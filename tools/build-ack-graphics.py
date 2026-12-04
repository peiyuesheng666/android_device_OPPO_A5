#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Build genuine upstream DRM/mapper4 modules from the existing PBAM00 graph.

Emit a hash-indexed boot-only overlay input; never write a device or partition.
The optional CPU renderer isolates KGSL-independent startup and is diagnostic.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import shlex
import tempfile
import subprocess
import xml.etree.ElementTree as ET

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--android', type=Path, default=Path('/root/sheng-pixelos/android'))
p.add_argument('--dest', type=Path, required=True)
p.add_argument('--jobs', type=int, default=6)
p.add_argument('--software-renderer', action='store_true')
a = p.parse_args()
android, dest = a.android.resolve(), a.dest.resolve()
assert android.joinpath('out/target/product/PBAM00/boot.img').is_file()
assert not dest.exists(), 'Preserve existing bundles; choose a new output directory'
assert 1 <= a.jobs <= 32
os.chdir(android)
ninja = str(android/'prebuilts/build-tools/linux-x86/bin/ninja')
base = android/'out/target/product/PBAM00'
graph = 'out/combined-custom_PBAM00.ninja'
all_targets = subprocess.check_output([ninja, '-f', graph, '-t', 'targets', 'all'], text=True)
targets = [line.rsplit(': ', 1)[0] for line in all_targets.splitlines()]

def find_target(module, leaf, bits=64):
    arch = 'android_vendor_arm64_' if bits == 64 else 'android_vendor_arm_'
    matches = [s for s in targets if f'/{module}/' in s and arch in s
               and not any(tag in s for tag in ('_apex', '_fuzzer', '_hwasan', '_scs')) and s.endswith('/unstripped/'+leaf)]
    assert len(matches) == 1, (module, bits, matches)
    return matches[0]

modules = [
    ('external/drm_hwcomposer/android.hardware.composer.hwc3-service.drm',
     'android.hardware.composer.hwc3-service.drm', 'bin/hw', 64),
    ('external/minigbm/cros_gralloc/gralloc4/android.hardware.graphics.allocator@4.0-service.minigbm_msm',
     'android.hardware.graphics.allocator@4.0-service.minigbm_msm', 'bin/hw', 64),
    ('external/minigbm/cros_gralloc/gralloc4/android.hardware.graphics.mapper@4.0-impl.minigbm_msm',
     'android.hardware.graphics.mapper@4.0-impl.minigbm_msm.so', 'lib64/hw', 64),
    ('external/minigbm/cros_gralloc/gralloc4/android.hardware.graphics.mapper@4.0-impl.minigbm_msm',
     'android.hardware.graphics.mapper@4.0-impl.minigbm_msm.so', 'lib/hw', 32),
    ('external/minigbm/gralloc.minigbm_msm', 'gralloc.minigbm_msm.so', 'lib64/hw', 64),
    ('external/minigbm/gralloc.minigbm_msm', 'gralloc.minigbm_msm.so', 'lib/hw', 32),
    ('external/libdrm/libdrm', 'libdrm.so', 'lib64', 64),
    ('external/libdrm/libdrm', 'libdrm.so', 'lib', 32),
]
if a.software_renderer:
    modules.append(('external/mesa3d/src/gallium/targets/lavapipe/vulkan.lvp', 'vulkan.lvp.so', 'lib64/hw', 64))
selected = [(find_target(mod, leaf, bits), directory+'/'+leaf, bits) for mod, leaf, directory, bits in modules]
# Serialize graph mutations/builds with the existing full-build entry.
import fcntl
lock = open('/tmp/pbam00-full-build.lock', 'w')
fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
subprocess.run([ninja, '-f', graph, '-j'+str(a.jobs), *[s[0] for s in selected]], check=True)
dest.mkdir(parents=True)
root = dest/'root'
root.mkdir()
readelf = android/'prebuilts/clang/host/linux-x86/clang-r596125/bin/llvm-readelf'
strip = readelf.with_name('llvm-strip')
entries = {}
pending = []
resolved = {}
llndk = set((base/'system/etc/llndk.libraries.txt').read_text().splitlines()) | {'libc.so', 'libm.so', 'libdl.so'}

