#!/usr/bin/env python3
"""Read-only, immediate C17 device gate for the exact formal A5 component set.

Run in the same WSL namespace as preflight-c17.py. Never flashes, pushes,
reboots, mounts device filesystems or reads a device partition. A passed
report authorizes no claim about deployment or runtime. Run afresh before
each vendor, formal boot or user-pinned Permissiver installation operation.
"""
import argparse
import datetime
import importlib.util
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import traceback
import zipfile

sys.dont_write_bytecode = True

SERIAL = 'b658f72c'
MODEL = 'PBAM00'
GEOMETRY = {'boot': ('/dev/block/mmcblk0p27', 67108864),
            'vendor': ('/dev/block/mmcblk0p62', 1476395008)}
REQUIRED = {'serial', 'model', 'mode', 'uid', 'boot_id', 'slot', 'slot_suffix',
            'boot', 'boot_device_alias', 'boot_bytes', 'boot_resolutions',
            'vendor', 'vendor_device_alias', 'vendor_bytes', 'cmdline', 'vendor_realpath'}


def require(value, message):
    if not value:
        raise ValueError(message)


def read_json(path):
    return json.loads(path.read_text(encoding='utf-8-sig'))


def validate_device(text):
    sections = text.split('\n__MOUNTINFO__\n')
    require(len(sections) == 2, 'Mountinfo section missing/ambiguous')
    tail = sections[1].split('\n__BLOCK_DEPS__\n')
    require(len(tail) == 2, 'Block metadata section missing/ambiguous')
    pairs = [line.split('=', 1) for line in sections[0].splitlines()]
    require(all(len(pair) == 2 for pair in pairs), 'Malformed identity output')
    require(len({pair[0] for pair in pairs}) == len(pairs), 'Duplicate identity field')
    identity = dict(pairs)
    require(set(identity) == REQUIRED, 'Missing or unexpected identity/geometry fields')
    require((identity['serial'], identity['model'], identity['mode'], identity['uid']) ==
            (SERIAL, MODEL, 'recovery', '0'), 'Expected unique PBAM00 root Recovery')
    require(re.fullmatch(r'[0-9a-f]{8}(?:-[0-9a-f]{4}){3}-[0-9a-f]{12}', identity['boot_id']) is not None,
            'Recovery boot_id missing or malformed')
    require(identity['slot'] == identity['slot_suffix'] == '', 'Unexpected A/B slot')
    require(not any(word.split('=', 1)[0] in ('androidboot.slot', 'androidboot.slot_suffix')
                    for word in identity['cmdline'].split()), 'Unexpected kernel cmdline slot fallback')
    for name, (node, size) in GEOMETRY.items():
        require(identity[name] == identity[name + '_device_alias'] == node,
                'Unexpected or disagreeing ' + name + ' partition aliases')
        require(identity[name + '_bytes'] == str(size), 'Unexpected ' + name + ' capacity')
    require(identity['boot_resolutions'] == GEOMETRY['boot'][0] + ',',
            'Ambiguous automatic AnyKernel boot lookup')
    validate_mounts(tail[0], tail[1], identity['vendor_realpath'])
    return identity


