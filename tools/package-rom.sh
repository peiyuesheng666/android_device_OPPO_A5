#!/bin/bash
# Package the same completed A5 target-files through the built Android OTA tool.
set -euo pipefail
test -f build/envsetup.sh
task_tools=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
task_product="$PWD/${OUT_DIR:-out}/target/product/PBAM00"
task_host="$PWD/${OUT_DIR:-out}/host/linux-x86"
task_target="$task_product/obj/PACKAGING/target_files_intermediates/custom_PBAM00-target_files"
task_package=${1:-"$task_product/PixelOS-17-PBAM00-$(date +%Y%m%d)-full.zip"}
task_package=$(realpath -m "$task_package")
task_reports="${task_package%.zip}-checks"
task_c17_system=${PBAM00_C17_SYSTEM_ROOT:?Set PBAM00_C17_SYSTEM_ROOT to the actual C17 system staging}
test -s "$task_c17_system/system/etc/selinux/plat_sepolicy.cil"
test -s "$task_product/custom_PBAM00-ota.zip"
test -s "$task_target/IMAGES/system.img"
test -s "$task_target/IMAGES/vendor.img"
test ! -e "$task_package"
mkdir -p "$(dirname "$task_package")" "$task_reports"
export PATH="$task_host/bin:$PATH"
python3 "$task_tools/verify-staged.py" "$PWD"
python3 "$task_tools/verify-formal-boot.py" --android-root "$PWD" --out-dir "${OUT_DIR:-out}" --report "$task_reports/formal-boot.json"
python3 "$task_tools/verify-vulkan-runtime.py" "$PWD" \
    --out-dir "${OUT_DIR:-out}" --report "$task_reports/vulkan-runtime.json"
python3 "$task_tools/verify-kernel-runtime-links.py" "$task_product/kernel" \
    --report "$task_reports/kernel-runtime-links.json"
python3 - "$task_product" "$task_reports/kernel.json" <<'PY'
import hashlib, json, pathlib, sys
product, report = map(pathlib.Path, sys.argv[1:])
kernel = product / 'kernel'
release = (product / 'obj/KERNEL_OBJ/include/config/kernel.release').read_text().strip()
assert release == '4.19.325-peiyuesheng-OPPOA5-kernel', release
config = (product / 'obj/KERNEL_OBJ/.config').read_text()
for option in ('CONFIG_EXT4_FS=y', 'CONFIG_EROFS_FS=y', 'CONFIG_F2FS_FS=y'):
    assert option in config.splitlines(), option
record = {'source': str(kernel), 'release': release, 'bytes': kernel.stat().st_size,
          'sha256': hashlib.sha256(kernel.read_bytes()).hexdigest()}
report.write_text(json.dumps(record, indent=2) + '\n')
PY
task_tmp=$(mktemp -d /tmp/pbam00-ota.XXXXXX)
trap 'rm -f "$task_tmp/ota_from_target_files"; rmdir "$task_tmp"' EXIT
python3 "$task_tools/make-ota-policy-tool.py" "$task_host/bin/ota_from_target_files" \
    "$task_tmp/ota_from_target_files" "$task_reports/install-policy-tool.json"
"$task_tmp/ota_from_target_files" --verbose --path "$task_host" "$task_target" "$task_package"
python3 "$task_tools/verify-package.py" "$task_package" \
    --kernel-evidence "$task_reports/kernel.json" --report "$task_reports/structure.json"
python3 "$task_tools/inspect-package.py" "$task_package" --report "$task_reports/installer.json"
python3 "$task_tools/verify-ota-signature.py" "$task_package" \
    --certificate build/make/target/product/security/testkey.x509.pem \
    --report "$task_reports/signature.json"
# Export exact formal images, compile their unchanged policy with C17, and
# retain one set for both systems. No C17 ramdisk or vendor variant is built.
python3 "$task_tools/export-shared-bottom.py" --android-root "$PWD" \
    --out-dir "${OUT_DIR:-out}" --ota "$task_package" \
    --c17-system "$task_c17_system" --output "$task_reports/shared-bottom"
sha256sum "$task_package" > "$task_package.sha256"
echo "A5_FULL_PACKAGE=$task_package"
