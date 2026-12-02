#!/usr/bin/env python3
"""Device-free gates for Recovery bottom writes, then system-only EDL, then boot.

Pending means a real validated system image is not deployed yet. It never
permits Android reboot until the final successful system transport is bound.
Permissiver installer exit zero remains unverified until fresh runtime evidence.
"""
import argparse
import importlib.util
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import hashlib
import zipfile

sys.dont_write_bytecode = True


def load(name):
    spec = importlib.util.spec_from_file_location('a5_sequence_' + name.replace('-', '_'),
                                                Path(__file__).with_name(name + '.py'))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


system = load('c17-system-evidence')
require, read, sha, local_path = system.require, system.read, system.sha, system.local_path


def delegate(mode, paths, boot_id=None):
    command = ['wsl', '-d', 'Ubuntu-22.04', '-u', 'root', '--', 'python3', '-B',
               system.canonical(Path(__file__).resolve()), mode]
    command += [system.canonical(system.local_path(path)) for path in paths]
    if boot_id is not None:
        command += ['--recovery-boot-id', boot_id]
    process = subprocess.run(command, capture_output=True, timeout=1800)
    require(process.returncode == 0, 'Sequence evidence failed: ' + process.stderr.decode(errors='replace')[-3000:])
    return json.loads(process.stdout)


def verify_pending_system(validation_path, strict_sha, boot_sha):
    path = local_path(validation_path)
    require(path.name == 'image-validation.json', 'Expected actual system image-validation.json')
    validation = read(path)
    actual = system.load_system_evidence(local_path(validation['image']), path.parent)
    require(actual['strict_original_report_sha256'] == actual['preflight_report_sha256'] == strict_sha and
            actual['formal_boot_sha256'] == boot_sha, 'Pending system belongs to another strict boot/preflight')
    return {'mode': 'validated_system_pending_write_no_reboot',
            'validation': system.canonical(path), 'validation_sha256': sha(path),
            'system_evidence': actual, 'system_deployed': False,
            'system_write_and_final_gate_required_before_reboot': True, 'runtime_verified': False}


def expected_write(deploy, plan, operation, result, payloads):
    stage = result['remote_stage']
    require(re.fullmatch(r'/tmp/a5-c17-stage-[0-9a-f]{32}', stage) is not None, 'Unexpected temporary stage')
    require(all(p['remote'] == stage + '/' + p['name'] for p in payloads), 'Payload is outside frozen temporary stage')
    command = deploy.shell_identity_guard(plan['recovery_boot_id']) + deploy.remote_payload_guard(payloads)
    if operation in ('vendor', 'boot'):
        require([p['name'] for p in payloads] == ['image.img'], 'Unexpected partition payload list')
        node, capacity = deploy.GEOMETRY[operation]
        require(result.get('partition') == operation and
                result.get('source_image_sha256') == plan[operation + '_sha256'] and
                result.get('transported_raw_sha256') == payloads[0]['sha256'] and
                result.get('transported_bytes') == payloads[0]['bytes'] and
                0 < payloads[0]['bytes'] <= capacity, 'Partition transport differs from frozen formal source')
        if operation == 'boot':
            require(payloads[0]['sha256'] == plan['boot_sha256'], 'Written boot payload was not the strict formal boot')
        elif 'sparse_transport_conversion' in result:
            conversion = result['sparse_transport_conversion']
            converted = [item for item in result['commands'] if item['name'] == 'expand-formal-sparse-vendor']
            require(conversion['source_sha256'] == plan['vendor_sha256'] and
                    sha(local_path(conversion['source'])) == plan['vendor_sha256'] and
                    conversion['raw_sha256'] == payloads[0]['sha256'] and
                    local_path(conversion['raw']) == local_path(payloads[0]['source']) and
                    conversion['expanded_bytes'] == payloads[0]['bytes'] == capacity and
                    conversion.get('semantic_image_changes') is False and
                    sha(local_path(conversion['converter'])) == conversion['converter_sha256'] and
                    len(converted) == 1 and converted[0]['exit'] == 0 and
                    converted[0]['argv'] == [conversion['converter'], conversion['source'], conversion['raw']],
                    'Vendor sparse transport is not bound to the formal source and native conversion')
        else:
            require(payloads[0]['sha256'] == plan['vendor_sha256'], 'Raw vendor payload differs from formal vendor')
        command += ('[ "$(readlink -f /dev/block/by-name/' + operation + ')" = ' + node + ' ]\n' +
                    '[ "$(blockdev --getsize64 ' + node + ')" = ' + str(capacity) + ' ]\n' +
                    'dd if=' + stage + '/image.img of=' + node + ' bs=1048576\nsync\necho A5_' +
                    operation.upper() + '_DD_EXIT_ZERO')
    else:
        require([p['name'] for p in payloads] == ['Permissiver_v5.zip', 'busybox', 'update-binary'],
                'Unexpected original ZIP bootstrap list')
        home = result['installer_home']
        require(re.fullmatch(r'/tmp/a5-anykernel-[0-9a-f]{32}', home) is not None, 'Unexpected installer home')
        require(result.get('partition') == 'boot' and result.get('ZIP_sha256') == plan['pinned_ZIP_sha256'] and
                result.get('installer_may_mask_write_failure') is True and
                result.get('installer_reads_boot_for_patching') is True, 'ZIP effects/status misrepresented')
        with zipfile.ZipFile(local_path(result['ZIP'])) as archive:
            originals = {'busybox': 'tools/busybox', 'update-binary': 'META-INF/com/google/android/update-binary'}
            require(payloads[0]['sha256'] == plan['pinned_ZIP_sha256'], 'Installer ZIP payload differs from original')
            for payload in payloads[1:]:
                require(hashlib.sha256(archive.read(originals[payload['name']])).hexdigest() == payload['sha256'],
                        'Installer bootstrap differs from original pinned ZIP')
        command += ('home=' + home + ' PATH=' + stage + '/bootstrap-bin:$PATH ' + stage +
                    '/busybox ash -x ' + stage + '/update-binary 3 1 ' + stage + '/Permissiver_v5.zip')
    return [plan['adb'], '-s', 'b658f72c', 'shell', command]


