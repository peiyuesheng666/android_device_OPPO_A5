#!/usr/bin/env python3
"""Bind local C17 EROFS contracts/APEX bytes to a successful strict preflight.

Called by the existing system validator. Linux root, local read-only mount;
no device commands, source staging changes, image mutation or phone reads.
"""
import argparse
import datetime
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import shutil
import stat
import subprocess
import sys
import traceback

sys.dont_write_bytecode = True
PARTS = ('system', 'system_ext', 'product')
MATRICES = {'system/etc/vintf/compatibility_matrix.2.xml': 'configs/vintf/framework-compatibility-matrix.2.xml',
            'system/etc/vintf/compatibility_matrix.pbam00.xml': 'configs/vintf/framework-compatibility-matrix.xml'}


def require(value, message):
    if not value:
        raise ValueError(message)


def sha(path):
    value = hashlib.sha256()
    with path.open('rb') as stream:
        for data in iter(lambda: stream.read(8 * 1024 * 1024), b''):
            value.update(data)
    return value.hexdigest()


def inventory(root):
    """All gate-relevant files, rejecting unnoticed links and extra containers."""
    result = {}
    for part in PARTS:
        base = root / part
        require(base.is_dir() and not base.is_symlink(), 'Missing/linked C17 partition: ' + part)
        candidates = []
        for name in ('etc/vintf', 'etc/selinux', 'apex'):
            directory = base / name
            if not directory.exists():
                continue
            require(directory.is_dir() and not directory.is_symlink(), 'Linked contract directory: ' + str(directory))
            for path in directory.rglob('*'):
                require(not path.is_symlink(), 'Contract/APEX link needs explicit resolution: ' + str(path))
                if name == 'apex':
                    require(path.is_file() and path.parent == directory and path.suffix in ('.apex', '.capex'),
                            'Unsupported extra/flattened APEX layout: ' + str(path))
                if path.is_file() and (name != 'apex' or path.suffix in ('.apex', '.capex')):
                    candidates.append(path)
        candidates += [base / name for name in ('build.prop', 'etc/build.prop') if (base / name).exists()]
        for path in candidates:
            require(not path.is_symlink() and path.resolve().is_relative_to(base.resolve()),
                    'Contract escapes its partition: ' + str(path))
            result[path.relative_to(root).as_posix()] = {'bytes': path.stat().st_size, 'sha256': sha(path)}
    require(result and any(name.endswith('.apex') for name in result), 'Empty platform/APEX inventory')
    return dict(sorted(result.items()))


