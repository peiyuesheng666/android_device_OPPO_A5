#!/usr/bin/env python3
"""Build a boot-only A5 stage probe using the matching PixelOS Soong objects."""
from pathlib import Path
import argparse, gzip, hashlib, json, os, runpy, shlex, struct, subprocess, tempfile, zlib
ap = argparse.ArgumentParser()
ap.add_argument('prior', type=Path)
ap.add_argument('dest', type=Path)
ap.add_argument('--kernel-out', type=Path)
ap.add_argument('--cache-trace', action='store_true')
ap.add_argument('--quiet-console', action='store_true',
                help='Suppress verbose UART output during PixelOS startup; retain cache kmsg snapshots')
ap.add_argument('--bootguard-seconds', type=int, choices=(80, 300), default=80)
ap.add_argument('--qsee-shm', action='store_true', help='Check the PBAM00 QSEE shared-memory DT addition')
a = ap.parse_args()
if a.qsee_shm and not a.kernel_out:
    ap.error('--qsee-shm requires --kernel-out')
prior, dest = a.prior.resolve(), a.dest.resolve()
tools = Path(__file__).resolve().parent
android = Path(os.environ.get('ANDROID_BUILD_TOP') or '/root/sheng-pixelos/android').resolve()
os.chdir(android)
sha = lambda data: hashlib.sha256(data).hexdigest()
img = 'ack-7.3-PBAM00-probe.raw.img'
old = (prior / img).read_bytes()
m = json.loads((prior/'manifest.json').read_text())
assert sha(old) == m['image_sha256'] == '1d072e96ee7ab2a2b48dac330985a053162d0372fe56b0bca7bbb658dc2e6707'
ks, ka, rs, ra, ss, sa, tags, page, ver, osbits = struct.unpack_from('<10I', old, 8)
assert (ka,ra,ss,sa,tags,page,ver)==(0x80008000,0x81000000,0,0,0x80000100,2048,0)
k = old[page:page+ks]
assert sha(k) == m['kernel_sha256']
helper = runpy.run_path(str(tools/'prepare-ack-probe.py'))
start = ((page + ks + page-1)//page)*page
rd = old[start:start+rs]
assert sha(rd)==m['ramdisk_sha256']
if a.kernel_out:
    kout = a.kernel_out.resolve()
    config = (kout/'.config').read_text().splitlines()
    for setting in ('CONFIG_TMPFS_XATTR=y','CONFIG_EXT4_FS=y','CONFIG_F2FS_FS=y','CONFIG_SECURITY_SELINUX=y','CONFIG_MODVERSIONS=y'):
        assert setting in config, setting
    release=(kout/'include/config/kernel.release').read_text().strip()
    assert release==m['kernel_release']
    compressed=(kout/'arch/arm64/boot/Image.gz').read_bytes()
    image=(kout/'arch/arm64/boot/Image').read_bytes()
    dtb=(kout/'arch/arm64/boot/dts/qcom/sdm450-oppo-a5-lk.dtb').read_bytes()
    if a.qsee_shm:
        # LK applies a signed overlay to this tree. Accept only the one new
        # A5 DMA pool, including its exact size, range and reuse policy.
        unpack = zlib.decompressobj(wbits=31)
        unpack.decompress(k)
        baseline = unpack.unused_data
        assert unpack.eof and sha(baseline) == m['dtb_sha256']
        pool = '/reserved-memory/a5-qsee-shm'
        with tempfile.TemporaryDirectory(prefix='pbam00-dtb-') as work:
            path = Path(work) / 'candidate.dtb'
            path.write_bytes(dtb)
            def get(*args):
                return subprocess.check_output(['fdtget', *args], text=True).strip()
            assert set(get('-p', str(path), pool).split()) == {
                'compatible', 'reusable', 'size', 'alignment', 'alloc-ranges'}
            assert not get('-l', str(path), pool)
            assert get('-t', 's', str(path), pool, 'compatible') == 'shared-dma-pool'
            for prop, values in {'size': [0, 0x1000000], 'alignment': [0, 0x400000],
                                 'alloc-ranges': [0, 0x80000000, 0, 0x80000000],
                                 'reusable': []}.items():
                assert [int(v, 16) for v in get('-t', 'x', str(path), pool, prop).split()] == values
            subprocess.run(['fdtput', '-r', str(path), pool], check=True)
            canonical = ['dtc', '-qqq', '-s', '-I', 'dtb', '-O', 'dtb']
            assert subprocess.check_output(canonical, input=baseline) == subprocess.check_output(
                canonical, input=path.read_bytes()), 'unexpected additional DT changes'
        m['prior_dtb_sha256'] = m['dtb_sha256']
        m['dtb_sha256'] = sha(dtb)
    assert sha(dtb)==m['dtb_sha256'] and gzip.decompress(compressed)==image and release.encode() in image
    m['lk_fdt_clearance_bytes']=helper['check_lk_image'](image)
    k=compressed+dtb; ks=len(k); start=((page+ks+page-1)//page)*page
    m['kernel_sha256']=sha(k)
entries = helper['cpio_read'](gzip.decompress(rd))
assert [name for name,_,_ in entries].count('init')==1
assert [name for name,_,_ in entries].count('a5diag')==1
# The current device tree keeps bootinit under src/. Older Soong builds
# used bootinit at the device root. Match the installed source layout so a
# stale object directory from the other layout cannot be selected.
device = Path('device/oppo/PBAM00')
module_dirs = [path for path in (device/'src/bootinit', device/'bootinit')
               if (path/'Android.bp').is_file() and (path/'metadata_exec.cpp').is_file()]
if len(module_dirs) != 1:
    ap.error(f'expected one PBAM00 bootinit source directory, found {module_dirs}')
module_dir = module_dirs[0]
intermediates = Path('out/soong/.intermediates') / module_dir / 'init_first_stage.pbam00'
objects = list(intermediates.glob('android_ramdisk_arm64*/obj/**/metadata_exec.o'))
if len(objects) != 1:
    ap.error(f'expected one arm64 ramdisk metadata object under {intermediates}, found {len(objects)}')
obj = objects[0]
base = intermediates / obj.relative_to(intermediates).parts[0]
link = base/'unstripped/init'
with tempfile.TemporaryDirectory(prefix='a5-pixelos-stage-') as tmp:
    tmp = Path(tmp)
    commands = subprocess.check_output(['prebuilts/build-tools/linux-x86/bin/ninja','-f','out/combined-custom_PBAM00.ninja','-t','commands','-s',str(obj),str(link)],text=True).splitlines()
    assert len(commands)==2
    new_obj = str(tmp/'metadata_exec.o')
    cc = shlex.split(commands[0]); assert cc[0]=='PWD=/proc/self/cwd' and cc[-1]==str(module_dir/'metadata_exec.cpp')
    cc[-1] = str(tools.parent/'src/bootinit/metadata_exec.cpp')
    cc[cc.index('-o')+1] = new_obj; cc[cc.index('-MF')+1]=new_obj+'.d'
    subprocess.run(cc[1:],check=True)
    ld = shlex.split(commands[1]); rsp = Path(str(link)+'.rsp').read_text()
    assert rsp.split().count(str(obj))==1
    (tmp/'link.rsp').write_text(rsp.replace(str(obj),new_obj))
    ld[ld.index('@'+str(link)+'.rsp')]='@'+str(tmp/'link.rsp'); ld[ld.index('-o')+1]=str(tmp/'init')
    subprocess.run(ld,check=True)
    subprocess.run([str(Path(ld[0]).parent/'llvm-strip'),'--strip-all',str(tmp/'init')],check=True)
    new_init=(tmp/'init').read_bytes()
    repl=[(name,fields,new_init if name=='init' else data) for name,fields,data in entries if name!='a5diag']
    packed = gzip.compress(helper['cpio_write'](repl),mtime=0)
    assert [(n,b) for n,_,b in helper['cpio_read'](gzip.decompress(packed))]==[(n,b) for n,_,b in repl]
    args = m['cmdline'].removeprefix('rdinit=/a5diag ').split()
    guard = f'a5bootguard={a.bootguard_seconds}'
    old_guard = f"a5bootguard={m['bootguard_seconds']}"
    assert [arg for arg in args if arg.startswith('a5bootguard=')] == [old_guard]
    args[args.index(old_guard)] = guard
    if a.quiet_console:
        assert args.count('initcall_debug') == args.count('loglevel=8') == 1
        args.remove('initcall_debug')
        args[args.index('loglevel=8')] = 'loglevel=4'
    cmd = ' '.join(args)
    if a.cache_trace:
        assert a.kernel_out and b'A5CACHE1 ' in image
        cmd+=' a5cachetrace=1'
    assert len(cmd.encode('ascii')) < 512 and guard in cmd.split() and not any(t.startswith('rdinit=') for t in cmd.split())
    (tmp/'kernel').write_bytes(k); (tmp/'rd').write_bytes(packed)
    version='.'.join(str((osbits>>shift)&127) for shift in (25,18,11))
    patch=f'{2000+((osbits>>4)&127):04d}-{osbits&15:02d}'
    subprocess.run(['python3','system/tools/mkbootimg/mkbootimg.py','--header_version','0','--base','0x80000000','--kernel_offset','0x8000','--ramdisk_offset','0x1000000','--second_offset','0','--tags_offset','0x100','--pagesize',str(page),'--kernel',str(tmp/'kernel'),'--ramdisk',str(tmp/'rd'),'--cmdline',cmd,'--os_version',version,'--os_patch_level',patch,'--output',str(tmp/img)],check=True)
    boot=(tmp/img).read_bytes()
    assert boot[page:page+ks]==k and boot[start:start+len(packed)]==packed and boot[64:576].split(b'\0')[0].decode()==cmd and len(boot)<=len(old)
    raw=boot.ljust(len(old),b'\0'); dest.mkdir(exist_ok=False)
    (dest/img).write_bytes(raw); (dest/'ramdisk.gz').write_bytes(packed)
    m.pop('early_logger_sha256'); m.update(image_sha256=sha(raw),prior_probe_sha256=sha(old),ramdisk_sha256=sha(packed),system_init_sha256=sha(new_init),changed_ramdisk_entries=['fstab.qcom','init'],added_ramdisk_entries=[],bootguard_seconds=a.bootguard_seconds,cmdline=cmd,purpose='PixelOS direct boot, ACK vendor paths and post-mount cache tracing')
    (dest/'manifest.json').write_text(json.dumps(m,indent=2)+'\n'); print(m['image_sha256'])
