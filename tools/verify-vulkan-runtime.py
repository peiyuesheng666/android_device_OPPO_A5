#!/usr/bin/env python3
"""Validate A5 Vulkan blobs against the runtime libraries in the system image."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess


def required_file(path: Path) -> Path:
    if not path.is_file():
        raise SystemExit(f'Required runtime-check input is missing: {path}')
    return path


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('rom_root', type=Path)
    parser.add_argument('--out-dir', type=Path, default=Path('out'))
    parser.add_argument('--report', type=Path)
    args = parser.parse_args()

    root = args.rom_root.resolve()
    out = args.out_dir if args.out_dir.is_absolute() else root / args.out_dir
    out = out.resolve()
    product = out / 'target/product/PBAM00'
    intermediates = out / 'soong/.intermediates'
    check_elf = required_file(out / 'host/linux-x86/bin/check_elf_file')
    llvm_readobj = required_file(
        root / 'prebuilts/clang/host/linux-x86/clang-r596125/bin/llvm-readobj')

    # Each entry is the original DT_NEEDED provider used by the failing Soong
    # rule. Only libc for 32-bit uses the full platform variant: the vendor
    # stub intentionally leaves compiler ABI helpers unresolved.
    providers = {
        'libc++': ('prebuilts/clang/host/linux-x86/libc++', ''),
        'libcutils': ('system/core/libcutils', 'libcutils'),
        'libdl': ('bionic/libdl', 'libdl'),
        'libhardware': ('hardware/libhardware', 'libhardware'),
        'liblog': ('system/logging/liblog', 'liblog'),
        'libm': ('bionic/libm', 'libm'),
        'libz': ('external/zlib/libz', ''),
    }
    report = {'device': 'PBAM00', 'checks': []}
    for bits, arch in ((32, 'arm'), (64, 'arm64')):
        variant = f'android_vendor_{arch}_armv8-a_cortex-a53_shared'
        shared = []
        libc_variant = ('android_arm_armv8-a_cortex-a53_shared'
                        if bits == 32 else variant)
        libc = required_file(intermediates / 'bionic/libc/libc' /
                             libc_variant / 'libc.so')
        shared.append(libc)
        for soname, (source, module) in providers.items():
            shared.append(required_file(intermediates / source / module /
                                        variant / f'{soname}.so'))
        libdir = 'lib' if bits == 32 else 'lib64'
        blob = required_file(root / f'vendor/oppo/PBAM00/proprietary/{libdir}/hw/vulkan.msm8953.so')
        runtime_nativewindow = required_file(
            product / f'system/{libdir}/libnativewindow.so')
        shared.append(runtime_nativewindow)
        gpu_module = 'pbam00_lib_lib'
        if bits == 64:
            gpu_module = 'pbam00_lib64_lib'
        for soname, module_suffix in (
                ('libadreno_utils.so', 'adreno_utils'),
                ('libgsl.so', 'gsl'), ('libllvm-qgl.so', 'llvm_qgl')):
            module = gpu_module + module_suffix + '_so'
            shared.append(required_file(intermediates /
                                        'vendor/oppo/PBAM00' / module /
                                        variant / soname))

        command = [str(check_elf), '--skip-unknown-elf-machine',
                   '--soname', 'vulkan.msm8953.so']
        for library in shared:
            command.extend(('--shared-lib', str(library)))
        command.extend(('--llvm-readobj', str(llvm_readobj), str(blob)))
        result = subprocess.run(command, cwd=root, text=True,
                                stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT)
        check = {
            'bits': bits,
            'blob': str(blob.relative_to(root)),
            'blob_sha256': hashlib.sha256(blob.read_bytes()).hexdigest(),
            'runtime_libnativewindow': str(runtime_nativewindow.relative_to(root)),
            'runtime_libnativewindow_sha256': hashlib.sha256(
                runtime_nativewindow.read_bytes()).hexdigest(),
            'exit_code': result.returncode,
            'output': result.stdout,
        }
        report['checks'].append(check)
        print(f'{bits}-bit Vulkan runtime ABI check: exit {result.returncode}')
        if result.stdout:
            print(result.stdout, end='')
        if result.returncode:
            if args.report:
                args.report.parent.mkdir(parents=True, exist_ok=True)
                args.report.write_text(json.dumps(report, indent=2) + '\n',
                                       encoding='utf-8')
            raise SystemExit(result.returncode)

    report['result'] = 'passed'
    if args.report:
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps(report, indent=2) + '\n',
                               encoding='utf-8')
    print('Both A5 Vulkan blobs resolve against the packaged system providers.')


if __name__ == '__main__':
    main()
