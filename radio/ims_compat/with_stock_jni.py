#!/usr/bin/env python3
"""Package the A.35 IMS JNI and its private media providers with the PBAM00 APK."""
import argparse
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED

LIBS = ('libimsmedia_jni.so', 'libimscamera_jni.so', 'lib-imsvt.so', 'lib-imscamera.so')

def package(apk, stock_lib64, out):
    entries = {'lib/arm64-v8a/' + name: (stock_lib64 / name).read_bytes() for name in LIBS}
    for name, data in entries.items():
        if data[:6] != b'\x7fELF\x02\x01' or int.from_bytes(data[18:20], 'little') != 183:
            raise ValueError(f'{name} is not an AArch64 ELF')
    with ZipFile(apk) as src, ZipFile(out, 'x', compression=ZIP_DEFLATED) as dst:
        for info in src.infolist():
            if info.filename not in entries and not info.filename.startswith('META-INF/'):
                dst.writestr(info, src.read(info))
        for name, data in entries.items():
            dst.writestr(name, data)

if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    for key in ('apk', 'stock_lib64', 'out'):
        ap.add_argument(key, type=Path)
    args = ap.parse_args()
    package(args.apk, args.stock_lib64, args.out)
