#!/usr/bin/env python3
"""Deploy the exact formal A5 vendor/boot, then the pinned user ZIP.

Linux/WSL host only. Every operation runs the complete current read-only gate
before preparation and immediately before the partition write. Never reboots,
reads a partition for verification, changes the formal images, or retries an
attempt. AnyKernel itself reads boot as part of the explicitly authorized patch.
"""
import argparse
import datetime
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import re
import shlex
import shutil
import struct
import subprocess
import sys
import uuid
import zipfile

sys.dont_write_bytecode = True
SERIAL = 'b658f72c'
MODEL = 'PBAM00'
GEOMETRY = {'boot': ('/dev/block/mmcblk0p27', 67108864),
            'vendor': ('/dev/block/mmcblk0p62', 1476395008)}
PASS = {'boot': 'FORMAL_BOOT_WRITE_EXIT_ZERO_RUNTIME_PENDING',
        'vendor': 'FORMAL_VENDOR_WRITE_EXIT_ZERO_RUNTIME_PENDING',
        'permissiver': 'PINNED_ZIP_INSTALLER_EXIT_ZERO_RUNTIME_PENDING'}


def require(value, message):
    if not value:
        raise ValueError(message)


def sha(path):
    h = hashlib.sha256()
    with Path(path).open('rb') as f:
        for chunk in iter(lambda: f.read(8 * 1024 * 1024), b''):
            h.update(chunk)
    return h.hexdigest()


def read(path):
    return json.loads(Path(path).read_text(encoding='utf-8-sig'))


def stamp():
    return datetime.datetime.now().astimezone().isoformat()


def save(path, value):
    temporary = path.with_name(path.name + '.tmp')
    temporary.write_text(json.dumps(value, ensure_ascii=False, indent=2) + '\n')
    temporary.replace(path)


def gate_command(args, output):
    command = [sys.executable, str(Path(__file__).with_name('preflight-c17-device.py'))]
    for name in ('formal_run', 'component_set', 'boot', 'vendor', 'preflight_report',
                 'permissiver_zip', 'adb'):
        command += ['--' + name.replace('_', '-'), str(getattr(args, name))]
    name = 'system_deployment' if args.system_deployment else 'system_validation'
    command += ['--' + name.replace('_', '-'), str(getattr(args, name))]
    return command + ['--operation', args.operation, '--output', str(output)]


def plan_from_gate(args, gate):
    plan = {'serial': SERIAL, 'model': MODEL,
            'formal_run': str(args.formal_run),
            'adb': str(args.adb), 'adb_sha256': sha(args.adb),
            'recovery_boot_id': gate['identity']['boot_id'],
            'component_set': str(args.component_set), 'component_set_sha256': sha(args.component_set),
            'strict_preflight_sha256': gate['strict_preflight']['sha256'],
            'boot_sha256': gate['components']['boot.img']['sha256'],
            'vendor_sha256': gate['components']['vendor.img']['sha256'],
            'pinned_ZIP_sha256': sha(args.permissiver_zip),
            'formal_images_mutated': False, 'readback_verification': False}
    if args.system_deployment:
        plan['system_deployment_sha256'] = gate['deployed_C17_system']['deployment_sha256']
    else:
        plan['pending_C17_system'] = gate['pending_C17_system']
        plan['reboot_prohibited_until_system_write_and_final_sequence_gate'] = True
    return plan


def require_predecessors(root, operation, plan):
    previous = {'vendor': (), 'boot': ('vendor',), 'permissiver': ('vendor', 'boot')}[operation]
    for name in previous:
        result_path = root / name / 'result.json'
        require(result_path.is_file(), 'Prior operation receipt is missing: ' + name)
        result = read(result_path)
        attempt_path = root / name / 'write-attempt.json'
        require(attempt_path.is_file() and result.get('write_attempted') is True and
                result.get('status') == PASS[name] and result.get('exit') == 0 and
                result.get('plan') == plan and result.get('errors') == [] and
                result.get('attempt_sha256') == sha(attempt_path),
                'Prior operation is failed, uncertain, or belongs to another component set: ' + name)
        for stream in ('stdout', 'stderr'):
            require(sha(root / name / ('write.' + stream)) == result.get(stream + '_sha256'),
                    'Prior raw write log changed: ' + name)
        require(('A5_' + name.upper() + '_DD_EXIT_ZERO').encode() in
                (root / name / 'write.stdout').read_bytes(), 'Prior actual write completion marker missing')
        writes = [item for item in result.get('commands', []) if item.get('name') == 'write']
        require(len(writes) == 1 and writes[0].get('exit') == 0 and
                writes[0].get('argv') == read(attempt_path).get('argv'), 'Prior write command trace differs')


