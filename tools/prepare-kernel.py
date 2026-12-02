#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Prepare the exported A5 kernel in the ROM checkout; does not compile."""
import argparse
from pathlib import Path

p = argparse.ArgumentParser()
p.add_argument('kernel', type=Path)
root = p.parse_args().kernel
# The tested runtime DTB edits must exist in source before rebuilding it.
runtime_links = root / 'arch/arm64/boot/dts/vendor/oppo-a5/oppo-a5-runtime-links.dtsi'
if not runtime_links.is_file():
    raise SystemExit('A5 runtime DTS links missing; export the current authoritative A5 source')
entry = root / 'arch/arm64/boot/dts/vendor/oppo-a5/sdm450-pmi632.dts'
if '#include "oppo-a5-runtime-links.dtsi"' not in entry.read_text():
    raise SystemExit('A5 runtime DTS links are not selected by the board entry')
board_makefile = entry.with_name('Makefile')
direct_makefile = root / 'arch/arm64/boot/dts/Makefile'
if any('DTC_FLAGS_sdm450-pmi632 += -@' not in path.read_text().splitlines()
       for path in (board_makefile, direct_makefile)):
    raise SystemExit('A5 bootloader DTBO symbol generation missing; export the authoritative A5 board Makefile')
# Sbox copies UAPI symlinks without their out-of-tree driver/techpack targets.
# Materialize their exact bytes in this exported A5 checkout so the declared
# include/**/* inputs remain complete; never alter the authoritative source.
kernel_root = root.resolve(strict=True)
for uapi in ('include/uapi', 'arch/arm64/include/uapi'):
    for link in sorted((root / uapi).rglob('*')):
        if not link.is_symlink():
            continue
        target = link.resolve(strict=True)
        if not target.is_relative_to(kernel_root) or not target.is_file():
            raise SystemExit(f'Invalid A5 UAPI link target: {link} -> {target}')
        contents = target.read_bytes()
        replacement = link.with_name(link.name + '.pbam00-uapi-tmp')
        with replacement.open('xb') as output:
            output.write(contents)
        replacement.replace(link)
boot = root / 'arch/arm64/boot'
boards = ['vendor/oppo-a5/sdm450-pmi632']
for board in boards:
    dts = boot / 'dts' / (board + '.dts')
    if not dts.is_file():
        raise SystemExit(f'Missing the A5 board DTS: {dts}')
config = root / 'arch/arm64/configs/oppo_a5_419_defconfig'
makefile = boot / 'Makefile'
cfg = config.read_text()
# Android memory accounting reads the genuine embedded kernel configuration.
for option in ('IKCONFIG', 'IKCONFIG_PROC'):
    keyline = 'CONFIG_' + option
    cfg = '\n'.join(line for line in cfg.splitlines()
                    if not line.startswith(keyline + '=') and line != '# ' + keyline + ' is not set') + '\n'
    cfg += keyline + '=y\n'
mk = makefile.read_text()
arch_makefile = root / 'arch/arm64/Makefile'
arch = arch_makefile.read_text()
old_rule = 'Image.gz-dtb: vmlinux scripts dtbs Image.gz'
new_rule = ('Image.gz-dtb: vmlinux scripts Image.gz ' +
            ' '.join(board + '.dtb' for board in boards))
if old_rule not in arch and new_rule not in arch:
    raise SystemExit('Unexpected arm64 Image.gz-dtb build target')
old = 'DTB_OBJS := $(shell find $(obj)/dts/ -name \\*.dtb)'
new = 'DTB_OBJS := $(addprefix $(obj)/dts/,$(DTB_LIST))'
if old not in mk and new not in mk:
    raise SystemExit('Unexpected kernel boot Makefile; review DTB ordering manually')
key = 'CONFIG_BUILD_ARM64_APPENDED_DTB_IMAGE_NAMES='
if sum(line.startswith(key) for line in cfg.splitlines()) != 1:
    raise SystemExit('Unexpected kernel defconfig')
def write_if_changed(path, content):
    if path.read_text() != content:
        path.write_text(content, newline='\n')

write_if_changed(config, ''.join(key + '"' + ' '.join(boards) + '"\n' if line.startswith(key) else line
                                for line in cfg.splitlines(keepends=True)))
write_if_changed(makefile, mk.replace(old, new))
write_if_changed(arch_makefile, arch.replace(old_rule, new_rule))

# This documentation-only link was orphaned in the exported kernel. Soong
# globs scripts/dtc/include-prefixes and rejects the dangling path.
link = boot / 'dts/vendor/bindings/media/camera'
if link.is_symlink() and not link.exists() and link.readlink().as_posix().rstrip('/') == '../../qcom/camera/bindings':
    link.unlink()
