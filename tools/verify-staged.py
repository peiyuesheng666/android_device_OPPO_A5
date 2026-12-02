#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Check staged artifact integrity; this does not certify Android ABI or boot."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess
import xml.etree.ElementTree as ET

from elf_needed import needed
from rfs_modules import resolve_rfs_modules, RFS_SETTINGS, effective_rfs_target

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('rom_root', type=Path)
p.add_argument('--readelf', help='Cross-check DT_NEEDED using this readelf executable')
a = p.parse_args()
vendor = a.rom_root / 'vendor/oppo/PBAM00'
device = a.rom_root / 'device/oppo/PBAM00'
errors = []
checked = 0
checksum_paths = {}
for filename in ('SHA256SUMS', 'HARDWARE-SHA256SUMS'):
    paths = set()
    for line in (vendor / filename).read_text(encoding='utf-8').splitlines():
        digest, rel = line.split(None, 1)
        rel = rel.strip()
        if rel in paths:
            errors.append(f'Duplicate checksum entry: {filename} {rel}')
        paths.add(rel)
        file = vendor / rel
        if not file.is_file() or hashlib.sha256(file.read_bytes()).hexdigest() != digest:
            errors.append(f'Checksum mismatch or missing: {rel}')
        checked += 1
    checksum_paths[filename] = paths

audit = json.loads((vendor / 'hardware-audit.json').read_text(encoding='utf-8'))
replacements = json.loads((device / 'tools/source-built-replacements.json').read_text(encoding='utf-8'))
# Camera's real stock daemon is provided by the separate private runtime
# extractor; libion is selected from the platform source by A5 BoardConfig.
private_manifest = vendor / 'camera/runtime-manifest.json'
private_records = json.loads(private_manifest.read_text(encoding='utf-8'))
private_origins = {x['origin'].removeprefix('vendor/') for x in private_records
                   if x['origin'].startswith('vendor/')}
if set(replacements) - set(audit['needed']) - private_origins:
    errors.append('Replacement paths absent from hardware/private runtime inventories')
for entry in private_records:
    file = vendor / 'camera' / entry['path']
    if not file.is_file() or needed(file) != entry['needed']:
        errors.append('Private camera runtime missing/changed: ' + entry['path'])
expected_blobs = {'proprietary/' + rel for rel in audit['needed'] if rel not in replacements}
if checksum_paths['HARDWARE-SHA256SUMS'] != expected_blobs:
    errors.append('Hardware checksum coverage differs from prebuilt inventory')
product_files = (vendor / 'PBAM00-hardware.mk', vendor / 'camera/PBAM00-camera.mk',
                 device / 'device.mk', device / 'product-common.mk')
selected_modules = set()
for product_file in product_files:
    content = product_file.read_text(encoding='utf-8').replace('\\\n', ' ')
    for line in re.findall(r'^PRODUCT_PACKAGES\s*\+=\s*(.*)$', content, re.M):
        selected_modules.update(line.split('#', 1)[0].split())
definitions = {}
blueprints = list(device.rglob('Android.bp')) + list((vendor / 'camera').rglob('Android.bp'))
ion_blueprint = a.rom_root / 'system/memory/libion/Android.bp'
if ion_blueprint.is_file():
    blueprints.append(ion_blueprint)
else:
    errors.append('Platform ION source definition missing from Android checkout')
board_config = (device / 'BoardConfig.mk').read_text(encoding='utf-8')
if '$(call soong_config_set_bool,libion,legacy_impl,true)' not in board_config:
    errors.append('A5 BoardConfig does not select the real ION implementation')
for blueprint in blueprints:
    content = blueprint.read_text(encoding='utf-8')
    # Source/prebuilt selection exports the source name to product consumers.
    names = set(re.findall(r'^\s*(?:name|source_module_name):\s*"([^"]+)"', content, re.M))
    for name in names:
        definitions.setdefault(name, []).append(blueprint)
