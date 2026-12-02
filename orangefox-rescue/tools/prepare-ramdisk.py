#!/usr/bin/env python3
"""Prepare the final A5 rescue ramdisk through the native BoardConfig hook."""
from pathlib import Path, PurePosixPath
import argparse
import hashlib
import json
import re

DEVICE = Path(__file__).resolve().parents[1]
MARKER = '# PBAM00 standalone rescue ramdisk v1'
SERVICE_MARKER = '# PBAM00 gated recovery service v1'
LOGD_MARKER = '# PBAM00 gated volatile logger v1'
NATIVE_SHA256 = {
    'init': 'd6eb97edb36a2af18b9243df3cce976745ad0a35c0e8edd1072fb29ca1eb07a8',
    'service': '843977f52c06b826b98d03a5e4bd4ac3bfb9245e7f647ded722393457178ef66',
    'logd': 'e0444a7b6470b51ab32ba52803ed8d9dba328c6d778a85cb89ba4cb1f24ed476',
}
PROPERTIES = {
    'ro.secure': '0',
    'ro.debuggable': '1',
    'ro.adb.secure': '0',
    'service.adb.root': '1',
    'persist.sys.usb.config': 'adb',
    'ro.sf.lcd_density': '280',
}
OPTIONAL_HOOKS = (
    'system/bin/runatboot.sh', 'system/bin/postrecoveryboot.sh',
    'system/bin/postfastboot.sh', 'system/bin/beforereboot.sh',
    'sbin/postformatdata.sh',
    'system/etc/init/recovery-persist.rc', 'system/etc/init/recovery-refresh.rc',
)


def ramdisk_path(root, relative):
    """Resolve ramdisk symlinks inside root, never against the host filesystem."""
    pending = list(PurePosixPath('/' + relative).parts[1:])
    resolved = []
    links = 0
    while pending:
        part = pending.pop(0)
        if part in ('', '.'):
            continue
        if part == '..':
            if not resolved:
                raise ValueError('ramdisk path escapes root')
            resolved.pop()
            continue
        candidate = root.joinpath(*resolved, part)
        if candidate.is_symlink():
            links += 1
            if links > 16:
                raise ValueError('ramdisk symlink loop')
            target = candidate.readlink().as_posix()
            if target.startswith('/'):
                resolved = []
            pending = list(PurePosixPath(target).parts) + pending
            if pending and pending[0] == '/':
                pending.pop(0)
        else:
            resolved.append(part)
    return root.joinpath(*resolved)


def sections(text):
    blocks = []
    for line in text.splitlines(True):
        if line and not line[0].isspace() and not line.startswith('#'):
            blocks.append([line])
        elif blocks:
            blocks[-1].append(line)
        else:
            blocks.append([line])
    return blocks


def prepare_init(text):
    if MARKER in text:
        return text
    if hashlib.sha256(text.encode()).hexdigest() != NATIVE_SHA256['init']:
        raise ValueError('generated init differs from the pinned clean Fox source')
    if text.count('service adbd ') != 1 or text.count('on init\n') != 1:
        raise ValueError('unknown upstream recovery init layout')
    result = []
    for block in sections(text):
        head = block[0].strip()
        if head == 'import /init.recovery.usb.rc':
            continue
        if head.startswith('on property:sys.usb.') or head.startswith('on fs'):
            continue
        if head in ('on property:service.adb.root=1', 'on property:ro.debuggable=1'):
            continue
        if head.startswith('service fastbootd '):
            continue
        if head == 'on early-init':
            block = [line for line in block if 'setprop sys.usb.configfs ' not in line]
        if head == 'on init':
            block.insert(1, '    # After ueventd coldboot, before imported logd/adbd actions.\n'
                           '    mount none /dev/null /dev/pmsg0 bind\n')
            block = [line for line in block if '/dev/binderfs' not in line]
            block += ['    # This verified A5 kernel provides classic binder nodes.\n',
                      '    chmod 0666 /dev/binder\n', '    chmod 0666 /dev/hwbinder\n',
                      '    chmod 0666 /dev/vndbinder\n\n']
        result.extend(block)
    return MARKER + '\n' + ''.join(result)


def prepare_service(text):
    if SERVICE_MARKER in text:
        return text
    if hashlib.sha256(text.encode()).hexdigest() != NATIVE_SHA256['service']:
        raise ValueError('generated recovery service differs from the pinned clean source')
    matches = 0
    result = []
    for block in sections(text):
        if block[0].startswith('service recovery '):
            matches += 1
            if not any(line.strip() == 'disabled' for line in block[1:]):
                block.insert(1, '    disabled\n')
        result.extend(block)
    if matches != 1:
        raise ValueError('expected one native recovery service')
    return SERVICE_MARKER + '\n' + ''.join(result)


def prepare_properties(text):
    lines = [line for line in text.splitlines()
             if line.split('=', 1)[0] not in PROPERTIES
             and line != '# PBAM00 recovery-only properties.']
    lines += ['# PBAM00 recovery-only properties.']
    lines += [key + '=' + value for key, value in PROPERTIES.items()]
    return '\n'.join(lines) + '\n'


