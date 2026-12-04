#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Build A5's ACK wcn36xx driver loader and hash-indexed runtime overlay.

This adapts only the driver lifetime. It does not implement a vendor Wi-Fi HAL,
provision an address, connect to a network, or write device partitions.
"""
import argparse,hashlib,json,shlex,shutil,subprocess,tempfile
from pathlib import Path
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--android',type=Path,required=True)
p.add_argument('--vendor',type=Path,required=True)
p.add_argument('--dest',type=Path,required=True)
p.add_argument('--supplicant-bundle',type=Path,help='Include verified real QCA-callback supplicant')
p.add_argument('--base-bundle',type=Path,help='Extend an already verified boot overlay')
a=p.parse_args();android=a.android.resolve();dest=a.dest.resolve()
repo=Path(__file__).resolve().parents[1];source=repo/'src/ackwifi/driver_loader.c'
assert not dest.exists(), 'Preserve previous bundles'
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
if a.base_bundle:
 base=a.base_bundle.resolve();manifest=json.loads((base/'manifest.json').read_text())
 for e in manifest['files']:
  f=base/'root'/e['path'];assert f.is_file() and not f.is_symlink()
  assert f.stat().st_size==e['bytes'] and sha(f)==e['sha256'],e['path']
 shutil.copytree(base,dest)
else:
 dest.mkdir(parents=True);manifest={'files':[]}
entries={e['path']:e for e in manifest['files']}
ninja=android/'prebuilts/build-tools/linux-x86/bin/ninja';graph='out/combined-custom_PBAM00.ninja'
def run(args,**kw):return subprocess.run(args,check=True,cwd=android,**kw)
def output(args):return subprocess.check_output(args,text=True,cwd=android)
db=json.loads(output([ninja,'-f',graph,'-t','compdb','-x','g.cc.ld']))
choices=[v for v in db if '/audio.usb.default/android_vendor_arm64_' in v.get('output','') and '/unstripped/' in v['output']]
assert len(choices)==1
variant=choices[0]['output'].split('/unstripped/')[0]
obj=variant+'/obj/hardware/libhardware/modules/usbaudio/audio_hal.o'
ccs=output([ninja,'-f',graph,'-t','commands','-s',obj]).splitlines();assert len(ccs)==1
clang=android/'prebuilts/clang/host/linux-x86/clang-r596125/bin'
soname='libpbam00_wcn36xx_loader.so'
def add(src,rel,context,mode):
 target=dest/'root'/rel;target.parent.mkdir(parents=True,exist_ok=True)
 shutil.copyfile(src,target);target.chmod(mode)
 entries[rel]={'path':rel,'bytes':target.stat().st_size,'sha256':sha(target),'mode':mode,'context':context}
with tempfile.TemporaryDirectory(prefix='pbam00-wcn36xx-') as tmp:
 tmp=Path(tmp);cc=shlex.split(ccs[0]);assert cc.pop(0)=='PWD=/proc/self/cwd'
 cc[-1]=str(source);cc[cc.index('-o')+1]=str(tmp/'loader.o');cc[cc.index('-MF')+1]=str(tmp/'loader.d')
 cc[-1:-1]=['-Wall','-Wextra','-Werror'];run(cc)
 ld=shlex.split(choices[0]['command']);assert not any(v.startswith('@') or v in ('&&',';') for v in ld)
 objects=[v for v in ld if '/obj/hardware/libhardware/modules/usbaudio/' in v and v.endswith('.o')];assert len(objects)==1
 ld=[str(tmp/'loader.o') if v in objects else v for v in ld]
 lib=tmp/soname;ld[ld.index('-o')+1]=str(lib)
 ld=[v for v in ld if not (not v.startswith('-') and v.endswith('.so') and v!=str(lib) and Path(v).name not in ('libc.so','libm.so','libdl.so','liblog.so'))]
 ld=[v.replace('-Wl,-soname,audio.usb.default.so','-Wl,-soname,'+soname) for v in ld]
 run(ld);run([clang/'llvm-strip','--strip-all',lib])
 symbols=output([clang/'llvm-readelf','--dyn-syms',lib])
 for sym in ['wifi_load_driver','is_wifi_driver_loaded','wifi_unload_driver','wifi_get_fw_path','wifi_change_fw_path']:assert sym in symbols
 add(lib,'vendor/lib64/'+soname,'u:object_r:vendor_file:s0',0o644)
 src=a.vendor.resolve()/'proprietary/bin/hw/android.hardware.wifi@1.0-service'
 target=tmp/src.name;shutil.copyfile(src,target)
 needed=output(['patchelf','--print-needed',target]).splitlines()
 if soname not in needed:run(['patchelf','--add-needed',soname,target])
 needed=output(['patchelf','--print-needed',target]).splitlines()
 assert needed.index(soname)<needed.index('libwifi-hal.so')
 add(target,'vendor/bin/hw/'+target.name,'u:object_r:hal_wifi_default_exec:s0',0o755)
 manifest['wcn36xx_loader']={'module':'libpbam00_wcn36xx_loader','source_sha256':sha(source),'builder_sha256':sha(Path(__file__)),'service_input_sha256':sha(src),'requires_real_wcn36xx_and_valid_mac':True,'legacy_419_forwarding':'RTLD_NEXT original functions','changes_vendor_hal_operations':False,'factory_mac_provisioned':False}
if a.supplicant_bundle:
 sb=a.supplicant_bundle.resolve();sm=json.loads((sb/'manifest.json').read_text())
 assert sm['stub_disabled'] and sm['cfi_preserved']
 assert sm['callback_library']=='//hardware/qcom-caf/wlan/qcwcn:lib_driver_cmd_qcwcn'
 for e in sm['files']:
  assert e['path']=='vendor/bin/hw/wpa_supplicant'
  f=sb/'root'/e['path'];assert f.stat().st_size==e['bytes'] and sha(f)==e['sha256']
  add(f,e['path'],e['context'],e['mode'])
 manifest['supplicant']={'bundle_manifest_sha256':sha(sb/'manifest.json'),
   'callback_library':sm['callback_library'],'cfi_preserved':True,'stub_disabled':True}
overlay=dest/'AckWifiResOverlayPBAM00.apk'
run(['python3',str(Path(__file__).with_name('build-ack-wifi-overlay.py')),
     '--android',str(android),'--dest',str(overlay)])
add(overlay,'vendor/overlay/AckWifiResOverlayPBAM00.apk','u:object_r:vendor_overlay_file:s0',0o644)
overlay.unlink()
manifest['wifi_scan']={'resource':'config_wificondMigrationEnabled','value':False,
 'implementation':'real wificond NL80211 feature masks','association_verified':False}
manifest['files']=list(entries.values());(dest/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
print(json.dumps(manifest['wcn36xx_loader']))
