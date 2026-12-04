# SPDX-License-Identifier: Apache-2.0
"""Shared validation for A5's generated, genuine Freedreno GLES libraries."""
import hashlib, json
from pathlib import Path
LIBRARIES = ('libEGL_mesa.so', 'libGLESv1_CM_mesa.so', 'libGLESv2_mesa.so', 'libgallium_dri.so')
def validated_runtime(directory, arch):
    directory = Path(directory).resolve()
    manifest = json.loads((directory/'build-manifest.json').read_text())
    assert manifest['arch'] == arch and manifest['api'] == 35
    assert manifest['kernel_interface'] == 'upstream MSM DRM'
    assert manifest['source_script_sha256'] == hashlib.sha256(Path(__file__).with_name('build-ack-freedreno.py').read_bytes()).hexdigest()
    assert all(not item['status'] for item in manifest['sources'].values()), 'Build from clean shared sources'
    assert manifest['gmem_patch']['shared_sources_modified'] is False
    assert manifest['gmem_patch']['script_sha256'] == hashlib.sha256(Path(__file__).with_name('ack_freedreno_gmem.py').read_bytes()).hexdigest()
    files = {Path(e['path']).name:e for e in manifest['files']}
    result = {}
    for name in LIBRARIES:
        e = files[name]
        assert e['path'] == 'runtime/'+name and e['soname'] == name
        p = directory/e['path']
        assert p.is_file() and not p.is_symlink()
        b = p.read_bytes()
        assert len(b) == e['bytes'] and hashlib.sha256(b).hexdigest() == e['sha256'], p
        assert b[:4] == b'\x7fELF' and b[4] == (2 if arch == 'arm64' else 1)
        assert int.from_bytes(b[18:20], 'little') == (183 if arch == 'arm64' else 40)
        result[name] = p
    return manifest, result
