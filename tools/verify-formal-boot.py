#!/usr/bin/env python3
"""Read-only checks of the one formal A5 boot; never repack a C17 variant."""
import argparse
import gzip
import hashlib
import importlib.util
import json
from pathlib import Path
import re
import stat
import struct
import subprocess


def digest(data):
    return hashlib.sha256(data).hexdigest()


def elf_build_id(data):
    assert data[:6] == b'\x7fELF\x02\x01', 'Expected little-endian ELF64 init'
    phoff = struct.unpack_from('<Q', data, 32)[0]
    phsize, phcount = struct.unpack_from('<HH', data, 54)
    for index in range(phcount):
        header = phoff + index * phsize
        if struct.unpack_from('<I', data, header)[0] != 4:
            continue
        offset = struct.unpack_from('<Q', data, header + 8)[0]
        size = struct.unpack_from('<Q', data, header + 32)[0]
        limit = offset + size
        while offset + 12 <= limit:
            namesize, descsize, kind = struct.unpack_from('<III', data, offset)
            offset += 12
            name = data[offset:offset + namesize]
            offset = (offset + namesize + 3) & ~3
            description = data[offset:offset + descsize]
            offset = (offset + descsize + 3) & ~3
            assert offset <= limit
            if name == b'GNU\0' and kind == 3:
                assert description
                return description.hex()
    raise ValueError('Missing GNU build-id')


