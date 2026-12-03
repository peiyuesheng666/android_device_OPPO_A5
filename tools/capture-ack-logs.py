#!/usr/bin/env python3
"""Collect A5 evidence; never flash, reboot, erase pstore or ACK log banks."""
import argparse
import datetime
import hashlib
import json
import re
from pathlib import Path
import subprocess
import sys
import time

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--adb', required=True)
    p.add_argument('--output-dir', type=Path, required=True)
    p.add_argument('--wait-seconds', type=int, default=0)
    p.add_argument('--exclude-boot-id', default='')
    p.add_argument('--ram-reader-module', type=Path,
                   help='Optional read-only 4.19 Recovery module for ACK RAM; normal loader checks apply')
    args = p.parse_args()
    assert 0 <= args.wait_seconds <= 900
    dest = args.output_dir
    dest.mkdir(parents=True, exist_ok=False)
    adb = [args.adb, '-s', 'b658f72c']
    rows, observations = [], []
    start = time.monotonic()

    def command(name, remote, required=False):
        try:
            r = subprocess.run(adb + ['exec-out', remote], capture_output=True, timeout=45)
            stdout, stderr, code = r.stdout, r.stderr, r.returncode
        except subprocess.TimeoutExpired as e:
            stdout, stderr, code = e.stdout or b'', e.stderr or b'', -1
        (dest/(name+'.stdout')).write_bytes(stdout)
        (dest/(name+'.stderr')).write_bytes(stderr)
        rows.append({'name': name, 'command': remote, 'exit': code,
                     'bytes': len(stdout), 'sha256': hashlib.sha256(stdout).hexdigest()})
        (dest/'captures.json').write_text(json.dumps(rows, indent=2)+'\n')
        if required and code:
            raise RuntimeError((name, code, stderr.decode(errors='replace')))
        return stdout

    while True:
        r = subprocess.run(adb + ['shell', 'getprop ro.product.device; getprop ro.boot.serialno; getprop ro.bootmode; id -u; uname -r; cat /proc/sys/kernel/random/boot_id'],
                           capture_output=True, timeout=15)
        identity = r.stdout.decode(errors='replace').splitlines()
        elapsed = round(time.monotonic()-start, 2)
        observations.append({'elapsed': elapsed, 'exit': r.returncode, 'identity': identity})
        (dest/'observations.json').write_text(json.dumps(observations, indent=2)+'\n')
        if (not r.returncode and len(identity) == 6 and
            identity[:2] == ['PBAM00', 'b658f72c'] and identity[3] == '0' and
            identity[5] != args.exclude_boot_id):
            break
        if elapsed >= args.wait_seconds:
            (dest/'result.json').write_text(json.dumps({'captured': False, 'elapsed': elapsed,
                'reason': 'No new authorized A5 root session observed', 'device_writes': False}, indent=2)+'\n')
            return 2
        time.sleep(2)
    (dest/'identity.txt').write_text('\n'.join(identity)+'\n')
    # In Windows adb shell mode, newlines can be translated even with -T.
    # command() uses exec-out. Verify each persistent cache sample on both ends.
    cache_samples = []
    mountinfo = command('cache-mount',
        'cat /sys/class/block/mmcblk0p33/dev; readlink -f /dev/block/bootdevice/by-name/cache; '
        'cat /proc/self/mountinfo').decode(errors='replace').splitlines()
    if (len(mountinfo) >= 2 and re.fullmatch(r'[0-9]+:[0-9]+', mountinfo[0])
            and mountinfo[1] == '/dev/block/mmcblk0p33' and any(
                len(parts := line.split()) >= 10 and parts[2:5] == [mountinfo[0], '/', '/cache']
                and ' - ext4 ' in line for line in mountinfo[2:])):
        listing = command('cache-samples', 'for f in /cache/a5-ack-*/sample-*/*.txt; do '
                          '[ -f "$f" ] && echo "$f"; done').decode(errors='replace')
        for filename in sorted(set(listing.splitlines())):
            sample = re.fullmatch(r'/cache/a5-ack-([0-9a-f]{8}(?:-[0-9a-f]{4}){3}-[0-9a-f]{12})/'
                                  r'sample-([0-9]|1[0-9]|2[0-3])/(state|dmesg)\.txt', filename)
            if not sample:
                continue
            boot_id, index, kind = sample.groups()
            name = f'cache-{boot_id}-{index}-{kind}'
            digest = command(name+'-sha256', 'sha256sum '+filename).split()
            raw_sample = command(name, 'cat '+filename)
            if not digest or digest[0] != hashlib.sha256(raw_sample).hexdigest().encode():
                raise RuntimeError('Incomplete cache sample: '+filename)
            cache_samples.append({'path': filename, 'sha256': digest[0].decode(), 'bytes': len(raw_sample)})
    geometry = command('geometry', 'readlink -f /dev/block/bootdevice/by-name/logdump; cat /sys/class/block/mmcblk0p55/start; cat /sys/class/block/mmcblk0p55/size', True).decode().splitlines()
    assert geometry == ['/dev/block/mmcblk0p55', '1672208', '131072'], geometry
    raw = command('logdump-tail', 'dd if=/dev/block/mmcblk0p55 bs=1048576 skip=62 count=2 2>/dev/null', True)
    assert len(raw) == 2097152
    for name, remote in [
        ('pstore', 'tar -C /sys/fs/pstore -cf - .'),
        ('pstore-list', 'ls -la /sys/fs/pstore'), ('dmesg', 'dmesg'),
        ('recovery-log', 'cat /tmp/recovery.log'), ('cmdline', 'cat /proc/cmdline'),
        ('iomem', 'cat /proc/iomem'), ('mounts', 'cat /proc/mounts'),
        ('bootguard', 'cat /sys/kernel/a5_bootguard/status'),
        ('bootlog', 'cat /sys/kernel/a5_bootlog/status'),
        ('reset-reason', 'getprop ro.boot.bootreason; getprop sys.boot.reason'),
    ]:
        command(name, remote)
    subprocess.run([sys.executable, str(Path(__file__).with_name('decode-bootlog.py')), 'archive',
                    str(dest/'logdump-tail.stdout'), '--out', str(dest/'verified-logdump')], check=True)
    ram_fragments = []
    helper_loaded = False
    if args.ram_reader_module and identity[4].startswith('4.19.'):
        assert identity[2] == 'recovery' and identity[4] == '4.19.325-peiyuesheng-OPPOA5-kernel'
        module = args.ram_reader_module.resolve()
        digest = hashlib.sha256(module.read_bytes()).hexdigest()
        staged = '/tmp/a5_ack_log_reader.ko'
        module_arg = str(module)
        if args.adb.lower().endswith('.exe') and sys.platform != 'win32':
            module_arg = subprocess.check_output(['wslpath', '-w', str(module)], text=True).strip()
        subprocess.run(adb+['push', module_arg, staged], check=True, capture_output=True)
        assert command('reader-staged-sha256', 'sha256sum '+staged, True).decode().split()[0] == digest
        try:
            command('reader-load', 'insmod '+staged, True)
            helper_loaded = True
            raw_ram = command('ack-ramoops-93f00000', 'cat /dev/a5_ack_log_snapshot', True)
            assert len(raw_ram) == 1048576
            for index, match in enumerate(re.finditer(rb'[\x09\x0a\x0d\x20-\x7e]{80,}', raw_ram)):
                text = match.group()
                if b'Linux version 7.3.' in text or b'A5BOOTCRUMB: ACK' in text:
                    name = f'ACK-RAM-fragment-{index}.txt'
                    (dest/name).write_bytes(text)
                    ram_fragments.append({'file': name, 'offset': match.start(), 'bytes': len(text)})
        finally:
            if helper_loaded:
                command('reader-unload', 'rmmod a5_ack_log_reader', True)
            command('reader-remove-staged', 'rm -f '+staged, True)
    payloads = list((dest/'verified-logdump').glob('*.txt'))
    ack_logs = [f.name for f in payloads if b'Linux version 7.3.' in f.read_bytes() or b'A5BOOTCRUMB: ACK' in f.read_bytes()]
    result = {'captured': True, 'time': datetime.datetime.now(datetime.timezone(datetime.timedelta(hours=8))).isoformat(),
              'identity': identity, 'cache_samples': cache_samples, 'ACK_logdump_payloads': ack_logs,
              'ACK_RAM_fragments': ram_fragments, 'temporary_RAM_reader_loaded': helper_loaded,
              'RAM_fragment_caveat': 'May be stale or partial; existing Recovery does not reserve this RAM. Attribute by build and command line.',
              'return_reason': 'unclassified; requires observation and failure log',
              'persistent_device_writes': False, 'partition_readback': False,
              'log_region_read': True, 'reboot': False, 'ack_sent': False}
    (dest/'result.json').write_text(json.dumps(result, indent=2)+'\n')
    print(json.dumps(result, indent=2))
    return 0

if __name__ == '__main__':
    raise SystemExit(main())
