#!/usr/bin/env python3
"""Verify actual PBAM00 non-A/B OTA archive structure without flashing it."""
import argparse
import hashlib
import json
from pathlib import Path
import struct
import zipfile

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('package', type=Path)
parser.add_argument('--kernel-evidence', type=Path, required=True)
parser.add_argument('--report', type=Path, required=True)
args = parser.parse_args()
errors, review, images = [], [], {}
expected = json.loads(args.kernel_evidence.read_text())
limits = {'boot': 67108864, 'system': 10737418240, 'vendor': 1476395008}

def consume(stream, count):
    while count:
        data = stream.read(min(count, 1024 * 1024))
        if not data:
            raise ValueError('truncated sparse image')
        count -= len(data)

def sparse_size(archive, name):
    with archive.open(name) as src:
        header = src.read(28)
        if len(header) < 28 or struct.unpack_from('<I', header)[0] != 0xed26ff3a:
            return archive.getinfo(name).file_size, 'raw'
        magic, major, minor, file_hdr, chunk_hdr, block, blocks, chunks, checksum = struct.unpack('<I4H4I', header)
        if major != 1 or file_hdr < 28 or chunk_hdr < 12 or not block or block % 4:
            raise ValueError('invalid sparse image header')
        consume(src, file_hdr - 28)
        accounted = 0
        for index in range(chunks):
            data = src.read(12)
            if len(data) != 12:
                raise ValueError('truncated sparse chunk header')
            kind, reserved, chunk_blocks, total = struct.unpack('<2H2I', data)
            consume(src, chunk_hdr - 12)
            payload = total - chunk_hdr
            if kind == 0xcac1:
                expected_payload = chunk_blocks * block
            elif kind == 0xcac2:
                expected_payload = 4
            elif kind == 0xcac3:
                expected_payload = 0
            elif kind == 0xcac4:
                expected_payload = 4
                if chunk_blocks:
                    raise ValueError('CRC sparse chunk contains output blocks')
            else:
                raise ValueError('unknown sparse chunk type')
            if payload != expected_payload:
                raise ValueError('invalid sparse chunk payload length')
            consume(src, payload)
            accounted += chunk_blocks
            if accounted > blocks:
                raise ValueError('sparse chunks exceed declared output size')
        if accounted != blocks or src.read(1):
            raise ValueError('sparse output size mismatch or trailing bytes')
        return block * blocks, 'sparse'

digest = hashlib.sha256()
with args.package.open('rb') as src:
    while data := src.read(8 * 1024 * 1024):
        digest.update(data)
