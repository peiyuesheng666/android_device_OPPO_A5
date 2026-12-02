"""Shared, device-free validation of this A5 C17 system evidence and write XML."""
import hashlib
import importlib.util
import subprocess
import sys
import json
import os
from pathlib import Path
import re
import xml.etree.ElementTree as ET

MATRICES = {'system/etc/vintf/compatibility_matrix.2.xml': 'configs/vintf/framework-compatibility-matrix.2.xml',
            'system/etc/vintf/compatibility_matrix.pbam00.xml': 'configs/vintf/framework-compatibility-matrix.xml'}
WALLPAPER = {
    '/my_stock/priv-app/ColorfulEngine/ColorfulEngine.apk': 'dc7a1695d61fa0c0c95587e4b5a9edd2d01cfde1ed0baa7d89b7bd6a3090cfc5',
    '/my_product/decouping_wallpaper/common/wallpaper_group/coe2_coz_orbuculum/WallpaperVersionOS17.coz2': 'de8c283591b931c2e08a1ba6a87259f9c8e8d9c742e3244d5bef5bbf38fe43e8'}


def require(value, message):
    if not value:
        raise ValueError(message)


def sha(path):
    value = hashlib.sha256()
    with path.open('rb') as stream:
        for data in iter(lambda: stream.read(8 * 1024 * 1024), b''):
            value.update(data)
    return value.hexdigest()


def canonical(path):
    text = str(path).replace('\\', '/')
    found = re.fullmatch(r'([A-Za-z]):/(.*)', text)
    return '/mnt/' + found[1].lower() + '/' + found[2] if found else text


def local_path(path):
    text = canonical(path)
    if os.name == 'nt':
        found = re.fullmatch(r'/mnt/([A-Za-z])/(.*)', text)
        if found:
            text = found[1] + ':/' + found[2]
    return Path(text).resolve()


def read(path):
    return json.loads(path.read_text(encoding='utf-8-sig'))


