#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Verify a local Permissiver V5 boot against an already-passed strict C17 gate.

Read-only: never installs a ZIP, repacks an image, accesses a device or flashes.
A patched boot is a deployment modification, not the unchanged formal image.
The pinned ZIP, exact strict boot, complete successful preflight and all retained
original inputs must still match. Local structure checks never prove runtime.
"""
import argparse
import datetime
import gzip
import hashlib
import json
import os
from pathlib import Path
import posixpath
import re
import stat
import struct
import sys
import traceback
import zipfile


ZIP_SHA256 = '0c99f03f7323bec5597e804522464598193d69137b1f51c1ed62931deea8502f'
PERMISSIVE = 'androidboot.selinux=permissive'
REQUIRED_STEPS = ('prerequisites', 'boot', 'contracts', 'policy', 'vintf')


def require(condition, message):
    if not condition:
        raise ValueError(message)


def sha(path):
    digest = hashlib.sha256()
    with Path(path).open('rb') as stream:
        for chunk in iter(lambda: stream.read(8 * 1024 * 1024), b''):
            digest.update(chunk)
    return digest.hexdigest()


def data_sha(data):
    return hashlib.sha256(data).hexdigest()


def recorded_path(value):
    # Real use normally runs in the same WSL namespace as preflight. Windows
    # can also resolve /mnt/<drive> records; inaccessible /root records fail.
    if os.name == 'nt':
        match = re.fullmatch(r'/mnt/([A-Za-z])/(.*)', value)
        if match:
            return Path(match[1] + ':/' + match[2]).resolve()
    return Path(value).resolve()


def cpio_record(data):
    position, names, entries, records = 0, set(), 0, {}
    while position + 110 <= len(data):
        header = data[position:position + 110]
        require(header[:6] in (b'070701', b'070702'), 'Unsupported or corrupt uncompressed CPIO')
        fields = [int(header[6 + i * 8:14 + i * 8], 16) for i in range(13)]
        size, name_size = fields[6], fields[11]
        begin = position + 110
        require(name_size > 0 and begin + name_size <= len(data), 'Truncated CPIO name')
        raw_name = data[begin:begin + name_size]
        require(raw_name.endswith(b'\0'), 'Unterminated CPIO name')
        name = raw_name[:-1].decode()
        payload = (begin + name_size + 3) & ~3
        position = (payload + size + 3) & ~3
        require(payload + size <= len(data), 'Truncated CPIO payload')
        if name == 'TRAILER!!!':
            require(size == 0 and not data[position:].strip(b'\0'), 'Nonzero data after CPIO trailer')
            duplicates = []
            for normalized, versions in records.items():
                if len(versions) > 1:
                    keys = ('mode', 'uid', 'gid', 'size', 'payload_sha256')
                    duplicates.append({'normalized_path': normalized, 'versions': versions,
                        'all_are_directories': all(version['is_directory'] for version in versions),
                        'same_mode_uid_gid_size_payload': len({tuple(version[key] for key in keys) for version in versions}) == 1})
            return {'bytes': len(data), 'sha256': data_sha(data), 'entries': entries,
                    'unique_names': len(names),
                    'inherited_duplicate_names': [record['normalized_path'] for record in duplicates],
                    'duplicate_records': duplicates}
        # Some old diagnostic ramdisks repeat directory records. Relation checks
        # preserve the complete CPIO byte stream, including order/duplicates;
        # acceptance of the formal original belongs to its strict preflight.
        normalized = posixpath.normpath(name.removeprefix('./').lstrip('/'))
        records.setdefault(normalized, []).append({'index': entries, 'raw_name': name,
            'normalized_path': normalized, 'mode': fields[1], 'mode_octal': oct(fields[1]),
            'uid': fields[2], 'gid': fields[3], 'size': size,
            'is_directory': stat.S_ISDIR(fields[1]), 'payload_sha256': data_sha(data[payload:payload + size])})
        names.add(name)
        entries += 1
    raise ValueError('CPIO trailer missing')


def parse_boot(data):
    """Parse/validate actual legacy header and components without modifying data."""
    require(1632 <= len(data) <= 67108864 and data[:8] == b'ANDROID!', 'Boot outside PBAM00 64 MiB/header0 bounds')
    values = struct.unpack_from('<10I', data, 8)
    ks, ka, rs, ra, ss, sa, ta, page, version, osbits = values
    require((ka, ra, ta, page, version, ss) ==
            (0x80008000, 0x81000000, 0x80000100, 2048, 0, 0), 'Unexpected PBAM00 boot geometry')
    require(ks > 0 and rs > 0, 'Empty kernel/ramdisk')
    align = lambda size: ((size + page - 1) // page) * page
    positions = (page, page + align(ks), page + align(ks) + align(rs))
    end = positions[2] + align(ss)
    require(end <= len(data), 'Truncated boot components or alignment')
    require(not data[end:].strip(b'\0'), 'Additional nonzero boot trailer is forbidden')
    components = {}
    component_id = hashlib.sha1()
    for name, offset, size in zip(('kernel', 'ramdisk', 'second'), positions, (ks, rs, ss)):
        require(offset + size <= len(data), 'Truncated ' + name)
        payload = data[offset:offset + size]
        require(not data[offset + size:offset + align(size)].strip(b'\0'), 'Nonzero component alignment padding: ' + name)
        components[name] = payload
        component_id.update(payload)
        component_id.update(struct.pack('<I', size))
    require(data[576:608] == component_id.digest() + b'\0' * 12, 'Boot component digest does not match contents')
    for first, last in ((64, 576), (608, 1632)):
        field = data[first:last]
        if b'\0' in field:
            require(not field.split(b'\0', 1)[1].strip(b'\0'), 'Hidden nonzero cmdline storage data')
    cmdline = (data[64:576].split(b'\0', 1)[0] + data[608:1632].split(b'\0', 1)[0]).decode().strip()
    ramdisk = components['ramdisk']
    compression = 'gzip' if ramdisk.startswith(b'\x1f\x8b') else 'none'
    cpio = gzip.decompress(ramdisk) if compression == 'gzip' else ramdisk
    cpio_info = cpio_record(cpio)
    return {'header': data[:page], 'kernel': components['kernel'], 'ramdisk': ramdisk,
            'second': components['second'], 'cpio': cpio, 'cmdline': cmdline,
            'summary': {'bytes': len(data), 'sha256': data_sha(data), 'kernel_bytes': ks,
                        'kernel_sha256': data_sha(components['kernel']), 'ramdisk_bytes': rs,
                        'ramdisk_sha256': data_sha(ramdisk), 'ramdisk_compression': compression,
                        'uncompressed_cpio': cpio_info, 'cmdline': cmdline,
                        'header_version': version, 'page_size': page, 'OSbits': osbits,
                        'geometry': dict(zip(('kernel_size', 'kernel_addr', 'ramdisk_size', 'ramdisk_addr',
                                              'second_size', 'second_addr', 'tags_addr', 'page_size',
                                              'header_version', 'OSbits'), values)),
                        'component_digest_sha1': component_id.hexdigest(),
                        'components_aligned_end': end, 'trailing_zero_bytes': len(data) - end}}


def compare_boots(formal_data, patched_data):
    """Pure relationship parser; by itself grants no formal/deployment permission."""
    formal, patched = parse_boot(formal_data), parse_boot(patched_data)
    old, new = formal['cmdline'].split(), patched['cmdline'].split()
    require(not any(option.split('=', 1)[0] == 'androidboot.selinux' for option in old),
            'Formal strict boot already contains androidboot.selinux key')
    require(not any(option in ('selinux=0', 'androidboot.selinux=permissive', 'enforcing=0') for option in old),
            'Formal boot contains an SELinux bypass')
    selinux = [option for option in new if option.split('=', 1)[0] == 'androidboot.selinux']
    require(selinux == [PERMISSIVE], 'Patched boot must add exactly one androidboot.selinux=permissive')
    require([option for option in new if option != PERMISSIVE] == old,
            'Other original command-line parameters changed or were reordered')
    require(formal['kernel'] == patched['kernel'], 'Patched kernel differs from formal kernel')
    require(formal['second'] == patched['second'], 'Patched second component differs')
    require(formal['cpio'] == patched['cpio'], 'Uncompressed ramdisk CPIO bytes changed')
    require(patched['summary']['ramdisk_compression'] == 'none', 'Pinned ZIP requires ramdisk_compression=none')
    left, right = bytearray(formal['header']), bytearray(patched['header'])
    # Every other header byte, including name, geometry, OSbits and padding,
    # must remain identical. Both digest fields have independently been checked.
    for begin, end in ((16, 20), (64, 576), (576, 608), (608, 1632)):
        left[begin:end] = b'\0' * (end - begin)
        right[begin:end] = b'\0' * (end - begin)
    require(left == right, 'Unexpected header modification outside ramdisk size, cmdline and normal digest')
    return {'status': 'LOCAL_PATCH_RELATION_PASSED_NOT_A_FLASH_GATE',
            'formal': formal['summary'], 'patched': patched['summary'],
            'checks': {'kernel_byte_identical': True, 'uncompressed_CPIO_byte_identical': True,
                       'ordered_original_cmdline_preserved': True, 'only_permissive_option_added': True,
                       'other_header_bytes_identical': True, 'normal_component_digests_valid': True,
                       'no_additional_nonzero_trailer': True, 'within_actual_partition_size': True},
            'allowed_header_regions': ['ramdisk_size', 'cmdline', 'extra_cmdline', 'normal_component_digest']}


def verify_zip(path):
    require(sha(path) == ZIP_SHA256, 'Permissiver ZIP differs from user-pinned V5 SHA256')
    with zipfile.ZipFile(path) as archive:
        require(len(archive.namelist()) == len(set(archive.namelist())), 'Duplicate ZIP entries')
        script = archive.read('anykernel.sh')
        text = script.decode()
        for pattern in (r'(?m)^block=boot;', r'(?m)^ramdisk_compression=none;',
                        r'(?m)^patch_cmdline androidboot\.selinux androidboot\.selinux=permissive\s*$',
                        r'(?m)^do\.modules=0\s*$'):
            require(re.search(pattern, text) is not None, 'Pinned installer semantic check failed: ' + pattern)
        scripts = {name: {'sha256': data_sha(archive.read(name)), 'bytes': archive.getinfo(name).file_size}
                   for name in ('anykernel.sh', 'tools/ak3-core.sh', 'META-INF/com/google/android/update-binary')}
    return {'source': str(path), 'sha256': ZIP_SHA256, 'bytes': path.stat().st_size,
            'scripts': scripts, 'ramdisk_compression': 'none', 'installer_executed': False,
            'device_check': 'ZIP disables device check; external PBAM00/b658f72c identity check still required',
            'write_status': 'ZIP generic cat branch masks write failure; no device write occurred here'}


def verify_preflight(path, formal_path, relationship):
    require(path.is_file(), 'Required strict formal preflight report is missing')
    directory = path.parent.resolve()
    record = json.loads(path.read_text())
    require(record.get('status') == 'C17_STATIC_PREFLIGHT_PASSED'
            and record.get('static_flash_gate_passed') is True,
            'Strict formal report is not a successful final C17 preflight; baseline is not accepted')
    require(record.get('device') == 'PBAM00' and record.get('serial') == 'b658f72c', 'Preflight targets another device')
    require(record.get('errors') == [] and record.get('mounted_paths_remaining') == [], 'Preflight has errors/unclosed mounts')
    for key, expected in (('original_inputs_unchanged', True), ('image_mutations', False),
                          ('device_operations', False), ('Permissiver_applied', False)):
        require(record.get(key) is expected, 'Unexpected strict preflight state: ' + key)
    steps = record.get('steps', {})
    require(all(steps.get(name, {}).get('passed') is True for name in REQUIRED_STEPS), 'Not every strict preflight step passed')
    require(all(value.get('passed') is True for value in steps.values()), 'A preflight step failed')
    policy = steps['policy'].get('details', {})
    require(policy.get('exit') == 0 and policy.get('neverallow_checks_enabled') is True, 'Strict neverallow policy gate missing')
    require(steps['vintf'].get('details', {}).get('exit') == 0, 'Actual VINTF gate did not exit zero')
    require(steps['vintf']['details'].get('properties', {}).get('ro.product.first_api_level') == '27', 'Shipping API27 gate missing')
    require(steps['boot'].get('details', {}).get('kernel_sha256') == relationship['formal']['kernel_sha256'],
            'Preflight checked another boot kernel')
    inputs = record.get('inputs')
    require(isinstance(inputs, dict) and len(inputs) >= 2, 'Complete original input provenance missing')
    verified, skipped, formal_matches = [], [], []
    for source, original in inputs.items():
        source_path = recorded_path(source)
        require(re.fullmatch(r'[0-9a-f]{64}', original.get('sha256', '')) is not None, 'Malformed input SHA256')
        require(isinstance(original.get('bytes'), int) and original['bytes'] >= 0, 'Malformed original input length')
        if source_path.is_relative_to(directory) and not source_path.exists():
            relative = source_path.relative_to(directory)
            parts = relative.parts
            require(parts and parts[0].startswith(('apex-', 'vendor-')) and 'mounted' in parts,
                    'Missing retained preflight input is not an unmounted temporary contract: ' + source)
            skipped.append({'source': source, 'reason': 'unmounted temporary contract; backing original input hashes rechecked'})
            continue
        require(source_path.is_file(), 'Retained original input unavailable: ' + source)
        actual = {'bytes': source_path.stat().st_size, 'sha256': sha(source_path)}
        require(actual == original, 'Preflight original input changed: ' + source)
        verified.append({'source': source, **actual})
        if actual['sha256'] == relationship['formal']['sha256'] and actual['bytes'] == relationship['formal']['bytes']:
            formal_matches.append(actual)
    require(len(formal_matches) == 1 and formal_matches[0]['sha256'] == relationship['formal']['sha256'],
            'Exact strict formal boot SHA256 is not bound to successful preflight input')
    # Recheck retained policy snapshots; input files under removed local loop
    # mounts are skipped only above, never as a substitute for original hashes.
    policy_inputs = policy.get('inputs', {})
    require(policy_inputs, 'Strict policy source snapshot hashes missing')
    snapshots = []
    for source, expected in policy_inputs.items():
        source_path = recorded_path(source)
        require(source_path.is_relative_to(directory) and source_path.is_file(), 'Policy snapshot missing/outside report')
        require(sha(source_path) == expected, 'Retained policy snapshot changed')
        snapshots.append({'source': source, 'sha256': expected})
    boot_details = steps['boot'].get('details', {})
    config = directory / 'kernel.config'
    release = directory / 'kernel.release'
    require(config.is_file() and release.is_file(), 'Retained actual kernel config/release missing')
    require(sha(config) == boot_details.get('embedded_config_sha256'), 'Retained kernel IKCONFIG snapshot changed')
    require(release.read_text().strip() == boot_details.get('release'), 'Retained kernel release changed')
    commands = record.get('commands', [])
    raw_logs = []
    for command in commands:
        require(command.get('exit') == 0 and not command.get('launch_error'), 'A preflight command failed')
        for stream in ('stdout', 'stderr'):
            name = command.get(stream)
            require(isinstance(name, str) and Path(name).name == name, 'Invalid raw log filename')
            log = directory / name
            require(log.resolve().is_relative_to(directory) and log.is_file(), 'Raw preflight log missing')
            expected = command.get(stream + '_sha256')
            require(sha(log) == expected, 'Raw preflight log SHA256 mismatch')
            raw_logs.append({'path': str(log), 'sha256': expected})
    secilc = [command for command in commands if command.get('name') == 'strict-c17-secilc']
    vintf = [command for command in commands if command.get('name') == 'c17-checkvintf']
    require(len(secilc) == len(vintf) == 1, 'Expected exact real strict policy and VINTF command records')
    require('-N' not in secilc[0].get('argv', []) and '-M' in secilc[0]['argv'], 'Neverallow bypass or incomplete secilc command')
    require('--check-compat' in vintf[0].get('argv', [])
            and 'ro.product.first_api_level=27' in vintf[0]['argv'] and '--kernel' in vintf[0]['argv'],
            'Actual VINTF/API27/kernel command missing')
    return {'source': str(path), 'sha256': sha(path), 'status': record['status'],
            'original_inputs_rehashed': verified, 'unmounted_temporary_inputs_skipped': skipped,
            'policy_snapshots_rehashed': snapshots, 'raw_logs_rehashed': raw_logs,
            'exact_strict_boot_bound_to_gate': True, 'all_steps_passed': True}


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--formal-boot', type=Path, required=True)
    parser.add_argument('--patched-boot', type=Path, required=True)
    parser.add_argument('--preflight-report', type=Path, required=True, help='Successful preflight-c17.py report.json for exact formal boot')
    parser.add_argument('--permissiver-zip', type=Path, required=True, help='User-pinned original Permissiver_v5.zip; never executed')
    parser.add_argument('--output', type=Path, required=True, help='New standalone report directory')
    args = parser.parse_args()
    output = args.output.resolve()
    require(not output.is_relative_to(args.preflight_report.resolve().parent), 'Output must be separate from preflight evidence')
    output.mkdir(parents=True, exist_ok=False)
    result = {'time': datetime.datetime.now().astimezone().isoformat(),
              'status': 'PERMISSIVER_VERIFICATION_FAILED_DO_NOT_FLASH', 'device': 'PBAM00', 'serial': 'b658f72c',
              'device_operations': False, 'partition_reads': False, 'partition_writes': False,
              'image_mutations': False, 'ZIP_installed': False, 'runtime_verified': False,
              'patched_boot_is_unchanged_formal_image': False, 'errors': [], 'steps': {},
              'limits': ['Patched boot is a separately recorded deployment modification',
                         'A failed or missing formal preflight forbids use of this patched boot',
                         'Successful local verification is not device startup/hardware acceptance',
                         'Verify unique b658f72c/PBAM00 and boot partition externally before any deployment',
                         'Keep formal image and post-Permissiver runtime results separate']}
    paths = [args.formal_boot, args.patched_boot, args.permissiver_zip, args.preflight_report]
    before = {}
    def step(name, function):
        try:
            details = function()
            result['steps'][name] = {'passed': True, 'details': details}
            return details
        except Exception as exc:
            result['steps'][name] = {'passed': False, 'error': str(exc)}
            result['errors'].append(name + ': ' + str(exc))
            (output / (name + '.exception.txt')).write_text(traceback.format_exc())
            return None
    try:
        for path in paths:
            if path.is_file():
                before[str(path.resolve())] = {'bytes': path.stat().st_size, 'sha256': sha(path)}
        step('pinned_ZIP', lambda: verify_zip(args.permissiver_zip))
        relationship = step('boot_relationship', lambda: compare_boots(args.formal_boot.read_bytes(), args.patched_boot.read_bytes()))
        if relationship is not None:
            step('successful_strict_formal_preflight', lambda: verify_preflight(args.preflight_report, args.formal_boot, relationship))
        else:
            result['errors'].append('Formal preflight binding not performed because image relationship failed')
        for path, expected in before.items():
            require(Path(path).is_file() and Path(path).stat().st_size == expected['bytes'] and sha(path) == expected['sha256'],
                    'Verification input changed: ' + path)
    except BaseException as exc:
        result['errors'].append(str(exc))
        (output / 'fatal.exception.txt').write_text(traceback.format_exc())
    if not result['errors'] and all(result['steps'].get(name, {}).get('passed') for name in
                                     ('pinned_ZIP', 'boot_relationship', 'successful_strict_formal_preflight')):
        result['status'] = 'PERMISSIVER_LOCAL_VERIFICATION_PASSED_RUNTIME_PENDING'
    result['input_files'] = before
    (output / 'report.json').write_text(json.dumps(result, indent=2, ensure_ascii=False) + '\n', encoding='utf-8')
    print(result['status'], str(output / 'report.json'))
    return 0 if not result['errors'] else 1


if __name__ == '__main__':
    raise SystemExit(main())
