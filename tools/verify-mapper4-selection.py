#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Verify that PBAM00 exposes mapper/allocator 4.0 as its public graphics path.

The static mode is safe to run offline. ``--runtime`` adds read-only ADB
evidence for a running PBAM00 and deliberately fails if the old allocator
service is still active or SurfaceFlinger does not map the A5 mapper4 blob.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import shlex
import subprocess
from pathlib import Path
import xml.etree.ElementTree as ET


ROOT = Path(__file__).resolve().parents[4]
DEVICE = ROOT / "device/oppo/PBAM00"
VENDOR = ROOT / "vendor/oppo/PBAM00"
COMPOSER_BINARY = "vendor.oppo.pbam00.graphics.composer@2.3-service"


def read(rel: str) -> str:
    return (ROOT / rel).read_text(encoding="utf-8")


def check_static() -> dict:
    board = read("device/oppo/PBAM00/BoardConfig.mk")
    device = read("device/oppo/PBAM00/device.mk")
    roots = read("device/oppo/PBAM00/tools/display-roots.txt")
    stage = read("device/oppo/PBAM00/tools/stage-hardware.py")
    display_stage = read("device/oppo/PBAM00/tools/stage-display.py")
    hardware_mk = read("vendor/oppo/PBAM00/PBAM00-hardware.mk")
    graphics_manifest = ET.parse(DEVICE / "src/graphics4/manifest.xml").getroot()
    hardware_manifest = ET.parse(VENDOR / "hardware-manifest.xml").getroot()

    public = []
    for hal in graphics_manifest.findall("hal"):
        name = hal.findtext("name")
        if name in {"android.hardware.graphics.mapper", "android.hardware.graphics.allocator"}:
            public.append((name, tuple(x.text for x in hal.findall("version"))))
    assert ("android.hardware.graphics.mapper", ("4.0",)) in public
    assert ("android.hardware.graphics.allocator", ("3.0", "4.0")) in public
    assert "TARGET_USES_GRALLOC4 := true" in board
    assert "pbam00_graphics_mapper4" in device and "pbam00_graphics_allocator4" in device
    assert "pbam00_graphics_composer23" in device
    assert "bin/hw/android.hardware.graphics.allocator@2.0-service" not in roots
    assert "lib*/hw/android.hardware.graphics.allocator@2.0-impl.so" not in roots
    assert "wanted = set()" in display_stage
    assert "if hal.findtext('name') in {'android.hardware.graphics.allocator'," in stage
    assert "PRODUCT_PACKAGES += android.hardware.graphics.allocator@2.0-service" not in hardware_mk
    assert "PRODUCT_PACKAGES += android.hardware.graphics.allocator@2.0-impl" not in hardware_mk
    assert "android.hardware.graphics.composer@2.1-service" not in roots
    assert "android.hardware.graphics.composer@2.1-impl.so" not in roots
    assert "PRODUCT_PACKAGES += android.hardware.graphics.composer@2.1-service" not in hardware_mk
    assert any(hal.findtext('name') == 'android.hardware.graphics.composer' and
               hal.findtext('version') == '2.3' for hal in graphics_manifest.findall('hal'))
    composer_rc = (DEVICE / 'rootdir/init.pbam00.display.rc').read_text()
    assert f'service hwcomposer-2-3 /vendor/bin/hw/{COMPOSER_BINARY}' in composer_rc
    assert 'vendor.qti.hardware.display.allocator' not in composer_rc, 'allocator owns its own init_rc'
    composer_bp = (DEVICE / 'Android.bp').read_text()
    assert f'stem: "{COMPOSER_BINARY}"' in composer_bp
    assert 'overrides: ["android.hardware.graphics.composer@2.3-service"]' in composer_bp
    contexts = (DEVICE / 'sepolicy/vendor/file_contexts').read_text()
    assert (r'/vendor/bin/hw/vendor\.oppo\.pbam00\.graphics\.composer@2\.3-service '
            'u:object_r:hal_graphics_composer_default_exec:s0') in contexts

    old_public = []
    for hal in hardware_manifest.findall("hal"):
        name = hal.findtext("name")
        version = hal.findtext("version")
        if name in {"android.hardware.graphics.mapper", "android.hardware.graphics.allocator"}:
            old_public.append((name, version))
    assert ("android.hardware.graphics.mapper", "2.0") not in old_public
    assert ("android.hardware.graphics.allocator", "2.0") not in old_public
    bp = read("vendor/oppo/PBAM00/Android.bp")
    for old in (
        "pbam00_bin_hw_android_hardware_graphics_allocator_2_0_service",
        "pbam00_lib_hw_android_hardware_graphics_allocator_2_0_impl_so",
        "pbam00_lib64_hw_android_hardware_graphics_allocator_2_0_impl_so",
        "pbam00_bin_hw_android_hardware_graphics_composer_2_1_service",
        "pbam00_lib_hw_android_hardware_graphics_composer_2_1_impl_so",
        "pbam00_lib64_hw_android_hardware_graphics_composer_2_1_impl_so",
        "pbam00_lib_hw_android_hardware_graphics_mapper_2_0_impl_so",
        "pbam00_lib64_hw_android_hardware_graphics_mapper_2_0_impl_so",
    ):
        assert old not in bp
    # HIDL interface libraries may remain transitive dependencies; implementations
    # and the mapper2-only stock composer frontend must not be installed.
    assert "PRODUCT_PACKAGES += android.hardware.graphics.mapper@2.0-impl" not in hardware_mk
    files = [
        DEVICE / "BoardConfig.mk", DEVICE / "device.mk",
        DEVICE / "Android.bp", DEVICE / "rootdir/init.pbam00.display.rc",
        DEVICE / "sepolicy/vendor/file_contexts",
        DEVICE / "tools/display-roots.txt", DEVICE / "tools/stage-hardware.py",
        DEVICE / "tools/stage-display.py", DEVICE / "src/graphics4/manifest.xml",
        VENDOR / "PBAM00-hardware.mk", VENDOR / "hardware-manifest.xml",
        VENDOR / "Android.bp",
    ]
    return {
        "mode": "static",
        "public_graphics_hal": public,
        "source_composer23_real_hwc2_backend": True,
        "files": [{"path": str(p), "sha256": hashlib.sha256(p.read_bytes()).hexdigest()} for p in files],
    }


