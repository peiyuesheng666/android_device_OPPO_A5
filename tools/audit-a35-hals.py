#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Audit A.35 HAL roots without starting or installing any HAL."""
import argparse
import json
from pathlib import Path
import re
import subprocess

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('stock_vendor', type=Path)
p.add_argument('output', type=Path)
p.add_argument('--readelf', default='readelf')
a = p.parse_args()
stock = a.stock_vendor
services = {}
for rc in sorted((stock / 'etc/init').rglob('*.rc')):
    for match in re.finditer(r'^service\s+(\S+)\s+(?:/system)?/vendor/(\S+)', rc.read_text(errors='replace'), re.M):
        name, path = match.groups()
        services.setdefault(path, []).append([name, rc.relative_to(stock).as_posix()])


def nonempty(path):
    return path.is_file() and path.stat().st_size > 0


report = {}
for group, patterns in json.loads(Path(__file__).with_name('hal-roots.json').read_text()).items():
    roots = {file for pattern in patterns for file in stock.glob(pattern) if nonempty(file)}
    missing_roots = [pattern for pattern in patterns if not any(nonempty(file) for file in stock.glob(pattern))]
    queue, records, missing = list(roots), {}, set()
    while queue:
        file = queue.pop()
        path = file.relative_to(stock).as_posix()
        if path in records:
            continue
        with file.open('rb') as handle:
            hdr = handle.read(5)
        if hdr not in (b'\x7fELF\x01', b'\x7fELF\x02'):
            raise SystemExit(f'Not an ELF file: {file}')
        abi = 'lib64' if hdr[-1] == 2 else 'lib'
        dynamic = subprocess.check_output([a.readelf, '-d', file], text=True)
        deps = sorted(set(re.findall(r'\(NEEDED\).*?\[([^\]]+)\]', dynamic)))
        records[path] = {'needed': deps, 'services': services.get(path, [])}
        for soname in deps:
            target = stock / abi / soname
            if nonempty(target):
                queue.append(target)
            else:
                missing.add(f'{abi}:{soname}')
    report[group] = {'unmatched_root_patterns': missing_roots, 'vendor_elf': dict(sorted(records.items())),
                     'resolve_on_target': sorted(missing)}
    print(f'{group}: {len(records)} vendor ELF, {len(missing)} external ABI/SONAME pairs, {len(missing_roots)} unmatched roots')
a.output.write_text(json.dumps(report, indent=2) + '\n')