def validate_mounts(mountinfo, block_metadata, vendor_realpath):
    require(vendor_realpath.startswith('/') and not any(c.isspace() for c in vendor_realpath),
            'Vendor mountpoint resolution is unavailable')
    nodes, devices = {}, {}
    for line in block_metadata.splitlines():
        found = re.fullmatch(r'([A-Za-z0-9._-]+)=([0-9]+:[0-9]+):([A-Za-z0-9._,-]*)', line)
        require(found is not None, 'Unrecognized block dependency metadata')
        name, device, slaves = found.groups()
        require(name not in nodes and device not in devices, 'Duplicate block metadata')
        nodes[name] = set(filter(None, slaves.split(',')))
        devices[device] = name
    targets = {Path(node).name for node, _ in GEOMETRY.values()}
    require(targets <= set(nodes), 'Target block device metadata missing')

    def ancestry(name, trail=()):
        require(name in nodes and name not in trail, 'Missing/cyclic block dependency')
        require(not name.startswith('dm-') or nodes[name], 'Unresolved mounted device-mapper backing')
        result = {name}
        for slave in nodes[name]:
            result |= ancestry(slave, trail + (name,))
        return result

    require(mountinfo.strip(), 'Empty mountinfo is not proof of unmounted targets')
    protected = {'/vendor', '/system/vendor', '/system_root/vendor', '/mnt/vendor', vendor_realpath}
    for line in mountinfo.splitlines():
        fields = line.split()
        require(len(fields) >= 10 and '-' in fields[6:], 'Malformed mountinfo')
        separator = fields.index('-', 6)
        require(len(fields) >= separator + 4 and re.fullmatch(r'[0-9]+:[0-9]+', fields[2]),
                'Malformed mount device metadata')
        point = re.sub(r'\\([0-7]{3})', lambda m: chr(int(m[1], 8)), fields[4])
        require(not any(point == path or point.startswith(path.rstrip('/') + '/') for path in protected),
                'Vendor mountpoint/subtree is mounted, including indirect/bind mounts')
        device = fields[2]
        if device in devices:
            require(not targets & ancestry(devices[device]), 'Boot/vendor backs a mounted filesystem')
        else:
            require(device.split(':')[0] == '0', 'Unresolved mounted block mapping')


def strict_cmdline(text):
    require(not any(word.split('=', 1)[0] == 'androidboot.selinux' or
                    word in ('selinux=0', 'enforcing=0') for word in text.split()),
            'Formal boot contains an SELinux bypass; do not replace strict build')


def check_formal_run(directory, sha, component_set):
    name = directory.name
    match = re.fullmatch(r'\d{8}-(shared\d+)', name)
    require(match is not None, 'Expected exact formal shared run directory')
    suffix = match.group(1)
    if (directory / 'phase').read_text().strip() == 'formal_build_complete_c17_preflight_pending':
        components = read_json(component_set)
        bound = components.get('formal_build', {})
        require(bound.get('mode') == 'formal_full_build_before_ota' and components.get('ota') is None,
                'Missing explicit pre-OTA formal build binding')
        spec = importlib.util.spec_from_file_location('pbam00_preota_build',
                    Path(__file__).with_name('formal-build-evidence.py'))
        helper = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(helper)
        verified = helper.verify(directory, Path(bound['android_root']), bound['out_dir'])
        require(verified == bound, 'Full-build evidence or exact product/target-files images changed')
        for filename in ('boot.img', 'vendor.img'):
            item, actual = components['components'][filename], verified['components'][filename]
            require(all(item.get(key) == actual[key] for key in ('source', 'bytes', 'sha256', 'target_files_sha256')),
                    'Export does not match this completed formal full build: ' + filename)
        return {'mode': 'formal_full_build_before_ota', 'formal_build': verified,
                'package': None, 'component_set': str(component_set.resolve())}
    require((directory / 'phase').read_text().strip() ==
            'formal_package_local_checks_complete_runtime_pending',
            'Formal build/package not both complete')
    checked = []
    for phase in ('build', 'package'):
        result = read_json(directory / (phase + '-result-' + suffix + '.json'))
        log = directory / (phase + '-' + suffix + '.log')
        require(result.get('exit') == 0 and
                (directory / (phase + '-' + suffix + '.exit')).read_text().strip() == '0',
                phase + ' did not exit zero')
        require(log.stat().st_size == result.get('log_bytes') and
                sha(log) == result.get('log_sha256'), phase + ' raw log changed')
        checked.append({'phase': phase, 'result': str(directory / (phase + '-result-' + suffix + '.json')),
                        'log_sha256': result['log_sha256']})
    package_log = directory / ('package-' + suffix + '.log')
    full = [line.removeprefix('A5_FULL_PACKAGE=') for line in
            package_log.read_text(errors='replace').splitlines()
            if line.startswith('A5_FULL_PACKAGE=')]
    require(len(full) == 1, 'Missing/ambiguous completed package path in formal log')
    package = Path(full[0]).resolve()
    require(package.is_file() and package.suffix == '.zip', 'Formal full package missing')
    expected = package.with_suffix('').with_name(package.stem + '-checks') / 'shared-bottom/component-set.json'
    require(component_set.resolve() == expected, 'Component set belongs to a different formal package')
    structure = read_json(expected.parent.parent / 'structure.json')
    require(structure.get('status') == 'ARCHIVE_STRUCTURE_PASSED' and structure.get('errors') == [] and
            structure.get('zip_crc') == 'PASS' and Path(structure['package']).resolve() == package and
            package.stat().st_size == structure.get('bytes') and sha(package) == structure.get('sha256'),
            'Formal full package does not match its successful structure/CRC/SHA evidence')
    shared = [line.removeprefix('A5_SHARED_PARTITIONS=') for line in
              package_log.read_text(errors='replace').splitlines()
              if line.startswith('A5_SHARED_PARTITIONS=')]
    require(len(shared) == 1 and Path(shared[0]).resolve() ==
            expected.parent / 'PBAM00-shared-boot-vendor.zip', 'Shared archive not bound to formal package log')
    return {'mode': 'packaged_ota', 'phases': checked, 'package': str(package), 'sha256': structure['sha256'],
            'component_set': str(expected)}


