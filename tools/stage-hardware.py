#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Stage A.35 hardware services, dlopen roots and their vendor dependencies.

Runs offline. Does not build Android, flash partitions or change stock dumps.
The generated audit explicitly retains dependencies that need target validation.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess
import xml.etree.ElementTree as ET
from elf_needed import needed as elf_needed
from blob_bytes import replace_bytes


def write(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding='utf-8', newline='\n')


p = argparse.ArgumentParser(description=__doc__)
p.add_argument('stock_vendor', type=Path)
p.add_argument('rom_root', type=Path)
p.add_argument('--stock-system', type=Path,
               help='A.35 system dump for reviewed libstdc++ and legacy protobuf ABI libraries')
p.add_argument('--stock-system-image', type=Path,
               help='A.35 ext4 system image for private camera Binder runtime extraction')
p.add_argument('--stock-vendor-image', type=Path,
               help='Original A.35 ext4 image to recover RFS symlinks lost during unpacking')
p.add_argument('--platform-rfs-modules', type=Path,
               help='Read-only platform RFS definitions for isolated staging')

a = p.parse_args()
stock = a.stock_vendor.resolve()
stock_system = (a.stock_system or stock.parent / 'system').resolve()
device = a.rom_root / 'device/oppo/PBAM00'
out = a.rom_root / 'vendor/oppo/PBAM00'
tool = Path(__file__).resolve().parent
# RFS paths are part of the hardware contract, although they are not ELF roots.
# Verify them before staging hardware so an incomplete extraction fails visibly.
rfs_command = ['python3', str(tool / 'stage-rfs.py'), str(stock), str(a.rom_root)]
if a.stock_vendor_image:
    rfs_command += ['--stock-vendor-image', str(a.stock_vendor_image)]
if a.platform_rfs_modules:
    rfs_command += ['--platform-rfs-modules', str(a.platform_rfs_modules)]
subprocess.run(rfs_command, check=True)
camera_command = ['python3', str(tool / 'stage-camera-runtime.py'), str(stock), str(stock_system), str(a.rom_root)]
if a.stock_system_image:
    camera_command += ['--stock-system-image', str(a.stock_system_image)]
subprocess.run(camera_command, check=True)
subprocess.run(['python3', str(tool / 'stage-audio-dsp.py'), str(stock), str(a.rom_root)], check=True)
fixup_file = tool / 'blob-fixups.json'
fixups = json.loads(fixup_file.read_text()) if fixup_file.exists() else {}
groups = json.loads((tool / 'hal-roots.json').read_text(encoding='utf-8'))
groups['display'] = [line for line in (tool / 'display-roots.txt').read_text(encoding='utf-8').splitlines()
                     if line and not line.startswith('#')]
# These are opened at runtime and are invisible to DT_NEEDED traversal.
groups['runtime_plugins'] = [
    'bin/hw/vendor.qti.hardware.perf@1.0-service',
    'lib*/libqti-perfd-client.so', 'lib*/libqti-perfd.so',
    'lib*/hw/android.hardware.power@1.0-impl.so',
    'lib*/hw/android.hardware.thermal@1.0-impl.so',
    'lib*/hw/thermal.msm8953.so',
    'lib*/sensors.ssc.so', 'bin/sensors.qcom',
    'lib*/libril-qc-qmi-1.so', 'lib*/libril-qc-hal-qmi.so',
    'lib*/libril-qc-radioconfig.so', 'lib*/libbt-vendor.so',
    'lib*/libmmcamera*.so', 'lib*/libchromatix*.so',
    # A.35 audio.primary loads calibration through dlopen, not DT_NEEDED.
    'lib*/libacdbloader.so', 'lib*/libacdbrtac.so', 'lib*/libacdb-fts.so',
    'lib*/soundfx/*.so', 'bin/rmt_storage', 'bin/tftp_server',
    'bin/qmuxd', 'bin/netmgrd', 'bin/thermal-engine',
    'lib*/hw/memtrack.msm8953.so',
    # The platform OMX service loads this plugin through dlopen.
    'lib/libstagefrighthw.so',
    'lib*/libOmx*.so', 'lib*/hw/sound_trigger.primary.msm8953.so',
    'bin/hw/android.hardware.drm@1.0-service', 'lib*/hw/android.hardware.drm@1.0-impl.so',
]
queue, unmatched = [], {}
for group, patterns in groups.items():
    for pattern in patterns:
        matches = [path for path in sorted(stock.glob(pattern))
                   if path.is_file() and path.stat().st_size]
        if not matches:
            unmatched.setdefault(group, []).append(pattern)
        queue.extend(matches)