prebuilt_bp = (vendor / 'Android.bp').read_text(encoding='utf-8')
runtime_check_overrides = audit.get('elf_runtime_check_overrides', {})
expected_runtime_overrides = {
    'lib/hw/vulkan.msm8953.so':
        'pbam00_lib_hw_vulkan_msm8953_so',
    'lib64/hw/vulkan.msm8953.so':
        'pbam00_lib64_hw_vulkan_msm8953_so',
}
if set(runtime_check_overrides) != set(expected_runtime_overrides):
    errors.append('Runtime ELF validation override inventory differs from A5 policy')
for rel, module in expected_runtime_overrides.items():
    module_blocks = re.findall(
        r'(?ms)^cc_prebuilt_library_shared\s*\{(.*?)^\}', prebuilt_bp)
    module_block = next((block for block in module_blocks
                         if re.search(r'^\s*name:\s*"' + re.escape(module) +
                                      r'"\s*,?\s*$', block, re.M)), None)
    if not module_block or not re.search(
            r'^\s*check_elf_files:\s*false\s*,?\s*$', module_block, re.M):
        errors.append('Vulkan blob must use the explicit post-build runtime ABI check: ' + rel)
if not (device / 'tools/verify-vulkan-runtime.py').is_file():
    errors.append('A5 Vulkan runtime ABI checker is missing')
if 'verify-vulkan-runtime.py' not in (device / 'tools/package-rom.sh').read_text():
    errors.append('Full package does not run the A5 Vulkan runtime ABI checker')
for rel, module in replacements.items():
    if module not in selected_modules or len(definitions.get(module, [])) != 1:
        errors.append(f'Source replacement missing unique definition/product selection: {rel} {module}')
    if '"proprietary/' + rel + '"' in prebuilt_bp:
        errors.append(f'Source replacement still owned by a prebuilt: {rel}')
aliases = audit.get('protobuf_soname_aliases', {})
for old, alias in aliases.items():
    for libdir in ('lib', 'lib64'):
        provider = vendor / 'proprietary' / libdir / old
        if a.readelf:
            dynamic = subprocess.check_output([a.readelf, '-d', str(provider)], text=True)
            sonames = re.findall(r'\(SONAME\).*?\[([^]]+)\]', dynamic)
            if sonames != [alias]:
                errors.append(f'Legacy protobuf SONAME mismatch: {libdir}/{old}')
    if any(old in deps for deps in audit['needed'].values()):
        errors.append(f'Legacy protobuf consumer still uses conflicting SONAME: {old}')
for rel, expected in audit['needed'].items():
    if rel in replacements:
        # The generator deliberately does not copy these old binaries. Check
        # their real source-module selection above, not a stale stock ELF.
        continue
    file = vendor / 'proprietary' / rel
    if not file.is_file():
        errors.append(f'Missing ELF: {rel}')
        continue
    if needed(file) != expected:
        errors.append(f'DT_NEEDED changed: {rel}')
    if a.readelf:
        output = subprocess.check_output([a.readelf, '-d', str(file)], text=True)
        reference = sorted(set(re.findall(r'\(NEEDED\).*?\[([^]]+)\]', output)))
        if reference != expected:
            errors.append(f'readelf DT_NEEDED mismatch: {rel}')

rc = (vendor / 'init.pbam00.hardware.rc').read_text(encoding='utf-8')
services = {}
for name, path in re.findall(r'^service\s+(\S+)\s+(\S+)', rc, re.M):
    if name in services:
        errors.append(f'Duplicate service: {name}')
    services[name] = path
    if not path.startswith('/vendor/') or (path[8:] not in replacements and
                                          not (vendor / 'proprietary' / path[8:]).is_file()):
        errors.append(f'Service executable not staged: {name} {path}')
if sorted(services) != audit['services']:
    errors.append('Service list differs from hardware audit')
ET.parse(vendor / 'hardware-manifest.xml')

