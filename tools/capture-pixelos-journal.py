#!/usr/bin/env python3
"""Recover a PixelOS boot trace by replaying the A5 cache journal on a host-only copy."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess
import tempfile
from uuid import UUID

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('observation', type=Path)
parser.add_argument('recovery_id', type=UUID)
parser.add_argument('--previous', required=True, type=Path)
args = parser.parse_args()
obs = args.observation.resolve()
assert obs.joinpath('before.txt').read_text().splitlines()[0] != str(args.recovery_id)
adb = [str(obs.parents[2] / 'tools/adb-partition-tool/vendor/platform-tools/adb.exe'), '-s', 'b658f72c', 'exec-out']
identity = ('getprop ro.serialno; getprop ro.product.device; getprop ro.bootmode; id -u; '
            'cat /proc/sys/kernel/random/boot_id; readlink -f /dev/block/bootdevice/by-name/cache; '
            'cat /sys/class/block/mmcblk0p33/start /sys/class/block/mmcblk0p33/size; '
            'grep -x PARTNAME=cache /sys/class/block/mmcblk0p33/uevent; grep mmcblk0p33 /proc/mounts || true')
expected = ['b658f72c', 'PBAM00', 'recovery', '0', str(args.recovery_id), '/dev/block/mmcblk0p33', '1021952', '524288', 'PARTNAME=cache']

def check_recovery():
    if subprocess.check_output(adb+[identity], timeout=10).decode().splitlines() != expected:
        raise RuntimeError('Recovery identity, cache geometry or mount state changed')

host_tools = Path('/root/sheng-pixelos/android/out/host/linux-x86/bin')
prior_ids = {p.name for p in args.previous.iterdir() if p.is_dir() and p.name.startswith('a5-pixelos-')}
prior_index = args.previous / 'journal-check.json'
if prior_index.is_file():
    prior_ids.update(json.loads(prior_index.read_text())['seen'])
assert prior_ids, 'Previous observation has no boot IDs'
with tempfile.TemporaryDirectory(prefix='pbam00-journal-') as work:
    temp = Path(work)
    raw = temp/'cache.ext4'
    check_recovery()
    with raw.open('xb') as out:
        subprocess.run(adb+['dd if=/dev/block/mmcblk0p33 bs=1048576 count=256 2>/dev/null'], stdout=out, check=True, timeout=120)
    check_recovery()
    assert raw.stat().st_size == 268435456
    subprocess.run([host_tools/'e2fsck', '-p', '-E', 'journal_only', raw], check=True, timeout=30)
    def debug(command):
        return subprocess.run([host_tools/'debugfs', '-R', command, raw], capture_output=True, check=True, timeout=30).stdout.decode()
    ids = set(re.findall(r'/(a5-pixelos-[a-f0-9-]{36})/', debug('ls -p /')))
    new = sorted(ids - prior_ids)
    (obs/'journal-check.json').write_text(json.dumps({'seen': sorted(ids), 'new': new, 'recovery_boot_id': str(args.recovery_id)}, indent=2)+'\n')
    for name in new:
        UUID(name.removeprefix('a5-pixelos-'))
        dest = obs/name
        dest.mkdir(exist_ok=True)
        logs = re.findall(r'/((?:services|crash|graphics)\.txt(?:\.[0-9]+)?)/', debug(f'ls -p /{name}/android-logd'))
        index = {}
        early = re.findall(r'/(kmsg-[0-9]{2}\.txt|early-init|init|early-fs|fs|post-fs|late-fs|post-fs-data|boot|svc-[a-z]+|boot-completed)/', debug(f'ls -p /{name}'))
        for f in sorted(set(['first-stage.txt','selinux-init.txt','kmsg-00.txt','late-kernel.bin','boot-completed'] + early)) + ['android-logd/'+v for v in logs]:
            tmp = temp/'record'
            tmp.unlink(missing_ok=True)
            debug(f'dump /{name}/{f} {tmp}')
            if not tmp.exists():
                continue
            data = tmp.read_bytes()
            output = dest/f
            output.parent.mkdir(exist_ok=True)
            output.write_bytes(data)
            index[f] = [len(data), hashlib.sha256(data).hexdigest()]
        (dest/'journal-index.json').write_text(json.dumps(index,indent=2)+'\n')
        if 'late-kernel.bin' in index:
            subprocess.run(['python3',str(Path(__file__).with_name('decode-pixelos-cache-trace.py')), dest/'late-kernel.bin'], check=True)
        print(name, sorted(index))
