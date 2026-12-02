#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Stage the A5 FCM2 and device framework contracts in a PBAM00 C17 kitchen.

Writes exactly two system XML files and their filesystem/SELinux recipe entries.
Never alters a device manifest, shipping API, boot/vendor, APK or shared library.
Use a new report directory for each run; repeated staging itself is idempotent.
"""
import argparse
import datetime
import hashlib
import json
import os
from pathlib import Path
import re
import sys
import tempfile
import traceback
import xml.etree.ElementTree as ET


def digest(data):
    return hashlib.sha256(data).hexdigest()


def require(condition, message):
    if not condition:
        raise ValueError(message)


def atomic_write(path, data):
    descriptor, temporary = tempfile.mkstemp(prefix='.' + path.name + '.a5-', dir=path.parent)
    try:
        with os.fdopen(descriptor, 'wb') as stream:
            stream.write(data)
            stream.flush()
            os.fsync(stream.fileno())
        os.replace(temporary, path)
    finally:
        if os.path.exists(temporary):
            os.unlink(temporary)


def append_exact(original, filename, kind):
    # Preserve all original bytes, including newline style, comments and order.
    text = original.decode('utf-8-sig')
    relative = 'system/system/etc/vintf/' + filename
    key = relative if kind == 'fs' else '/' + relative
    wanted = key + ' 0 0 0644' if kind == 'fs' else re.escape(key) + ' u:object_r:system_file:s0'
    matches = []
    for line in text.splitlines():
        fields = line.split()
        if not fields or fields[0].startswith('#'):
            continue
        candidate = fields[0] if kind == 'fs' else fields[0].replace(r'\.', '.')
        if candidate == key:
            matches.append(line)
    require(len(matches) <= 1, 'Duplicate exact recipe entry: ' + key)
    if matches:
        require(matches[0].split() == wanted.split(), 'Conflicting recipe entry: ' + matches[0])
        return original, wanted, False
    newline = b'\r\n' if b'\r\n' in original else b'\n'
    separator = b'' if not original or original.endswith(b'\n') else newline
    return original + separator + wanted.encode() + newline, wanted, True


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--kitchen', type=Path, required=True, help='Explicit OPPOA5ColorOS17 kitchen root')
    parser.add_argument('--report-dir', type=Path, required=True, help='New directory outside kitchen for backups and result')
    args = parser.parse_args()
    kitchen = args.kitchen.resolve()
    report = args.report_dir.resolve()
    require(not report.is_relative_to(kitchen), 'Report/backup directory must be outside kitchen')
    report.mkdir(parents=True, exist_ok=False)
    record = {'time': datetime.datetime.now().astimezone().isoformat(), 'kitchen': str(kitchen),
              'status': 'C17_VINTF_STAGING_FAILED', 'partition': 'system',
              'device': 'PBAM00', 'serial': 'b658f72c', 'device_operations': False,
              'boot_vendor_modified': False, 'APK_library_modified': False,
              'shipping_API_modified': False, 'device_FCM_level_modified': False,
              'image_built': False, 'deployed_to_phone': False, 'runtime_verified': False,
              'source_contracts': [], 'files': [], 'recipe_entries': [],
              'limits': ['Two XML files in future C17 system only; no flash authorization',
                         'Does not fix kernel FCM or guarantee all HAL/API compatibility',
                         'Run final boot/vendor C17 preflight and separate real-device validation']}
    originals, replacements, installed = {}, {}, []
    try:
        require(kitchen.name == 'OPPOA5ColorOS17', 'Expected the PBAM00 OPPOA5ColorOS17 kitchen directory')
        require(kitchen.is_dir() and not kitchen.is_symlink(), 'Kitchen root must be a real directory')
        vintf = kitchen / 'system/system/etc/vintf'
        config = kitchen / 'config'
        require(vintf.is_dir() and config.is_dir(), 'Missing PBAM00 C17 system/system/etc/vintf or config')
        for directory in (vintf, config):
            require(directory.resolve().is_relative_to(kitchen), 'Kitchen directory escapes root')
        require(any(vintf.glob('compatibility_matrix.*.xml')), 'Expected existing C17 framework matrices')
        recipes = {'fs': config / 'system_fs_config', 'contexts': config / 'system_file_contexts'}
        for path in recipes.values():
            require(path.is_file() and not path.is_symlink(), 'Expected real C17 recipe file: ' + str(path))
            originals[path] = path.read_bytes()
            replacements[path] = originals[path]
        # Establish actual kitchen path, mode and label conventions before writes.
        fs_lines = originals[recipes['fs']].decode('utf-8-sig').splitlines()
        fc_lines = originals[recipes['contexts']].decode('utf-8-sig').splitlines()
        require(any(line.split()[:4] == ['system/system/etc/vintf', '0', '0', '0755'] for line in fs_lines),
                'Kitchen VINTF directory ownership/mode differs from expected recipe')
        require(any(len(line.split()) == 4 and line.split()[0].startswith('system/system/etc/vintf/compatibility_matrix.')
                    and line.split()[1:] == ['0', '0', '0644'] for line in fs_lines),
                'No existing C17 VINTF matrix with root:root 0644 recipe')
        require(any(line.split() == ['/system/system/etc/vintf', 'u:object_r:system_file:s0'] for line in fc_lines),
                'Kitchen VINTF system_file SELinux convention differs')
        device = Path(__file__).resolve().parents[1]
        sources = [('configs/vintf/framework-compatibility-matrix.2.xml', 'compatibility_matrix.2.xml', '2'),
                   ('configs/vintf/framework-compatibility-matrix.xml', 'compatibility_matrix.pbam00.xml', None)]
        for source_name, destination_name, level in sources:
            source = device / source_name
            data = source.read_bytes()
            tree = ET.fromstring(data)
            require(tree.tag == 'compatibility-matrix' and tree.get('type') == 'framework' and tree.get('version') == '1.0',
                    'Expected actual A5 framework compatibility matrix: ' + source_name)
            require(tree.get('level') == level, 'Unexpected source FCM level; refusing API/FCM uplift')
            require(set(tree.attrib) <= {'version', 'type', 'level'}, 'Unexpected framework matrix root attributes')
            require(not any('target-level' in node.attrib for node in tree.iter()), 'Device FCM changes forbidden')
            destination = vintf / destination_name
            require(not destination.is_symlink(), 'Refuse matrix symlink destination')
            old = destination.read_bytes() if destination.exists() else None
            require(old is None or old == data, 'Unknown same-name different-content matrix: ' + str(destination))
            originals[destination] = old
            replacements[destination] = data
            record['source_contracts'].append({'source': str(source), 'sha256': digest(data), 'bytes': len(data),
                                                'type': 'framework', 'level': level, 'destination': str(destination)})
            for kind, path in recipes.items():
                updated, line, added = append_exact(replacements[path], destination_name, kind)
                replacements[path] = updated
                record['recipe_entries'].append({'recipe': str(path), 'line': line, 'added': added})
        # Validate and plan every target before backing up or changing anything.
        for path, data in replacements.items():
            old = originals[path]
            changed = old != data
            relative = path.relative_to(kitchen)
            entry = {'path': str(path), 'relative_path': str(relative), 'existed': old is not None,
                     'changed': changed, 'before_sha256': digest(old) if old is not None else None,
                     'after_sha256': digest(data), 'before_bytes': len(old) if old is not None else None,
                     'after_bytes': len(data)}
            if changed and old is not None:
                backup = report / 'before' / relative
                backup.parent.mkdir(parents=True, exist_ok=True)
                backup.write_bytes(old)
                require(backup.read_bytes() == old, 'Backup differs: ' + str(path))
                entry['backup'] = str(backup)
            record['files'].append(entry)
        (report / 'plan.json').write_text(json.dumps(record, indent=2, ensure_ascii=False) + '\n', encoding='utf-8')
        for source in record['source_contracts']:
            require(digest(Path(source['source']).read_bytes()) == source['sha256'], 'A5 source matrix changed during plan')
        for path, old in originals.items():
            current = path.read_bytes() if path.exists() else None
            require(current == old, 'Kitchen target changed after plan: ' + str(path))
        for path, data in replacements.items():
            if originals[path] != data:
                atomic_write(path, data)
                installed.append(path)
                require(path.read_bytes() == data, 'Write verification failed: ' + str(path))
        for path, data in replacements.items():
            require(path.read_bytes() == data, 'Final staging verification failed: ' + str(path))
        record['status'] = 'C17_VINTF_STAGING_PASSED'
        record['changed_files'] = len(installed)
        record['idempotent_no_changes'] = not installed
    except BaseException as exc:
        record['error'] = str(exc)
        (report / 'exception.txt').write_text(traceback.format_exc(), encoding='utf-8')
        failures = []
        for path in reversed(installed):
            try:
                require(path.read_bytes() == replacements[path], 'Refuse rollback over concurrent changes')
                if originals[path] is None:
                    path.unlink()
                else:
                    atomic_write(path, originals[path])
            except BaseException as rollback_error:
                failures.append(str(path) + ': ' + str(rollback_error))
        record['rollback_errors'] = failures
        record['rollback_complete'] = not failures
    (report / 'result.json').write_text(json.dumps(record, indent=2, ensure_ascii=False) + '\n', encoding='utf-8')
    print(record['status'], str(report / 'result.json'))
    if record.get('error'):
        print(record['error'], file=sys.stderr)
    return 0 if record['status'] == 'C17_VINTF_STAGING_PASSED' else 1


if __name__ == '__main__':
    raise SystemExit(main())
