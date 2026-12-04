#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Rebuild A5 supplicant driver callbacks with the existing exact Android graph.

The normal product selects the same QCA private library through BoardConfig.
This standalone bring-up builder preserves its output, CFI and shared inputs.
It does not modify shared sources, the graph, existing objects or any device.
"""
import argparse,hashlib,json,shlex,shutil,subprocess
from pathlib import Path
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--android',type=Path,required=True)
p.add_argument('--dest',type=Path,required=True)
a=p.parse_args();android=a.android.resolve();dest=a.dest.resolve()
assert not dest.exists(), 'Preserve previous outputs'
repo=Path(__file__).resolve().parents[1]
assert '//hardware/qcom-caf/wlan/qcwcn:lib_driver_cmd_qcwcn' in (repo/'BoardConfig.mk').read_text()
ninja=android/'prebuilts/build-tools/linux-x86/bin/ninja';graph='out/combined-custom_PBAM00.ninja'
def out(args):return subprocess.check_output(args,cwd=android,text=True)
commands=[]
def run(args):
 args=list(map(str,args));commands.append(args);subprocess.run(args,cwd=android,check=True)
def command(target):
 lines=out([ninja,'-f',graph,'-t','commands','-s',target]).splitlines();assert len(lines)==1
 args=shlex.split(lines[0]);assert not any(v in ('&&',';','|') for v in args)
 if args[0]=='PWD=/proc/self/cwd':args.pop(0)
 return args
# These are the already-built vendor ABI/CFI variants, never mainline or host.
variant='out/soong/.intermediates/external/wpa_supplicant_8/wpa_supplicant/wpa_supplicant/android_vendor_arm64_armv8-a_cortex-a53_cfi'
source='external/wpa_supplicant_8/wpa_supplicant/src/drivers/'
qca='hardware/qcom-caf/wlan/qcwcn/wpa_supplicant_8_lib'
qvariant='out/soong/.intermediates/'+qca+'/lib_driver_cmd_qcwcn/android_vendor_arm64_armv8-a_cortex-a53_static'
objnames=['driver_nl80211','driver_nl80211_android']
originals=[variant+'/obj/'+source+n+'.o' for n in objnames]
ccs=[command(n) for n in originals]
assert all('-DANDROID_LIB_STUB' in c for c in ccs), 'Unexpected graph: use the normal product build if already configured'
assert any(x.startswith('-fsanitize=cfi') for x in ccs[0]), 'Preserve original CFI'
dest.mkdir(parents=True);(dest/'obj').mkdir()
sources=[];replacements={}
def compile_one(cc,new_source):
 cc=[x for x in cc if x!='-DANDROID_LIB_STUB']
 obj=dest/'obj'/(Path(new_source).stem+'.o');cc[cc.index('-o')+1]=str(obj);cc[cc.index('-MF')+1]=str(obj)+'.d';cc[-1]=new_source
 run(cc);sources.append(new_source);return obj
for original,cc in zip(originals,ccs):replacements[original]=str(compile_one(cc,cc[-1]))
# The private library inherits wpa cflags. Match its original includes and
# add the same CFI/visibility/ThinLTO instrumentation as the caller.
qobjects=[]
for f in sorted((android/qca).glob('driver_cmd*.c')):
 obj=qvariant+'/obj/'+qca+'/'+f.stem+'.o';cc=command(obj)
 for flag in ccs[0]:
  if flag.startswith(('-fsanitize','-fno-sanitize','-fvisibility','-flto','-fsplit-lto')) and flag not in cc:cc.insert(-1,flag)
 qobjects.append(compile_one(cc,str(f)))
assert len(qobjects)==6
clang=android/'prebuilts/clang/host/linux-x86/clang-r596125/bin'
lib=dest/'lib_driver_cmd_qcwcn.a';run([clang/'llvm-ar','rcs',lib,*qobjects])
link=command(variant+'/unstripped/wpa_supplicant')
rsp_args=[x for x in link if x.startswith('@')];assert len(rsp_args)==1
rsp=android/rsp_args[0][1:];args=shlex.split(rsp.read_text());assert set(originals).issubset(args)
args=[replacements.get(x,x) for x in args]
# Object references precede the real callback archive; shared dependencies
# remain unchanged, including libnl and libdl.
firstlib=next(i for i,x in enumerate(args) if x.endswith('.a'));args.insert(firstlib,str(lib))
newrsp=dest/'supplicant.rsp';newrsp.write_text(shlex.join(args)+'\n')
link[link.index(rsp_args[0])]='@'+str(newrsp);binary=dest/'wpa_supplicant.unstripped';link[link.index('-o')+1]=str(binary)
run(link)
symbols=out([clang/'llvm-nm',binary])
for name in ['wpa_driver_nl80211_driver_cmd','__cfi_check']:assert name in symbols,name
runtime=dest/'root/vendor/bin/hw/wpa_supplicant';runtime.parent.mkdir(parents=True)
shutil.copyfile(binary,runtime);run([clang/'llvm-strip','--strip-all',runtime]);runtime.chmod(0o755)
sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
manifest={'files':[{'path':str(runtime.relative_to(dest/'root')),'bytes':runtime.stat().st_size,'sha256':sha(runtime),'mode':0o755,'context':'u:object_r:hal_wifi_supplicant_default_exec:s0'}],
 'callback_library':'//hardware/qcom-caf/wlan/qcwcn:lib_driver_cmd_qcwcn','stub_disabled':True,'cfi_preserved':True,
 'source_files':{s:sha(android/s) for s in sources},'builder_sha256':sha(Path(__file__)),
 'board_config_sha256':sha(repo/'BoardConfig.mk'),'commands':commands,'input_response_sha256':sha(rsp),'input_response':str(rsp.relative_to(android))}
(dest/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n');print(manifest['files'][0]['sha256'])
