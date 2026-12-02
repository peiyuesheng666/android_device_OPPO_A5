#!/usr/bin/env python3
"""Verify and export the unchanged formal PBAM00 boot/vendor for both systems."""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path
import struct
import subprocess
import tempfile
import zipfile


def sha(path):
    digest = hashlib.sha256()
    with path.open('rb') as stream:
        for block in iter(lambda: stream.read(8 * 1024 * 1024), b''):
            digest.update(block)
    return digest.hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--android-root', type=Path, required=True)
    parser.add_argument('--out-dir', default='out')
    origin = parser.add_mutually_exclusive_group(required=True)
    origin.add_argument('--ota', type=Path)
    origin.add_argument('--formal-run', type=Path,
                        help='Completed full build; export exact partitions before OTA packaging')
    parser.add_argument('--c17-system', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    args.android_root = args.android_root.resolve()
    product = args.android_root / args.out_dir / 'target/product/PBAM00'
    target = product / 'obj/PACKAGING/target_files_intermediates/custom_PBAM00-target_files'
    host = args.android_root / args.out_dir / 'host/linux-x86/bin'
    assert product.name == 'PBAM00'
    formal_build = None
    if args.formal_run is not None:
        spec = importlib.util.spec_from_file_location('pbam00_formal_build',
                    Path(__file__).with_name('formal-build-evidence.py'))
        helper = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(helper)
        formal_build = helper.verify(args.formal_run, args.android_root, args.out_dir)
    args.output.mkdir(parents=True, exist_ok=False)
    # The native full OTA rule builds vendor in canonical target-files rather
    # than necessarily installing a second product-root image. Never create a
    # copy to satisfy a provenance assumption or rebuild a C17-only variant.
    sources = {'boot.img': product / 'boot.img', 'vendor.img': target / 'IMAGES/vendor.img'}
    components = {}
    for name, path in sources.items():
        assert path.is_file() and path.stat().st_size > 0, path
        digest = sha(path)
        assert digest == sha(target / 'IMAGES' / name), 'Target-files differs: ' + name
        installed = product / name
        counterpart = {'path': str(installed), 'present': installed.exists()}
        if installed.exists():
            counterpart.update(bytes=installed.stat().st_size, sha256=sha(installed))
            assert path.stat().st_size == counterpart['bytes'] and digest == counterpart['sha256'], 'Installed product copy differs: ' + name
        components[name] = {'source': str(path), 'bytes': path.stat().st_size,
                            'sha256': digest, 'target_files_sha256': digest,
                            'source_kind': 'target_files' if name == 'vendor.img' else 'product_matches_target_files',
                            'product_counterpart': counterpart}
    if args.ota is not None:
        with zipfile.ZipFile(args.ota) as ota:
            assert hashlib.sha256(ota.read('boot.img')).hexdigest() == components['boot.img']['sha256']

    # The exact vendor policy must pass both the formal build and the actual
    # C17 platform. Compile only a diagnostic policy; never rewrite the image.
    vendor = product / 'vendor/etc/selinux'
    # Verify the checked policy is in the exported image, not merely a newer
    # product staging directory beside an old image. Work only on local files.
    with sources['vendor.img'].open('rb') as stream:
        sparse = struct.unpack('<I', stream.read(4))[0] == 0xed26ff3a
    image_policy = {}
    with tempfile.TemporaryDirectory(prefix='pbam00-shared-policy-') as temporary:
        scratch = Path(temporary)
        image = sources['vendor.img']
        if sparse:
            image = scratch / 'vendor.raw.img'
            subprocess.run([str(host / 'simg2img'), str(sources['vendor.img']), str(image)], check=True)
        for name in ('vendor_sepolicy.cil', 'plat_pub_versioned.cil',
                     'plat_sepolicy_vers.txt', 'genfs_labels_version.txt'):
            extracted = scratch / name
            result = subprocess.run([str(host / 'debugfs'), '-R',
                'dump /etc/selinux/' + name + ' ' + str(extracted), str(image)], capture_output=True)
            (args.output / ('image-' + name + '.log')).write_bytes(result.stdout + result.stderr)
            assert result.returncode == 0 and extracted.is_file(), name
            assert extracted.read_bytes() == (vendor / name).read_bytes(), 'Image policy differs: ' + name
            image_policy[name] = sha(extracted)
    version = (vendor / 'plat_sepolicy_vers.txt').read_text().strip()
    genfs = (vendor / 'genfs_labels_version.txt').read_text().strip()
    platform = args.c17_system
    inputs = [platform / 'system/etc/selinux/plat_sepolicy.cil',
              platform / f'system/etc/selinux/mapping/{version}.cil',
              platform / 'system_ext/etc/selinux/system_ext_sepolicy.cil',
              platform / f'system_ext/etc/selinux/mapping/{version}.cil',
              platform / 'product/etc/selinux/product_sepolicy.cil',
              platform / f'product/etc/selinux/mapping/{version}.cil',
              vendor / 'plat_pub_versioned.cil', vendor / 'vendor_sepolicy.cil',
              platform / f'system/etc/selinux/plat_sepolicy_genfs_{genfs}.cil']
    before = {str(path): sha(path) for path in inputs}
    command = [str(host / 'secilc'), '-m', '-M', 'true', '-G', '-c', '31']
    command += [str(path) for path in inputs]
    command += ['-o', str(args.output / 'c17-policy-check.bin'),
                '-f', str(args.output / 'c17-policy-check.contexts')]
    result = subprocess.run(command, capture_output=True)
    (args.output / 'c17-policy.log').write_bytes(result.stdout + result.stderr)
    policy = {'argv': command, 'exit': result.returncode,
              'neverallow_checks_enabled': True, 'inputs_sha256': before,
              'image_policy_sha256': image_policy,
              'inputs_unchanged': before == {str(path): sha(path) for path in inputs}}
    (args.output / 'c17-policy.json').write_text(json.dumps(policy, indent=2) + '\n')
    assert result.returncode == 0, (result.stdout + result.stderr).decode(errors='replace')[-5000:]
    assert policy['inputs_unchanged']

    with sources['vendor.img'].open('rb') as stream:
        header = stream.read(28)
    sparse = struct.unpack_from('<I', header)[0] == 0xed26ff3a
    vendor_bytes = (struct.unpack_from('<I', header, 12)[0] *
                    struct.unpack_from('<I', header, 16)[0]) if sparse else sources['vendor.img'].stat().st_size
    assert vendor_bytes <= 1476395008
    boot = sources['boot.img'].read_bytes()
    assert boot[:8] == b'ANDROID!' and len(boot) <= 67108864
    kernel_size = struct.unpack_from('<I', boot, 8)[0]
    page = struct.unpack_from('<I', boot, 36)[0]
    assert boot[page:page + kernel_size] == (product / 'kernel').read_bytes()
    components['vendor.img'].update(format='android_sparse' if sparse else 'raw',
                                    expanded_bytes=vendor_bytes)
    record = {'status': 'FORMAL_SHARED_COMPONENTS_LOCAL_CHECKS_PASSED',
              'device': 'PBAM00', 'serial': 'b658f72c', 'components': components,
              'same_boot_and_vendor_for_PixelOS_and_C17': True,
              'ota': str(args.ota) if args.ota is not None else None,
              'C17_policy_exit': result.returncode,
              'image_mutations': False, 'phone_writes': False,
              'runtime_verified': False, 'Permissiver_applied': False,
              'limits': ['C17 boot preflight required before every boot write',
                         'C17 and PixelOS require separate real-device acceptance',
                         'Permissiver deployment state must be recorded separately']}
    if formal_build is not None:
        # Recheck the finished run and exact images after the C17 policy check.
        assert helper.verify(args.formal_run, args.android_root, args.out_dir) == formal_build
        record['formal_build'] = formal_build
    archive = args.output / 'PBAM00-shared-boot-vendor.zip'
    with zipfile.ZipFile(archive, 'x', compression=zipfile.ZIP_STORED, allowZip64=True) as output:
        for name, path in sources.items():
            output.write(path, name)
        output.writestr('component-set.json', json.dumps(record, indent=2) + '\n')
    with zipfile.ZipFile(archive) as output:
        for name in sources:
            digest = hashlib.sha256()
            with output.open(name) as stream:
                for block in iter(lambda: stream.read(8 * 1024 * 1024), b''):
                    digest.update(block)
            assert digest.hexdigest() == components[name]['sha256'], name
    record['partition_archive'] = {'path': str(archive), 'bytes': archive.stat().st_size,
                                    'sha256': sha(archive)}
    (args.output / 'component-set.json').write_text(json.dumps(record, indent=2) + '\n')
    print('A5_SHARED_PARTITIONS=' + str(archive))


if __name__ == '__main__':
    main()