def add(src, rel, bits, context='u:object_r:vendor_file:s0'):
    target = root/'vendor'/rel
    if rel in entries:
        return
    target.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(src, target)
    if target.read_bytes().startswith(b'\x7fELF'):
        if rel == 'lib64/hw/vulkan.lvp.so':
            symbols = dest/'symbols/vendor'/rel
            symbols.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(src, symbols)
        subprocess.run([strip, '--strip-all', target], check=True)
        pending.append((target, bits))
    executable = rel.startswith('bin/')
    if executable:
        context = ('u:object_r:hal_graphics_composer_default_exec:s0' if 'composer' in rel else
                   'u:object_r:hal_graphics_allocator_default_exec:s0')
    elif rel.endswith('.so'):
        context = 'u:object_r:same_process_hal_file:s0'
    mode = 0o755 if executable else 0o644
    target.chmod(mode)
    entries[rel] = dict(path='vendor/'+rel, bytes=target.stat().st_size,
                        sha256=hashlib.sha256(target.read_bytes()).hexdigest(), mode=mode, context=context)

a5_lavapipe = {}
for target, rel, bits in selected:
    source = android/target
    if rel == 'lib64/hw/vulkan.lvp.so':
        # Reuse the installed Soong variant's exact compile/link dependencies.
        # The formal A5 module in src/ackgraphics builds the same adapter.
        adapter = Path(__file__).resolve().parents[1]/'src/ackgraphics/lavapipe_sw_loader.c'
        pipe_object = next(t for t in targets if
            '/pipe_loader_static/android_vendor_arm64_' in t and t.endswith('/pipe_loader_sw.o'))
        commands = subprocess.check_output([ninja, '-f', graph, '-t', 'commands', '-s',
                                            pipe_object, target], text=True).splitlines()
        assert len(commands) == 2
        with tempfile.TemporaryDirectory(prefix='pbam00-lavapipe-') as work:
            temp = Path(work)
            cc = shlex.split(commands[0])
            assert cc.pop(0) == 'PWD=/proc/self/cwd'
            cc[-1] = str(adapter)
            cc[cc.index('-o')+1] = str(temp/'loader.o')
            cc[cc.index('-MF')+1] = str(temp/'loader.d')
            cc[-1:-1] = ['-Iexternal/mesa3d/src/gallium/auxiliary/pipe-loader']
            subprocess.run(cc, check=True)
            # Ninja removes rsp files after normal successful links. compdb -x
            # expands the graph's exact response binding even when it is absent.
            database = json.loads(subprocess.check_output(
                [ninja, '-f', graph, '-t', 'compdb', '-x', 'g.cc.ld'], text=True))
            links = [entry for entry in database if entry.get('output') == target]
            assert len(links) == 1
            ld = shlex.split(links[0]['command'])
            assert not any(arg.startswith('@') or arg in ('&&', ';') for arg in ld)
            layout_source = adapter.with_name('lavapipe_ahb_layout.c')
            image_object = next(t for t in targets if '/lavapipe_st/android_vendor_arm64_' in t
                                and t.endswith('/lvp_image.o'))
            image_command = subprocess.check_output([ninja, '-f', graph, '-t', 'commands', '-s',
                                                     image_object], text=True).splitlines()
            assert len(image_command) == 1
            layout_cc = shlex.split(image_command[0])
            assert layout_cc.pop(0) == 'PWD=/proc/self/cwd'
            layout_cc[-1] = str(layout_source)
            layout_cc[layout_cc.index('-o')+1] = str(temp/'ahb-layout.o')
            layout_cc[layout_cc.index('-MF')+1] = str(temp/'ahb-layout.d')
            subprocess.run(layout_cc, check=True)
            ld[1:1] = [str(temp/'loader.o'), str(temp/'ahb-layout.o'),
                       '-Wl,--wrap=lvp_BindImageMemory2', '-Wl,--wrap=lvp_image_init']
            ld[ld.index('-o')+1] = str(temp/'vulkan.lvp.so')
            subprocess.run(ld, check=True)
            add(temp/'vulkan.lvp.so', rel, bits)
            a5_lavapipe = {'adapter_sha256': hashlib.sha256(adapter.read_bytes()).hexdigest(),
                           'ahb_layout_sha256': hashlib.sha256(layout_source.read_bytes()).hexdigest(),
                           'formal_module': 'vulkan.lvp.pbam00',
                           'platform_link_target': target}
    else:
        add(source, rel, bits)
