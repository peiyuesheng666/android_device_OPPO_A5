#!/usr/bin/env python3
"""Produce a paired C17 boot/vendor set from one completed PBAM00 build."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import struct


def sha(path):
    h = hashlib.sha256()
    with path.open('rb') as f:
        for block in iter(lambda: f.read(1024 * 1024), b''):
            h.update(block)
    return h.hexdigest()


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--android-root', type=Path, required=True)
    p.add_argument('--out-dir', default='out')
    p.add_argument('--c17-system', type=Path, required=True)
    p.add_argument('--c17-template-boot', type=Path, required=True)
    p.add_argument('--output', type=Path, required=True)
    a = p.parse_args()
    product = a.android_root / a.out_dir / 'target/product/PBAM00'
    host = a.android_root / a.out_dir / 'host/linux-x86/bin'
    target = product / 'obj/PACKAGING/target_files_intermediates/custom_PBAM00-target_files'
    tools = Path(__file__).resolve().parent
    assert (product / 'custom_PBAM00-ota.zip').is_file(), 'Finish complete build first'
    # C17 uses its original ramdisk, with this completed build's full kernel.
    # Pixel OTA whole-boot equality is checked by package-rom.sh separately.
    compiled_kernel = (product / 'kernel').read_bytes()
    for path in (target / 'IMAGES/boot.img', product / 'boot.img'):
        boot = path.read_bytes()
        assert boot[:8] == b'ANDROID!'
        size = struct.unpack_from('<I', boot, 8)[0]
        page = struct.unpack_from('<I', boot, 36)[0]
        assert boot[page:page+size] == compiled_kernel, path
    a.output.mkdir(parents=True, exist_ok=False)
    env = os.environ.copy()
    env['PATH'] = str(host) + os.pathsep + env.get('PATH', '')
    commands = []
    def run(name, command):
        result = subprocess.run([str(x) for x in command], env=env, capture_output=True)
        (a.output / (name + '.log')).write_bytes(result.stdout + result.stderr)
        commands.append({'name': name, 'exit': result.returncode, 'argv': [str(x) for x in command]})
        (a.output / 'commands.json').write_text(json.dumps(commands, indent=2) + '\n')
        if result.returncode:
            raise RuntimeError(name + ': ' + (result.stdout + result.stderr).decode(errors='replace')[-3500:])
    # Native filesystem staging preserves all RFS/toolbox/module symlinks.
    with tempfile.TemporaryDirectory(prefix='pbam00-c17-') as task_tmp:
        native = Path(task_tmp)
        stage = native / 'stage'
        run('prepare-vendor', ['python3', '-B', tools / 'prepare-c17-vendor.py',
            '--product', product, '--c17-system', a.c17_system,
            '--secilc', host / 'secilc', '--output', stage])
        shutil.copyfile(stage / 'report.json', a.output / 'vendor-policy.json')
        vendor = stage / 'vendor'
        fsconfig = native / 'vendor_fs_config.txt'
        text = (target / 'META/vendor_filesystem_config.txt').read_text()
        paths = {line.split()[0] for line in text.splitlines() if line.strip()}
        for path in sorted(vendor.rglob('*')):
            relative = 'vendor/' + str(path.relative_to(vendor))
            if relative in paths:
                continue
            mode = '755' if path.is_dir() or relative.startswith('vendor/bin/') else '644'
            if path.is_symlink():
                mode = '777'
            text += f'{relative} 0 0 {mode} capabilities=0x0\n'
        fsconfig.write_text(text)
        shutil.copyfile(fsconfig, a.output / 'vendor_fs_config.txt')
        contexts = native / 'vendor_file_contexts.bin'
        combined_contexts = native / 'combined_file_contexts'
        context_sources = [a.c17_system / 'system/etc/selinux/plat_file_contexts',
                           a.c17_system / 'system_ext/etc/selinux/system_ext_file_contexts',
                           a.c17_system / 'product/etc/selinux/product_file_contexts',
                           vendor / 'etc/selinux/vendor_file_contexts']
        assert context_sources[0].is_file()
        combined_contexts.write_text('\n'.join(path.read_text() for path in context_sources if path.is_file()) + '\n')
        run('compile-contexts', [host / 'sefcontext_compile', '-o', contexts,
                                 combined_contexts])
        # Build and inspect on the SSD's native filesystem; copy once to the
        # deliverable directory after success, avoiding random HDD/DrvFS I/O.
        image = native / 'vendor-c17-1476395008.raw.img'
        run('build-vendor-image', [host / 'mkuserimg_mke2fs', '-T', '0',
            '-C', fsconfig, '-L', 'vendor', '--reserved_percent', '0', vendor, image,
            'ext4', 'vendor', '1476395008', contexts])
        assert image.stat().st_size == 1476395008
        run('vendor-fs-check', [host / 'e2fsck', '-fn', image])
        # Verify local image contents; never read the phone's written partitions.
        for index, relative in enumerate(('bin/sensors.qcom', 'lib/libsensor1.so',
                'lib64/libsensor1.so', 'bin/hw/vendor.oplus.hardware.charger-V12-service',
                'etc/selinux/vendor_sepolicy.cil', 'etc/selinux/precompiled_sepolicy',
                'etc/init/init.pbam00.sensors.rc')):
            extracted = native / ('extract-' + str(index))
            run('image-content-' + str(index), [host / 'debugfs', '-R',
                'dump /' + relative + ' ' + str(extracted), image])
            assert sha(extracted) == sha(vendor / relative), relative
        run('build-c17-boot', ['python3', '-B', tools / 'build-c17-compatible-boot.py',
            '--template', a.c17_template_boot, '--kernel', product / 'kernel',
            '--output', a.output / 'boot-c17-67108864.raw.img',
            '--report', a.output / 'boot-c17.json'])
        shutil.copyfile(image, a.output / image.name)
        assert sha(image) == sha(a.output / image.name)
        records = {name: {'bytes': (a.output / name).stat().st_size,
                         'sha256': sha(a.output / name)} for name in
                   ('vendor-c17-1476395008.raw.img', 'boot-c17-67108864.raw.img')}
        record = {'status': 'C17_COMPONENT_SET_LOCAL_PASSED', 'components': records,
                  'Pixel_kernel_sha256': sha(product / 'kernel'),
                  'Pixel_boot_sha256': sha(product / 'boot.img'),
                  'Pixel_vendor_sha256': sha(target / 'IMAGES/vendor.img'),
                  'source_product': str(product), 'phone_writes': False,
                  'runtime_verified': False, 'system_changed': False,
                  'vendor_format': 'ext4 matching the compiled A5 vendor and C17 fstab',
                  'scope': 'A5 C17 formal packaging variant; no manual output patching',
                  'limitations': ['Must verify this paired set on b658f72c/PBAM00 in C17 before PixelOS',
                                  'Hardware, root, persistent failure logs and auto rescue remain runtime requirements']}
        (a.output / 'component-set.json').write_text(json.dumps(record, indent=2) + '\n')
        print(json.dumps(record, indent=2))


if __name__ == '__main__':
    main()
