#!/usr/bin/env python3
"""Validate A5 ramdisk preparation against the pinned clean Fox init files."""
from pathlib import Path
import argparse
import contextlib
import hashlib
import importlib.util
import io
import json
import subprocess
import sys
import tempfile
import zlib

sys.dont_write_bytecode = True
DEVICE = Path(__file__).resolve().parents[1]
PIN = '8cd9df2b4cbbbf99acc3182faaa8d0f10cee9779'


def load(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def snapshot(root):
    return {p.relative_to(root).as_posix(): hashlib.sha256(p.read_bytes()).hexdigest()
            for p in root.rglob('*') if p.is_file() and not p.is_symlink()}


def run(args):
    prepare = load('prepare_ramdisk', DEVICE / 'tools/prepare-ramdisk.py')
    staging = load('stage_device', DEVICE / 'tools/stage-device.py')
    staging.verify_assets()
    kernel = (DEVICE / 'prebuilt/Image.gz-dtb').read_bytes()
    provenance = json.loads((DEVICE / 'prebuilt/kernel-provenance.json').read_text())
    assert hashlib.sha256(kernel).hexdigest() == provenance['kernel_sha256']
    stream = zlib.decompressobj(16 + zlib.MAX_WBITS)
    image = stream.decompress(kernel)
    assert b'Linux version 4.19.' in image
    assert hashlib.sha256(stream.unused_data).hexdigest() == provenance['dtb_tail_sha256']
    cmdline = ' '.join(line.split(':=', 1)[-1].split('+=', 1)[-1].strip()
                       for line in (DEVICE / 'kernel-cmdline.mk').read_text().splitlines()
                       if line.startswith('BOARD_KERNEL_CMDLINE '))
    assert 'a5bootguard=' not in cmdline and 'a5logpart=0' in cmdline and 'panic=0' in cmdline
    assert 'ramoops.dump_oops=0' in cmdline and 'ramoops.pmsg_size=0x40000' in cmdline
    assert len(cmdline.encode()) < 1536
    for path in (DEVICE / 'tools').glob('*.py'):
        compile(path.read_text(), str(path), 'exec')
    artifact = args.evidence.absolute()
    artifact.mkdir(parents=True, exist_ok=True)
    base = args.fox_tree / 'bootable/recovery'
    raw = {}
    for source, target in (
        ('etc/init.rc', 'system/etc/init/hw/init.rc'),
        ('etc/init.recovery.service22.rc', 'init.recovery.service.rc'),
        ('etc/init.recovery.logd.rc', 'init.recovery.logd.rc'),
    ):
        raw[target] = subprocess.check_output(['git', '-C', str(base), 'show', PIN + ':' + source])
    tests = ['independent 4.19 kernel and DTB match provenance, recovery cmdline has no system watchdog']
    try:
        prepare.prepare_init(raw['system/etc/init/hw/init.rc'].decode() + '\non fs\n    mount_all /fstab.unsafe\n')
    except ValueError as error:
        assert 'pinned clean Fox source' in str(error)
    else:
        raise AssertionError('changed common init source was accepted')
    tests.append('changed common init input rejected by clean source hash')
    # DrvFS cannot create the absolute POSIX symlinks found in real ramdisks.
    # Keep this disposable fixture on the Linux temp filesystem.
    with tempfile.TemporaryDirectory(prefix='a5-rescue-qa-') as temp:
        root = Path(temp) / 'root'
        root.mkdir()
        for name, data in raw.items():
            path = root / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(data)
        (root / 'prop.default').write_text('ro.secure=1\nro.debuggable=0\nro.secure=1\nro.adb.secure=1\n')
        (root / 'etc').symlink_to('/system/etc')
        (root / 'sbin').symlink_to('/system/bin')
        (root / 'system/bin').mkdir()
        for name in prepare.OPTIONAL_HOOKS:
            path = prepare.ramdisk_path(root, name)
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text('#!/system/bin/sh\necho unexpected installer startup\n')
        (root / 'system/etc/twrp.fstab').write_text('/data ext4 /dev/block/bootdevice/by-name/userdata\n')
        (root / 'fstab.qcom').write_text('/dev/block/mmcblk0p63 /data ext4 rw wait\n')
        (root / 'system/etc/twrp.flags').write_text('/data flags=storage;datamedia\n')
        (root / 'vendor/etc').mkdir(parents=True)
        (root / 'vendor/etc/fstab.qcom').write_text('/dev/block/mmcblk0p63 /data ext4 rw wait\n')
        (root / 'fstab.alias').symlink_to('/vendor/etc/fstab.qcom')
        with contextlib.redirect_stdout(io.StringIO()):
            prepare.prepare(root)
        first = snapshot(root)
        with contextlib.redirect_stdout(io.StringIO()):
            prepare.prepare(root)
        assert first == snapshot(root), 'ramdisk preparation is not idempotent'
        tests.append('clean pinned init transformed, idempotent, virtual absolute symlink paths contained')
        props = (root / 'prop.default').read_text()
        for key, value in prepare.PROPERTIES.items():
            assert props.count(key + '=') == 1
            assert key + '=' + value + '\n' in props
        tests.append('effective recovery properties deduplicated')
        assert all(not prepare.ramdisk_path(root, name).exists() for name in prepare.OPTIONAL_HOOKS)
        assert not any(line.strip() and not line.startswith('#') for line in
                       (root / 'system/etc/twrp.fstab').read_text().splitlines())
        for name in ('fstab.qcom', 'system/etc/twrp.flags', 'vendor/etc/fstab.qcom', 'fstab.alias'):
            text = prepare.ramdisk_path(root, name).read_text()
            assert not any(line.strip() and not line.startswith('#') for line in text.splitlines())
        tests.append('installer hooks removed, all alternate fstabs/flags including a virtual symlink contain no entries')
        for name in raw:
            target = artifact / ('prepared-' + Path(name).name)
            target.write_bytes((root / name).read_bytes())
        (artifact / 'effective-prop.default').write_text(props)
        if args.init_verifier:
            results = []
            for name in tuple(raw) + (
                'init.recovery.qcom.rc', 'init.recovery.pbam00_rescue.rc', 'init.recovery.pbam00_usb.rc',
            ):
                command = [str(args.init_verifier), str(root / name)]
                result = subprocess.run(command, text=True, capture_output=True)
                results.append({'file': name, 'exit': result.returncode,
                                'stdout': result.stdout, 'stderr': result.stderr})
            (artifact / 'host-init-verifier.json').write_text(json.dumps(results, indent=2) + '\n')
            assert all(r['exit'] == 0 for r in results), results
            tests.append('native host_init_verifier passed every prepared and A5 init script')
        # Unknown userdata mount actions fail before any output write.
        injected = root / 'init.recovery.unexpected.rc'
        injected.write_text('on fs\n    mount_all /fstab.unsafe\n')
        before = snapshot(root)
        try:
            prepare.prepare(root)
        except ValueError as error:
            assert 'forbidden startup route' in str(error)
        else:
            raise AssertionError('unsafe additional init script was accepted')
        assert snapshot(root) == before
        tests.append('unexpected mount_all rejected before mutation')
        injected.unlink()
        loop = root / 'loop'
        loop.symlink_to('/loop')
        try:
            prepare.ramdisk_path(root, 'loop/file')
        except ValueError:
            pass
        else:
            raise AssertionError('symlink loop accepted')
        tests.append('symlink loop rejected')

        guard = (DEVICE / 'recovery/root/system/bin/pbam00-rescue-guard.sh').read_text()
        guard_results = []
        cases = [
            ('memory-safe', 'tmpfs /data tmpfs rw 0 0\ntmpfs /tmp tmpfs rw 0 0\n', True, 0),
            ('physical-data', '/dev/block/mmcblk0p63 /data ext4 rw 0 0\ntmpfs /tmp tmpfs rw 0 0\n', True, 1),
            ('missing-data', 'tmpfs /tmp tmpfs rw 0 0\n', True, 1),
            ('other-block-mount', 'tmpfs /data tmpfs rw 0 0\ntmpfs /tmp tmpfs rw 0 0\n/dev/block/mmcblk0p63 /hidden ext4 rw 0 0\n', True, 1),
            ('pmsg-not-isolated', 'tmpfs /data tmpfs rw 0 0\ntmpfs /tmp tmpfs rw 0 0\n', False, 1),
        ]
        for name, mounts, isolated, expected in cases:
            case = Path(temp) / name
            case.mkdir()
            (case / 'mounts').write_text(mounts)
            (case / 'null').touch()
            if isolated:
                (case / 'pmsg').hardlink_to(case / 'null')
            else:
                (case / 'pmsg').touch()
            body = guard
            for source, target in (
                ('/proc/mounts', case / 'mounts'), ('/dev/pmsg0', case / 'pmsg'),
                ('/dev/null', case / 'null'), ('/dev/kmsg', case / 'kmsg'),
                ('/tmp/pbam00-rescue', case / 'settings'),
            ):
                body = body.replace(source, str(target))
            body = 'setprop() { printf "%s\\n" "$*" >>"' + str(case / 'properties') + '"; }\n' + body
            result = subprocess.run(['sh'], input=body, text=True, capture_output=True)
            assert result.returncode == expected, (name, result)
            assert (case / 'properties').exists() == (expected == 0)
            guard_results.append({'case': name, 'exit': result.returncode,
                                  'ready_set': (case / 'properties').exists()})
        tests.append('real shell guard accepts memory isolation and rejects four failure modes')
    report = {
        'clean_recovery_commit': PIN,
        'clean_inputs': {name: hashlib.sha256(data).hexdigest() for name, data in raw.items()},
        'tests': tests, 'guard_cases': guard_results,
        'source_sha256': snapshot(DEVICE),
        'recovery_built': False, 'phone_operated': False, 'runtime_verified': False,
    }
    (artifact / 'static-validation.json').write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps({'tests': tests, 'guard_cases': guard_results,
                      'evidence': str(artifact)}, indent=2))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--fox-tree', type=Path, required=True)
    parser.add_argument('--evidence', type=Path, required=True)
    parser.add_argument('--init-verifier', type=Path)
    run(parser.parse_args())