def cpio_entries(data, duplicate_directories=None, entry_owners=None):
    position = 0
    entries = {}
    directory_owners = {}
    while position + 110 <= len(data):
        header = data[position:position + 110]
        assert header[:6] in (b'070701', b'070702'), position
        fields = [int(header[6 + i * 8:14 + i * 8], 16) for i in range(13)]
        mode, size, name_size = fields[1], fields[6], fields[11]
        start = position + 110
        name = data[start:start + name_size - 1].decode()
        assert data[start + name_size - 1] == 0
        start = (start + name_size + 3) & ~3
        payload = data[start:start + size]
        assert len(payload) == size
        position = (start + size + 3) & ~3
        if name == 'TRAILER!!!':
            return entries
        name = name.removeprefix('./').lstrip('/')
        if name in entries:
            previous_mode, previous_payload = entries[name]
            # mkbootfs can emit /dev once for the root tree and again for
            # device-node input. Identical empty directories are idempotent;
            # files, conflicting modes/owners, and directory data are not.
            assert stat.S_ISDIR(mode) and stat.S_ISDIR(previous_mode), ('Duplicate non-directory ramdisk entry', name)
            assert mode == previous_mode and directory_owners[name] == (fields[2], fields[3]), ('Conflicting duplicate directory', name)
            assert not payload and not previous_payload, ('Nonempty duplicate directory', name)
            if duplicate_directories is not None:
                duplicate_directories.append({'name': name, 'mode': mode, 'uid': fields[2], 'gid': fields[3]})
            continue
        entries[name] = (mode, payload)
        if entry_owners is not None:
            entry_owners[name] = (fields[2], fields[3])
        if stat.S_ISDIR(mode):
            directory_owners[name] = (fields[2], fields[3])
    raise ValueError('Missing CPIO trailer')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--android-root', required=True, type=Path)
    parser.add_argument('--out-dir', default='out')
    parser.add_argument('--report', required=True, type=Path)
    args = parser.parse_args()
    root = args.android_root
    product = root / args.out_dir / 'target/product/PBAM00'
    boot = (product / 'boot.img').read_bytes()
    assert boot[:8] == b'ANDROID!' and len(boot) <= 67108864
    ksize, ka, rsize, ra, second, sa, ta, page, version, osbits = struct.unpack_from('<10I', boot, 8)
    assert (ka, ra, ta, page, version, second) == (0x80008000, 0x81000000, 0x80000100, 2048, 0, 0)
    assert boot[page:page + ksize] == (product / 'kernel').read_bytes()
    rd_start = page + (ksize + page - 1) // page * page
    ramdisk = boot[rd_start:rd_start + rsize]
    assert len(ramdisk) == rsize
    unpacked = gzip.decompress(ramdisk) if ramdisk.startswith(b'\x1f\x8b') else ramdisk
    duplicate_directories = []
    entry_owners = {}
    entries = cpio_entries(unpacked, duplicate_directories, entry_owners)
    mode, init = entries['init']
    assert entry_owners['init'] == (0, 0), 'Formal root init must be owned by root:root'
    assert stat.S_ISREG(mode) and mode & 0o111 and init.startswith(b'\x7fELF')
    assert stat.S_IMODE(mode) == 0o750, 'Formal root init must retain the proven 0750 layout'
    assert 'system/init' not in entries, 'Obsolete misplaced /system/init remains in ramdisk'
    assert init == (product / 'ramdisk/init').read_bytes()
    assert b'PBAM00_METADATA ready backend=/cache/metadata before=selinux_setup' in init
    assert b'cache is not the mounted ext4 backend' in init
    fstab = (root / 'device/oppo/PBAM00/rootdir/fstab.qcom').read_bytes()
    assert entries['fstab.qcom'][1] == fstab
    rows = [line.split() for line in fstab.decode().splitlines() if line and not line.startswith('#')]
    cache = [row for row in rows if row[1] == '/cache']
    assert len(cache) == 1 and cache[0][2] == 'ext4' and 'first_stage_mount' in cache[0][4].split(',')
    data = [row for row in rows if row[1] == '/data']
    assert [row[2] for row in data] == ['ext4', 'f2fs']
    assert all('sysfs_path=/dev/a5-emmc' in row[4] and 'formattable' not in row[4] and 'resize' not in row[4] for row in data)
    assert [row[2] for row in rows if row[1] == '/system'] == ['ext4', 'erofs']
    cmdline = (boot[64:576].split(b'\0', 1)[0] + b' ' + boot[608:1632].split(b'\0', 1)[0]).decode().strip()
    options = cmdline.split()
    for option in ('a5logpart=1', 'ramoops.console_size=0x20000', 'ramoops.pmsg_size=0x20000',
                   'ramoops.mem_size=0x100000', 'ramoops.record_size=0x20000', 'ramoops.dump_oops=1'):
        assert option in options, option
    assert 'androidboot.selinux=permissive' not in options
    spec = importlib.util.spec_from_file_location('pbam00_runtime_links',
            Path(__file__).with_name('verify-kernel-runtime-links.py'))
    runtime = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(runtime)
    image, trees = runtime.inspect_kernel(boot[page:page + ksize])
    chosen = [tree for _, tree in trees
              if tree.get('/::qcom,board-id') == struct.pack('>3I', 11, 1, 18031)]
    assert len(chosen) == 1, 'Expected exactly one PBAM00 DTB'
    assert image.count(b'IKCFG_ST') == image.count(b'IKCFG_ED') == 1
    config = gzip.decompress(image.split(b'IKCFG_ST', 1)[1].split(b'IKCFG_ED', 1)[0])
    bootloader_symbols = runtime.verify_bootloader_symbols(chosen[0])
    ramoops = runtime.verify_ramoops_boot(chosen[0], options, config.decode().splitlines())
    module = root / args.out_dir / 'soong/.intermediates/device/oppo/PBAM00/src/bootinit/init_first_stage.pbam00'
    candidates = [p for p in module.glob('*/unstripped/init') if 'android_ramdisk_arm64' in str(p)]
    assert len(candidates) == 1, [str(p) for p in candidates]
    unstripped = candidates[0]
    stripped = unstripped.parent.parent / 'init'
    assert stripped.read_bytes() == init, 'Ramdisk init differs from the source-built module output'
    build_id = elf_build_id(init)
    assert elf_build_id(unstripped.read_bytes()) == build_id, 'Unstripped and installed init build-id differ'
    toolchains = sorted((root / 'prebuilts/clang/host/linux-x86').glob('clang-r*/bin/llvm-objdump'))
    assert toolchains
    result = subprocess.run([str(toolchains[-1]), '-d', '--no-show-raw-insn', str(unstripped)],
                            check=True, capture_output=True, text=True)
    assert re.search(r'\bbl\s+[^\n]*<__wrap_execv>', result.stdout), 'First stage does not call the wrapped execv'
    assert '<__wrap_execv>:' in result.stdout
    record = {'status': 'FORMAL_SHARED_BOOT_LOCAL_CHECKS_PASSED', 'boot_sha256': digest(boot),
              'boot_bytes': len(boot), 'kernel_sha256': digest((product / 'kernel').read_bytes()),
              'init_sha256': digest(init), 'init_mode': oct(mode),
              'init_uid': entry_owners['init'][0], 'init_gid': entry_owners['init'][1],
              'misplaced_system_init_absent': True,
              'ramdisk_sha256': digest(ramdisk), 'ramdisk_entries': len(entries),
              'duplicate_empty_directory_entries': duplicate_directories,
              'fstab_sha256': digest(fstab), 'cmdline': cmdline, 'ramoops': ramoops,
              'bootloader_symbols': bootloader_symbols,
              'wrapped_execv_call_verified': True, 'unstripped_init': str(unstripped),
              'source_module_init': str(stripped), 'init_build_id': build_id,
              'source_module_bytes_match_ramdisk': True, 'unstripped_build_id_matches_ramdisk': True,
              'metadata_backend': '/cache/metadata', 'formal_boot_permissiver_applied': False,
              'image_mutations': False, 'phone_operations': False, 'runtime_verified': False,
              'limits': ['Actual C17 and PixelOS boot required', 'Observe metadata relabel and AConfig runtime',
                         'C17 policy and interface preflight required before writing',
                         'Permissiver install state must be tracked separately']}
    args.report.parent.mkdir(parents=True, exist_ok=True)
    args.report.write_text(json.dumps(record, indent=2) + '\n')
    print(record['status'], record['boot_sha256'])


if __name__ == '__main__':
    main()
