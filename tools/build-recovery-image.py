#!/usr/bin/env python3
"""Build a standalone PBAM00 Pixel recovery from an already built ramdisk.

Uses the same device preparation code as BOARD_RECOVERY_IMAGE_PREPARE.
Does not build a kernel, invoke adb or modify the input recovery image.
"""
from pathlib import Path, PurePosixPath
import argparse, gzip, hashlib, importlib.util, json, stat, struct, subprocess, tempfile

DEVICE=Path(__file__).resolve().parents[1]
spec=importlib.util.spec_from_file_location('prepare',Path(__file__).with_name('prepare-recovery.py'))
prepare=importlib.util.module_from_spec(spec)
spec.loader.exec_module(prepare)
sha=lambda data:hashlib.sha256(data).hexdigest()

def unpack(blob):
    assert blob[:8]==b'ANDROID!'
    k,ka,r,ra,second,sa,ta,page,version,osver=struct.unpack_from('<10I',blob,8)
    assert page==2048 and version==0 and second==0
    assert (ka,ra,ta)==(0x80008000,0x81000000,0x80000100)
    start=page+((k+page-1)//page)*page
    data=gzip.decompress(blob[start:start+r])
    entries={};pos=0
    while pos+110<=len(data):
        h=data[pos:pos+110]
        assert h[:6] in (b'070701',b'070702')
        v=[int(h[i:i+8],16) for i in range(6,110,8)]
        name=data[pos+110:pos+110+v[11]-1].decode().removeprefix('./')
        begin=(pos+110+v[11]+3)&~3
        body=data[begin:begin+v[6]]
        assert len(body)==v[6]
        if name=='TRAILER!!!': break
        p=PurePosixPath(name)
        assert not p.is_absolute() and '..' not in p.parts and name not in entries
        entries[name]=(v,body)
        pos=(begin+v[6]+3)&~3
    else: raise AssertionError('Missing cpio trailer')
    return entries,blob[page:page+k]

def pack(entries):
    result=bytearray()
    for name,(values,data) in list(entries.items())+[('TRAILER!!!',([0]*13,b''))]:
        v=list(values);name_bytes=name.encode()+b'\0'
        v[6]=len(data);v[11]=len(name_bytes);v[12]=0
        result+=b'070701'+''.join(f'{x:08x}' for x in v).encode()+name_bytes
        result+=bytes((-len(result))%4)
        result+=data;result+=bytes((-len(result))%4)
    return gzip.compress(bytes(result),mtime=0)

def overlay(entries,name,data,mode=0o100644):
    for parent in reversed(PurePosixPath(name).parents):
        key=parent.as_posix()
        if key=='.':continue
        if key not in entries:
            v=[0]*13;v[1]=0o40755;v[4]=2
            entries[key]=(v,b'')
        else:assert stat.S_ISDIR(entries[key][0][1]),key
    if name in entries:
        v=entries[name][0]
        assert stat.S_ISREG(v[1]),name
    else:
        v=[0]*13;v[1]=mode;v[4]=1
    entries[name]=(v,data)

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--source-recovery',type=Path,required=True)
    p.add_argument('--output',type=Path,required=True)
    p.add_argument('--mkbootimg',type=Path,required=True)
    p.add_argument('--kernel',type=Path,help='Explicit recovery test kernel; default is device prebuilt')
    p.add_argument('--kernel-provenance',type=Path,help='Provenance matching the explicit kernel')
    a=p.parse_args()
    assert not a.output.exists(),'Refusing output overwrite'
    original=a.source_recovery.read_bytes()
    entries,old_kernel=unpack(original)
    original_entries={name:body for name,(_,body) in entries.items()}
    for name,data in prepare.prepared_files(entries['prop.default'][1],entries['system/etc/init/hw/init.rc'][1]).items():
        overlay(entries,name,data)
    extra=DEVICE/'recovery/root'
    for path in sorted(extra.rglob('*')):
        if path.is_file():
            assert not path.is_symlink()
            overlay(entries,path.relative_to(extra).as_posix(),path.read_bytes())
    assert bool(a.kernel)==bool(a.kernel_provenance),'Explicit kernel requires matching provenance'
    kernel=a.kernel or DEVICE/'recovery/prebuilt/Image.gz-dtb'
    provenance=json.loads((a.kernel_provenance or kernel.parent/'kernel-provenance.json').read_text())
    assert sha(kernel.read_bytes())==provenance['kernel_sha256']
    board=(DEVICE/'recovery/BoardConfigRecovery.mk').read_text()
    cmdline=next(line.split(':=',1)[1].strip() for line in board.splitlines() if line.startswith('PBAM00_RECOVERY_CMDLINE :='))
    assert 'a5bootguard=' not in cmdline
    assert '/data' not in entries['system/etc/recovery.fstab'][1].decode()
    assert 'userdata' not in '\n'.join(line for line in entries['system/etc/recovery.fstab'][1].decode().splitlines() if not line.startswith('#'))
    with tempfile.TemporaryDirectory(prefix='pbam00-pixel-recovery-') as tmp:
        ramdisk=Path(tmp)/'ramdisk.gz';ramdisk.write_bytes(pack(entries))
        command=[str(a.mkbootimg),'--kernel',str(kernel),'--ramdisk',str(ramdisk),
          '--header_version','0','--base','0x80000000','--pagesize','2048',
          '--kernel_offset','0x8000','--ramdisk_offset','0x1000000',
          '--second_offset','0xf00000','--tags_offset','0x100',
          '--os_version','8.1.0','--os_patch_level','2021-03','--cmdline',cmdline,
          '--output',str(a.output)]
        subprocess.run(command,check=True)
    built=a.output.read_bytes()
    check,actual_kernel=unpack(built)
    assert len(built)<=67108864 and actual_kernel==kernel.read_bytes()
    assert struct.unpack_from('<I',built,44)[0]==int(provenance['stock_os_version_raw'],16)
    for name in entries:assert check[name][1]==entries[name][1],name
    changed=[n for n in check if n not in original_entries or check[n][1]!=original_entries[n]]
    report={'source_image':str(a.source_recovery),'source_sha256':sha(original),
      'image':str(a.output),'bytes':len(built),'sha256':sha(built),
      'independent_kernel':provenance['description'],'kernel_sha256':sha(actual_kernel),
      'system_kernel_replaced':False,'kernel_compiled':provenance.get('compiled',False),'bootguard_in_recovery':False,
      'persistent_logdump_enabled':'a5logpart=1' in cmdline,
      'adb_default':'root, no screen authorization required','userdata_in_fstab':False,
      'changed_ramdisk_entries':changed,'ramdisk_entries':len(check),'flashed':False,
      'scope':'Offline image checks only; init, USB, display and kernel must be device tested'}
    a.output.with_suffix('.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report,indent=2))

if __name__=='__main__':main()