def load_system_evidence(image, output):
    """Always hash the real local image; stat and cached SHA alone never pass."""
    image, output = image.resolve(), output.resolve()
    validation_path = output / 'image-validation.json'
    validation = read(validation_path)
    require(validation.get('schema_version') == 2 and validation.get('strict_contracts_bound') is True and
            validation.get('original_wallpaper_verified') is True, 'Complete v2 system content validation required')
    require(local_path(validation['image']) == image, 'System validation names another image')
    before = image.stat()
    require(0 < before.st_size <= 10 * 1024**3 and before.st_size % 512 == 0, 'Invalid system image geometry')
    with image.open('rb') as stream:
        require(stream.read(4096)[1024:1028] == bytes.fromhex('e2e1f5e0'), 'Expected raw EROFS system')
    actual = sha(image)
    after = image.stat()
    require((before.st_size, before.st_mtime_ns) == (after.st_size, after.st_mtime_ns), 'System image changed while hashing')
    require(validation.get('bytes') == before.st_size and validation.get('sha256') == actual,
            'Actual system image differs from validated bytes')
    # Windows creates this receipt. Across WSL, SHA is authoritative even if
    # filesystem timestamp presentation differs in the sub-microsecond part.
    if os.name == 'nt':
        require(validation.get('mtime_ns') == before.st_mtime_ns, 'System image timestamp changed')
    for key in ('obsolete_wifi_rc_absent', 'wifi_apex_present', 'wifi_oem_signing_block_preserved',
                'wifi_patched_payload_present'):
        require(validation.get(key) is True, 'Missing existing WiFi image acceptance: ' + key)
    require(validation.get('full_decode_exit') == 0 and
            (output / 'new-system-full-decode-observed.exit').read_text().strip() == '0', 'Full EROFS decode did not pass')
    require(sha(output / 'new-system-full-decode.log') == validation.get('decode_log_sha256'), 'Decode log changed')
    contracts = output / 'c17-image-contracts'
    report_path = contracts / 'report.json'
    report = read(report_path)
    require(sha(report_path) == validation.get('contracts_report_sha256'), 'Image contract report changed')
    require(report.get('status') == 'C17_SYSTEM_IMAGE_CONTRACTS_PASSED' and report.get('errors') == [] and
            report.get('mounted_paths_remaining') == [] and report.get('phone_operations') is False and
            report.get('image_mutations') is False and report.get('runtime_verified') is False,
            'Local image contract binding is incomplete')
    require(local_path(report['image']) == image and report.get('image_sha256') == actual and
            report.get('image_bytes') == before.st_size, 'Contracts belong to another image')
    manifest_path = contracts / 'contract-manifest.json'
    snapshot_path = contracts / 'strict-preflight.snapshot.json'
    require(sha(manifest_path) == report.get('contract_manifest_sha256') == validation.get('contract_manifest_sha256'),
            'Image contract manifest changed')
    require(sha(snapshot_path) == report.get('preflight_report_sha256') == validation.get('preflight_report_sha256'),
            'Bound strict preflight snapshot changed')
    snapshot, manifest = read(snapshot_path), read(manifest_path)
    require(snapshot.get('status') == 'C17_STATIC_PREFLIGHT_PASSED' and snapshot.get('static_flash_gate_passed') is True and
            snapshot.get('serial') == 'b658f72c' and snapshot.get('device') == 'PBAM00' and
            snapshot.get('errors') == [] and snapshot.get('mounted_paths_remaining') == [], 'Strict preflight snapshot did not pass')
    require(all(snapshot.get('steps', {}).get(name, {}).get('passed') is True for name in
                ('prerequisites', 'boot', 'contracts', 'policy', 'vintf')), 'Incomplete bound strict preflight')
    root = local_path(manifest['c17_system'])
    require(root == image.parent / 'system', 'Contract manifest names another kitchen')
    expected = {local_path(path).relative_to(root).as_posix(): item for path, item in snapshot['inputs'].items()
                if local_path(path).is_relative_to(root)}
    require(expected and expected == manifest.get('files') and len(expected) == report.get('file_count'),
            'Image inventory does not bind exact strict C17 inputs')
    device = Path(__file__).resolve().parents[1]
    for name, source in MATRICES.items():
        require(name in expected and expected[name]['sha256'] == sha(device / source), 'Required A5 matrix missing/changed')
        require(manifest['matrix_metadata'].get(name) ==
                {'uid': 0, 'gid': 0, 'mode': '0o644', 'context': 'u:object_r:system_file:s0'}, 'Matrix image metadata not verified')
    commands = report.get('commands', [])
    require([item['name'] for item in commands] == ['mount-local-system-ro', 'umount-local-system'],
            'Missing exact successful local mount/unmount trace')
    for command in commands:
        require(command.get('exit') == 0, 'Local contract command failed')
        for stream in ('stdout', 'stderr'):
            name = command[stream]
            require(Path(name).name == name and sha(contracts / name) == command[stream + '_sha256'], 'Contract command log changed')
    wallpaper_path = output / 'targeted-content-validation.json'
    wallpaper = read(wallpaper_path)
    require(sha(wallpaper_path) == validation.get('wallpaper_report_sha256') and len(wallpaper) == len(WALLPAPER),
            'Original wallpaper proof missing/changed')
    require({item['file']: item['sha256'] for item in wallpaper} == WALLPAPER and
            all(item.get('matches_input') is True for item in wallpaper), 'Withdrawn wallpaper changes remain')
    strict = revalidate_strict(report['preflight_report'], report['formal_boot'])
    require(strict['sha256'] == validation['preflight_report_sha256'],
            'Retained original strict preflight differs from system image binding')
    require(report['strict_preflight']['sha256'] == strict['sha256'], 'Original strict report binding changed')
    return {'strict_original_report_sha256': strict['sha256'],
            'formal_boot_sha256': strict['formal_boot_sha256'],
            'validation': canonical(validation_path), 'validation_sha256': sha(validation_path),
            'image': canonical(image), 'image_sha256': actual, 'bytes': before.st_size,
            'image_mtime_ns': validation['mtime_ns'], 'contracts_report_sha256': sha(report_path),
            'contract_manifest': canonical(manifest_path), 'contract_manifest_sha256': sha(manifest_path),
            'preflight_report_sha256': sha(snapshot_path), 'wallpaper_report_sha256': sha(wallpaper_path),
            'decode_log_sha256': validation['decode_log_sha256']}