def prepare_logd(text):
    if LOGD_MARKER in text:
        return text
    if hashlib.sha256(text.encode()).hexdigest() != NATIVE_SHA256['logd']:
        raise ValueError('generated logd service differs from the pinned clean source')
    result = []
    services = 0
    for block in sections(text):
        if block[0].strip() == 'on init':
            if any(line.strip() != 'start logd' for line in block[1:] if line.strip()):
                raise ValueError('unknown logd startup actions')
            continue
        if block[0].startswith('service logd '):
            services += 1
            if not any(line.strip() == 'disabled' for line in block[1:]):
                block.insert(1, '    disabled\n')
        result.extend(block)
    if services != 1:
        raise ValueError('expected one native logd service')
    return LOGD_MARKER + '\n' + ''.join(result)


def validate_files(files):
    init = files['system/etc/init/hw/init.rc'].decode()
    service = files['init.recovery.service.rc'].decode()
    logd = files['init.recovery.logd.rc'].decode()
    if 'mount binder binder ' in init or 'restart adbd' in init:
        raise ValueError('upstream binderfs/early-adbd action remains')
    if 'on property:sys.usb.' in init or 'mount functionfs' in init:
        raise ValueError('duplicate USB state machine remains')
    if '    mount none /dev/null /dev/pmsg0 bind\n' not in init:
        raise ValueError('pmsg write isolation missing')
    recovery = [b for b in sections(service) if b[0].startswith('service recovery ')]
    if len(recovery) != 1 or not any(line.strip() == 'disabled' for line in recovery[0]):
        raise ValueError('native recovery service is not gated')
    logger = [b for b in sections(logd) if b[0].startswith('service logd ')]
    if len(logger) != 1 or not any(line.strip() == 'disabled' for line in logger[0]):
        raise ValueError('native logd service is not gated')
    fstab = files['system/etc/recovery.fstab'].decode()
    if any(line.strip() and not line.lstrip().startswith('#') for line in fstab.splitlines()):
        raise ValueError('rescue fstab must contain no physical partition entries')
    for name, data in files.items():
        if not name.endswith(('.rc', '.sh')):
            continue
        for line in data.decode().splitlines():
            command = line.strip()
            if command.startswith('#'):
                continue
            if re.search(r'\b(?:mount_all|swapon_all)\b|tp_fw_update|a5bootguard|by-name/userdata|mmcblk0p63', command):
                raise ValueError('forbidden startup route in ' + name + ': ' + command)
            if name.endswith('.rc') and command.startswith('mount '):
                filesystem = command.split()[1]
                if filesystem not in ('tmpfs', 'cgroup', 'cgroup2', 'configfs', 'functionfs', 'pstore', 'none'):
                    raise ValueError('physical filesystem mount in ' + name + ': ' + command)


def prepare(root):
    if root.is_symlink() or not root.is_dir():
        raise ValueError('root must be the generated ramdisk directory')
    init = ramdisk_path(root, 'system/etc/init/hw/init.rc')
    service = ramdisk_path(root, 'init.recovery.service.rc')
    logd = ramdisk_path(root, 'init.recovery.logd.rc')
    props = ramdisk_path(root, 'prop.default')
    files = {
        'system/etc/init/hw/init.rc': prepare_init(init.read_text()).encode(),
        'init.recovery.service.rc': prepare_service(service.read_text()).encode(),
        'init.recovery.logd.rc': prepare_logd(logd.read_text()).encode(),
        'prop.default': prepare_properties(props.read_text()).encode(),
        'system/etc/recovery.fstab': (DEVICE / 'recovery.fstab').read_bytes(),
    }
    overlay = DEVICE / 'recovery/root'
    for path in overlay.rglob('*'):
        if path.is_file():
            files[path.relative_to(overlay).as_posix()] = path.read_bytes()
    # Prevent native helpers from discovering an alternate boot/vendor fstab.
    # This acts only on host-generated ramdisk files, never on the device.
    for path in root.rglob('*'):
        if path.name.startswith('fstab') or path.name.endswith('.fstab') or path.name == 'twrp.flags':
            relative = path.relative_to(root).as_posix()
            if ramdisk_path(root, relative).is_file():
                files[relative] = files['system/etc/recovery.fstab']
    validate_files(files)
    # Validate all final init files as well, including entries outside the overlay.
    for path in root.rglob('*.rc'):
        if path.is_symlink():
            continue
        relative = path.relative_to(root).as_posix()
        if relative in OPTIONAL_HOOKS:
            continue
        if relative not in files:
            validate_files({**files, relative: path.read_bytes()})
    targets = {name: ramdisk_path(root, name) for name in files}
    optional_targets = {name: ramdisk_path(root, name) for name in OPTIONAL_HOOKS}
    for name, target in optional_targets.items():
        if target.exists() and not target.is_file():
            raise ValueError('optional startup hook is not a file: ' + name)
    alternate = ramdisk_path(root, 'system/etc/twrp.fstab')
    for name, data in files.items():
        target = targets[name]
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(data)
        target.chmod(0o755 if name.endswith('.sh') else 0o644)
    for relative, target in optional_targets.items():
        if target.exists():
            target.unlink()
    # TWRP prefers twrp.fstab over recovery.fstab, so it must match as well.
    if alternate.exists():
        alternate.write_bytes(files['system/etc/recovery.fstab'])
    report = {
        'profile': 'PBAM00 standalone rescue',
        'changed_files': {name: hashlib.sha256(data).hexdigest() for name, data in files.items()},
        'userdata_partition_entries': 0,
        'recovery_service_gated': True,
        'root_adb_properties': PROPERTIES,
        'runtime_verified': False,
    }
    print(json.dumps(report, indent=2))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, required=True)
    prepare(parser.parse_args().root.absolute())
