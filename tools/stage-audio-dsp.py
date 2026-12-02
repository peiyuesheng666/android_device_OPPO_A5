#!/usr/bin/env python3
"""Keep the A.35 Hexagon Dirac module and its resource in their RFSA path."""
from pathlib import Path
import argparse, shutil, struct
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('stock_vendor',type=Path);p.add_argument('rom_root',type=Path)
a=p.parse_args();source=a.stock_vendor/'lib/rfsa/adsp'
out=a.rom_root/'vendor/oppo/PBAM00/audio-dsp';(out/'proprietary').mkdir(parents=True,exist_ok=True)
elf=(source/'capi_v2_dirac.so.1').read_bytes()
assert elf[:5]==b'\x7fELF\x01' and struct.unpack_from('<H',elf,18)[0]==164,'Expected original Hexagon ELF'
modules=[];bp=['// A.35 DSP binaries; these are Hexagon code, not ARM shared libraries.']
for filename,name in [('capi_v2_dirac.so.1','pbam00_dsp_dirac'),('dirac_resource.dar','pbam00_dsp_dirac_resource')]:
 shutil.copyfile(source/filename,out/'proprietary'/filename)
 modules.append(name)
 bp.append('prebuilt_rfsa {\n    name: "'+name+'",\n    vendor: true,\n    src: "proprietary/'+filename+'",\n    filename: "'+filename+'",\n    sub_dir: "adsp",\n}\n')
(out/'Android.bp').write_text('\n'.join(bp)+'\n')
(out/'PBAM00-audio-dsp.mk').write_text('PRODUCT_PACKAGES += '+' '.join(modules)+'\n')
print('Staged original Dirac DSP module and resource at vendor/lib/rfsa/adsp')