def local_adb_file(args, path):
    if args.adb.suffix.lower() != '.exe':
        return str(path.resolve())
    result = subprocess.run(['wslpath', '-w', str(path.resolve())], capture_output=True, text=True, check=True)
    value = result.stdout.strip()
    require(value and '\n' not in value, 'Failed Windows ADB file path translation')
    return value


def shell_identity_guard(boot_id=None):
    guard = ('set -e\n'
            '[ "$(getprop ro.serialno)" = b658f72c ]\n'
            '[ "$(getprop ro.product.model)" = PBAM00 ]\n'
            '[ "$(getprop ro.bootmode)" = recovery ]\n'
            '[ "$(id -u)" = 0 ]\n')
    if boot_id is not None:
        require(re.fullmatch(r'[0-9a-f]{8}(?:-[0-9a-f]{4}){3}-[0-9a-f]{12}', boot_id) is not None,
                'Invalid frozen Recovery boot_id')
        guard += '[ "$(cat /proc/sys/kernel/random/boot_id)" = ' + boot_id + ' ]\n'
    return guard



def remote_payload_guard(prepared):
    commands = []
    for payload in prepared:
        require(re.fullmatch(r'[0-9a-f]{64}', payload['sha256']) is not None,
                'Malformed frozen temporary payload SHA')
        require(payload['remote'].startswith('/tmp/a5-c17-stage-') and
                '..' not in payload['remote'].split('/'), 'Unexpected temporary payload scope')
        commands.append('[ "$(sha256sum ' + shlex.quote(payload['remote']) +
                        ' | cut -d" " -f1)" = ' + payload['sha256'] + ' ]')
    return '\n'.join(commands) + '\n'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('formal-run', 'component-set', 'boot', 'vendor', 'preflight-report',
                 'permissiver-zip', 'adb', 'android-root', 'output'):
        parser.add_argument('--' + name, type=Path, required=True)
    system = parser.add_mutually_exclusive_group(required=True)
    system.add_argument('--system-deployment', type=Path)
    system.add_argument('--system-validation', type=Path)
    parser.add_argument('--operation', choices=('vendor', 'boot', 'permissiver'), required=True)
    args = parser.parse_args()
    require(os.name == 'posix' and __debug__, 'Use unoptimized Linux/WSL Python')
    for name, value in vars(args).items():
        if isinstance(value, Path):
            setattr(args, name, value.resolve())
    require(shutil.disk_usage('/mnt/c').free >= 15 * 1024**3, 'C below 15GiB')
    for protected in (args.formal_run, args.component_set.parent.parent,
                      args.preflight_report.parent,
                      (args.system_deployment or args.system_validation).parent,
                      Path(__file__).resolve().parent):
        require(not args.output.is_relative_to(protected), 'Do not alter protected source or formal evidence')
    root = args.output
    root.mkdir(parents=True, exist_ok=True)
    operation = root / args.operation
    require(not operation.exists(), 'Operation already has evidence; inspect it instead of repeating')
    operation.mkdir()
    result = {'time': stamp(), 'serial': SERIAL, 'model': MODEL, 'operation': args.operation,
              'status': 'PREPARATION_FAILED_NO_PARTITION_WRITE', 'write_attempted': False,
              'readback_verification': False, 'rebooted': False, 'runtime_verified': False,
              'formal_images_mutated': False, 'commands': [], 'errors': []}
    base = [str(args.adb), '-s', SERIAL]

    def run(name, command, timeout=120):
        item = {'name': name, 'argv': list(map(str, command))}
        result['commands'].append(item)
        stdout, stderr = operation / (name + '.stdout'), operation / (name + '.stderr')
        with stdout.open('xb') as out, stderr.open('xb') as err:
            process = subprocess.run(item['argv'], stdout=out, stderr=err, timeout=timeout)
        item.update(exit=process.returncode, stdout=stdout.name, stderr=stderr.name,
                    stdout_sha256=sha(stdout), stderr_sha256=sha(stderr))
        save(operation / 'progress.json', result)
        require(process.returncode == 0, name + ' exited ' + str(process.returncode))
        return stdout.read_bytes()

    def shell(name, command, timeout=120):
        return run(name, base + ['shell', command], timeout)

    def fresh_gate(name):
        directory = operation / name
        run(name, gate_command(args, directory), timeout=1800)
        record = read(directory / 'report.json')
        require(record.get('status') == 'C17_IMMEDIATE_DEVICE_GATE_PASSED_NOT_DEPLOYED' and
                record.get('errors') == [] and record.get('serial') == SERIAL and
                record.get('model') == MODEL and record.get('operation') == args.operation,
                'Complete immediate C17 gate did not pass')
        return record, sha(directory / 'report.json')

    try:
        first, first_sha = fresh_gate('gate-before-preparation')
        plan = plan_from_gate(args, first)
        result['plan'] = plan
        plan_path = root / 'deployment-plan.json'
        if plan_path.exists():
            require(read(plan_path) == plan, 'Deployment component set changed')
        else:
            require(args.operation == 'vendor', 'Begin this component set with vendor')
            save(plan_path, plan)
        require_predecessors(root, args.operation, plan)
        if args.operation in ('vendor', 'boot'):
            image = getattr(args, args.operation)
            require(sha(image) == plan[args.operation + '_sha256'], 'Formal source image changed')
            if args.operation == 'vendor':
                with image.open('rb') as stream:
                    header = stream.read(28)
                    sparse = header[:4] == bytes.fromhex('3aff26ed')
                if sparse:
                    require(len(header) == 28 and struct.unpack_from('<H', header, 4)[0] == 1,
                            'Unsupported formal sparse header')
                    block_size, block_count = struct.unpack_from('<II', header, 12)
                    expected_raw_bytes = block_size * block_count
                else:
                    expected_raw_bytes = image.stat().st_size
                require(0 < expected_raw_bytes <= GEOMETRY['vendor'][1] and expected_raw_bytes % 512 == 0,
                        'Formal vendor expanded length exceeds identified geometry')
                if sparse:
                    converted = operation / 'vendor.raw.img'
                    tool = args.android_root / 'out/host/linux-x86/bin/simg2img'
                    require(tool.is_file() and not converted.exists(), 'Missing native simg2img or stale output')
                    run('expand-formal-sparse-vendor', [str(tool), str(image), str(converted)], timeout=600)
                    result['sparse_transport_conversion'] = {'source': str(image), 'source_sha256': sha(image),
                        'raw': str(converted), 'raw_sha256': sha(converted), 'expanded_bytes': expected_raw_bytes,
                        'converter': str(tool), 'converter_sha256': sha(tool), 'semantic_image_changes': False}
                    image = converted
                require(image.stat().st_size == expected_raw_bytes, 'Raw vendor differs from exact formal expanded length')
                with image.open('rb') as stream:
                    stream.seek(1080)
                    require(stream.read(2) == bytes.fromhex('53ef'), 'Expected the formal ext4 vendor filesystem')
            else:
                with image.open('rb') as stream:
                    require(stream.read(8) == b'ANDROID!', 'Formal boot is not an Android boot image')
            expected_payload_hashes = {'image.img': (result['sparse_transport_conversion']['raw_sha256']
                if 'sparse_transport_conversion' in result else plan[args.operation + '_sha256'])}
            require(sha(getattr(args, args.operation)) == plan[args.operation + '_sha256'],
                    'Formal source changed during payload preparation')
            payloads = [('image.img', image)]
        else:
            require(sha(args.permissiver_zip) == plan['pinned_ZIP_sha256'] ==
                    '0c99f03f7323bec5597e804522464598193d69137b1f51c1ed62931deea8502f', 'Pinned ZIP changed')
            bootstrap = operation / 'bootstrap'
            bootstrap.mkdir()
            original_asset_hashes = {}
            with zipfile.ZipFile(args.permissiver_zip) as archive:
                for member, name in [('tools/busybox', 'busybox'),
                                     ('META-INF/com/google/android/update-binary', 'update-binary')]:
                    data = archive.read(member)
                    original_asset_hashes[name] = hashlib.sha256(data).hexdigest()
                    (bootstrap / name).write_bytes(data)
            expected_payload_hashes = dict(original_asset_hashes)
            expected_payload_hashes['Permissiver_v5.zip'] = plan['pinned_ZIP_sha256']
            payloads = [('Permissiver_v5.zip', args.permissiver_zip),
                        ('busybox', bootstrap / 'busybox'), ('update-binary', bootstrap / 'update-binary')]
        required = sum(p.stat().st_size for _, p in payloads)
        space = shell('temporary-space', shell_identity_guard(plan['recovery_boot_id']) + 'df -k /tmp; grep "^MemAvailable:" /proc/meminfo').decode().replace('\r\n', '\n')
        free_lines = [line.split() for line in space.splitlines() if line.split() and line.split()[-1] == '/tmp']
        require(len(free_lines) == 1 and len(free_lines[0]) >= 6 and free_lines[0][0] == 'tmpfs', 'Expected Recovery /tmp tmpfs')
        require(int(free_lines[0][-3]) * 1024 >= required + 64 * 1024**2, 'Recovery temporary space is insufficient')
        memory = re.findall(r'^MemAvailable:\s+([0-9]+) kB$', space, re.M)
        require(len(memory) == 1 and int(memory[0]) * 1024 >= required + 256 * 1024**2, 'Recovery RAM reserve is insufficient')
        stage = '/tmp/a5-c17-stage-' + uuid.uuid4().hex
        result['remote_stage'] = stage
        shell('create-unique-stage', shell_identity_guard(plan['recovery_boot_id']) + 'test ! -e ' + stage + '; mkdir -m 700 ' + stage)
        prepared = []
        for number, (name, path) in enumerate(payloads):
            remote = stage + '/' + name
            digest = expected_payload_hashes[name]
            require(sha(path) == digest, 'Prepared payload differs from its frozen formal/ZIP bytes')
            length = path.stat().st_size
            run('push-' + str(number), base + ['push', local_adb_file(args, path), remote], timeout=600)
            actual = shell('temporary-hash-' + str(number), 'sha256sum ' + shlex.quote(remote)).decode().split()
            require(len(actual) >= 2 and actual[0] == digest == sha(path) and path.stat().st_size == length,
                    'Transferred temporary payload differs: ' + name)
            prepared.append({'name': name, 'source': str(path), 'remote': remote,
                             'bytes': length, 'sha256': digest})
        result['temporary_payloads'] = prepared
        second, second_sha = fresh_gate('gate-immediately-before-write')
        require(plan_from_gate(args, second) == plan, 'Formal/deployed inputs changed during preparation')
        for number, payload in enumerate(prepared):
            actual = shell('final-temporary-hash-' + str(number),
                           'sha256sum ' + shlex.quote(payload['remote'])).decode().split()
            require(len(actual) >= 2 and actual[0] == payload['sha256'] == sha(Path(payload['source'])),
                    'Temporary/local payload changed after final gate')
        if args.operation in ('vendor', 'boot'):
            node, capacity = GEOMETRY[args.operation]
            require(0 < image.stat().st_size <= capacity, 'Prepared image exceeds identified capacity')
            marker = 'A5_' + args.operation.upper() + '_DD_EXIT_ZERO'
            command = (shell_identity_guard(plan['recovery_boot_id']) + remote_payload_guard(prepared) +
                '[ "$(readlink -f /dev/block/by-name/' + args.operation + ')" = ' + node + ' ]\n' +
                '[ "$(blockdev --getsize64 ' + node + ')" = ' + str(capacity) + ' ]\n' +
                'dd if=' + stage + '/image.img of=' + node + ' bs=1048576\nsync\necho ' + marker)
            actual_command = base + ['shell', command]
            result.update(partition=args.operation, source_image_sha256=plan[args.operation + '_sha256'],
                          transported_raw_sha256=prepared[0]['sha256'], transported_bytes=prepared[0]['bytes'],
                          installer_reads_boot_for_patching=False)
        else:
            home = '/tmp/a5-anykernel-' + uuid.uuid4().hex
            shell('prepare-original-installer', shell_identity_guard(plan['recovery_boot_id']) +
                  'chmod 755 ' + stage + '/busybox ' + stage + '/update-binary\n' +
                  'mkdir ' + stage + '/bootstrap-bin\nln -s ../busybox ' + stage + '/bootstrap-bin/unzip\n' +
                  'test ! -e ' + home)
            # This is the original ZIP/installer, not a repacked or patched ZIP.
            # Busybox supplies unzip when the Recovery has no standalone unzip.
            command = (shell_identity_guard(plan['recovery_boot_id']) + remote_payload_guard(prepared) + 'home=' + home + ' PATH=' + stage +
                       '/bootstrap-bin:$PATH ' + stage + '/busybox ash -x ' + stage +
                       '/update-binary 3 1 ' + stage + '/Permissiver_v5.zip')
            actual_command = base + ['shell', command]
            marker = None
            result.update(partition='boot', installer_reads_boot_for_patching=True,
                          installed_boot_modification_requested=True, ZIP=args.permissiver_zip.as_posix(),
                          ZIP_sha256=plan['pinned_ZIP_sha256'], installer_home=home,
                          installer_may_mask_write_failure=True)
        attempt = {'time': stamp(), 'serial': SERIAL, 'model': MODEL, 'operation': args.operation,
                   'write_attempted': True, 'argv': actual_command, 'plan': plan,
                   'gate_before_preparation_sha256': first_sha,
                   'gate_immediately_before_write_sha256': second_sha,
                   'readback_verification': False, 'rebooted': False, 'temporary_payloads': prepared}
        attempt_path = operation / 'write-attempt.json'
        require(not attempt_path.exists(), 'Never replay a partition or ZIP write attempt')
        save(attempt_path, attempt)
        result['write_attempted'] = True
        result['status'] = 'WRITE_ATTEMPTED_RESULT_PENDING'
        save(operation / 'result.json', result)
        output = run('write', actual_command, timeout=1800)
        if marker is not None:
            require(marker.encode() in output, 'Partition write completion marker missing')
        result.update(status=PASS[args.operation], exit=0, attempt_sha256=sha(attempt_path),
                      stdout_sha256=sha(operation / 'write.stdout'), stderr_sha256=sha(operation / 'write.stderr'))
        save(operation / 'result.json', result)
        # Host originals and any converted raw image remain for diagnostics.
        # Clean only this verified /tmp bootstrap directory after a zero exit.
        cleanup = 'rm -f ' + ' '.join(shlex.quote(stage + '/' + name) for name, _ in payloads)
        if args.operation == 'permissiver':
            cleanup += '\nrm -f ' + stage + '/bootstrap-bin/unzip\nrmdir ' + stage + '/bootstrap-bin'
        cleanup += '\nrmdir ' + stage
        try:
            run('cleanup-temporary-stage', base + ['shell', cleanup], timeout=120)
        except Exception as error:
            # A cleanup failure cannot turn an observed zero-exit write into an
            # uncertain write, nor justify replaying it. Preserve the stage.
            result['temporary_cleanup_error'] = str(error)

    except BaseException as error:
        result['errors'].append(str(error))
        if result['write_attempted']:
            result['status'] = 'WRITE_ATTEMPT_UNCERTAIN_OR_FAILED_DO_NOT_REPEAT'
        save(operation / 'result.json', result)
        print(result['status'], str(error), file=sys.stderr)
        return 1
    result['completed'] = stamp()
    save(operation / 'result.json', result)
    print(result['status'], operation / 'result.json')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
