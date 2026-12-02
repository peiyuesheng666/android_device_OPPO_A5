#!/usr/bin/env python3
"""Check reviewed DT_NEEDED additions and cleared symbol versions in staged ELF."""
import argparse
import json
from pathlib import Path
import re
import subprocess
from blob_bytes import verify_bytes

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('rom_root', type=Path)
parser.add_argument('--readelf', required=True)
parser.add_argument('--report', type=Path)
args = parser.parse_args()
tool = Path(__file__).resolve().parent
fixups = json.loads((tool / 'blob-fixups.json').read_text())
vendor = args.rom_root / 'vendor/oppo/PBAM00'
audit = json.loads((vendor / 'hardware-audit.json').read_text())
errors, evidence = [], {}
if audit['dependency_fixups'] != fixups:
    errors.append('Generated hardware audit does not match current reviewed fixups')
for rel, rules in fixups.items():
    path = vendor / 'proprietary' / rel
    if rel not in audit['needed'] or not path.is_file():
        errors.append(f'Fixup target is not in the selected staged ELF set: {rel}')
        continue
    dynamic = subprocess.check_output([args.readelf, '-d', str(path)], text=True)
    needed = sorted(set(re.findall(r'\(NEEDED\).*?\[([^]]+)\]', dynamic)))
    for library in rules.get('add_needed', []):
        if library not in needed:
            errors.append(f'Missing added dependency: {rel}: {library}')
    for old, new in rules.get('replace_needed', {}).items():
        if old in needed or new not in needed:
            errors.append(f'Incorrect replaced dependency: {rel}: {old} -> {new}')
    undefined = []
    if rules.get('clear_symbol_versions'):
        symbols = subprocess.check_output([args.readelf, '--dyn-syms', '--wide', str(path)], text=True)
        for line in symbols.splitlines():
            row = line.split()
            if len(row) >= 8 and row[0].endswith(':') and row[6] == 'UND':
                undefined.append(row[7])
        for symbol in rules['clear_symbol_versions']:
            if symbol not in undefined:
                errors.append(f'Expected unversioned undefined symbol absent: {rel}: {symbol}')
            if any(name.startswith(symbol + '@') for name in undefined):
                errors.append(f'Old symbol version still required: {rel}: {symbol}')
    try:
        verify_bytes(path.read_bytes(), rules.get('byte_replacements', []))
    except ValueError as error:
        errors.append(f'{rel}: {error}')
    evidence[rel] = {'byte_replacements': rules.get('byte_replacements', []), 'needed': needed,
                     'cleared_versions': {name: name in undefined
                                          for name in rules.get('clear_symbol_versions', [])}}
result = {'status': 'FAIL' if errors else 'PASS', 'checked_blobs': len(evidence),
          'scope': 'reviewed ELF metadata only; namespace/linking/runtime unverified',
          'evidence': evidence, 'errors': errors}
if args.report:
    args.report.write_text(json.dumps(result, indent=2) + '\n')
if errors:
    raise SystemExit('\n'.join(errors))
print(f'PASS: {len(evidence)} staged fixup targets have reviewed dependencies and cleared versions')