with zipfile.ZipFile(args.package) as z:
    names = z.namelist()
    if len(names) != len(set(names)):
        errors.append('Duplicate archive entry names')
    bad = z.testzip()
    if bad:
        errors.append('ZIP CRC failed: ' + bad)
    for name in names:
        if name.startswith('/') or '..' in Path(name).parts or '\\' in name:
            errors.append('Unsafe archive entry: ' + name)
    required = ['boot.img', 'META-INF/com/google/android/updater-script',
                'META-INF/com/google/android/update-binary', 'META-INF/com/android/metadata']
    for name in required:
        if name not in names:
            errors.append('Missing OTA entry: ' + name)
    metadata = {}
    if required[-1] in names:
        for line in z.read(required[-1]).decode().splitlines():
            if '=' in line:
                k, v = line.split('=', 1)
                metadata[k] = v
        if 'PBAM00' not in metadata.get('pre-device', '').split('|'):
            errors.append('Metadata pre-device does not select PBAM00')
        if metadata.get('ota-type') != 'BLOCK':
            errors.append('Expected BLOCK non-A/B OTA')
        if metadata.get('ota-wipe') == 'yes':
            errors.append('OTA requests userdata wipe')
    for part in ('system', 'vendor'):
        image = part + '.img'
        transfer = part + '.transfer.list'
        if image in names:
            try:
                logical, kind = sparse_size(z, image)
                images[part] = {'kind': kind, 'logical_bytes': logical, 'limit': limits[part]}
            except ValueError as exc:
                errors.append('Invalid ' + image + ': ' + str(exc))
        elif transfer in names:
            lines = z.read(transfer).decode().splitlines()
            try:
                version = int(lines[0])
                blocks = int(lines[1])
                if version not in (1, 2, 3, 4) or blocks <= 0:
                    raise ValueError('unsupported transfer version or empty image')
                highest = 0
                # v2+ lines 2/3 hold stash metadata, not block commands.
                for line in lines[4 if version >= 2 else 2:]:
                    fields = line.split()
                    if not fields:
                        continue
                    # Full block OTA should only have these commands. Incremental
                    # moves/patches require a known source build and separate review.
                    if fields[0] not in ('new', 'zero', 'erase'):
                        errors.append('Unexpected full OTA transfer command: ' + line)
                        continue
                    values = list(map(int, fields[1].split(',')))
                    if values[0] != len(values) - 1 or values[0] % 2:
                        raise ValueError('invalid block range count')
                    for start, end in zip(values[1::2], values[2::2]):
                        if start < 0 or end <= start:
                            raise ValueError('invalid block interval')
                        highest = max(highest, end)
                # total_blocks counts written blocks; highest range also covers
                # erase/zero ranges, preventing an undersized partition check.
                logical = max(blocks, highest) * 4096
                images[part] = {'kind': 'block-transfer', 'logical_bytes': logical,
                                'written_blocks': blocks, 'highest_block': highest,
                                'limit': limits[part]}
                if not any(n in names for n in (part + '.new.dat', part + '.new.dat.br')):
                    errors.append('Missing new block payload: ' + part)
            except (ValueError, IndexError) as exc:
                errors.append('Invalid ' + transfer + ': ' + str(exc))
        else:
            errors.append('Missing partition image or transfer list: ' + part)
    if 'boot.img' in names:
        boot = z.read('boot.img')
        if len(boot) < 1632 or boot[:8] != b'ANDROID!':
            errors.append('Invalid legacy boot image header')
        else:
            kernel_size, kernel_addr, ramdisk_size, ramdisk_addr, second_size, second_addr, tags_addr, page_size, version = struct.unpack_from('<9I', boot, 8)
            if version != 0 or page_size != 2048:
                errors.append('Unexpected boot header version/page size')
            kernel = boot[page_size:page_size + kernel_size]
            kernel_sha = hashlib.sha256(kernel).hexdigest()
            if len(kernel) != kernel_size or kernel_sha != expected['sha256']:
                errors.append('Packaged kernel differs from recorded compiled kernel')
            cmdline = (boot[64:576].split(b'\0', 1)[0] + b' ' +
                       boot[608:1632].split(b'\0', 1)[0]).decode(errors='replace').strip()
            for token in ('a5logpart=1', 'a5bootguard=80'):
                if token not in cmdline.split():
                    errors.append('Required boot argument missing: ' + token)
            ramdisk_start = ((page_size + kernel_size + page_size - 1) // page_size) * page_size
            if ramdisk_size <= 0 or ramdisk_start + ramdisk_size > len(boot):
                errors.append('Boot ramdisk absent or out of bounds')
            images['boot'] = {'logical_bytes': len(boot), 'limit': limits['boot'],
                              'kernel_sha256': kernel_sha, 'kernel_bytes': kernel_size,
                              'header_version': version, 'page_size': page_size,
                              'ramdisk_bytes': ramdisk_size, 'cmdline': cmdline}
    for part, info in images.items():
        if info['logical_bytes'] > limits[part]:
            errors.append('Partition image exceeds declared size: ' + part)
    if 'recovery.img' in names:
        review.append('Recovery image is present; verify installer never overwrites OrangeFox')
result = {'status': 'FAILED' if errors else 'ARCHIVE_STRUCTURE_PASSED',
          'package': str(args.package.resolve()), 'bytes': args.package.stat().st_size,
          'sha256': digest.hexdigest(), 'zip_crc': 'PASS' if not bad else 'FAIL',
          'metadata': metadata, 'images': images, 'errors': errors, 'review': review,
          'scope': 'Archive structure, CRC, image ranges and kernel provenance only; run inspect-a5-ota.py separately. Signatures, update-binary, image internals, encryption compatibility and runtime remain unverified.'}
args.report.write_text(json.dumps(result, indent=2, ensure_ascii=False) + '\n')
print(json.dumps(result, indent=2, ensure_ascii=False))
raise SystemExit(bool(errors))
