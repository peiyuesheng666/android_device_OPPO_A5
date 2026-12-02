#!/usr/bin/env python3
"""Relocate A.35 IMS references to Android's actual legacy IMS API.

This prepares a diagnostic candidate, not a completed IMS implementation.
Keep the supplied modem protocol, resources, and hardware client unchanged.
"""
from pathlib import Path
import argparse
import json
import re
import subprocess
import zipfile


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--rom", type=Path, required=True)
    parser.add_argument("--apk", type=Path, required=True)
    parser.add_argument("--vzw", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=False)
    java = args.rom / "prebuilts/jdk/jdk21/linux-x86/bin/java"
    tools = args.rom / "prebuilts/extract-tools/common/smali"

    def run(name, command):
        result = subprocess.run(list(map(str, command)), capture_output=True)
        (args.output / (name + ".log")).write_bytes(result.stdout + result.stderr)
        if result.returncode:
            raise RuntimeError(f"{name}: exit {result.returncode}")

    smali = args.output / "smali"
    run("disassemble", [java, "-jar", tools / "baksmali.jar", "disassemble",
                        args.apk, "-o", smali])
    aliases = {
        "Landroid/telephony/ims/ImsService;":
            "Landroid/telephony/ims/compat/ImsService;",
        "Landroid/telephony/ims/feature/ImsFeature;":
            "Landroid/telephony/ims/compat/feature/ImsFeature;",
        "Landroid/telephony/ims/feature/MMTelFeature;":
            "Landroid/telephony/ims/compat/feature/MMTelFeature;",
        "Landroid/telephony/ims/feature/RcsFeature;":
            "Landroid/telephony/ims/compat/feature/RcsFeature;",
        "Landroid/telephony/ims/stub/ImsCallSessionImplBase;":
            "Landroid/telephony/ims/compat/stub/ImsCallSessionImplBase;",
        "Landroid/telephony/ims/stub/ImsConfigImplBase;":
            "Landroid/telephony/ims/compat/stub/ImsConfigImplBase;",
        "Landroid/telephony/ims/stub/ImsUtListenerImplBase;":
            "Landroid/telephony/ims/compat/stub/ImsUtListenerImplBase;",
        "Lcom/android/ims/internal/ImsVideoCallProvider;":
            "Landroid/telephony/ims/ImsVideoCallProvider;",
        # The proxy already implements and forwards its callbacks itself. Its
        # removed base supplied no state, and only its Object constructor was
        # used. Keep the actual proxy rather than introducing a fake listener.
        "Landroid/telephony/ims/stub/ImsCallSessionListenerImplBase;":
            "Ljava/lang/Object;",
    }
    for value in ["ImsCallForwardInfo", "ImsCallProfile", "ImsConferenceState",
                  "ImsExternalCallState", "ImsReasonInfo", "ImsSsInfo",
                  "ImsStreamMediaProfile"]:
        aliases[f"Lcom/android/ims/{value};"] = f"Landroid/telephony/ims/{value};"
    for value, private in [("ImsSsData", "LegacySsData"),
                           ("ImsSuppServiceNotification", "LegacySuppServiceNotification")]:
        aliases[f"Lcom/android/ims/{value};"] = (
            f"Lorg/codeaurora/ims/pbam00/{private};")
    changed = []
    for path in smali.rglob("*.smali"):
        original = path.read_text()
        body = original
        for old, new in aliases.items():
            body = body.replace(old, new)
        # This A.35 constructor already receives its real service Context as p3.
        # Android's retained compat config base now explicitly requires it.
        if path.name == "ImsConfigImpl.smali":
            old = "invoke-direct {p0}, Landroid/telephony/ims/compat/stub/ImsConfigImplBase;-><init>()V"
            assert body.count(old) == 1
            body = body.replace(old, "invoke-direct {p0, p3}, Landroid/telephony/ims/compat/stub/ImsConfigImplBase;-><init>(Landroid/content/Context;)V")
        # Convert the complete modem result at the real framework Binder
        # boundary, after the original code has filled every mutable field.
        for legacy, current in [("LegacySsData", "ImsSsData"),
                                ("LegacySuppServiceNotification", "ImsSuppServiceNotification")]:
            descriptor = f"Lorg/codeaurora/ims/pbam00/{legacy};"
            lines = body.splitlines()
            for index, line in enumerate(lines):
                if ("invoke-interface" in line and "Lcom/android/ims/internal/" in line
                        and descriptor in line):
                    registers = re.search(r"\{([^}]+)\}", line)[1].split(", ")
                    argument = registers[-1]
                    conversion = (
                        f"    invoke-virtual {{{argument}}}, {descriptor}->framework()Landroid/telephony/ims/{current};\n"
                        f"    move-result-object {argument}\n")
                    lines[index] = conversion + line.replace(descriptor,
                        f"Landroid/telephony/ims/{current};")
            body = "\n".join(lines) + "\n"
        if path.name == "ImsCallSessionImpl.smali":
            old_get = "iget-object v1, v1, Landroid/telephony/ims/ImsConferenceState;->mParticipants:Ljava/util/LinkedHashMap;"
            old_set = "iput-object v3, v1, Landroid/telephony/ims/ImsConferenceState;->mParticipants:Ljava/util/LinkedHashMap;"
            assert body.count(old_get) == 1 and body.count(old_set) == 1
            body = body.replace(old_get,
                "invoke-static {v1}, Lorg/codeaurora/ims/pbam00/ConferenceValues;->get(Landroid/telephony/ims/ImsConferenceState;)Ljava/util/LinkedHashMap;\n    move-result-object v1")
            body = body.replace(old_set,
                "invoke-static {v1, v3}, Lorg/codeaurora/ims/pbam00/ConferenceValues;->set(Landroid/telephony/ims/ImsConferenceState;Ljava/util/LinkedHashMap;)V")
        if body != original:
            path.write_text(body)
            changed.append(str(path.relative_to(smali)))
    classpath = [args.rom / "out-pbam00-preflight/soong/.intermediates/frameworks/base/framework-minus-apex/android_common/combined/framework.jar",
                 args.rom / "out-pbam00-preflight/soong/.intermediates/frameworks/opt/net/ims/ims-common/android_common/combined/ims-common.jar"]
    classes = args.output / "value-classes"
    classes.mkdir()
    run("compile-values", [java.with_name("javac"), "--release", "8", "-cp",
        ":".join(map(str, classpath)), "-d", classes,
        *Path(__file__).with_name("src").rglob("*.java")])
    sdk = args.rom / "prebuilts/sdk/current/public/android.jar"
    run("dex-values", [java, "-cp", args.rom / "prebuilts/r8/r8.jar",
        "com.android.tools.r8.D8", "--min-api", "27", "--lib", sdk,
        "--output", args.output / "values.zip", *classes.rglob("*.class")])
    helpers = args.output / "value-smali"
    run("disassemble-values", [java, "-jar", tools / "baksmali.jar", "disassemble",
        args.output / "values.zip", "-o", helpers])
    for source in helpers.rglob("*.smali"):
        target = smali / source.relative_to(helpers)
        target.parent.mkdir(parents=True, exist_ok=True)
        assert not target.exists()
        target.write_bytes(source.read_bytes())
    vzw = args.output / "vzw-smali"
    run("disassemble-vzw", [java, "-jar", tools / "baksmali.jar", "disassemble",
        args.vzw, "-o", vzw])
    for source in vzw.rglob("*.smali"):
        target = smali / source.relative_to(vzw)
        target.parent.mkdir(parents=True, exist_ok=True)
        assert not target.exists(), "Do not shadow IMS or framework classes"
        target.write_bytes(source.read_bytes())
    # These generated Java HIDL bindings are not in the Android 17 boot
    # classpath. Link the real current manager/base implementation used by
    # registerForNotifications; do not replace it with an always-ready callback.
    hidl_jar = args.rom / "out-pbam00-preflight/soong/.intermediates/system/libhidl/transport/manager/1.0/android.hidl.manager-V1.0-java/android_common/dex/android.hidl.manager-V1.0-java.jar"
    hidl = args.output / "hidl-smali"
    run("disassemble-hidl", [java, "-jar", tools / "baksmali.jar", "disassemble",
        hidl_jar, "-o", hidl])
    for source in hidl.rglob("*.smali"):
        target = smali / source.relative_to(hidl)
        target.parent.mkdir(parents=True, exist_ok=True)
        assert not target.exists(), "Do not shadow the application's HIDL classes"
        target.write_bytes(source.read_bytes())
    run("assemble", [java, "-jar", tools / "smali.jar", "assemble", smali,
                     "-o", args.output / "classes.dex"])
    host = args.rom / "out-pbam00-preflight/host/linux-x86/bin"
    framework_resources = args.rom / "out-pbam00-preflight/target/product/PBAM00/system/framework/framework-res.apk"
    run("manifest", [host / "aapt2", "link", "--manifest",
        Path(__file__).with_name("AndroidManifest.xml"), "-I", framework_resources,
        "-o", args.output / "manifest.apk"])
    with zipfile.ZipFile(args.output / "manifest.apk") as manifest:
        manifest_bytes = manifest.read("AndroidManifest.xml")
    # Keep every original resource ID. Only the service's manifest and DEX
    # change; the declared library is supplied in full inside the APK.
    with zipfile.ZipFile(args.apk) as source, zipfile.ZipFile(
            args.output / "ims-relocated-diagnostic.apk", "w",
            compression=zipfile.ZIP_DEFLATED) as output:
        for entry in source.infolist():
            if entry.filename.startswith("META-INF/") or entry.filename == "classes.dex":
                continue
            output.writestr(entry, manifest_bytes if entry.filename == "AndroidManifest.xml"
                            else source.read(entry))
        output.write(args.output / "classes.dex", "classes.dex")
    (args.output / "result.json").write_text(json.dumps({
        "changed_files": changed, "aliases": aliases,
        "hardware_implementation_replaced": False,
        "installed": False, "ims_registered": False,
        "remaining": ["old ImsManager members",
                      "runtime class linkage and actual modem registration"],
    }, indent=2) + "\n")


if __name__ == "__main__":
    main()