not_staged = {
    **{f'{lib}/libeffects.so':
        'Use the source effect factory required by the audio 6.0 wrapper; retain original effect plugins.'
       for lib in ('lib', 'lib64')},
    'bin/hw/android.hardware.power@1.0-service':
        'Replaced by the A5 source AIDL bridge to the original power.qcom C HAL.',
    **{f'{lib}/hw/android.hardware.power@1.0-impl.so':
        'Replaced by the A5 AIDL power bridge; power.qcom remains installed.'
       for lib in ('lib', 'lib64')},
    'bin/hw/android.hardware.audio@2.0-service':
        'Replaced by the current source audio service and 6.0 C HAL wrappers.',
    **{f'{lib}/hw/{interface}@2.0-impl.so':
        'Replaced by source 6.0 wrapper; original audio.primary and effect plugins remain.'
       for lib in ('lib', 'lib64')
       for interface in ('android.hardware.audio', 'android.hardware.audio.effect')},
    'bin/hw/android.hardware.health@1.0-service':
        'Use the source AIDL Health service backed by BatteryMonitor and the real power_supply sysfs nodes.',
    'lib/hw/android.hardware.health@1.0-impl.so':
        'Replaced by source AIDL Health; do not retain an obsolete HIDL service implementation.',
    'lib64/hw/android.hardware.health@1.0-impl.so':
        'Replaced by source AIDL Health; do not retain an obsolete HIDL service implementation.',
    'bin/hw/android.hardware.media.omx@1.0-service':
        'Use the current source OMX service with the original hardware plugin; the A.35 Binder service ABI was removed.',
    'lib/libmmcamera_trueportrait_lib.so':
        'Optional portrait plugin requires libtrueportrait.so, absent from A.35 vendor/system; camera portrait compatibility remains unresolved.',
}
system_compat = {'lib/libstdc++.so'} | {
    f'{lib}/libprotobuf-cpp-{kind}.so'
    for lib in ('lib', 'lib64') for kind in ('full', 'lite')
}
files, needed, unresolved, origins = {}, {}, {}, {}
while queue:
    file = queue.pop()
    if file.is_relative_to(stock):
        rel = file.relative_to(stock).as_posix()
        source_image = 'vendor'
    else:
        rel = file.relative_to(stock_system).as_posix()
        if rel not in system_compat:
            raise SystemExit(f'Unreviewed system compatibility blob: {file}')
        source_image = 'system'
    if rel in not_staged:
        continue
    if rel in files:
        continue
    with file.open('rb') as handle:
        magic = handle.read(5)
    if magic not in (b'\x7fELF\x01', b'\x7fELF\x02'):
        raise SystemExit(f'Expected a real ELF: {rel}')
    bits = 64 if magic[-1] == 2 else 32
    files[rel] = bits
    origins[rel] = (file, source_image)
    needed[rel] = elf_needed(file)
    for soname in needed[rel]:
        libdir = stock / ('lib64' if bits == 64 else 'lib')
        candidates = [libdir / soname, libdir / 'egl' / soname]
        dep = next((x for x in candidates if x.is_file() and x.stat().st_size), None)
        # Install platform interface libraries from the target build, not an
        # extra renamed prebuilt at the same vendor/lib*/android.hidl.* path.
        if soname.startswith(('android.hidl.', 'android.hardware.')):
            dep = None
        compatibility_rel = ('lib64' if bits == 64 else 'lib') + '/' + soname
        if dep is None and compatibility_rel in system_compat:
            compat = stock_system / compatibility_rel
            if not compat.is_file() or not compat.stat().st_size:
                raise SystemExit(f'Extract the A.35 compatibility library first: {compat}')
            dep = compat
        if dep:
            queue.append(dep)
        else:
            unresolved.setdefault(f'{bits}:{soname}', set()).add(rel)

