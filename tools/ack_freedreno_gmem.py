# SPDX-License-Identifier: Apache-2.0
"""A5-only Freedreno object replacement; shared Mesa sources stay unchanged."""
import hashlib, json, shlex, subprocess
from pathlib import Path
GMEM_SOURCE = 'src/gallium/drivers/freedreno/freedreno_gmem.c'
def patched_source(text):
    # fdl cpp already includes storage samples. Derive bytes per sample from
    # the actual storage format, then apply framebuffer samples exactly once;
    # this also handles render-to-texture with different storage samples.
    for old,new in (
        ('rsc->layout.cpp * pfb->samples', 'util_format_get_blocksize(rsc->layout.format) * pfb->samples'),
        ('rsc->stencil->layout.cpp * pfb->samples', 'util_format_get_blocksize(rsc->stencil->layout.format) * pfb->samples')):
        assert text.count(old) == 1, 'Review changed upstream GMEM sample accounting'
        text = text.replace(old,new)
    return text

def relink_gmem(mesa, build, out):
    mesa,build,out = map(lambda p:Path(p).resolve(), (mesa,build,out))
    stage=out/'pbam00-gmem';stage.mkdir(exist_ok=True)
    source=mesa/GMEM_SOURCE
    original=source.read_text();patched=patched_source(original)
    staged=stage/'freedreno_gmem.c';staged.write_text(patched)
    def command(target):
        lines=subprocess.check_output(['ninja','-C',str(build),'-t','commands','-s',target],text=True).splitlines()
        assert len(lines)==1
        return shlex.split(lines[0])
    obj='src/gallium/drivers/freedreno/libfreedreno.a.p/freedreno_gmem.c.o'
    archive='src/gallium/drivers/freedreno/libfreedreno.a'
    target='src/gallium/targets/dri/libgallium_dri.so'
    cc=command(obj);assert cc[-2]=='-c' and (build/cc[-1]).resolve()==source
    cc[-1]=str(staged)
    newobj=stage/'freedreno_gmem.o'
    cc[cc.index('-o')+1]=str(newobj)
    cc[cc.index('-MF')+1]=str(newobj)+'.d'
    cc[cc.index('-MQ')+1]=str(newobj)
    ar=command(archive)
    assert ar[:4]==['rm','-f',archive,'&&'] and Path(ar[4]).name=='llvm-ar'
    ar=ar[4:];assert ar[1]=='csrDT' and ar[2]==archive and ar.count(obj)==1
    ar[1]='csrD';newarchive=stage/'libfreedreno-pbam00.a'
    # Fresh archive, so removed members can never survive a source update.
    if newarchive.exists():newarchive.unlink()
    ar[2]=str(newarchive);ar[ar.index(obj)]=str(newobj)
    ld=command(target);assert ld[ld.index('-o')+1]==target and ld.count(archive)==1
    ld[ld.index(archive)]=str(newarchive)
    for cmd in (cc,ar,ld):subprocess.run(cmd,cwd=build,check=True)
    assert source.read_text()==original
    sha=lambda b:hashlib.sha256(b).hexdigest()
    record=dict(source=str(source),source_sha256=sha(original.encode()),
        staged_source_sha256=sha(patched.encode()),script_sha256=sha(Path(__file__).read_bytes()),
        object_sha256=sha(newobj.read_bytes()),shared_sources_modified=False,
        fix='Depth/stencil storage-format bytes times framebuffer samples exactly once')
    (stage/'manifest.json').write_text(json.dumps(record,indent=2)+'\n')
    return record
