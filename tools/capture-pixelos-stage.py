#!/usr/bin/env python3
"""Collect A5 boot trace from the existing cache filesystem without replaying its journal."""
import argparse, hashlib, json, re, subprocess
from pathlib import Path
p = argparse.ArgumentParser()
p.add_argument('observation',type=Path)
p.add_argument('--boot-id', help='Collect one attributed ACK boot without duplicating older trials')
a = p.parse_args()
if a.boot_id and not re.fullmatch(r"[a-f0-9]{8}(?:-[a-f0-9]{4}){3}-[a-f0-9]{12}", a.boot_id):
    p.error("invalid ACK boot ID")
out = a.observation.resolve()
adb = [str(out.parents[2] / 'tools/adb-partition-tool/vendor/platform-tools/adb.exe'), '-s','b658f72c','exec-out']
def remote(command):
    return subprocess.run(adb+[command],check=True,capture_output=True,timeout=40).stdout
serial, dev, mode, uid, current = remote('getprop ro.serialno; getprop ro.product.device; getprop ro.bootmode; id -u; cat /proc/sys/kernel/random/boot_id').decode().splitlines()
assert (serial,dev,mode,uid)==('b658f72c','PBAM00','recovery','0')
assert current != (out/'before.txt').read_text().splitlines()[0]
assert remote('readlink -f /dev/block/bootdevice/by-name/cache; cat /sys/class/block/mmcblk0p33/start /sys/class/block/mmcblk0p33/size').splitlines()==[b'/dev/block/mmcblk0p33',b'1021952',b'524288']
where='/tmp/a5-stage-trace-ro'
remote('grep -qx PARTNAME=cache /sys/class/block/mmcblk0p33/uevent && ! grep -q "mmcblk0p33\\| /cache " /proc/mounts && mkdir -p '+where+' && mount -t ext4 -o ro,noload /dev/block/mmcblk0p33 '+where)
try:
    pattern = '/a5-pixelos-' + (a.boot_id or '*')
    found=remote('ls -1d '+where+pattern).decode().splitlines()
    for name in found:
        if not re.fullmatch(re.escape(where)+r'/a5-pixelos-[a-f0-9-]{36}',name): continue
        files=remote('ls -1 '+name).decode().splitlines()
        if not any(f == 'first-stage.txt' or re.fullmatch(r'kmsg-[0-9]+\.txt', f) for f in files): continue
        loc=out/Path(name).name
        loc.mkdir(exist_ok=True)
        index={}
        if 'android-logd' in files:
            files.remove('android-logd')
            for entry in remote('ls -1 '+name+'/android-logd').decode().splitlines():
                if re.fullmatch(r'(?:services|crash|graphics)\.txt(?:\.[1-9][0-9]*)?',entry):
                    files.append('android-logd/'+entry)
            (loc/'android-logd').mkdir(exist_ok=True)
        for file in files:
            if not re.fullmatch('(?:android-logd/)?[a-z0-9.-]{1,64}',file): continue
            path=name+'/'+file
            checksum=remote('sha256sum '+path).decode().split()[0]
            data=remote('cat '+path)
            assert hashlib.sha256(data).hexdigest()==checksum
            (loc/file).write_bytes(data); index[file]=[len(data),checksum]
        (loc/'index.json').write_text(json.dumps(index,indent=2)+'\n')
        print(loc,sorted(index))
finally:
    remote('umount '+where+' && rmdir '+where)
