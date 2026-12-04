#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Build the A5 real-MotionEvent diagnostic APK without modifying the Soong graph."""
import argparse,hashlib,json,subprocess,zipfile
from pathlib import Path

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--android',type=Path,required=True)
p.add_argument('--dest',type=Path,required=True)
a=p.parse_args()
android=a.android.resolve();dest=a.dest.resolve()
assert not dest.exists(), 'Preserve existing diagnostic output'
source=Path(__file__).resolve().parent.parent/'src/ackdiag/touch'
jar=android/'prebuilts/sdk/current/public/android.jar'
jdk=android/'prebuilts/jdk/jdk21/linux-x86/bin'
aapt=android/'out/host/linux-x86/bin/aapt2'
signer=android/'out/host/linux-x86/framework/apksigner.jar'
for f in [jar,jdk/'java',jdk/'javac',aapt,signer]:assert f.is_file(),f
dest.mkdir(parents=True);classes=dest/'classes';classes.mkdir();dex=dest/'dex';dex.mkdir()
sources=sorted((source/'src').rglob('*.java'));assert sources
commands=[
 [str(jdk/'javac'),'-encoding','UTF-8','-source','8','-target','8','-bootclasspath',str(jar),'-d',str(classes),*[str(f) for f in sources]],
 [str(aapt),'link','-I',str(jar),'--manifest',str(source/'AndroidManifest.xml'),'-o',str(dest/'unsigned.apk')],
]
for command in commands:subprocess.run(command,check=True)
command=[str(jdk/'java'),'-cp',str(android/'prebuilts/r8/r8.jar'),'com.android.tools.r8.D8','--min-api','29','--lib',str(jar),'--output',str(dex),*[str(f) for f in sorted(classes.rglob('*.class'))]]
subprocess.run(command,check=True);commands.append(command)
with zipfile.ZipFile(dest/'unsigned.apk','a',compression=zipfile.ZIP_DEFLATED) as z:
 for f in dex.glob('*.dex'):z.write(f,f.name)
key=android/'build/make/target/product/security/testkey'
command=[str(jdk/'java'),'-jar',str(signer),'sign','--key',str(key.with_suffix('.pk8')),'--cert',str(key.with_suffix('.x509.pem')),'--out',str(dest/'PBAM00TouchProbe.apk'),str(dest/'unsigned.apk')]
subprocess.run(command,check=True);commands.append(command)
subprocess.run([str(jdk/'java'),'-jar',str(signer),'verify','--verbose',str(dest/'PBAM00TouchProbe.apk')],check=True)
digest=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
manifest=dict(apk_sha256=digest(dest/'PBAM00TouchProbe.apk'),source_files={str(f.relative_to(source)):digest(f) for f in [source/'Android.bp',source/'AndroidManifest.xml',*sources]},commands=commands,synthetic_input=False)
(dest/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
print(manifest['apk_sha256'])