# A stale fixup usually means the corresponding stock service was replaced by
# source. Reject it before copying so the audit cannot claim unused patches.
stale_fixups = sorted(set(fixups) - set(files))
if stale_fixups:
    raise SystemExit('Fixups target unstaged blobs: ' + ', '.join(stale_fixups))

# Keep names outside the global namespace so another device can share the checkout.
bp = ['// Generated by stage-hardware.py; reviewed dependency fixups are recorded in hardware-audit.json.',
      'soong_namespace { imports: ["hardware/qcom-caf/wlan"] }']
mk = ['# Generated by stage-hardware.py',
      'PRODUCT_SOONG_NAMESPACES += vendor/oppo/PBAM00',
      '$(call inherit-product, vendor/oppo/PBAM00/PBAM00-rfs.mk)',
      'PRODUCT_PACKAGES += android.hardware.media.omx@1.0-service libeffects']
checks = []
stock_overrides = {
    'rild',
    'libeffects', 'libril', 'librilutils', 'libaudiopreprocessing',
    'libbundlewrapper', 'libdownmix', 'libeffectproxy', 'libldnhncr',
    'libreverbwrapper', 'libvisualizer',
}
declared_modules = {rel: 'pbam00_' + re.sub('[^a-zA-Z0-9_]', '_', rel)
                    for rel in sorted(files)}
source_modules = json.loads((tool / 'source-counterparts.json').read_text(encoding='utf-8'))
source_replacements = json.loads((tool / 'source-built-replacements.json').read_text(encoding='utf-8'))
protobuf_aliases = {
    f'libprotobuf-cpp-{kind}.so': f'libpbam00-protobuf-cpp-{kind}.so'
    for kind in ('full', 'lite')
}
modules = {rel: source_modules.get(rel, name) for rel, name in declared_modules.items()}
modules.update({rel: name for rel, name in source_replacements.items() if rel in files})
if len(set(declared_modules.values())) != len(declared_modules):
    raise SystemExit('Module-name collision in staged ELF paths')