while pending:
    target, bits = pending.pop()
    needed = re.findall(r'\(NEEDED\).*?\[([^\]]+)\]', subprocess.check_output([readelf, '-d', target], text=True))
    lib = 'lib64' if bits == 64 else 'lib'
    for soname in needed:
        rel = lib+'/'+soname
        if rel in entries:
            continue
        # Native minigbm and the reporter are always owned by this bundle.
        mandatory = soname in {'libminigbm_gralloc_msm.so', 'drm_hwcomposer_atom_reporter.so'}
        installed = [base/'vendor'/rel]
        existing = next((x for x in installed if x.is_file()), None)
        if existing and not mandatory:
            resolved[str(target.relative_to(root))+':'+soname] = str(existing)
            continue
        if soname in llndk:
            resolved[str(target.relative_to(root))+':'+soname] = 'platform LLNDK; provided by the system/APEX linker namespace'
            continue
        module = soname.removesuffix('.so')
        source = android/find_target(module, soname, bits)
        if not source.is_file():
            subprocess.run([ninja, '-f', graph, '-j'+str(a.jobs), str(source.relative_to(android))], check=True)
        add(source, rel, bits)

# HIDL scans every matching mapper library. Cover the installed QTI entry too,
# so directory enumeration cannot silently select the old ION mapper.
for bits in (64, 32):
    lib = 'lib64' if bits == 64 else 'lib'
    native = root/'vendor'/lib/'hw/android.hardware.graphics.mapper@4.0-impl.minigbm_msm.so'
    add(native, lib+'/hw/android.hardware.graphics.mapper@4.0-impl-qti-display.so', bits)

# Replace the old service declarations and the aggregate graphics contracts.
# Both replacements are in the boot overlay; physical vendor stays untouched.
rc = (android/'external/drm_hwcomposer/hwc3/hwc3-drm.rc').read_text()
add_rc = (android/'external/minigbm/cros_gralloc/gralloc4/android.hardware.graphics.allocator@4.0-service.minigbm_msm.rc').read_text()
texts = {
    'etc/init/init.pbam00.display.rc': rc,
    'etc/init/vendor.qti.hardware.display.allocator-service.rc': add_rc,
}
manifest = ET.parse(base/'vendor/etc/vintf/manifest.xml').getroot()
for hal in list(manifest):
    if hal.tag == 'hal' and hal.findtext('name') in {
        'android.hardware.graphics.composer', 'android.hardware.graphics.allocator',
        'android.hardware.graphics.mapper', 'vendor.qti.hardware.display.allocator',
        'vendor.qti.hardware.display.mapper'}:
        manifest.remove(hal)
for rel in ['external/drm_hwcomposer/hwc3/hwc3-drm.xml',
            'external/minigbm/cros_gralloc/gralloc4/android.hardware.graphics.allocator@4.0.xml',
            'external/minigbm/cros_gralloc/gralloc4/android.hardware.graphics.mapper@4.0.xml']:
    for hal in ET.parse(android/rel).getroot():
        manifest.append(hal)
ET.indent(manifest)
texts['etc/vintf/manifest.xml'] = ET.tostring(manifest, encoding='unicode')+'\n'
props = (base/'vendor/build.prop').read_text()
values = {'ro.hardware.gralloc': 'minigbm_msm', 'ro.hardware.hwcomposer': 'drm'}
if a.software_renderer:
    # Match configs/ack/graphics.mk. Lavapipe implements sync-FD semaphore
    # import/export required by RenderEngine; SwiftShader does not.
    values.update({'ro.hardware.egl': 'angle', 'ro.hardware.vulkan': 'lvp',
                   'debug.renderengine.backend': 'skiavkthreaded'})
lines = [line for line in props.splitlines() if line.partition('=')[0] not in values]
texts['build.prop'] = '\n'.join(lines+[key+'='+value for key, value in values.items()])+'\n'
for rel, content in texts.items():
    src = dest/'text-input'
    src.write_text(content)
    add(src, rel, 0, 'u:object_r:vendor_configs_file:s0' if rel.startswith('etc/') else 'u:object_r:vendor_file:s0')
(dest/'text-input').unlink()
if a.software_renderer:
    overlay = dest/'AckSoftwareDisplayResOverlayPBAM00.apk'
    subprocess.run(['python3', str(Path(__file__).with_name('build-ack-display-overlay.py')),
                    '--android', str(android), '--dest', str(overlay)], check=True)
    add(overlay, 'overlay/AckSoftwareDisplayResOverlayPBAM00.apk', 0,
        'u:object_r:vendor_overlay_file:s0')
    overlay.unlink()
index = {'renderer': 'lavapipe-diagnostic' if a.software_renderer else 'external',
         'modules': modules, 'a5_lavapipe': a5_lavapipe, 'files': list(entries.values()), 'resolved_dependencies': resolved,
         'note': 'CPU renderer and 64-bit Vulkan are bring-up only; GPU and 32-bit renderer acceptance pending.'}
(dest/'manifest.json').write_text(json.dumps(index, indent=2)+'\n')
print('ACK_GRAPHICS_BUNDLE', dest, len(entries), sum(x['bytes'] for x in entries.values()))
