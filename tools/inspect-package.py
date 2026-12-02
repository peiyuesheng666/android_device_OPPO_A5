#!/usr/bin/env python3
"""Review a non-A/B test OTA for protected-partition operations; never flash it."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import zipfile

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('package', type=Path)
parser.add_argument('--report', type=Path)
args = parser.parse_args()
script_name = 'META-INF/com/google/android/updater-script'
errors, findings = [], []
with zipfile.ZipFile(args.package) as archive:
    names = archive.namelist()
    if len(names) != len(set(names)):
        errors.append('Duplicate ZIP entry names require review')
    if script_name not in names:
        raise SystemExit('No legacy updater-script: this inspector cannot validate this package type')
    script = archive.read(script_name).decode('utf-8')
    # Inspect logical statements, so a partition name on the next line cannot
    # evade detection. Comments are excluded from instruction matching.
    stripped = '\n'.join(line for line in script.splitlines()
                         if not line.lstrip().startswith('#'))
    for statement in stripped.split(';'):
        normalized = ' '.join(statement.split())
        if not normalized:
            continue
        if re.search(r'by-name/(?:userdata|recovery)(?:["/\s]|$)|"/(?:data|recovery)"', normalized):
            errors.append('Protected partition/path referenced: ' + normalized)
        for block in re.findall(r'/dev/block/[^"\s,:;)]+', normalized):
            if not re.fullmatch(r'/dev/block/(?:bootdevice|platform/[^"\s]+?)/by-name/'
                                r'(?:boot|system|vendor|cache|misc)', block):
                errors.append('Unreviewed raw block target: ' + block)
        if re.search(r'\b(?:format|wipe_block_device|delete_recursive)\s*\(', normalized):
            findings.append('Destructive updater operation requires explicit partition review: ' + normalized)
        if 'run_program(' in normalized:
            errors.append('External program call requires separate implementation review: ' + normalized)
    for name in names:
        if name.endswith('/install-recovery.sh'):
            body = archive.read(name).decode('utf-8', errors='replace')
            if re.search(r'applypatch|by-name/recovery|flash_image|\bdd\b', body):
                errors.append('Recovery replacement script packaged: ' + name)
    result = {
        'status': 'REVIEW_REQUIRED' if errors or findings else 'STATIC_CHECKS_PASSED',
        'scope': 'visible installer script only; image contents, update-binary behavior, '
                 'device identity, bootguard, signatures and hardware still require validation',
        'package': str(args.package),
        'updater_script_sha256': hashlib.sha256(script.encode()).hexdigest(),
        'contains_recovery_image': 'recovery.img' in names,
        'errors': errors, 'review_items': findings,
    }
if args.report:
    args.report.write_text(json.dumps(result, indent=2, ensure_ascii=False) + '\n')
print(json.dumps(result, ensure_ascii=False, indent=2))
if errors or findings:
    raise SystemExit(1)