def inspect_command():
    return r'''set -e
printf 'serial=%s\n' "$(getprop ro.serialno)"
printf 'model=%s\n' "$(getprop ro.product.model)"
printf 'mode=%s\n' "$(getprop ro.bootmode)"
printf 'uid=%s\n' "$(id -u)"
printf 'boot_id=%s\n' "$(cat /proc/sys/kernel/random/boot_id)"
printf 'slot=%s\n' "$(getprop ro.boot.slot)"
printf 'slot_suffix=%s\n' "$(getprop ro.boot.slot_suffix)"
printf 'cmdline=%s\n' "$(cat /proc/cmdline)"
for part in boot vendor; do
  printf '%s=%s\n' "$part" "$(readlink -f /dev/block/by-name/$part)"
  printf '%s_device_alias=%s\n' "$part" "$(readlink -f /dev/block/bootdevice/by-name/$part)"
  printf '%s_bytes=%s\n' "$part" "$(blockdev --getsize64 /dev/block/by-name/$part)"
done
printf 'boot_resolutions='
target=''
# Fixed ZIP setup_ak() candidate and branch order; slots are rejected above.
for name in ramdisk boot BOOT LNX android_boot bootimg KERN-A kernel KERNEL; do
  if [ -e /proc/mtd ]; then
    test -r /proc/mtd || exit 75
    if grep -w "$name" /proc/mtd >/dev/null; then exit 75; fi
  fi
  for group in 1 2 3 4 5 6; do
    case "$group" in
      1) set -- /dev/block/by-name/$name;;
      2) set -- /dev/block/bootdevice/by-name/$name;;
      3) set -- /dev/block/platform/*/by-name/$name;;
      4) set -- /dev/block/platform/*/*/by-name/$name;;
      5) set -- /dev/$name;;
      6) continue;;
    esac
    count=0
    for path in "$@"; do
      if [ -e "$path" ]; then count=$((count+1)); target=$path; fi
    done
    test "$count" -le 1 || exit 76
    if [ "$count" -eq 1 ]; then break 2; fi
  done
done
test -n "$target" && test -b "$target" || exit 77
node=$(readlink -f "$target") || exit 78
printf '%s,\n' "$node"
printf 'vendor_realpath=%s\n' "$(readlink -f /vendor)"
printf '__MOUNTINFO__\n'
cat /proc/self/mountinfo
printf '\n__BLOCK_DEPS__\n'
for path in /sys/class/block/*; do
  test -r "$path/dev" || exit 79
  printf '%s=%s:' "${path##*/}" "$(cat "$path/dev")"
  for slave in "$path"/slaves/*; do
    test ! -e "$slave" || printf '%s,' "${slave##*/}"
  done
  printf '\n'
done
'''


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--formal-run', type=Path, required=True)
    parser.add_argument('--component-set', type=Path, required=True)
    parser.add_argument('--boot', type=Path, required=True)
    parser.add_argument('--vendor', type=Path, required=True)
    parser.add_argument('--preflight-report', type=Path, required=True)
    system = parser.add_mutually_exclusive_group(required=True)
    system.add_argument('--system-deployment', type=Path,
                        help='Completed system-edl-result.json bound to this exact strict preflight')
    system.add_argument('--system-validation', type=Path,
                        help='Actual image-validation.json; system write and final sequence gate still required before reboot')
    parser.add_argument('--permissiver-zip', type=Path, required=True)
    parser.add_argument('--adb', type=Path, required=True)
    parser.add_argument('--operation', choices=('vendor', 'boot', 'permissiver'), required=True)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    output = args.output.resolve()
    for protected in (args.preflight_report.resolve().parent, args.formal_run.resolve(),
                      args.component_set.resolve().parent.parent,
                      (args.system_deployment or args.system_validation).resolve().parent,
                      Path(__file__).resolve().parent):
        require(not output.is_relative_to(protected), 'Output must not alter formal evidence')
    output.mkdir(parents=True, exist_ok=False)
    record = {'time': datetime.datetime.now().astimezone().isoformat(),
              'status': 'C17_DEVICE_GATE_FAILED_DO_NOT_WRITE', 'serial': SERIAL,
              'model': MODEL, 'operation': args.operation, 'errors': [],
              'partition_reads': False, 'partition_writes': False, 'pushes': False,
              'reboots': False, 'ZIP_installed': False, 'runtime_verified': False,
              'limits': ['Read-only immediate gate, never a deployment result',
                         'No permission to replay an uncertain or successful write',
                         'Deployed C17 system must bind the same retained strict preflight and formal boot',
                         'ZIP generic write masks failures; retain trace and verify fresh boot cmdline/SELinux',
                         'Strict formal boot and post-Permissiver runtime must be recorded separately']}
    try:
        require(os.name == 'posix', 'Run in the Linux namespace of the strict preflight inputs')
        require(shutil.disk_usage('/mnt/c').free >= 15 * 1024**3, 'C below 15GiB: stop for space maintenance')
        spec = importlib.util.spec_from_file_location('a5_permissiver_gate',
                    Path(__file__).with_name('verify-c17-permissiver.py'))
        verifier = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(verifier)
        record['formal_run'] = check_formal_run(args.formal_run, verifier.sha, args.component_set)
        components = read_json(args.component_set)
        require(components.get('status') == 'FORMAL_SHARED_COMPONENTS_LOCAL_CHECKS_PASSED' and
                components.get('device') == MODEL and components.get('serial') == SERIAL and
                components.get('same_boot_and_vendor_for_PixelOS_and_C17') is True and
                components.get('image_mutations') is False and
                components.get('Permissiver_applied') is False, 'Not the strict formal shared component set')
        if record['formal_run']['mode'] == 'packaged_ota':
            require(Path(components['ota']).resolve() == Path(record['formal_run']['package']),
                    'Shared components name another OTA')
        else:
            require(components.get('ota') is None and components.get('formal_build') ==
                    record['formal_run']['formal_build'], 'Pre-OTA full-build source binding differs')
        archive = components['partition_archive']
        archive_path = args.component_set.resolve().parent / 'PBAM00-shared-boot-vendor.zip'
        require(Path(archive['path']).resolve() == archive_path and
                archive_path.stat().st_size == archive.get('bytes') and
                verifier.sha(archive_path) == archive.get('sha256'),
                'Formal exported partition archive missing or changed')
        record['partition_archive'] = archive
        record['components'] = {}
        for name, path in (('boot.img', args.boot), ('vendor.img', args.vendor)):
            item = components['components'][name]
            digest = verifier.sha(path)
            require(digest == item.get('sha256') == item.get('target_files_sha256') and
                    path.stat().st_size == item.get('bytes'), 'Formal component changed: ' + name)
            record['components'][name] = {'source': str(path.resolve()), 'sha256': digest,
                                           'bytes': path.stat().st_size}
        with zipfile.ZipFile(archive_path) as shared:
            require(sorted(shared.namelist()) == ['boot.img', 'component-set.json', 'vendor.img'],
                    'Unexpected/duplicate shared archive entries')
            inner = json.loads(shared.read('component-set.json'))
            require(inner == {key: value for key, value in components.items() if key != 'partition_archive'},
                    'Shared archive metadata differs from outer formal record')
            for name in ('boot.img', 'vendor.img'):
                digest = hashlib.sha256()
                with shared.open(name) as stream:
                    for data in iter(lambda: stream.read(8 * 1024 * 1024), b''):
                        digest.update(data)
                require(digest.hexdigest() == record['components'][name]['sha256'],
                        'Shared archive entry differs from exact formal ' + name)
        boot = verifier.parse_boot(args.boot.read_bytes())
        strict_cmdline(boot['cmdline'])
        record['strict_preflight'] = verifier.verify_preflight(
            args.preflight_report.resolve(), args.boot.resolve(), {'formal': boot['summary']})
        preflight = read_json(args.preflight_report)
        vendor = record['components']['vendor.img']
        require(preflight['inputs'].get(str(args.vendor.resolve())) ==
                {'bytes': vendor['bytes'], 'sha256': vendor['sha256']},
                'Matching formal vendor not bound to this strict preflight')
        evidence_spec = importlib.util.spec_from_file_location('a5_deployed_system_evidence',
                        Path(__file__).with_name('c17-system-evidence.py'))
        system_evidence = importlib.util.module_from_spec(evidence_spec)
        evidence_spec.loader.exec_module(system_evidence)
        if args.system_deployment:
            record['deployed_C17_system'] = system_evidence.verify_deployed_system(
                args.system_deployment, record['strict_preflight']['sha256'],
                record['components']['boot.img']['sha256'])
        else:
            sequence_spec = importlib.util.spec_from_file_location('a5_pending_system_sequence',
                            Path(__file__).with_name('c17-shared-sequence-evidence.py'))
            sequence = importlib.util.module_from_spec(sequence_spec)
            sequence_spec.loader.exec_module(sequence)
            record['pending_C17_system'] = sequence.verify_pending_system(
                args.system_validation, record['strict_preflight']['sha256'],
                record['components']['boot.img']['sha256'])
            record['system_not_yet_deployed'] = True
            record['reboot_prohibited_until_system_write_and_final_sequence_gate'] = True
        record['pinned_ZIP'] = verifier.verify_zip(args.permissiver_zip)
        require(shutil.disk_usage('/mnt/c').free >= 15 * 1024**3, 'C fell below 15GiB; stop for space maintenance')
        command = [str(args.adb), '-s', SERIAL, 'shell', inspect_command()]
        result = subprocess.run(command, capture_output=True, timeout=45)
        (output / 'device.stdout').write_bytes(result.stdout)
        (output / 'device.stderr').write_bytes(result.stderr)
        record['device_query_exit'] = result.returncode
        require(result.returncode == 0, 'Device query failed; no write is permitted')
        record['identity'] = validate_device(result.stdout.decode().replace('\r\n', '\n'))
        record['status'] = 'C17_IMMEDIATE_DEVICE_GATE_PASSED_NOT_DEPLOYED'
        record['completed'] = datetime.datetime.now().astimezone().isoformat()
    except BaseException as error:
        record['errors'].append(str(error))
        (output / 'exception.txt').write_text(traceback.format_exc())
    (output / 'report.json').write_text(json.dumps(record, indent=2, ensure_ascii=False) + '\n')
    print(record['status'], output / 'report.json')
    return 1 if record['errors'] else 0


if __name__ == '__main__':
    raise SystemExit(main())
