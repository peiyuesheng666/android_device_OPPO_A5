#!/usr/bin/env python3
"""Verify per-sample checksums and extract the A5 bring-up kernel ring."""
import argparse
import json
from pathlib import Path
import re
import zlib

SLOT = 512 * 1024
HEADER = 4096

def decode(source):
    data = source.read_bytes()
    if len(data) != 16 * SLOT:
        raise ValueError('Unexpected cache trace size')
    trailer = data[-HEADER:].split(b'\x00', 1)[0]
    if trailer.startswith(b'A5EXPIRE1 '):
        match = re.fullmatch(rb'(A5EXPIRE1 (\d+) (\d+)) ([0-9a-f]{8})\n', trailer)
        if not match or zlib.crc32(match[1]) != int(match[4], 16):
            raise ValueError('Invalid watchdog expiry record')
        timeout, uptime_ns = int(match[2]), int(match[3])
        if not 30 <= timeout <= 600 or uptime_ns < timeout * 10**9:
            raise ValueError('Inconsistent watchdog expiry time')
        (source.parent / 'watchdog-expiry.json').write_text(json.dumps(
            dict(timeout_seconds=timeout, expiry_boottime_ns=uptime_ns, action='recovery reset'), indent=2)+'\n')
    records = []
    for idx in range(16):
        slot = data[idx * SLOT : (idx + 1) * SLOT]
        header = slot[:HEADER].split(b'\x00', 1)[0]
        if not header:
            continue
        match = re.fullmatch(rb'A5CACHE1 (\d+) (\d+) (\d+) ([0-9a-f]{8})\n', header)
        if not match:
            raise ValueError(f'Invalid slot {idx} header')
        seq, uptime, length = map(int, match.groups()[:3])
        if seq != idx or not 0 < length <= SLOT - HEADER:
            raise ValueError(f'Invalid record bounds in slot {idx}')
        payload = slot[HEADER:HEADER + length]
        if zlib.crc32(payload) != int(match[4], 16):
            raise ValueError(f'Checksum mismatch for slot {idx}')
        name = f'slot-{idx:02d}-kernel-{uptime:03d}s.txt'
        (source.parent / name).write_bytes(payload)
        records.append(dict(slot=idx, seconds=uptime, size=length, file=name))
    if not records:
        raise ValueError('No committed cache trace records')
    (source.parent / 'trace-index.json').write_text(json.dumps(records, indent=2)+'\n')
    return records

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('trace', type=Path)
    records = decode(parser.parse_args().trace)
    print(f"{len(records)} verified samples from {records[0]['seconds']}s to {records[-1]['seconds']}s")
