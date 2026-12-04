#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Replace only the renderer in a complete A5 ACK graphics bundle."""
import argparse, hashlib, json, shutil
from pathlib import Path
from ack_freedreno import validated_runtime, LIBRARIES
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--base',type=Path,required=True)
p.add_argument('--arm64',type=Path,required=True)
p.add_argument('--arm',type=Path,required=True)
p.add_argument('--dest',type=Path,required=True)
a=p.parse_args()
assert not a.dest.exists()
m=json.loads((a.base/'manifest.json').read_text())
assert m['audio_handoff'] and m['soundtrigger_handoff']
entries=[]
for e in m['files']:
    f=a.base/'root'/e['path']; b=f.read_bytes()
    assert len(b)==e['bytes'] and hashlib.sha256(b).hexdigest()==e['sha256']
    if e['path'].endswith(('/vulkan.lvp.so','/AckSoftwareDisplayResOverlayPBAM00.apk')):continue
    dst=a.dest/'root'/e['path'];dst.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(f,dst)
    dst.chmod(e['mode']);entries.append(e.copy())
renderers={}
for arch in ('arm64','arm'):
    manifest,files=validated_runtime(getattr(a,arch),arch)
    renderers[arch]=manifest
    for name,src in files.items():
        lib='lib64' if arch=='arm64' else 'lib'
        rel='vendor/'+lib+('/egl/' if name!='libgallium_dri.so' else '/')+name
        dst=a.dest/'root'/rel;dst.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(src,dst);dst.chmod(0o644)
        entries.append(dict(path=rel,bytes=dst.stat().st_size,sha256=hashlib.sha256(dst.read_bytes()).hexdigest(),mode=0o644,context='u:object_r:same_process_hal_file:s0'))
# No Vulkan implementation is claimed for A5xx. Existing LVP is absent from the
# immutable view; RenderEngine and HWUI both select real GLES.
props=a.dest/'root/vendor/build.prop'
values={'ro.hardware.egl':'mesa','ro.hardware.vulkan':'none',
        'debug.renderengine.backend':'skiaglthreaded','debug.hwui.renderer':'skiagl'}
lines=[s for s in props.read_text().splitlines() if s.partition('=')[0] not in values]
props.write_text('\n'.join(lines+[k+'='+v for k,v in values.items()])+'\n')
for e in entries:
    if e['path']=='vendor/build.prop':e.update(bytes=props.stat().st_size,sha256=hashlib.sha256(props.read_bytes()).hexdigest())
m.update(renderer='freedreno-gles',files=entries,a5_freedreno=renderers,
    source_commit=__import__('subprocess').check_output(['git','-C',str(Path(__file__).resolve().parent.parent),'rev-parse','HEAD'],text=True).strip(),
    note='A5xx GLES hardware renderer; boot, windows, physical display and performance require real-device acceptance.',
    base_bundle_manifest_sha256=hashlib.sha256((a.base/'manifest.json').read_bytes()).hexdigest())
for key in ('a5_lavapipe','screen_fade','retained_audio_soundtrigger'):m.pop(key,None)
m['modules']=[v for v in m['modules'] if 'lavapipe' not in v[0]]
(a.dest/'manifest.json').write_text(json.dumps(m,indent=2)+'\n')
print('A5 Freedreno bundle:',a.dest,len(entries))
