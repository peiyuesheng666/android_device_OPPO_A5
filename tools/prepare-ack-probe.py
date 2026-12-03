#!/usr/bin/env python3
"""Build an A5 kernel/ADB probe for boot; never write the recovery partition."""
import argparse
import gzip
import hashlib
import json
from pathlib import Path
import stat
import struct
import subprocess

SOURCE_SHA = 'd338227222d4ee7985499328208a34f53fb0de64ad6680582b3d8cf105e7bc6e'
PARTITION_BYTES = 67108864
ACK_PROBE_CMDLINE = ('console=ttyMSM0,115200,n8 androidboot.console=ttyMSM0 androidboot.hardware=qcom '
               'androidboot.bootdevice=7824900.mmc androidboot.boot_devices=soc@0/7824900.mmc '
               'firmware_class.path=/vendor/firmware pstore.compress=none '
               'ramoops.mem_address=0x93f00000 ramoops.mem_size=0x100000 ramoops.record_size=0x20000 '
               'ramoops.console_size=0x20000 ramoops.pmsg_size=0x20000 ramoops.ftrace_size=0x1000 '
               'ramoops.ecc=0 ramoops.mem_type=0 a5logpart=1 a5bootguard=80 panic=5 oops=panic initcall_debug loglevel=8')
sha = lambda data: hashlib.sha256(data).hexdigest()

# Stock PBAM00 LK places the arm64 Image and firmware-fixed FDT here.
# image_size in the arm64 header includes BSS and early page tables.
LK_IMAGE_BASE = 0x10080000
LK_FDT_BASE = 0x13400000


def check_lk_image(image):
    if len(image) < 64 or image[56:60] != b'ARMd':
        raise ValueError('Expected an arm64 Image')
    image_size = struct.unpack_from('<Q', image, 16)[0]
    if image_size < len(image):
        raise ValueError('Invalid arm64 image_size for the PBAM00 boot image')
    end = LK_IMAGE_BASE + image_size
    if end > LK_FDT_BASE:
        raise ValueError(f'PBAM00 kernel ends at {end:#x}, overlapping the LK FDT at {LK_FDT_BASE:#x}')
    return LK_FDT_BASE - end

def cpio_read(data):
    entries, pos = [], 0
    while pos + 110 <= len(data):
        magic = data[pos:pos + 6]
        assert magic in (b'070701', b'070702')
        values = [int(data[pos + 6 + i * 8:pos + 14 + i * 8], 16) for i in range(13)]
        name_end = pos + 110 + values[11]
        name = data[pos + 110:name_end - 1].decode()
        assert data[name_end - 1] == 0
        start = (name_end + 3) & ~3
        body = data[start:start + values[6]]
        assert len(body) == values[6]
        pos = (start + values[6] + 3) & ~3
        entries.append((name, values, body))
        if name == 'TRAILER!!!':
            return entries
    raise ValueError('Missing CPIO trailer')