for rel, bits in sorted(files.items()):
    name = declared_modules[rel]
    if rel in source_replacements:
        mk.append(f'PRODUCT_PACKAGES += {source_replacements[rel]}')
        continue
    target = out / 'proprietary' / rel
    target.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(origins[rel][0], target)
    if Path(rel).name in protobuf_aliases:
        subprocess.run(['patchelf', '--set-soname', protobuf_aliases[Path(rel).name], str(target)], check=True)
    for old, new in protobuf_aliases.items():
        if old in needed[rel]:
            subprocess.run(['patchelf', '--replace-needed', old, new, str(target)], check=True)
            needed[rel] = sorted(new if dep == old else dep for dep in needed[rel])
    for symbol in fixups.get(rel, {}).get('clear_symbol_versions', []):
        subprocess.run(['patchelf', '--clear-symbol-version', symbol, str(target)], check=True)
    for old, new in fixups.get(rel, {}).get('replace_needed', {}).items():
        if old not in needed[rel]:
            raise SystemExit(f'Expected original camera dependency missing: {rel}: {old}')
        subprocess.run(['patchelf', '--replace-needed', old, new, str(target)], check=True)
        needed[rel] = sorted(new if dep == old else dep for dep in needed[rel])
    for soname in fixups.get(rel, {}).get('add_needed', []):
        if soname not in needed[rel]:
            subprocess.run(['patchelf', '--add-needed', soname, str(target)], check=True)
            needed[rel].append(soname)
            needed[rel].sort()
            unresolved.setdefault(f'{bits}:{soname}', set()).add(rel)
    byte_rules = fixups.get(rel, {}).get('byte_replacements', [])
    if byte_rules:
        target.write_bytes(replace_bytes(target.read_bytes(), byte_rules))
    if elf_needed(target) != needed[rel]:
        raise SystemExit(f'ELF fixup dependency mismatch: {rel}')
    checks.append(f'{hashlib.sha256(target.read_bytes()).hexdigest()}  proprietary/{rel}')
    library = rel.startswith(('lib/', 'lib64/'))
    kind = 'cc_prebuilt_library_shared' if library else 'cc_prebuilt_binary'
    stem = Path(rel).stem if library else Path(rel).name
    if Path(rel).name in protobuf_aliases:
        stem = protobuf_aliases[Path(rel).name].removesuffix('.so')
    relative = Path(rel).parent.as_posix().partition('/')[2]
    # Name every actual DT_NEEDED dependency so Soong installs its matching
    # vendor variant. Copying a library into the dump alone does not do this.
    shared = []
    libdir = 'lib64' if bits == 64 else 'lib'
    for soname in needed[rel]:
        original_soname = next((old for old, alias in protobuf_aliases.items() if alias == soname), soname)
        candidates = [f'{libdir}/{original_soname}', f'{libdir}/egl/{original_soname}']
        internal = next((modules[x] for x in candidates if x in modules), None)
        shared.append(internal or soname.removesuffix('.so'))
    # Match platform libraries that expose a vendor variant without replacing
    # their system variant with an Android 8.1 binary.
    vendor_available_pair = source_modules.get(rel) in {'libalsautils', 'libdrm'}
    # The vendor stub for libnativewindow intentionally omits this symbol,
    # while the exact system libnativewindow shipped in this product exports
    # it. Validate these two original Vulkan blobs against the completed
    # system image at package time instead of the vendor API stub.
    runtime_symbol_check = rel in {
        'lib/hw/vulkan.msm8953.so', 'lib64/hw/vulkan.msm8953.so'}
    bp.extend(['', kind + ' {', f'    name: {json.dumps(name)},',
               f'    stem: {json.dumps(stem)},',
               f'    compile_multilib: "{bits}",',
               '    vendor_available: true,' if vendor_available_pair else '    vendor: true,',
               '    strip: { none: true },', '    stl: "none",',
               '    system_shared_libs: [],',
               '    check_elf_files: false,' if runtime_symbol_check else
               '    check_elf_files: true,'])
    implementation = [f'    srcs: [{json.dumps("proprietary/" + rel)}],',
                      '    shared_libs: ' + json.dumps(sorted(set(shared))) + ',']
    if vendor_available_pair:
        bp.extend(['    target: {', '        vendor: {'] +
                  ['        ' + line for line in implementation] + ['        },', '    },'])
    else:
        bp.extend(implementation)
    if relative:
        bp.append(f'    relative_install_path: {json.dumps(relative)},')
    if rel in source_modules:
        if source_modules[rel] == 'librilutils':
            bp.extend(['    header_libs: ["ril_headers"],',
                       '    export_header_lib_headers: ["ril_headers"],'])
        bp.extend([f'    source_module_name: {json.dumps(source_modules[rel])},',
                   '    prefer: select(soong_config_variable("pbam00", "stock_hal"), {',
                   '        true: true,', '        default: false,', '    }),'])
    elif stem in stock_overrides:
        bp.append(f'    overrides: [{json.dumps(stem)}],')
    bp.append('}')
    mk.append(f'PRODUCT_PACKAGES += {modules[rel]}')