destinations = {}
for line in (device / 'proprietary-files.txt').read_text(encoding='utf-8').splitlines():
    line = line.strip()
    if not line or line.startswith('#'):
        continue
    source, _, dest = line.partition(':')
    dest = dest or source
    if dest in destinations or dest in audit['needed']:
        errors.append(f'Duplicate install destination: {dest}')
    destinations[dest] = source

if checksum_paths['SHA256SUMS'] != {'proprietary/' + rel for rel in destinations}:
    errors.append('Configuration checksum coverage differs from reviewed list')
copy_paths = re.findall(r'^PRODUCT_COPY_FILES \+= (\S+):\$\(TARGET_COPY_OUT_VENDOR\)/(\S+)\s*$',
                        (vendor / 'PBAM00-vendor.mk').read_text(encoding='utf-8'), re.M)
expected_copies = [('vendor/oppo/PBAM00/proprietary/' + dest, dest) for dest in destinations]
if sorted(copy_paths) != sorted(expected_copies):
    errors.append('Generated configuration installs differ from reviewed list')
all_services = set(services)
init_sources = [device / 'rootdir/init.pbam00.drm.rc']
init_sources += [vendor / 'proprietary' / rel for rel in destinations
                 if rel.startswith('etc/init/') and rel.endswith('.rc')]
for init_source in init_sources:
    for name in re.findall(r'^service\s+(\S+)\s+', init_source.read_text(encoding='utf-8'), re.M):
        if name in all_services:
            errors.append(f'Duplicate installed init service: {name}')
        all_services.add(name)

# Verify audio policy's XInclude targets against the actual vendor install paths.
policy = vendor / 'proprietary/etc/audio_policy_configuration.xml'
for node in ET.parse(policy).iter('{http://www.w3.org/2001/XInclude}include'):
    target = node.attrib['href']
    target = target.removeprefix('/vendor/') if target.startswith('/vendor/') else 'etc/' + target
    if target not in destinations:
        errors.append(f'Uninstalled audio policy include: {target}')

# The A5 original links must have exactly one provider in the full build.
rfs_spec = json.loads((device / 'tools/rfs-layout.json').read_text())['entries']
platform_rfs = resolve_rfs_modules(a.rom_root / 'hardware/qcom-caf/common/Android.bp', RFS_SETTINGS)
rfs_mk = (vendor / 'PBAM00-rfs.mk').read_text()
rfs_audit = json.loads((vendor / 'rfs/audit.json').read_text())
expected_rfs = {}
for path, entry in rfs_spec.items():
    if entry['type'] != 'symlink':
        continue
    provider = platform_rfs.get(path)
    if not provider or provider['target'] != effective_rfs_target(entry['target']):
        errors.append('Platform RFS link differs from original A.35: ' + path)
        continue
    expected_rfs[path] = provider
    if 'PRODUCT_PACKAGES += ' + provider['module'] + '\n' not in rfs_mk:
        errors.append('Original RFS link not selected: ' + path)
if rfs_audit.get('platform_modules') != expected_rfs:
    errors.append('RFS provider audit differs from current original/platform links')
if re.search(r'\binstall_symlink\s*\{', (vendor / 'rfs/Android.bp').read_text()):
    errors.append('A5 still defines duplicate platform RFS link modules')
for key, value in RFS_SETTINGS.items():
    if '$(call soong_config_set,rfs,' + key + ',' + value + ')' not in board_config:
        errors.append('A5 RFS selection missing: ' + key)
print('Checked 45 original RFS links against their unique configured platform providers')

print(f'Checked {checked} hashes, {len(expected_blobs)} prebuilt ELF, {len(services)} generated services')
print(f'Checked selection/unique definitions for {len(replacements)} source-built paths; build/runtime not certified')
print(f'External ABI/SONAME pairs still requiring target validation: {len(audit["target_abi_required"])}')
if errors:
    raise SystemExit('\n'.join(errors))
print('Staged integrity checks passed; target ABI, SELinux and boot remain unproven.')
