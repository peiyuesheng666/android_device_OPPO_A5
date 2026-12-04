#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Build a headless PBAM00 real wificond and AIDL supplicant diagnostics."""
from pathlib import Path
import argparse,subprocess,zipfile,json,hashlib
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--android',type=Path,required=True)
p.add_argument('--dest',type=Path,required=True)
a=p.parse_args();android=a.android.resolve();dest=a.dest.resolve()
assert not dest.exists(), 'Preserve prior diagnostic artifacts'
source=Path(__file__).resolve().parent.parent/'src/ackdiag/wifi'
jdk=android/'prebuilts/jdk/jdk21/linux-x86/bin';jar=android/'prebuilts/sdk/current/public/android.jar'
dest.mkdir(parents=True);classes=dest/'classes';classes.mkdir();dex=dest/'dex';dex.mkdir()
sources=sorted(source.glob('*.java'));assert sources
commands=[
 [str(jdk/'javac'),'-encoding','UTF-8','-source','8','-target','8','-bootclasspath',str(jar),'-d',str(classes),*[str(f) for f in sources]],
 [str(jdk/'java'),'-cp',str(android/'prebuilts/r8/r8.jar'),'com.android.tools.r8.D8','--min-api','29','--lib',str(jar),'--output',str(dex)],
]
subprocess.run(commands[0],check=True,cwd=dest)
commands[1].extend(str(f) for f in sorted(classes.rglob('*.class')))
aidl=android/'out/soong/.intermediates/hardware/interfaces/wifi/supplicant/aidl/android.hardware.wifi.supplicant-V5-java/android_common_apex31/javac/android.hardware.wifi.supplicant-V5-java.jar'
assert aidl.is_file(), 'Build the product frozen V5 AIDL Java library first'
commands[1].append(str(aidl))
subprocess.run(commands[1],check=True,cwd=dest)
artifact=dest/'PBAM00WificondProbe.jar'
with zipfile.ZipFile(artifact,'w',compression=zipfile.ZIP_DEFLATED) as archive:
 for f in dex.glob('*.dex'):archive.write(f,f.name)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
manifest=dict(artifact_sha256=sha(artifact),source_files={str(f.relative_to(source)):sha(f) for f in [source/'Android.bp',*sources]},builder_sha256=sha(Path(__file__)),aidl_v5_java_sha256=sha(aidl),commands=commands,headless=True,associates=False,requires_wifi_disabled=True,requires_valid_mac=True)
(dest/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
print(manifest['artifact_sha256'])
