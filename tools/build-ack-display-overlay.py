#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Build the software-only A5 screen fade RRO with the platform Android tools."""
import argparse
from pathlib import Path
import subprocess
import tempfile

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--android', type=Path, default=Path('/root/sheng-pixelos/android'))
p.add_argument('--dest', type=Path, required=True)
a = p.parse_args()
android, dest = a.android.resolve(), a.dest.resolve()
assert not dest.exists()
source = Path(__file__).resolve().parents[1] / 'overlay/AckSoftwareDisplayResOverlayPBAM00'
tools = android / 'out/host/linux-x86/bin'
framework = android / 'out/target/product/PBAM00/system/framework/framework-res.apk'
key = android / 'build/target/product/security/testkey'
dest.parent.mkdir(parents=True, exist_ok=True)
with tempfile.TemporaryDirectory(prefix='pbam00-ack-rro-') as temp:
    tmp = Path(temp)
    subprocess.run([tools/'aapt2', 'compile', '--dir', source/'res', '-o', tmp/'resources.zip'], check=True)
    subprocess.run([tools/'aapt2', 'link', '--manifest', source/'AndroidManifest.xml',
                    '-I', framework, '--auto-add-overlay', '--min-sdk-version', '28',
                    '--target-sdk-version', '28', '--version-code', '1', '--version-name', '1',
                    '--no-resource-removal', '-o', tmp/'unsigned.apk', tmp/'resources.zip'], check=True)
    subprocess.run([tools/'zipalign', '-f', '4', tmp/'unsigned.apk', tmp/'aligned.apk'], check=True)
    subprocess.run([tools/'apksigner', 'sign', '--key', str(key)+'.pk8', '--cert', str(key)+'.x509.pem',
                    '--out', dest, tmp/'aligned.apk'], check=True)
    subprocess.run([tools/'apksigner', 'verify', '--verbose', dest], check=True)
print(dest)
