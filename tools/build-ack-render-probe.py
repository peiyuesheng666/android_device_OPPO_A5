#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Build A5 rendering or read-only scanout diagnostics with platform CRT/ABI inputs."""
import argparse,json,os,pathlib,shlex,subprocess
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--android',type=pathlib.Path,default=pathlib.Path('/root/sheng-pixelos/android'))
p.add_argument('--dest',type=pathlib.Path,required=True)
p.add_argument('--probe',choices=['render_layout_probe','scanout_probe','anb_layout_probe'],default='render_layout_probe')
a=p.parse_args(); android=a.android.resolve();out=a.dest.resolve();assert not out.exists()
out.parent.mkdir(parents=True,exist_ok=True);os.chdir(android)
n=str(android/'prebuilts/build-tools/linux-x86/bin/ninja');g='out/combined-custom_PBAM00.ninja'
db=json.loads(subprocess.check_output([n,'-f',g,'-t','compdb','-x','g.cc.ld'],text=True))
links=[x for x in db if '/toolbox/' in x.get('output','') and 'android_arm64_' in x['output'] and x['output'].endswith('/unstripped/toolbox')]
assert len(links)==1
ld=shlex.split(links[0]['command']);assert not any(x.startswith('@') or x in ('&&',';') for x in ld)
objs=[x for x in ld if '/obj/system/core/toolbox/' in x and x.endswith('.o')]
template=next(x for x in objs if x.endswith('/getevent.o'))
cc=shlex.split(subprocess.check_output([n,'-f',g,'-t','commands','-s',template],text=True).strip())
assert cc.pop(0)=='PWD=/proc/self/cwd'
cc[-1]=str(pathlib.Path(__file__).resolve().parents[1]/('src/ackgraphics/'+a.probe+'.c'))
cc[cc.index('-o')+1]=str(out)+'.o';cc[cc.index('-MF')+1]=str(out)+'.d'
if a.probe == 'scanout_probe': cc[cc.index('-c'):cc.index('-c')]=['-Iexternal/libdrm/include/drm']
if a.probe == 'anb_layout_probe':
    cc[cc.index('-c'):cc.index('-c')]=['-Iexternal/vulkan-headers/include', '-Iframeworks/native/vulkan/include', '-Ihardware/libhardware/include', '-Isystem/core/libcutils/include', '-Isystem/core/libsystem/include', '-Isystem/core/libutils/include']
subprocess.run(cc,check=True)
ld=[x for x in ld if x not in objs and not (x.endswith('.a') and 'libclang_rt.builtins' not in x) and not (x.endswith('.so') and pathlib.Path(x).name not in ('libc.so','libm.so','libdl.so'))]
ld.insert(1,str(out)+'.o');ld[ld.index('-o')+1]=str(out);subprocess.run(ld,check=True)
print(out)
