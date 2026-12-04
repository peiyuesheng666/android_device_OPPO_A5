#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Compile the A5 ACK policy with the installed PixelOS policy inputs.

Reproduce the original vendor CIL before adding the formal A5 ACK .te source.
Never modify the Android outputs. secilc keeps neverallow checks enabled.
"""
import argparse, hashlib, json, os, subprocess
from pathlib import Path
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--android', type=Path, default=Path('/root/sheng-pixelos/android'))
p.add_argument('--dest', type=Path, required=True)
p.add_argument('--software-renderer', action='store_true', help='Include explicit A5 LLVM CPU renderer diagnostic policy')
a = p.parse_args()
android, dest = a.android.resolve(), a.dest.resolve()
assert not dest.exists()
dest.mkdir(parents=True)
os.chdir(android)
host = android/'out/host/linux-x86/bin'
inter = android/'out/soong/.intermediates/system/sepolicy'
base = android/'out/target/product/PBAM00'
source = Path(__file__).resolve().parents[1]/'sepolicy/ack/hal_graphics_allocator_default.te'
sha = lambda b: hashlib.sha256(b).hexdigest()
inputs = {}
def read(path):
    data = path.read_bytes(); inputs[str(path)] = sha(data); return data
def run(args):
    result = subprocess.run([str(x) for x in args], capture_output=True)
    with (dest/'compile.log').open('ab') as log:
        log.write((str(args)+'\n').encode()+result.stdout+result.stderr)
    assert result.returncode == 0, result.stderr.decode(errors='replace')
def cil(name):
    return inter/name/'android_common/PBAM00'/name
conf = read(cil('vendor_sepolicy.conf'))
original_vendor = read(base/'vendor/etc/selinux/vendor_sepolicy.cil')
pub = cil('pub_policy.cil'); read(pub)
mask = inter/'reqd_policy_mask.cil/android_common/reqd_policy_mask.cil'; read(mask)
plat_pub = cil('plat_pub_versioned.cil'); read(plat_pub)
version = read(base/'vendor/etc/selinux/plat_sepolicy_vers.txt').decode().strip()
def compile_vendor(folder, data):
    folder.mkdir()
    conf_path = folder/'vendor.conf'; conf_path.write_bytes(data)
    unversioned, mapping, versioned = [folder/x for x in ('unversioned.cil','mapping.cil','versioned.cil')]
    run([host/'checkpolicy','-C','-M','-L','-c','30','-o',unversioned,conf_path])
    run([host/'build_sepolicy','filter_out','-f',mask,'-t',unversioned])
    run([host/'version_policy','-b',pub,'-n',version,'-o',mapping,'-m'])
    run([host/'version_policy','-b',pub,'-n',version,'-t',unversioned,'-o',versioned])
    run([host/'build_sepolicy','filter_out','-f',mapping,'-t',versioned])
    final = folder/'vendor_sepolicy.cil'
    final.write_bytes(mapping.read_bytes()+versioned.read_bytes())
    run([host/'build_sepolicy','filter_out','-f',plat_pub,'-t',final])
    # version_policy emits this source-path comment; normalize only that comment.
    text = final.read_text()
    text = text.replace(';;* lms 1 '+str(unversioned)+'\n', ';;* lms 1 out/soong/.intermediates/system/sepolicy/vendor_sepolicy.unversioned.cil/android_common/PBAM00/vendor_sepolicy.unversioned.cil\n', 1)
    final.write_text(text)
    return final
baseline = compile_vendor(dest/'baseline',conf)
assert baseline.read_bytes() == original_vendor, 'Existing vendor policy cannot be reproduced'
# Explicit permissions in the .te file need no ad-hoc macro reimplementation.
sources = [source]
if a.software_renderer:
    sources.append(source.parents[1]/'ack-software/renderer.te')
extra = b'\n'.join(read(path) for path in sources)
assert b'permissive ' not in extra and b'dontaudit ' not in extra

anchor = b'#line 1 "system/sepolicy/reqd_mask/roles"'
assert conf.count(anchor) == 1
addition = ('#line 1 "'+str(source)+'"\n').encode()+extra+b'\n'
# genfscon is a separate grammar section after the role declarations.
genfs_source = source.with_name('genfs_contexts')
genfs_extra = read(genfs_source)
assert b'permissive ' not in genfs_extra and b'dontaudit ' not in genfs_extra
genfs_anchor = b'#line 1 \"device/oppo/PBAM00/sepolicy/vendor/genfs_contexts\"'
assert conf.count(genfs_anchor) == 1
new_conf = conf.replace(anchor, addition + anchor)
new_conf = new_conf.replace(genfs_anchor, genfs_extra + b'\n' + genfs_anchor)
sources.append(genfs_source)
vendor = compile_vendor(dest/'ack',new_conf)
root = dest/'root/vendor/etc/selinux'; root.mkdir(parents=True)
(root/'vendor_sepolicy.cil').write_bytes(vendor.read_bytes())
# Platform-private udmabuf policy belongs to this device's system_ext source.
# Reproduce its original CIL too, and ship real fallback inputs plus matching
# cache hashes for ephemeral, read-only binds; never alter installed outputs.
system_ext_cil = base/'system/system_ext/etc/selinux/system_ext_sepolicy.cil'
system_ext_payloads = {}
if a.software_renderer:
    ext_source = source.parents[1]/'ack-software-system-ext/renderer.te'
    ext_conf_path = cil('system_ext_sepolicy.conf')
    ext_conf = read(ext_conf_path)
    plat_cil = inter/'plat_sepolicy.cil/android_common/plat_sepolicy.cil'
    read(plat_cil)
    def compile_system_ext(folder, data):
        folder.mkdir()
        conf_path = folder/'system_ext.conf'; conf_path.write_bytes(data)
        result = folder/'system_ext_sepolicy.cil'
        run([host/'checkpolicy','-C','-M','-L','-c','30','-o',result,conf_path])
        run([host/'build_sepolicy','filter_out','-f',plat_cil,'-t',result])
        return result
    original_ext = read(system_ext_cil)
    ext_baseline = compile_system_ext(dest/'system-ext-baseline', ext_conf)
    assert ext_baseline.read_bytes() == original_ext, 'Existing system_ext policy cannot be reproduced'
    ext_extra = read(ext_source)
    assert b'permissive ' not in ext_extra and b'dontaudit ' not in ext_extra
    ext_anchor = b'#line 1 "system/sepolicy/private/roles_decl"'
    assert ext_conf.count(ext_anchor) == 1
    ext_new = compile_system_ext(dest/'system-ext-ack', ext_conf.replace(ext_anchor, ext_extra + b'\n' + ext_anchor))
    ext_mapping = read(base/'system/system_ext/etc/selinux/mapping'/(version+'.cil'))
    old_ext_hash = read(base/'system/system_ext/etc/selinux/system_ext_sepolicy_and_mapping.sha256')
    assert (sha(original_ext + ext_mapping)+'\n').encode() == old_ext_hash
    system_ext_cil = root/'pbam00_system_ext_sepolicy.cil'
    system_ext_cil.write_bytes(ext_new.read_bytes())
    ext_hash = root/'pbam00_system_ext_sepolicy_and_mapping.sha256'
    ext_hash.write_text(sha(ext_new.read_bytes()+ext_mapping)+'\n')
    system_ext_payloads = {
        'vendor/etc/selinux/'+system_ext_cil.name: 'system/system_ext/etc/selinux/system_ext_sepolicy.cil',
        'vendor/etc/selinux/'+ext_hash.name: 'system/system_ext/etc/selinux/system_ext_sepolicy_and_mapping.sha256',
    }
version_genfs = read(base/'vendor/etc/selinux/genfs_labels_version.txt').decode().strip()
policy_inputs = [base/'system/etc/selinux'/('plat_sepolicy_genfs_'+version_genfs+'.cil'),
 base/'system/etc/selinux/plat_sepolicy.cil',
 system_ext_cil,
 base/'system/product/etc/selinux/product_sepolicy.cil',
 base/'vendor/etc/selinux/plat_pub_versioned.cil',root/'vendor_sepolicy.cil',
 base/'system/etc/selinux/mapping'/(version+'.cil'),
 base/'system/system_ext/etc/selinux/mapping'/(version+'.cil'),
 base/'system/product/etc/selinux/mapping'/(version+'.cil')]
for path in policy_inputs: read(path)
assert (base/'odm/etc/selinux/odm_sepolicy.cil').exists() is False, 'Handle real ODM policy explicitly'
run([host/'secilc','-m','-M','true','-G','-c','30',*policy_inputs,'-o',root/'precompiled_sepolicy','-f','/dev/null'])
run([host/'sepolicy-analyze',root/'precompiled_sepolicy','permissive'])
original_permissive = subprocess.check_output([str(host/'sepolicy-analyze'),str(base/'vendor/etc/selinux/precompiled_sepolicy'),'permissive'])
new_permissive = subprocess.check_output([str(host/'sepolicy-analyze'),str(root/'precompiled_sepolicy'),'permissive'])
assert set(original_permissive.splitlines()) == set(new_permissive.splitlines())
assert b'hal_graphics_allocator_default' not in new_permissive.splitlines()
# Pin the policy cache keys to the exact platform policy being compiled.
for name in ('plat','system_ext','product'):
    part = 'system' if name == 'plat' else 'system/'+name
    src = base/part/'etc/selinux'/(name+'_sepolicy_and_mapping.sha256')
    (root/('precompiled_sepolicy.'+name+'_sepolicy_and_mapping.sha256')).write_bytes(
        (root/'pbam00_system_ext_sepolicy_and_mapping.sha256').read_bytes()
        if name == 'system_ext' and a.software_renderer else read(src))
files = []
for f in sorted(root.iterdir()):
    files.append(dict(path=str(f.relative_to(dest/'root')),bytes=f.stat().st_size,
        sha256=sha(f.read_bytes()),mode=0o644,context='u:object_r:sepolicy_file:s0'))
manifest = dict(files=files,source=str(source),sources=[str(path) for path in sources],software_renderer=a.software_renderer,source_sha256=sha(extra+b'\n'+genfs_extra),inputs_sha256=inputs,
    system_ext_policy_payloads=system_ext_payloads,system_ext_baseline_cil_reproduced=a.software_renderer,
    baseline_vendor_cil_reproduced=True,neverallow_checks_enabled=True,permissive_domains_unchanged=True,
    note='Real policy for native ACK graphics; enforcing unchanged; boot-only overlay input.')
(dest/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
print('ACK_POLICY_BUNDLE',dest)
