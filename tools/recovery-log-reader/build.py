#!/usr/bin/env python3
"""Build the 4.19 Recovery RAM reader from its real exported headers.

The loader must accept the original vermagic and symbol CRCs. Never use a
forced load or disable signature/version checks to load this helper.
"""
import argparse
from pathlib import Path
import subprocess

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--headers', type=Path, required=True, help='Unpacked live Recovery kheaders.tar.xz')
    p.add_argument('--kernel-build', type=Path, required=True, help='4.19 build with Module.symvers and scripts/mod/modpost')
    p.add_argument('--clang', type=Path, required=True)
    p.add_argument('--ld', type=Path, required=True)
    p.add_argument('--output-dir', type=Path, required=True)
    a = p.parse_args()
    out = a.output_dir.resolve()
    out.mkdir(parents=True, exist_ok=True)
    headers = a.headers.resolve()
    release = (headers/'include/generated/utsrelease.h').read_text()
    assert '4.19.325-peiyuesheng-OPPOA5-kernel' in release
    includes = ['arch/arm64/include', 'arch/arm64/include/generated', 'include',
                'arch/arm64/include/uapi', 'arch/arm64/include/generated/uapi',
                'include/uapi', 'include/generated/uapi']
    common = [str(a.clang), '--target=aarch64-linux-gnu', '-D__KERNEL__', '-DMODULE',
              '-DKBUILD_MODNAME="a5_ack_log_reader"', '-DKBUILD_BASENAME="a5_ack_log_reader"',
              '-include', str(headers/'include/linux/kconfig.h')]
    common += ['-I'+str(headers/x) for x in includes]
    common += ['-O2', '-fno-pic', '-fno-pie', '-fno-stack-protector', '-fno-builtin',
               '-mgeneral-regs-only', '-fno-asynchronous-unwind-tables', '-Wno-address-of-packed-member']
    obj = out/'a5_ack_log_reader.o'
    subprocess.run(common+['-c', str(Path(__file__).with_name('a5_ack_log_reader.c')), '-o', str(obj)], check=True)
    subprocess.run([str(a.kernel_build/'scripts/mod/modpost'), '-m', '-a', '-I',
                    str(a.kernel_build/'Module.symvers'), str(obj)], check=True)
    mod = out/'a5_ack_log_reader.mod.o'
    subprocess.run(common+['-c', str(out/'a5_ack_log_reader.mod.c'), '-o', str(mod)], check=True)
    # Standard arm64 module PLT sections are required by CONFIG_ARM64_MODULE_PLTS.
    lds = out/'module.lds'
    lds.write_text('SECTIONS { .plt 0 : { BYTE(0) } .init.plt 0 : { BYTE(0) } .text.ftrace_trampoline 0 : { BYTE(0) } }\n')
    subprocess.run([str(a.ld), '-r', '-m', 'aarch64elf', '-T', str(lds), '-o',
                    str(out/'a5_ack_log_reader.ko'), str(obj), str(mod)], check=True)
    print(out/'a5_ack_log_reader.ko')

if __name__ == '__main__':
    main()
