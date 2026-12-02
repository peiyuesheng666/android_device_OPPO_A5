#!/usr/bin/env python3
"""Use this build's full kernel/DTB with the pinned, tested C17 ramdisk."""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path
import struct

TEMPLATE_SHA256 = '3996f6813758d2000d996bf9b8083aab114abfb8325a4c50efccd0c7c84fd156'
RAMDISK_SHA256 = '0be59216326cedf13e33597165a7fced939d0c5850f4051bd12b48ec93b93485'
PARTITION_BYTES = 67108864
sha256 = lambda data: hashlib.sha256(data).hexdigest()


def parse_boot(blob):
    if blob[:8] != b'ANDROID!':
        raise ValueError('Not an Android boot image')
    ksize, ka, rsize, ra, second, sa, ta, page, version, osbits = struct.unpack_from('<10I', blob, 8)
    if (ka, ra, ta, page, version, second) != (0x80008000, 0x81000000, 0x80000100, 2048, 0, 0):
        raise ValueError('Unexpected C17 boot header or component layout')
    align = lambda size: (size + page - 1) // page * page
    rd_start = page + align(ksize)
    if rd_start + rsize > len(blob) or any(blob[rd_start + align(rsize):]):
        raise ValueError('Truncated ramdisk or unexpected nonzero trailer')
    return blob[page:page + ksize], blob[rd_start:rd_start + rsize], page, osbits


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('template', 'kernel', 'output', 'report'):
        parser.add_argument('--' + name, type=Path, required=True)
    args = parser.parse_args()
    if args.output.exists() or args.report.exists():
        raise ValueError('Refusing to overwrite a boot or provenance report')
    original, kernel = args.template.read_bytes(), args.kernel.read_bytes()
    if sha256(original) != TEMPLATE_SHA256 or len(original) != PARTITION_BYTES:
        raise ValueError('C17 template does not match its recorded runtime provenance')
    _, ramdisk, page, osbits = parse_boot(original)
    if sha256(ramdisk) != RAMDISK_SHA256:
        raise ValueError('C17 original compressed ramdisk differs')
    spec = importlib.util.spec_from_file_location('pbam00_runtime',
            Path(__file__).with_name('verify-kernel-runtime-links.py'))
    runtime = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(runtime)
    image, trees = runtime.inspect_kernel(kernel)
    matching = [(data, tree) for data, tree in trees
                if tree.get('/::qcom,board-id') == struct.pack('>3I', 11, 1, 18031)]
    if len(matching) != 1:
        raise ValueError('Expected exactly one current compiled PBAM00 DTB')
    dtb, tree = matching[0]
    checks = runtime.verify_tree(tree)
    align = lambda size: (size + page - 1) // page * page
    header = bytearray(original[:page])
    struct.pack_into('<I', header, 8, len(kernel))
    digest = hashlib.sha1()
    for component in (kernel, ramdisk, b''):
        digest.update(component)
        digest.update(struct.pack('<I', len(component)))
    header[576:608] = digest.digest() + bytes(12)
    result = (bytes(header) + kernel + bytes(align(len(kernel)) - len(kernel))
              + ramdisk + bytes(align(len(ramdisk)) - len(ramdisk)))
    if len(result) > PARTITION_BYTES:
        raise ValueError('C17 boot exceeds the actual 64MiB partition')
    result += bytes(PARTITION_BYTES - len(result))
    new_kernel, new_ramdisk, new_page, new_osbits = parse_boot(result)
    if (new_kernel, new_ramdisk, new_page, new_osbits) != (kernel, ramdisk, page, osbits):
        raise ValueError('Repacked component read-back failed')
    before, after = bytearray(original[:page]), bytearray(result[:page])
    for data in (before, after):
        data[8:12] = bytes(4)
        data[576:608] = bytes(32)
    if before != after:
        raise ValueError('Unintended C17 header change')
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with args.output.open('xb') as out:
        out.write(result)
    if args.output.read_bytes() != result:
        raise ValueError('Local output read-back differs')
    record = {'status': 'C17_BOOT_LOCAL_STRUCTURE_PASSED',
              'template': str(args.template), 'template_sha256': sha256(original),
              'output': str(args.output), 'output_bytes': len(result),
              'output_sha256': sha256(result), 'compiled_kernel': str(args.kernel),
              'compiled_kernel_sha256': sha256(kernel), 'Image_sha256': sha256(image),
              'compiled_DTB_sha256': sha256(dtb), 'DTB_count': len(trees),
              'DTB_policy': 'same complete compiled kernel/DTB component as Pixel boot; no old DTB appended',
              'ramdisk_sha256': sha256(ramdisk), 'ramdisk_unchanged': True,
              'header_preserved_except_kernel_size_and_component_digest': True,
              'os_version_bits_unchanged': osbits, 'runtime_link_checks': checks,
              'flashed': False, 'runtime_verified': False,
              'limitations': ['C17 boot and hardware require this round runtime verification',
                             'System automatic rescue and REC 15 minute detection remain unverified']}
    args.report.write_text(json.dumps(record, indent=2) + '\n')
    print(json.dumps(record, indent=2))


if __name__ == '__main__':
    main()
