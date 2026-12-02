#!/usr/bin/env python3
"""Stage the completed PBAM00 vendor with its explicit C17 policy and services."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess
import os


def expressions(text):
    text = re.sub(r';[^\n]*', '', text)
    depth, start = 0, None
    for index, char in enumerate(text):
        if char == '(':
            if depth == 0:
                start = index
            depth += 1
        elif char == ')':
            depth -= 1
            if depth < 0:
                raise ValueError('Unbalanced CIL')
            if depth == 0:
                yield text[start:index + 1]
    if depth:
        raise ValueError('Incomplete CIL')


def digest(path):
    h = hashlib.sha256()
    with path.open('rb') as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b''):
            h.update(chunk)
    return h.hexdigest()


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--product', type=Path, required=True)
    p.add_argument('--c17-system', type=Path, required=True,
                   help='Actual C17 system staging containing system, system_ext and product')
    p.add_argument('--secilc', type=Path, required=True)
    p.add_argument('--output', type=Path, required=True)
    a = p.parse_args()
    assert a.product.name == 'PBAM00', a.product
    if a.output.exists():
        raise ValueError('Refusing to overwrite an existing C17 vendor stage')
    device = Path(__file__).resolve().parents[1]
    profile = device / 'src/opluscompat'
    base = a.product / 'vendor'
    manifest = json.loads((profile / 'prebuilt/manifest.json').read_text(encoding='utf-8-sig'))
    for row in manifest:
        source = profile / 'prebuilt' / row['path']
        assert digest(source) == row['sha256'] and source.stat().st_size == row['bytes'], source
    a.output.mkdir(parents=True)
    vendor = a.output / 'vendor'
    shutil.copytree(base, vendor, symlinks=True)
    # C17 mounts its EROFS system as / and has no /persist mount point.
    # Preserve the blob's dirname==realpath check using a same-length,
    # canonical bind target beneath the existing writable /mnt tmpfs.
    sensor_paths = []
    for relative in ('bin/sensors.qcom', 'lib/libsensor1.so', 'lib64/libsensor1.so'):
        path = vendor / relative
        blob = path.read_bytes()
        old, new = b'/persist/sensors', b'/mnt/sns/sensors'
        assert len(old) == len(new) and blob.count(old) == 2, relative
        replaced = blob.replace(old, new)
        assert len(replaced) == len(blob) and old not in replaced
        before = digest(path)
        path.write_bytes(replaced)
        sensor_paths.append({'file': relative, 'before_sha256': before,
                             'after_sha256': digest(path), 'path_literals_replaced': 2,
                             'canonical_validation_unchanged': True})
    sensor_rc = vendor / 'etc/init/init.pbam00.sensors.rc'
    text = sensor_rc.read_text()
    old_mount = '    mount none /mnt/vendor/persist /persist bind'
    assert text.count(old_mount) == 1
    sensor_rc.write_text(text.replace(old_mount,
        '    mkdir /mnt/sns 0755 root root\n'
        '    restorecon /mnt/sns\n'
        '    mount none /mnt/vendor/persist /mnt/sns bind'))
    rfs_links = []
    for path in (vendor / 'rfs').rglob('*'):
        if path.is_symlink():
            old = os.readlink(path)
            if old.startswith('/persist/'):
                new = '/mnt/vendor/persist/' + old[len('/persist/'):]
                path.unlink()
                path.symlink_to(new)
                rfs_links.append({'file': str(path.relative_to(vendor)), 'before': old, 'after': new})
    for row in manifest:
        target = vendor / row['path']
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(profile / 'prebuilt' / row['path'], target)
        target.chmod(0o755 if row['path'].startswith('bin/') else 0o644)

    policy_dir = vendor / 'etc/selinux'
    original = (policy_dir / 'vendor_sepolicy.cil').read_text()
    assert '(type hal_imsrtp)' in original and not re.search(r'\ba5_hal_imsrtp\b', original)
    adapted, renames = re.subn(r'\bhal_imsrtp\b', 'a5_hal_imsrtp', original)
    normalize = lambda s: ' '.join(s.split())
    rejected = {normalize(s) for s in json.loads((profile / 'c17-rejected-debug-grants.json').read_text(encoding='utf-8-sig'))}
    removed, kept = [], []
    for statement in expressions(adapted):
        if normalize(statement) in rejected:
            assert statement.startswith('(allow ')
            removed.append(normalize(statement))
        else:
            kept.append(statement)
    assert removed, 'Expected platform-incompatible inherited debug grants were absent'
    existing = {normalize(s) for s in kept}
    extra = list(expressions((profile / 'a5_oplus_compat.cil').read_text()))
    appended = []
    for statement in extra:
        if normalize(statement) not in existing:
            kept.append(statement)
            appended.append(normalize(statement))
            existing.add(normalize(statement))
    vendor_cil = policy_dir / 'vendor_sepolicy.cil'
    vendor_cil.write_text('\n'.join(kept) + '\n')

    rc = vendor / 'etc/init/init.pbam00.opluscompat.rc'
    # Preserve the existing disabled project V1 service and its own closure.
    rc.write_text((profile / 'init.pbam00.opluscompat.rc').read_text())
    hw = vendor / 'etc/init/hw/init.qcom.rc'
    entry = 'import /vendor/etc/init/init.pbam00.opluscompat.rc'
    if entry not in hw.read_text().splitlines():
        hw.write_text(entry + '\n' + hw.read_text())
    vintf = vendor / 'etc/vintf/manifest/a5_oplus_compat.xml'
    vintf.parent.mkdir(parents=True, exist_ok=True)
    declaration = (profile / 'manifest.xml').read_text()
    declaration = declaration.replace('<name>vendor.oplus.hardware.charger</name>\n        <version>1</version>',
                                      '<name>vendor.oplus.hardware.charger</name>\n        <version>12</version>')
    assert '<version>12</version>' in declaration
    vintf.write_text(declaration)
    context_lines = {
        'vendor_file_contexts': [r'/vendor/bin/hw/vendor\.oplus\.hardware\.charger-V12-service u:object_r:a5_oplus_compat_exec:s0',
                                 r'/vendor/bin/hw/vendor\.oplus\.hardware\.(charger@1\.0-service|stability\.oplus_project-V1-service) u:object_r:a5_oplus_compat_exec:s0',
                                 '/mnt/sns -d u:object_r:persist_file:s0',
                                 '/mnt/sns/sensors(/.*)? u:object_r:sensors_persist_file:s0'],
        'vendor_service_contexts': ['vendor.oplus.hardware.charger.ICharger/default u:object_r:a5_oplus_charger_service:s0',
                                    'vendor.oplus.hardware.stability.oplus_project.IOplusProject/default u:object_r:a5_oplus_project_service:s0'],
    }
    for filename, lines in context_lines.items():
        path = policy_dir / filename
        text = path.read_text()
        for line in lines:
            if line not in text.splitlines():
                text += '\n' + line + '\n'
        path.write_text(text)
    version = (policy_dir / 'plat_sepolicy_vers.txt').read_text().strip()
    genfs = (policy_dir / 'genfs_labels_version.txt').read_text().strip()
    platform = a.c17_system
    inputs = [platform / 'system/etc/selinux/plat_sepolicy.cil',
              platform / f'system/etc/selinux/mapping/{version}.cil',
              platform / 'system_ext/etc/selinux/system_ext_sepolicy.cil',
              platform / f'system_ext/etc/selinux/mapping/{version}.cil',
              platform / 'product/etc/selinux/product_sepolicy.cil',
              platform / f'product/etc/selinux/mapping/{version}.cil',
              policy_dir / 'plat_pub_versioned.cil', vendor_cil,
              platform / f'system/etc/selinux/plat_sepolicy_genfs_{genfs}.cil']
    assert all(path.is_file() for path in inputs), inputs
    command = [str(a.secilc), '-m', '-M', 'true', '-G', '-v', '-c', '31']
    command += [str(path) for path in inputs]
    command += ['-o', str(policy_dir / 'precompiled_sepolicy'), '-f', str(a.output / 'compiled_file_contexts')]
    assert '-N' not in command
    result = subprocess.run(command, capture_output=True)
    (a.output / 'policy-compile.log').write_bytes(result.stdout + result.stderr)
    if result.returncode == 0:
        for partition, name in [('system', 'plat'), ('system_ext', 'system_ext'), ('product', 'product')]:
            source = platform / partition / 'etc/selinux' / (name + '_sepolicy_and_mapping.sha256')
            destination = policy_dir / ('precompiled_sepolicy.' + name + '_sepolicy_and_mapping.sha256')
            assert source.is_file(), source
            shutil.copyfile(source, destination)
    report = {'status': 'C17_VENDOR_STAGE_POLICY_PASSED' if result.returncode == 0 else 'C17_VENDOR_STAGE_POLICY_FAILED',
              'policy_exit': result.returncode, 'policy_command': command,
              'neverallow_checks_enabled': True, 'private_type_renames': renames,
              'removed_inherited_debug_grants': removed, 'appended_C17_policy': appended,
              'product_vendor': str(base), 'C17_vendor_stage': str(vendor),
              'Pixel_vendor_changed': False, 'system_changed': False,
              'phone_writes': False, 'runtime_verified': False,
              'prebuilt_inputs': manifest,
              'C17_sensor_path_adaptation': sensor_paths,
              'C17_RFS_persist_links': rfs_links,
              'limitations': ['C17-specific policy is not the Pixel vendor policy',
                              'Image generation and same-round C17 boot pairing still required',
                              'Sensor canonical path, auto rescue, and hardware need runtime verification']}
    (a.output / 'report.json').write_text(json.dumps(report, indent=2) + '\n')
    print(report['status'])
    if result.returncode:
        print((result.stdout + result.stderr).decode(errors='replace')[:5000])
    raise SystemExit(result.returncode)


if __name__ == '__main__':
    main()
