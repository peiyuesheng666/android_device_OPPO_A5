#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Build only: A5 direct Recovery restart fallback after preserving shutdown evidence."""
import argparse, hashlib, json, re, subprocess
from pathlib import Path
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--kernel', type=Path, required=True)
p.add_argument('--android', type=Path, default=Path('/root/sheng-pixelos/android'))
p.add_argument('--dest', type=Path, required=True)
a = p.parse_args()
assert not a.dest.exists(), 'Keep prior diagnostic artifacts'
def macro(path, name):
    text = path.read_text()
    return int(re.search(r'#define\s+' + name + r'\s+(0x[0-9a-fA-F]+|[0-9]+)\b', text).group(1), 0)
uapi = a.kernel / 'include/uapi'
for name, expected in [('__NR_sync', 81), ('__NR_reboot', 142), ('__NR_exit', 93)]:
    assert macro(uapi/'asm-generic/unistd.h', name) == expected, name
for name, expected in [('LINUX_REBOOT_MAGIC1', 0xfee1dead), ('LINUX_REBOOT_MAGIC2', 0x28121969),
                       ('LINUX_REBOOT_CMD_RESTART2', 0xa1b2c3d4)]:
    assert macro(uapi/'linux/reboot.h', name) == expected, name
clang = a.android/'prebuilts/clang/host/linux-x86/clang-r596125/bin/clang'
source = Path(__file__).resolve().parents[1]/'src/ackdiag/direct_recovery_reboot.S'
a.dest.mkdir(parents=True)
elf = a.dest/'pbam00-ack-direct-recovery-reboot'
subprocess.run([str(clang), '--target=aarch64-linux-android35', '-nostdlib', '-static',
                '-Wl,-e,_start', '-Wl,--build-id=sha1', str(source), '-o', str(elf)], check=True)
headers = subprocess.check_output([str(clang.with_name('llvm-readelf')), '-h', '-l', str(elf)], text=True)
assert 'AArch64' in headers and 'INTERP' not in headers
(a.dest/'elf-headers.txt').write_text(headers)
(a.dest/'manifest.json').write_text(json.dumps({
    'source_sha256': hashlib.sha256(source.read_bytes()).hexdigest(),
    'elf_sha256': hashlib.sha256(elf.read_bytes()).hexdigest(),
    'bytes': elf.stat().st_size, 'operation': 'sync; reboot(RESTART2, recovery)',
    'device_operated': False, 'purpose': 'Bounded diagnostic fallback; save orderly shutdown evidence first'
}, indent=2) + '\n')
print(elf)
