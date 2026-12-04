#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Build A5 real-HAL handoff for both ABIs and extend a verified ACK bundle."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shlex
import shutil
import subprocess
import tempfile

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--soundtrigger', action='store_true', help='Build the genuine sound-trigger HAL handoff instead of primary audio')
p.add_argument('--android', type=Path, default=Path('/root/sheng-pixelos/android'))
p.add_argument('--graphics-bundle', required=True, type=Path)
p.add_argument('--dest', required=True, type=Path)
a = p.parse_args()
android = a.android.resolve()
module = 'sound_trigger.primary.pbam00_ack' if a.soundtrigger else 'audio.primary.pbam00_ack'
property_name = 'ro.hardware.sound_trigger.primary' if a.soundtrigger else 'ro.hardware.audio.primary'
source = Path(__file__).resolve().parents[1]/('src/ackaudio/soundtrigger_handoff.c' if a.soundtrigger else 'src/ackaudio/primary_handoff.c')
base = a.graphics_bundle.resolve()
assert not a.dest.exists()
os.chdir(android)
ninja = str(android/'prebuilts/build-tools/linux-x86/bin/ninja')
graph = 'out/combined-custom_PBAM00.ninja'
database = json.loads(subprocess.check_output([ninja, '-f', graph, '-t', 'compdb', '-x', 'g.cc.ld'], text=True))
manifest = json.loads((base/'manifest.json').read_text())
for entry in manifest['files']:
    file = base/'root'/entry['path']
    assert file.is_file() and not file.is_symlink()
    assert file.stat().st_size == entry['bytes']
    assert hashlib.sha256(file.read_bytes()).hexdigest() == entry['sha256']
shutil.copytree(base, a.dest)
entries = {entry['path']: entry for entry in manifest['files']}
readelf = android/'prebuilts/clang/host/linux-x86/clang-r596125/bin/llvm-readelf'
strip = readelf.with_name('llvm-strip')
for bits, arch, directory in [(64, 'android_vendor_arm64_', 'lib64'), (32, 'android_vendor_arm_', 'lib')]:
    choices = [d for d in database if '/audio.usb.default/' in d.get('output', '') and arch in d['output'] and '/unstripped/' in d['output']]
    assert len(choices) == 1
    template = choices[0]
    variant = template['output'].split('/unstripped/')[0]
    obj = variant+'/obj/hardware/libhardware/modules/usbaudio/audio_hal.o'
    command = subprocess.check_output([ninja, '-f', graph, '-t', 'commands', '-s', obj], text=True).splitlines()
    assert len(command) == 1
    with tempfile.TemporaryDirectory(prefix='pbam00-audio-') as work:
        work = Path(work)
        cc = shlex.split(command[0])
        assert cc.pop(0) == 'PWD=/proc/self/cwd'
        cc[-1] = str(source)
        cc[cc.index('-o')+1] = str(work/'handoff.o')
        cc[cc.index('-MF')+1] = str(work/'handoff.d')
        cc.insert(-1, '-Werror')
        subprocess.run(cc, check=True)
        ld = shlex.split(template['command'])
        assert not any(v.startswith('@') or v in ('&&', ';') for v in ld)
        # Keep target CRT/ABI/linker inputs; replace only this module's code.
        objects = [v for v in ld if '/obj/hardware/libhardware/modules/usbaudio/' in v and v.endswith('.o')]
        assert len(objects) == 1
        ld = [str(work/'handoff.o') if v in objects else v for v in ld]
        output = work/(module+'.so')
        ld[ld.index('-o')+1] = str(output)
        ld = [v for v in ld if not (not v.startswith('-') and v.endswith('.so') and v != str(output) and Path(v).name not in ('libc.so', 'libdl.so', 'liblog.so', 'libm.so'))]
        ld = [v.replace('-Wl,-soname,audio.usb.default.so', '-Wl,-soname,'+module+'.so') for v in ld]
        subprocess.run(ld, check=True)
        subprocess.run([strip, '--strip-all', output], check=True)
        dynamic = subprocess.check_output([readelf, '-d', output], text=True)
        assert module+'.so' in dynamic
        assert 'HMI' in subprocess.check_output([readelf, '--dyn-syms', output], text=True)
        rel = 'vendor/'+directory+'/hw/'+output.name
        target = a.dest/'root'/rel
        shutil.copyfile(output, target)
        target.chmod(0o644)
        entries[rel] = dict(path=rel, bytes=target.stat().st_size, sha256=hashlib.sha256(target.read_bytes()).hexdigest(), mode=0o644, context='u:object_r:vendor_file:s0')
prop = a.dest/'root/vendor/build.prop'
lines = [line for line in prop.read_text().splitlines() if not line.startswith(property_name+'=')]
prop.write_text('\n'.join(lines)+'\n'+property_name+'=pbam00_ack\n')
entries['vendor/build.prop'].update(bytes=prop.stat().st_size, sha256=hashlib.sha256(prop.read_bytes()).hexdigest())
manifest['files'] = list(entries.values())
key = 'soundtrigger_handoff' if a.soundtrigger else 'audio_handoff'
manifest[key] = dict(formal_module=module, source_sha256=hashlib.sha256(source.read_bytes()).hexdigest(), behavior='ENODEV without ALSA; genuine msm8953 HAL forwarding when ALSA exists; no simulated streams')
(a.dest/'manifest.json').write_text(json.dumps(manifest, indent=2)+'\n')
print(json.dumps(manifest[key]))