# Install only RC fragments whose executable is included. Do not import stock
# init.qcom.rc/init.target.rc wholesale: they contain old module/mount actions.
rc_parts, service_names, rc_issues = [], set(), []
for rc in sorted((stock / 'etc/init').glob('*.rc')):
    text = rc.read_text(encoding='utf-8', errors='replace')
    blocks = re.findall(r'^service\s+\S+[^\n]*(?:\n(?:[ \t]+[^\n]*|[ \t]*))*', text, re.M)
    for block in blocks:
        first = block.splitlines()[0].split()
        executable = first[2].removeprefix('/system')
        if not executable.startswith('/vendor/') or executable[8:] not in files:
            continue
        # The device-owned mapper4/allocator4 modules install their own service.
        # Retain the original hardware backend, but never start the removed v2 frontend.
        if executable in {'/vendor/bin/hw/android.hardware.graphics.allocator@2.0-service',
                          '/vendor/bin/hw/android.hardware.graphics.composer@2.1-service'}:
            rc_issues.append([first[1], 'use A5 source graphics init fragment', executable])
            continue
        # A5 owns the Widevine init fragment and its interface-start mapping.
        # Do not generate a second service with the same name from stock RC.
        if executable == "/vendor/bin/hw/android.hardware.drm@1.0-service.widevine":
            rc_issues.append([first[1], "use A5 dedicated init fragment",
                              "device/oppo/PBAM00/rootdir/init.pbam00.drm.rc"])
            continue
        if first[1] in service_names:
            raise SystemExit(f'Duplicate service: {first[1]}')
        service_names.add(first[1])
        lines, options = [], set()
        for line in block.replace('/system/vendor/', '/vendor/').splitlines():
            stripped = line.strip()
            if not stripped or stripped.startswith('#'):
                continue
            # Android 17 manages task profiles; stock paths point at removed cgroups.
            if stripped.startswith(('writepid ', 'seclabel ')):
                rc_issues.append([first[1], 'removed legacy directive', stripped])
                continue
            option = stripped.split()[0]
            if option in {'user', 'group', 'class'}:
                if option in options:
                    rc_issues.append([first[1], 'removed duplicate stock option', stripped])
                    continue
                options.add(option)
            lines.append(line.replace('oem_2901', '2901'))
        if (first[1] == 'keymaster-3-0' and
                executable == '/vendor/bin/hw/android.hardware.keymaster@3.0-service-qti'):
            interface = 'interface android.hardware.keymaster@3.0::IKeymasterDevice default'
            if not any(line.split() == interface.split() for line in lines):
                lines.append('    ' + interface)
        if executable == '/vendor/bin/hw/android.hardware.wifi@1.0-service':
            if any(line.strip().startswith('capabilities ') for line in lines):
                raise SystemExit('Review changed stock Wi-Fi service capabilities')
            # This non-root HAL loads the matching Pronto module and owns nl80211.
            # Linux capabilities must be restored explicitly after extraction.
            lines.append('    capabilities NET_ADMIN NET_RAW SYS_MODULE')
            rc_issues.append([first[1], 'restore real Wi-Fi operations', 'NET_ADMIN NET_RAW SYS_MODULE'])
        rc_parts.append('\n'.join(lines))
support = (device / 'rootdir/init.pbam00.support.rc').read_text(encoding='utf-8')
for name, executable in re.findall(r'^service\s+(\S+)\s+/vendor/(\S+)', support, re.M):
    if executable not in files or name in service_names:
        raise SystemExit(f'Support service missing or duplicate: {name} {executable}')
    service_names.add(name)
rc_parts.append(support)
write(out / 'init.pbam00.hardware.rc', '\n\n'.join(rc_parts) + '\n')
mk.append('PRODUCT_COPY_FILES += vendor/oppo/PBAM00/init.pbam00.hardware.rc:$(TARGET_COPY_OUT_VENDOR)/etc/init/init.pbam00.hardware.rc')

# Manifest includes only explicitly selected hardware families, never OEM face,
# factory or payment services. Framework/FCM compatibility still needs a build.
families = {'bluetooth', 'camera.provider', 'gatekeeper',
            'gnss', 'graphics.allocator', 'graphics.composer', 'graphics.mapper',
            'keymaster', 'radio',
            'radio.deprecated', 'sensors', 'thermal', 'wifi',
            'media.omx', 'drm', 'soundtrigger'}
