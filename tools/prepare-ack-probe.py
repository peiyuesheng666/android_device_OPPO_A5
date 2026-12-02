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
sha = lambda data: hashlib.sha256(data).hexdigest()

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
    new_entries = []
    for name, fields, body in entries:
        if name == 'init.recovery.qcom.rc':
            assert stat.S_ISREG(fields[1])
            assert body.count(b'7000000.dwc3') == 1
            assert body.count(b'/dev/block/platform/soc/7824900.sdhci') == 1
            body = body.replace(b'7000000.dwc3', b'7000000.usb').replace(
                b'/dev/block/platform/soc/7824900.sdhci', b'/dev/block/platform/soc@0/7824900.mmc')
        if body != before[name][1]:
            changed.append(name)
        new_entries.append((name, fields, body))
    assert changed == ['init.recovery.qcom.rc'], changed
    ramdisk = gzip.compress(cpio_write(new_entries), mtime=0)
    parsed = cpio_read(gzip.decompress(ramdisk))
    assert len(parsed) == len(entries)
    for name, fields, body in parsed:
        previous_fields, previous_body = before[name]
        assert fields[:6] == previous_fields[:6] and fields[7:11] == previous_fields[7:11]
        if name not in changed:
            assert body == previous_body, name
    image = (args.kernel_out / 'arch/arm64/boot/Image').read_bytes()
    assert image[56:60] == b'ARMd'
    release = (args.kernel_out / 'include/config/kernel.release').read_text().strip()
    assert release == '7.3.0-peiyuesheng-OPPOA5-kernel', release
    compressed = (args.kernel_out / 'arch/arm64/boot/Image.gz').read_bytes()
    assert gzip.decompress(compressed) == image
    dtb = (args.kernel_out / 'arch/arm64/boot/dts/qcom/sdm450-oppo-a5-lk.dtb').read_bytes()
    assert dtb[:4] == b'\xd0\x0d\xfe\xed' and struct.unpack_from('>I', dtb, 4)[0] == len(dtb)
    kernel = compressed + dtb
    cmdline = ('console=ttyMSM0,115200,n8 androidboot.console=ttyMSM0 androidboot.hardware=qcom '
               'androidboot.bootdevice=7824900.mmc androidboot.boot_devices=soc@0/7824900.mmc '
               'firmware_class.path=/vendor/firmware pstore.compress=none '
               'ramoops.mem_address=0x93f00000 ramoops.mem_size=0x100000 ramoops.record_size=0x20000 '
               'ramoops.console_size=0x20000 ramoops.pmsg_size=0x20000 ramoops.ftrace_size=0x1000 '
               'ramoops.ecc=0 ramoops.mem_type=0 a5logpart=1 a5bootguard=80 panic=5 oops=panic initcall_debug loglevel=8')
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
              'source_recovery_sha256': SOURCE_SHA, 'kernel_release': release,
              'kernel_sha256': sha(kernel), 'dtb_sha256': sha(dtb), 'ramdisk_sha256': sha(ramdisk),
              'changed_ramdisk_entries': changed, 'all_other_ramdisk_bytes_preserved': True,
              'cmdline': cmdline, 'ramoops_address': '0x93f00000', 'output': str(output),
              'image_bytes': PARTITION_BYTES, 'image_sha256': sha(output.read_bytes()),
              'intended_partition': 'boot/mmcblk0p27', 'device_writes': False, 'recovery_partition_written': False,
              'runtime_verified': False, 'bootguard_seconds': 80, 'probe_expected_to_return_recovery': True}
    (args.output_dir / 'manifest.json').write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps(report, indent=2))

if __name__ == '__main__':
    main()