def validate_xml(path, image, plan):
    require(local_path(plan['image']) == image.resolve(), 'XML plan names another actual system image')
    require((plan['start_sector'], plan['partition_sectors']) == (2048000, 20971520), 'Not the identified A5 system geometry')
    require(plan['bytes'] > 0 and plan['bytes'] % 512 == 0 and
            plan['bytes'] <= plan['partition_sectors'] * 512 and plan['image_sectors'] == plan['bytes'] // 512,
            'System plan byte/sector bounds invalid')
    root = ET.parse(path).getroot()
    require(root.tag == 'data' and root.attrib == {} and len(root) == 1 and not (root.text or '').strip(),
            'Expected exactly one system program command')
    row = root[0]
    expected = dict(SECTOR_SIZE_IN_BYTES='512', file_sector_offset='0', filename=plan['image'], label='system',
                    num_partition_sectors=str(plan['image_sectors']), physical_partition_number='0',
                    sparse='false', start_sector=str(plan['start_sector']))
    require(row.tag == 'program' and row.attrib == expected and len(row) == 0 and
            not (row.text or '').strip() and not (row.tail or '').strip(), 'XML program exceeds exact planned system scope')
    require(sha(path) == plan['xml_sha256'], 'Prepared XML changed')
    return expected


def revalidate_strict(preflight_report, formal_boot):
    """Rehash the original strict evidence in its actual WSL namespace."""
    if os.name == 'nt':
        command = ['wsl', '-d', 'Ubuntu-22.04', '-u', 'root', '--', 'python3',
                   canonical(Path(__file__).resolve()), '--revalidate-strict',
                   canonical(preflight_report), canonical(formal_boot)]
        process = subprocess.run(command, capture_output=True, timeout=1200)
        require(process.returncode == 0, 'Original strict evidence revalidation failed: ' +
                process.stderr.decode(errors='replace')[-1600:])
        return json.loads(process.stdout)
    spec = importlib.util.spec_from_file_location('c17_retained_strict',
                Path(__file__).with_name('verify-c17-permissiver.py'))
    verifier = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(verifier)
    formal = Path(formal_boot).resolve()
    boot = verifier.parse_boot(formal.read_bytes())
    strict = verifier.verify_preflight(Path(preflight_report).resolve(), formal,
                                       {'formal': boot['summary']})
    return {'sha256': strict['sha256'], 'source': strict['source'],
            'formal_boot_sha256': boot['summary']['sha256'],
            'original_inputs_revalidated': True}


