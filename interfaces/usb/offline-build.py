#!/usr/bin/env python3
"""Build the unwired A5 USB HAL in isolation using the existing PBAM00 toolchain.

Only --out is written. Soong/Ninja are queried for existing command lines;
neither the Android sources nor their product outputs are changed.
"""
import argparse
import hashlib
import json
from pathlib import Path
import shlex
import subprocess


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--android', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    android, out = args.android.resolve(), args.out.resolve()
    source = Path(__file__).resolve().parent
    if out == android or out == source or android in out.parents:
        raise SystemExit('--out must be outside the Android checkout and source directory')
    out.mkdir(parents=True, exist_ok=True)
    results = []

    def run(name, argv):
        argv = [str(x) for x in argv]
        process = subprocess.run(argv, cwd=android, text=True, capture_output=True)
        (out / (name + '.log')).write_text(process.stdout + process.stderr)
        results.append(dict(name=name, argv=argv, exit=process.returncode))
        (out / 'steps.json').write_text(json.dumps(results, indent=2))
        print(name, process.returncode, flush=True)
        if process.returncode:
            raise SystemExit(process.stderr[-8000:])
        return process.stdout

    ninja = android / 'prebuilts/build-tools/linux-x86/bin/ninja'
    intermediates = 'out-pbam00-preflight/soong/.intermediates/'
    variant = 'android_vendor_arm64_armv8-a_cortex-a53'
    memtrack = intermediates + 'device/oppo/PBAM00/interfaces/memtrack/android.hardware.memtrack-service.pbam00/' + variant
    legacy = intermediates + 'device/oppo/PBAM00/src/compat/libpbam00_legacyhidl/' + variant + '_shared'

    def command(name, target):
        text = run(name, [ninja, '-f', 'out-pbam00-preflight/combined-custom_PBAM00.ninja',
                          '-t', 'commands', target])
        return shlex.split(text.splitlines()[-1])

    reference = command('reference-compile', memtrack + '/obj/device/oppo/PBAM00/interfaces/memtrack/service.o')
    hidl_reference = command('reference-hidl', legacy + '/obj/device/oppo/PBAM00/src/compat/legacy_hidl.o')
    link = command('reference-link', memtrack + '/unstripped/android.hardware.memtrack-service.pbam00')
    flags, index = [], 1  # skip Ninja's PWD= prefix
    while index < len(reference):
        item = reference[index]
        if item in ('-o', '-MF'):
            index += 2
            continue
        if item != '-MD' and not item.endswith('/memtrack/service.cpp'):
            flags.append(item)
        index += 1
    for flag in hidl_reference:
        if flag.startswith('-I') and flag not in flags:
            flags.append(flag)
    for directory in ('system/libhidl/base/include', 'system/libhidl/transport/include',
                      'system/libhwbinder/include', 'system/libfmq/include', 'system/libfmq/base',
                      'system/core/libcutils/include', 'system/core/libutils/include',
                      'system/core/libutils/binder/include', 'system/libbase/include'):
        flags.append('-I' + directory)
    generated = out / 'generated'
    generated.mkdir(exist_ok=True)
    flags += ['-I' + str(generated), '-I' + str(source), '-Wall', '-Wextra', '-Werror']
    (out / 'compile-flags.json').write_text(json.dumps(flags, indent=2))
    hidl_gen = android / 'out-pbam00-preflight/host/linux-x86/bin/hidl-gen'
    for version in ('1.0', '1.1', '1.2'):
        for language in ('c++-headers', 'c++-sources'):
            run('generate-' + version + '-' + language, [
                hidl_gen, '-o', generated, '-L' + language,
                '-randroid.hardware:hardware/interfaces', '-randroid.hidl:system/libhidl/transport',
                'android.hardware.usb@' + version])
    objects = []
    for filename in ('PortState.cpp', 'Usb.cpp', 'service.cpp'):
        obj = out / (filename + '.o')
        run('compile-' + filename, flags + ['-o', obj, source / filename])
        objects.append(obj)
    for filename in sorted(generated.rglob('*.cpp')):
        obj = out / ('api-' + filename.parent.name + '-' + filename.stem + '.o')
        run('compile-' + obj.stem, flags + ['-fPIC', '-o', obj, filename])

    # Reuse real ROM CRT/libc++/bionic link inputs, replacing the example service
    # objects and dependencies with the actual USB interface implementation.
    opts = link[link.index('-o') + 2:]
    shared_opts = ['-shared' if item == '-pie' else item for item in opts
                   if not item.startswith('-Wl,-dynamic-linker,')]
    response = next(item[1:] for item in link if item.startswith('@'))
    libraries = [item for item in shlex.split((android / response).read_text())
                 if not item.endswith('service.o') and not any(part in item for part in
                    ('libbinder_ndk/', 'hardware/libhardware/', 'hardware/interfaces/memtrack/'))]
    for name, directory in (('libhidlbase', 'system/libhidl'),
                            ('libutils', 'system/core/libutils'),
                            ('libcutils', 'system/core/libcutils'), ('liblog', 'system/logging/liblog')):
        libraries.append(intermediates + directory + '/' + name + '/' + variant + '_shared/' + name + '.so')
    dependencies = []
    for version in ('1.0', '1.1', '1.2'):
        name = 'android.hardware.usb@' + version + '.so'
        destination = out / name
        begin = intermediates + 'bionic/libc/crtbegin_so/' + variant + '/crtbegin_so.o'
        end = intermediates + 'bionic/libc/crtend_so/' + variant + '/crtend_so.o'
        run('link-' + name, [link[0], begin] + sorted(out.glob('api-' + version + '-*.o')) +
            libraries + dependencies + [end, '-o', destination] + shared_opts + ['-Wl,-soname,' + name])
        dependencies.append(destination)
    binary = out / 'android.hardware.usb@1.2-service.pbam00'
    run('link-service', [link[0], link[1]] + objects + libraries + dependencies +
        [link[3], '-o', binary] + opts)
    run('build-host-test', ['g++', '-std=c++17', '-Wall', '-Wextra', '-Werror', '-I' + str(source),
                           source / 'PortState.cpp', source / 'tests/port-state-test.cpp',
                           '-o', out / 'port-state-test'])
    run('host-test', [out / 'port-state-test'])
    verifier = android / 'out-pbam00-preflight/host/linux-x86/bin/host_init_verifier'
    run('init-verifier', [verifier, source / 'android.hardware.usb@1.2-service.pbam00.rc'])
    files = [binary] + dependencies
    report = dict(runtime_verified=False, source_sha256={
        str(path.relative_to(source)): hashlib.sha256(path.read_bytes()).hexdigest()
        for path in source.rglob('*') if path.is_file() and '__pycache__' not in str(path)},
        outputs={path.name: dict(bytes=path.stat().st_size,
                                sha256=hashlib.sha256(path.read_bytes()).hexdigest()) for path in files})
    (out / 'build-result.json').write_text(json.dumps(report, indent=2))


if __name__ == '__main__':
    main()