def shell(adb: str, serial: str, command: str) -> str:
    return subprocess.check_output([adb, "-s", serial, "shell", command], text=True, errors="replace")


def check_runtime(adb: str, serial: str, probe: str) -> dict:
    assert serial == 'b658f72c', 'PBAM00 only'
    assert shell(adb, serial, 'getprop ro.product.device').strip() == 'PBAM00'
    assert shell(adb, serial, 'getprop ro.serialno').strip() == serial
    assert shell(adb, serial, 'getprop sys.boot_completed').strip() == '1'
    ps = shell(adb, serial, "ps -A -o PID,NAME,ARGS")
    maps = shell(adb, serial, "p=$(pidof surfaceflinger); cat /proc/$p/maps 2>/dev/null | grep -E 'mapper@4.0-impl-qti-display'")
    lshal = shell(adb, serial, "lshal 2>/dev/null | grep -E 'graphics\\.(mapper|allocator)|qti.hardware.display'")
    old_allocator = "android.hardware.graphics.allocator@2.0-service" in ps
    mapper4_loaded = "android.hardware.graphics.mapper@4.0-impl-qti-display.so" in maps
    composer_maps = shell(adb, serial, f"p=$(pidof {COMPOSER_BINARY}); test -n \"$p\" && cat /proc/$p/maps")
    old_composer = any(name in ps for name in (
        "android.hardware.graphics.composer@2.1-service",
        "android.hardware.graphics.composer@2.3-service",
    ))
    allocator4_registered = 'android.hardware.graphics.allocator@4.0::IAllocator/default' in lshal
    composer_mapper4 = 'android.hardware.graphics.mapper@4.0-impl-qti-display.so' in composer_maps
    composer_mapper2 = 'android.hardware.graphics.mapper@2.0-impl.so' in composer_maps
    result = {
        "mode": "runtime",
        "serial": serial,
        "old_allocator_service_running": old_allocator,
        "stock_composer_service_running": old_composer,
        "surfaceflinger_mapper4_loaded": mapper4_loaded,
        "allocator4_registered": allocator4_registered,
        "composer_mapper4_loaded": composer_mapper4,
        "composer_mapper2_implementation_loaded": composer_mapper2,
        "composer_maps": composer_maps,
        "ps": ps,
        "surfaceflinger_mapper4_maps": maps,
        "lshal": lshal,
    }
    assert not old_allocator, "old allocator2 service is still running"
    assert not old_composer, "stock composer frontend is still running"
    assert mapper4_loaded, "SurfaceFlinger did not map the A5 mapper4 implementation"
    assert allocator4_registered, 'allocator4 is not registered'
    assert composer_mapper4 and not composer_mapper2, 'composer is not using the A5 mapper4 path'
    # This probe allocates real buffers and checks CPU/GPU pixel round trips.
    probe_output = shell(adb, serial, shlex.quote(probe))
    assert 'ALLOCATIONS=2 PIXEL_ROUNDTRIP_FAILURES=0' in probe_output
    result['pixel_roundtrip_probe'] = probe_output
    return result


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--runtime", action="store_true")
    ap.add_argument("--adb", default="adb")
    ap.add_argument("--serial", default="b658f72c")
    ap.add_argument("--probe", default="/data/local/tmp/a5-graphics4-probe")
    ap.add_argument("--out", type=Path)
    args = ap.parse_args()
    result = check_static()
    if args.runtime:
        result = {"static": result, "runtime": check_runtime(args.adb, args.serial, args.probe)}
    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(json.dumps(result, indent=2, ensure_ascii=False), encoding="utf-8")
    print(json.dumps(result, indent=2, ensure_ascii=False))


if __name__ == "__main__":
    main()