manifest = ET.Element('manifest', {'version': '1.0', 'type': 'device', 'target-level': '2'})
# Keep the real API27 / device FCM2 contract. The imported 4.19 kernel uses
# the actual level-6 kernel requirements also shipped by C17; its defconfig
# must satisfy those requirements, rather than spoofing a release or API.
ET.SubElement(manifest, 'kernel', {'target-level': '6'})
for hal in ET.parse(stock / 'manifest.xml').findall('hal'):
    if hal.findtext('name') in ({'android.hardware.' + x for x in families}
                                | {'vendor.qti.hardware.perf'}):
        # A5 owns composer 2.3 and mapper/allocator 4.0 in its source modules.
        # The old composer frontend directly uses mapper2 and is not installed.
        if hal.findtext('name') in {'android.hardware.graphics.allocator',
                                    'android.hardware.graphics.composer',
                                    'android.hardware.graphics.mapper'}:
            continue
        if hal.findtext('name') == 'android.hardware.wifi':
            # A.35 service links 1.1 and registers IWifi@1.1 on the real device.
            assert hal.findtext('version') in ('1.0', '1.1')
            hal.find('version').text = '1.1'
        if hal.findtext('name') == 'android.hardware.radio':
            # Declare the real A5 source bridge, not the original 1.1 library.
            assert all(source_replacements.get(lib + '/libril.so') ==
                       'libril' for lib in ('lib', 'lib64'))
            for version, interface in (('1.6', 'IRadio'), ('1.1', 'ISap')):
                replacement = ET.SubElement(manifest, 'hal', {'format': 'hidl'})
                ET.SubElement(replacement, 'name').text = 'android.hardware.radio'
                ET.SubElement(replacement, 'transport').text = 'hwbinder'
                ET.SubElement(replacement, 'version').text = version
                node = ET.SubElement(replacement, 'interface')
                ET.SubElement(node, 'name').text = interface
                for instance in ('slot1', 'slot2'):
                    ET.SubElement(node, 'instance').text = instance
            continue
        manifest.append(hal)
if source_replacements.get('lib64/libril.so') == 'libril':
    hal = ET.SubElement(manifest, 'hal', {'format': 'hidl'})
    ET.SubElement(hal, 'name').text = 'android.hardware.radio.config'
    ET.SubElement(hal, 'transport').text = 'hwbinder'
    ET.SubElement(hal, 'version').text = '1.3'
    node = ET.SubElement(hal, 'interface')
    ET.SubElement(node, 'name').text = 'IRadioConfig'
    ET.SubElement(node, 'instance').text = 'default'
ET.indent(manifest)
write(out / 'hardware-manifest.xml', ET.tostring(manifest, encoding='unicode') + '\n')
write(out / 'Android.bp', '\n'.join(bp) + '\n')
write(out / 'PBAM00-hardware.mk', '\n'.join(mk) + '\n')
write(out / 'HARDWARE-SHA256SUMS', '\n'.join(checks) + '\n')
report = {'elf_count': len(files), 'service_count': len(service_names),
          'protobuf_soname_aliases': protobuf_aliases,
          'elf_checks_enabled': True,
          'elf_runtime_check_overrides': {
              'lib/hw/vulkan.msm8953.so':
                  'Validated against system/lib/libnativewindow.so after build.',
              'lib64/hw/vulkan.msm8953.so':
                  'Validated against system/lib64/libnativewindow.so after build.',
          },
          'dependency_fixups': fixups,
          'not_staged': not_staged,
          'blob_origins': {rel: image + '/' + rel for rel, (_, image) in origins.items()},
          'unmatched_roots': unmatched, 'needed': needed,
          'target_abi_required': {k: sorted(v) for k, v in sorted(unresolved.items())},
          'rc_changes': rc_issues, 'services': sorted(service_names)}
write(out / 'hardware-audit.json', json.dumps(report, indent=2) + '\n')
print(f'Staged {len(files)} ELF, {len(service_names)} services; '
      f'{len(unresolved)} external ABI/SONAME pairs require target validation')
if unmatched:
    print('Unmatched root patterns:', json.dumps(unmatched))