def verify_deployed_system(deployment_path, expected_preflight_sha, expected_boot_sha):
    """Bind completed system-only transport evidence to this exact boot gate.

    Uses local bytes and retained write logs only; never reads a phone partition.
    """
    deployment_path = Path(deployment_path).resolve()
    output = deployment_path.parent
    require(deployment_path.name == 'system-edl-result.json', 'Expected completed system deployment receipt')
    deployment = read(deployment_path)
    require(deployment.get('serial') == 'b658f72c' and deployment.get('model') == 'PBAM00' and
            deployment.get('only_written_partition') == 'system' and deployment.get('system_readback') is False,
            'System deployment target/scope differs')
    require(all(deployment.get(key) is True for key in
                ('flashed', 'write_attempted', 'transport_success', 'local_source_integrity_after')) and
            deployment.get('flash_exit') == 0 and deployment.get('integrity_error') is None,
            'System write is incomplete, uncertain, or failed')
    current = load_system_evidence(local_path(deployment['image']), output)
    require(deployment.get('system_evidence') == current, 'Deployed system evidence or actual image changed')
    require(current['preflight_report_sha256'] == current['strict_original_report_sha256'] ==
            deployment.get('preflight_report_sha256') == expected_preflight_sha,
            'System deployment and this boot/vendor gate use different strict preflights')
    require(current['formal_boot_sha256'] == expected_boot_sha, 'Deployed system was checked with another formal boot')
    require(deployment.get('sha256') == current['image_sha256'] and
            deployment.get('bytes') == current['bytes'], 'Deployed source bytes differ')
    plan = read(output / 'system-edl-plan.json')
    require(all(deployment.get(key) == value for key, value in plan.items()), 'Deployment differs from its prepared plan')
    validate_xml(output / 'flash-system-only.xml', local_path(deployment['image']), plan)
    attempt = read(output / 'system-write-attempt.json')
    require(attempt.get('write_attempted') is True and attempt.get('serial') == 'b658f72c' and
            attempt.get('model') == 'PBAM00' and attempt.get('system_evidence') == current and
            attempt.get('image_sha256') == current['image_sha256'] and
            attempt.get('xml_sha256') == plan['xml_sha256'], 'Write attempt is not bound to this system')
    command = deployment.get('flash_command')
    require(isinstance(command, list) and len(command) == 5 and command[-1] == '--sendxml=flash-system-only.xml' and
            command[2:4] == ['--memoryname=emmc', '--noprompt'] and
            attempt.get('command') == command, 'Unexpected actual system write command')
    port = deployment.get('port')
    require(isinstance(port, str) and re.fullmatch(r'COM[0-9]+', port) is not None and
            command[1] == '--port=' + chr(92) * 2 + '.' + chr(92) + port and
            command[0] == plan.get('fh_loader_path') and
            sha(local_path(command[0])) == plan.get('fh_loader_sha256'),
            'Actual write command differs from the prepared tool or identified port')
    transition_path = output / 'edl-port.json'
    transition = read(transition_path)
    require(sha(transition_path) == deployment.get('edl_port_sha256') and
            transition.get('port') == port and transition.get('serial_before_edl') == 'b658f72c' and
            transition.get('location') == plan.get('expected_usb_location'), 'EDL transition trace differs')
    for filename in ('gpt-before-edl.bin', 'gpt-in-edl.bin'):
        require(sha(output / filename) == plan.get('gpt_sha256'), 'Identified GPT evidence changed: ' + filename)
    for filename, key, marker in [('sahara-system.log', 'sahara_log_sha256', b'Sahara protocol completed'),
                                  ('gpt-in-edl.log', 'gpt_edl_log_sha256', b'All Finished Successfully')]:
        trace = output / filename
        require(sha(trace) == deployment.get(key) and marker in trace.read_bytes(),
                'Actual transport trace missing/changed: ' + filename)
    log = output / 'flash-system-only.log'
    require(sha(log) == deployment.get('flash_log_sha256') and
            b'All Finished Successfully' in log.read_bytes(), 'Actual system write log missing/changed/failed')
    return {'deployment': canonical(deployment_path), 'deployment_sha256': sha(deployment_path),
            'image_sha256': current['image_sha256'], 'bytes': current['bytes'],
            'strict_preflight_sha256': expected_preflight_sha,
            'formal_boot_sha256': expected_boot_sha, 'transport_evidence_bound': True,
            'phone_partition_readback': False, 'runtime_verified': False}


if __name__ == '__main__':
    if len(sys.argv) != 4 or sys.argv[1] != '--revalidate-strict':
        raise SystemExit('Use --revalidate-strict PRECHECK_REPORT FORMAL_BOOT')
    print(json.dumps(revalidate_strict(sys.argv[2], sys.argv[3])))