def verify_bottom_sequence(root, validation_path, recovery_boot_id=None):
    if os.name == 'nt':
        return delegate('--verify-bottom', [root, validation_path], recovery_boot_id)
    root = local_path(root)
    plan_path = root / 'deployment-plan.json'
    plan = read(plan_path)
    require((plan.get('serial'), plan.get('model')) == ('b658f72c', 'PBAM00') and
            plan.get('formal_images_mutated') is False and plan.get('readback_verification') is False and
            plan.get('reboot_prohibited_until_system_write_and_final_sequence_gate') is True and
            'system_deployment_sha256' not in plan, 'Not the pending-system sequence plan')
    boot_id = plan['recovery_boot_id']
    require(re.fullmatch(r'[0-9a-f]{8}(?:-[0-9a-f]{4}){3}-[0-9a-f]{12}', boot_id) is not None,
            'Missing frozen Recovery boot_id')
    if recovery_boot_id is not None:
        require(recovery_boot_id == boot_id, 'Recovery session changed before EDL')
    pending = verify_pending_system(validation_path, plan['strict_preflight_sha256'], plan['boot_sha256'])
    require(pending == plan['pending_C17_system'], 'Frozen real system validation changed')
    component_set = local_path(plan['component_set'])
    require(sha(component_set) == plan['component_set_sha256'], 'Formal component manifest changed')
    gate = load('preflight-c17-device')
    bound = gate.check_formal_run(local_path(plan['formal_run']), sha, component_set)
    components = read(component_set)
    require(components.get('status') == 'FORMAL_SHARED_COMPONENTS_LOCAL_CHECKS_PASSED' and
            components.get('Permissiver_applied') is False and components.get('image_mutations') is False,
            'Formal shared component status changed')
    for name in ('boot', 'vendor'):
        item = components['components'][name + '.img']
        source = local_path(item['source'])
        require(sha(source) == item['sha256'] == plan[name + '_sha256'] and source.stat().st_size == item['bytes'],
                'Formal image changed after bottom writes: ' + name)
    require(sha(local_path(plan['adb'])) == plan['adb_sha256'], 'ADB tool changed')
    deploy = load('deploy-c17-shared')
    verifier = load('verify-c17-permissiver')
    receipts = {}
    for operation in ('vendor', 'boot', 'permissiver'):
        directory = root / operation
        result_path, attempt_path = directory / 'result.json', directory / 'write-attempt.json'
        result, attempt = read(result_path), read(attempt_path)
        require(result.get('plan') == attempt.get('plan') == plan and
                result.get('status') == deploy.PASS[operation] and result.get('exit') == 0 and
                result.get('errors') == [] and result.get('write_attempted') is True and
                result.get('attempt_sha256') == sha(attempt_path) and
                result.get('runtime_verified') is False and result.get('rebooted') is False and
                result.get('readback_verification') is False and result.get('formal_images_mutated') is False and
                attempt.get('write_attempted') is True and attempt.get('rebooted') is False,
                'Missing, uncertain, mismatched or misrepresented operation: ' + operation)
        require((result.get('serial'), result.get('model'), result.get('operation')) ==
                (attempt.get('serial'), attempt.get('model'), attempt.get('operation')) ==
                ('b658f72c', 'PBAM00', operation), 'Operation target differs')
        payloads = attempt['temporary_payloads']
        require(payloads == result['temporary_payloads'], 'Frozen payload evidence differs')
        for payload in payloads:
            source = local_path(payload['source'])
            require(source.stat().st_size == payload['bytes'] and sha(source) == payload['sha256'],
                    'Retained local payload changed')
        expected = expected_write(deploy, plan, operation, result, payloads)
        writes = [item for item in result['commands'] if item['name'] == 'write']
        require(len(writes) == 1 and writes[0]['exit'] == 0 and
                writes[0]['argv'] == attempt['argv'] == expected, 'Actual write command differs from exact scoped operation')
        for stream in ('stdout', 'stderr'):
            digest = sha(directory / ('write.' + stream))
            require(digest == result[stream + '_sha256'] == writes[0][stream + '_sha256'], 'Actual write log changed')
        if operation != 'permissiver':
            require(('A5_' + operation.upper() + '_DD_EXIT_ZERO').encode() in
                    (directory / 'write.stdout').read_bytes(), 'Actual DD completion marker missing')
        else:
            pinned = verifier.verify_zip(local_path(result['ZIP']))
            require(sha(local_path(result['ZIP'])) == plan['pinned_ZIP_sha256'], 'Original pinned ZIP changed')
        for dirname, key in (('gate-before-preparation', 'gate_before_preparation_sha256'),
                             ('gate-immediately-before-write', 'gate_immediately_before_write_sha256')):
            report_path = directory / dirname / 'report.json'
            report = read(report_path)
            require(sha(report_path) == attempt[key] and
                    report.get('status') == 'C17_IMMEDIATE_DEVICE_GATE_PASSED_NOT_DEPLOYED' and
                    report.get('errors') == [] and report.get('operation') == operation and
                    report.get('pending_C17_system') == pending and report.get('formal_run') == bound and
                    report.get('strict_preflight', {}).get('sha256') == plan['strict_preflight_sha256'] and
                    report.get('system_not_yet_deployed') is True and
                    report.get('reboot_prohibited_until_system_write_and_final_sequence_gate') is True,
                    'Original immediate gate changed or uses a different system/formal set')
            identity = gate.validate_device((report_path.parent / 'device.stdout').read_text().replace('\r\n', '\n'))
            require(identity == report['identity'] and identity['boot_id'] == boot_id and
                    report.get('device_query_exit') == 0, 'Original live Recovery identity/session evidence differs')
            for name in ('boot.img', 'vendor.img'):
                require(report['components'][name]['sha256'] == plan[name[:-4] + '_sha256'],
                        'Original immediate gate names another image')
        receipts[operation] = {'result_sha256': sha(result_path), 'attempt_sha256': sha(attempt_path),
                               'write_stdout_sha256': result['stdout_sha256'], 'write_stderr_sha256': result['stderr_sha256']}
    return {'status': 'BOTTOM_TRANSPORT_COMPLETE_SYSTEM_WRITE_PENDING_NO_REBOOT',
            'root': system.canonical(root), 'plan_sha256': sha(plan_path), 'recovery_boot_id': boot_id,
            'boot_sha256': plan['boot_sha256'], 'vendor_sha256': plan['vendor_sha256'],
            'pinned_ZIP_sha256': plan['pinned_ZIP_sha256'], 'strict_preflight_sha256': plan['strict_preflight_sha256'],
            'system_validation': pending['validation'], 'system_validation_sha256': pending['validation_sha256'],
            'system_image_sha256': pending['system_evidence']['image_sha256'], 'operations': receipts,
            'Permissiver_boot_effect_verified': False, 'runtime_verified': False, 'reboot_prohibited': True}


