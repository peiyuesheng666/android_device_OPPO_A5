#!/usr/bin/env python3
"""Device-specific preparation of generated Pixel/Lineage recovery ramdisks."""
from pathlib import Path
import argparse
import re

DEVICE = Path(__file__).resolve().parents[1]
PROPERTIES = {
    'ro.sf.lcd_density': '280',
    'ro.secure': '0',
    'ro.debuggable': '1',
    'ro.adb.secure': '0',
    'service.adb.root': '1',
    'persist.sys.usb.config': 'adb',
    'ro.recovery.usb.vid': '18d1',
    'ro.recovery.usb.adb.pid': 'd001',
    'ro.recovery.usb.fastboot.pid': '4ee0',
}

def prepare_properties(data):
    lines = data.decode().splitlines()
    lines = [line for line in lines if line.split('=', 1)[0] not in PROPERTIES]
    lines += ['# PBAM00 recovery-only root ADB; independent of system properties.']
    lines += [f'{key}={value}' for key, value in PROPERTIES.items()]
    return ('\n'.join(lines) + '\n').encode()

def prepare_init(data):
    text = data.decode()
    # The verified A5 4.19 baseline exports classic binder nodes, not binderfs.
    block = '''    # Mount binderfs
    mkdir /dev/binderfs
    mount binder binder /dev/binderfs stats=global
    chmod 0755 /dev/binderfs

    symlink /dev/binderfs/binder /dev/binder
    chmod 0666 /dev/binderfs/binder'''
    if block in text:
        text = text.replace(block, '    # PBAM00 stock kernel provides /dev/binder directly.\n    chmod 0666 /dev/binder', 1)
    else:
        assert 'mount binder binder /dev/binderfs' not in text, 'Unknown binderfs init layout'
    # Eagerly mounting two FunctionFS instances is unsuitable for this USB
    # driver. The device init owns the lazy fastboot mount.
    text = re.sub(r'^    (?:mkdir /dev/usb-ffs/fastboot|mount functionfs fastboot)[^\n]*\n', '', text, flags=re.M)
    return text.encode()

def prepared_files(props, init):
    return {
        'prop.default': prepare_properties(props),
        'system/etc/init/hw/init.rc': prepare_init(init),
        'system/etc/recovery.fstab': (DEVICE/'recovery/recovery.fstab').read_bytes(),
        'res/images/font.png': (DEVICE/'recovery/root/res/images/font.png').read_bytes(),
        'res/images/font_menu.png': (DEVICE/'recovery/root/res/images/font_menu.png').read_bytes(),
    }

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, required=True)
    args = parser.parse_args()
    root = args.root
    for name, data in prepared_files((root/'prop.default').read_bytes(),
                                    (root/'system/etc/init/hw/init.rc').read_bytes()).items():
        target = root/name
        assert not target.is_symlink(), target
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(data)

if __name__ == '__main__':
    main()