def bind_inventory(files, preflight, root):
    inputs = {}
    for source, record in preflight['inputs'].items():
        path = Path(source).resolve()
        if path.is_relative_to(root):
            inputs[path.relative_to(root).as_posix()] = record
    require(files == inputs, 'C17 contract/APEX set or bytes differ from strict preflight original inputs')
    require(set(MATRICES) <= set(files), 'Both A5 framework matrices must be in actual strict preflight')
    require('system/etc/selinux/plat_sepolicy.cil' in files, 'Platform policy missing')
    device = Path(__file__).resolve().parents[1]
    for destination, source in MATRICES.items():
        require(files[destination]['sha256'] == sha(device / source), 'A5 matrix differs from authoritative source: ' + destination)
    return inputs


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--image', type=Path, required=True)
    parser.add_argument('--c17-system', type=Path, required=True)
    parser.add_argument('--formal-boot', type=Path, required=True)
    parser.add_argument('--preflight-report', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    for field in ('image', 'c17_system', 'formal_boot', 'preflight_report', 'output'):
        setattr(args, field, getattr(args, field).resolve())
    require(not args.output.is_relative_to(args.c17_system.parent), 'Output must be outside kitchen')
    require(not args.output.is_relative_to(args.preflight_report.parent), 'Preserve strict gate evidence')
    require(not args.output.is_relative_to(Path(__file__).resolve().parent), 'Preserve A5 source')
    args.output.mkdir(parents=True, exist_ok=False)
    point = args.output / 'mounted-local-system'
    mounted = False
    result = {'time': datetime.datetime.now().astimezone().isoformat(),
              'status': 'C17_SYSTEM_IMAGE_CONTRACTS_FAILED_DO_NOT_FLASH',
              'partition': 'system', 'device': 'PBAM00', 'serial': 'b658f72c',
              'formal_boot': str(args.formal_boot), 'preflight_report': str(args.preflight_report),
              'phone_operations': False, 'image_mutations': False, 'runtime_verified': False,
              'errors': [], 'commands': [], 'mounted_paths_remaining': []}

    def run(name, command):
        item = {'name': name, 'argv': list(map(str, command))}
        result['commands'].append(item)
        process = subprocess.run(item['argv'], capture_output=True)
        for stream, data in (('stdout', process.stdout), ('stderr', process.stderr)):
            filename = name + '.' + stream
            (args.output / filename).write_bytes(data)
            item[stream] = filename
            item[stream + '_sha256'] = hashlib.sha256(data).hexdigest()
        item['exit'] = process.returncode
        require(process.returncode == 0, name + ' failed')

    try:
        require(sys.platform.startswith('linux') and os.geteuid() == 0, 'Linux root required for local read-only mount')
        require(shutil.disk_usage('/mnt/c').free >= 15 * 1024**3, 'C below 15GiB')
        before = args.image.stat()
        require(0 < before.st_size <= 10 * 1024**3 and before.st_size % 512 == 0, 'System image geometry invalid')
        with args.image.open('rb') as stream:
            require(stream.read(4096)[1024:1028] == bytes.fromhex('e2e1f5e0'), 'Expected raw EROFS system image')
        digest = sha(args.image)
        spec = importlib.util.spec_from_file_location('strict_c17_binding', Path(__file__).with_name('verify-c17-permissiver.py'))
        verifier = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(verifier)
        boot = verifier.parse_boot(args.formal_boot.read_bytes())
        result['strict_preflight'] = verifier.verify_preflight(args.preflight_report, args.formal_boot, {'formal': boot['summary']})
        preflight_bytes = args.preflight_report.read_bytes()
        require(hashlib.sha256(preflight_bytes).hexdigest() == result['strict_preflight']['sha256'],
                'Strict preflight report changed after revalidation')
        preflight = json.loads(preflight_bytes)
        expected = inventory(args.c17_system)
        bind_inventory(expected, preflight, args.c17_system)
        point.mkdir()
        run('mount-local-system-ro', ['mount', '-o', 'loop,ro', args.image, point])
        mounted = True
        actual = inventory(point)
        require(actual == expected, 'EROFS image contracts/APEX differ: missing/extra/changed files')
        metadata = {}
        for name in MATRICES:
            path = point / name
            st = path.stat()
            context = os.getxattr(path, 'security.selinux').rstrip(b'\0').decode()
            require((st.st_uid, st.st_gid, stat.S_IMODE(st.st_mode), context) ==
                    (0, 0, 0o644, 'u:object_r:system_file:s0'), 'Incorrect image matrix mode/owner/SELinux label: ' + name)
            metadata[name] = {'uid': st.st_uid, 'gid': st.st_gid, 'mode': oct(stat.S_IMODE(st.st_mode)), 'context': context}
        run('umount-local-system', ['umount', point])
        mounted = False
        require(inventory(args.c17_system) == expected, 'C17 source inputs changed during image verification')
        require(args.preflight_report.read_bytes() == preflight_bytes, 'Strict preflight report changed')
        require(sha(args.image) == digest, 'System image changed during verification')
        after = args.image.stat()
        require((before.st_size, before.st_mtime_ns) == (after.st_size, after.st_mtime_ns), 'System image stat changed')
        manifest = {'c17_system': str(args.c17_system), 'files': actual, 'matrix_metadata': metadata}
        manifest_path = args.output / 'contract-manifest.json'
        manifest_path.write_text(json.dumps(manifest, sort_keys=True, indent=2) + '\n')
        snapshot = args.output / 'strict-preflight.snapshot.json'
        snapshot.write_bytes(preflight_bytes)
        result.update(status='C17_SYSTEM_IMAGE_CONTRACTS_PASSED', image=str(args.image),
                      image_bytes=before.st_size, image_sha256=digest, file_count=len(actual),
                      contract_manifest_sha256=sha(manifest_path),
                      preflight_report_sha256=sha(snapshot))
    except BaseException as error:
        result['errors'].append(str(error))
        (args.output / 'exception.txt').write_text(traceback.format_exc())
    finally:
        mounted = mounted or point.is_mount()
        if mounted:
            try:
                run('cleanup-umount-local-system', ['umount', point])
                mounted = False
            except BaseException as error:
                result['errors'].append('Cleanup unmount failed: ' + str(error))
        if mounted:
            result['mounted_paths_remaining'] = [str(point)]
        if result['errors']:
            result['status'] = 'C17_SYSTEM_IMAGE_CONTRACTS_FAILED_DO_NOT_FLASH'
        (args.output / 'report.json').write_text(json.dumps(result, indent=2) + '\n')
    print(result['status'], args.output / 'report.json')
    return 1 if result['errors'] else 0


if __name__ == '__main__':
    raise SystemExit(main())