def cpio_write(entries):
    out = bytearray()
    for name, metadata, body in entries:
        fields = list(metadata)
        fields[6] = len(body)
        fields[11] = len(name.encode()) + 1
        fields[12] = 0
        out += b'070701' + ''.join(f'{value:08x}' for value in fields).encode() + name.encode() + b'\0'
        out += bytes((-len(out)) % 4)
        out += body
        out += bytes((-len(out)) % 4)
    return bytes(out)

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source-recovery', required=True, type=Path)
    parser.add_argument('--kernel-out', required=True, type=Path)
    parser.add_argument('--mkbootimg', required=True, type=Path)
    parser.add_argument('--output-dir', required=True, type=Path)
    parser.add_argument('--cache-snapshot', action='store_true', help='Include PBAM00 boot-only cache logger')
    args = parser.parse_args()
    args.output_dir.mkdir(parents=True, exist_ok=False)
    original = args.source_recovery.read_bytes()
    assert sha(original) == SOURCE_SHA
    assert original[:8] == b'ANDROID!'
    ksize, ka, rsize, ra, ssize, sa, tags, page, version, osbits = struct.unpack_from('<10I', original, 8)
    assert (ka, ra, tags, page, version, ssize) == (0x80008000, 0x81000000, 0x80000100, 2048, 0, 0)
    rd_start = page + ((ksize + page - 1) // page) * page
    entries = cpio_read(gzip.decompress(original[rd_start:rd_start + rsize]))
    before = {name: (list(fields), body) for name, fields, body in entries}
    assert 'system/bin/recovery' in before and 'init' in before
    changed = []
    config = (args.kernel_out / '.config').read_text().splitlines()
    use_binderfs = 'CONFIG_ANDROID_BINDERFS=y' in config
    if use_binderfs:
        devices = next(line for line in config if line.startswith('CONFIG_ANDROID_BINDER_DEVICES='))
        binder_nodes = ('binder', 'hwbinder', 'vndbinder')
        if not set(binder_nodes).issubset(devices.partition('=')[2].strip('"').split(',')):
            raise ValueError('ACK probe requires binder, hwbinder and vndbinder in binderfs')
    capture_name = 'system/etc/a5-ack-cache.sh'
    if args.cache_snapshot:
        capture = Path(__file__).with_name('ack-cache-snapshot.sh').read_bytes()
        assert capture_name not in before and capture.startswith(b'#!/system/bin/sh\n')
    new_entries = []
    for name, fields, body in entries:
        if name == 'prop.default':
            # On the ACK DRM backend an unspecified format falls back to RGB565.
            # A5 minui draws four-byte pixels; BGRX selects DRM_FORMAT_XRGB8888.
            assert stat.S_ISREG(fields[1]) and b'ro.minui.pixel_format=' not in body
            body = body.rstrip(b'\n') + b'\nro.minui.pixel_format=BGRX_8888\n'
        if name == 'init.recovery.qcom.rc':
            assert stat.S_ISREG(fields[1])
            assert body.count(b'7000000.dwc3') == 1
            assert body.count(b'/dev/block/platform/soc/7824900.sdhci') == 1
            body = body.replace(b'7000000.dwc3', b'7000000.usb').replace(
                b'/dev/block/platform/soc/7824900.sdhci', b'/dev/block/platform/soc@0/7824900.mmc')
        if name == 'system/etc/init/hw/init.rc' and use_binderfs:
            classic = b'    # PBAM00 stock kernel provides /dev/binder directly.\n    chmod 0666 /dev/binder\n'
            if body.count(classic) != 1 or body.count(b'    start servicemanager\n') != 1:
                raise ValueError('Unrecognized PBAM00 recovery Binder init layout')
            if body.index(classic) > body.index(b'    start servicemanager\n'):
                raise ValueError('Binder setup must precede servicemanager')
            binder_setup = ['    mkdir /dev/binderfs 0755 root root',
                            '    mount binder binder /dev/binderfs']
            for node in binder_nodes:
                binder_setup.extend([f'    chmod 0666 /dev/binderfs/{node}',
                                     f'    symlink /dev/binderfs/{node} /dev/{node}'])
            body = body.replace(classic, ('\n'.join(binder_setup) + '\n').encode())
        if args.cache_snapshot and name == 'system/etc/init/hw/init.rc':
            anchor = b'    start servicemanager\n'
            assert body.count(anchor) == 1
            body = body.replace(anchor, b'    start a5_ack_capture\n' + anchor)
            body += (b'\nservice a5_ack_capture /system/bin/sh /system/etc/a5-ack-cache.sh\n'
                     b'    user root\n    seclabel u:r:recovery:s0\n    disabled\n    oneshot\n')
        if args.cache_snapshot and name == 'TRAILER!!!':
            metadata = list(before['system/etc/init/hw/init.rc'][0])
            metadata[0] = max(f[0] for _, f, _ in entries) + 1
            metadata[1:5] = [stat.S_IFREG | 0o644, 0, 0, 1]
            new_entries.append((capture_name, metadata, capture))
        if body != before[name][1]:
            changed.append(name)
        new_entries.append((name, fields, body))
    expected = {'init.recovery.qcom.rc', 'prop.default'}
    if use_binderfs or args.cache_snapshot:
        expected.add('system/etc/init/hw/init.rc')
    assert len(changed) == len(expected) and set(changed) == expected, changed
    ramdisk = gzip.compress(cpio_write(new_entries), mtime=0)
    parsed = cpio_read(gzip.decompress(ramdisk))
    assert len(parsed) == len(entries) + int(args.cache_snapshot)
    parsed_files = {name: body for name, _, body in parsed}
    if use_binderfs:
        init = parsed_files['system/etc/init/hw/init.rc']
        start = init.index(b'    start servicemanager\n')
        assert b'    mount binder binder /dev/binderfs\n' in init[:start]
        for node in binder_nodes:
            chmod = f'    chmod 0666 /dev/binderfs/{node}\n'.encode()
            link = f'    symlink /dev/binderfs/{node} /dev/{node}\n'.encode()
            assert chmod in init[:start] and link in init[:start]
            assert init.index(chmod) < init.index(link) < start
    for name, fields, body in parsed:
        if args.cache_snapshot and name == capture_name:
            assert body == capture and fields[1] == stat.S_IFREG | 0o644
            continue
        previous_fields, previous_body = before[name]
        assert fields[:6] == previous_fields[:6] and fields[7:11] == previous_fields[7:11]
        if name not in changed:
            assert body == previous_body, name
    image = (args.kernel_out / 'arch/arm64/boot/Image').read_bytes()
    fdt_clearance = check_lk_image(image)
    release = (args.kernel_out / 'include/config/kernel.release').read_text().strip()
    assert release == '7.3.0-peiyuesheng-OPPOA5-kernel', release
    if b'Linux version ' + release.encode('ascii') + b' ' not in image:
        raise ValueError('Compiled Image release differs from kernel.release')
    compressed = (args.kernel_out / 'arch/arm64/boot/Image.gz').read_bytes()
    assert gzip.decompress(compressed) == image
    dtb = (args.kernel_out / 'arch/arm64/boot/dts/qcom/sdm450-oppo-a5-lk.dtb').read_bytes()
    assert dtb[:4] == b'\xd0\x0d\xfe\xed' and struct.unpack_from('>I', dtb, 4)[0] == len(dtb)
    kernel = compressed + dtb
    cmdline = ACK_PROBE_CMDLINE
    (args.output_dir / 'Image.gz-dtb').write_bytes(kernel)
    (args.output_dir / 'ramdisk.gz').write_bytes(ramdisk)
    (args.output_dir / 'cmdline.txt').write_text(cmdline + '\n')
    output = args.output_dir / 'ack-7.3-PBAM00-probe.raw.img'
    os_version = '.'.join(str((osbits >> shift) & 0x7f) for shift in [25, 18, 11])
    patch = f'{2000 + ((osbits >> 4) & 0x7f):04d}-{osbits & 0xf:02d}'
    subprocess.run(['python3', str(args.mkbootimg), '--header_version', '0', '--base', '0x80000000',
                    '--kernel_offset', '0x8000', '--ramdisk_offset', '0x1000000', '--second_offset', '0',
                    '--tags_offset', '0x100', '--pagesize', '2048', '--kernel', str(args.output_dir / 'Image.gz-dtb'),
                    '--ramdisk', str(args.output_dir / 'ramdisk.gz'), '--cmdline', cmdline,
                    '--os_version', os_version, '--os_patch_level', patch, '--output', str(output)], check=True)
    boot = output.read_bytes()
    assert len(boot) <= PARTITION_BYTES
    sizes = struct.unpack_from('<10I', boot, 8)
    assert sizes[0] == len(kernel) and sizes[2] == len(ramdisk) and sizes[8] == 0 and sizes[9] == osbits
    assert boot[page:page + len(kernel)] == kernel
    new_rd_start = page + ((len(kernel) + page - 1) // page) * page
    assert boot[new_rd_start:new_rd_start + len(ramdisk)] == ramdisk
    output.write_bytes(boot + bytes(PARTITION_BYTES - len(boot)))
    report = {'purpose': 'ACK kernel and root ADB bring-up only; not Android boot completion or recovery display acceptance',
              'source_recovery_sha256': SOURCE_SHA, 'kernel_release': release, 'lk_fdt_clearance_bytes': fdt_clearance,
              'kernel_sha256': sha(kernel), 'dtb_sha256': sha(dtb), 'ramdisk_sha256': sha(ramdisk),
              'changed_ramdisk_entries': changed,
              'added_ramdisk_entries': [capture_name] if args.cache_snapshot else [],
              'cache_snapshot_sha256': sha(capture) if args.cache_snapshot else None,
              'binderfs_default_nodes': list(binder_nodes) if use_binderfs else [],
              'binderfs_setup_precedes_servicemanager': use_binderfs,
              'all_other_ramdisk_bytes_preserved': True,
              'cmdline': cmdline, 'ramoops_address': '0x93f00000', 'output': str(output),
              'image_bytes': PARTITION_BYTES, 'image_sha256': sha(output.read_bytes()),
              'intended_partition': 'boot/mmcblk0p27', 'device_writes': False, 'recovery_partition_written': False,
              'runtime_verified': False, 'bootguard_seconds': 80, 'probe_expected_to_return_recovery': True}
    (args.output_dir / 'manifest.json').write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps(report, indent=2))

if __name__ == '__main__':
    main()