def verify_completed_sequence(root, deployment_path):
    if os.name == 'nt':
        return delegate('--verify-complete', [root, deployment_path])
    deployment = read(local_path(deployment_path))
    frozen = deployment['bottom_sequence']
    bottom = verify_bottom_sequence(root, frozen['system_validation'])
    require(bottom == frozen, 'Bottom sequence changed after EDL preparation')
    require(deployment.get('reboot_sent') is False and deployment.get('post_flash_reboot_sent') is False,
            'Reset already attempted; never replay it')
    written = system.verify_deployed_system(local_path(deployment_path), bottom['strict_preflight_sha256'], bottom['boot_sha256'])
    require(written['image_sha256'] == bottom['system_image_sha256'], 'Actually written system differs from pending image')
    return {'status': 'ALL_PLANNED_WRITES_TRANSPORT_BOUND_RUNTIME_PENDING', 'bottom': bottom,
            'system': written, 'phone_operations': False, 'runtime_verified': False,
            'Permissiver_boot_effect_verified': False}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    modes = parser.add_mutually_exclusive_group(required=True)
    modes.add_argument('--verify-bottom', nargs=2, metavar=('ROOT', 'VALIDATION'))
    modes.add_argument('--verify-complete', nargs=2, metavar=('ROOT', 'DEPLOYMENT'))
    parser.add_argument('--recovery-boot-id')
    args = parser.parse_args()
    value = (verify_bottom_sequence(*args.verify_bottom, args.recovery_boot_id) if args.verify_bottom else
             verify_completed_sequence(*args.verify_complete))
    print(json.dumps(value))
