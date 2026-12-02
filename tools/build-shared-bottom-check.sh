#!/bin/bash
# Check newly selected shared vendor components without rebuilding a test kernel.
set -eo pipefail
test -f build/envsetup.sh
exec 9>/tmp/pbam00-full-build.lock
flock -n 9
python3 device/oppo/PBAM00/tools/stage-oplus.py
export OUT_DIR=${OUT_DIR:-out}
export SOONG_BUILD_THREADS=${PBAM00_SOONG_JOBS:-16}
export GOMAXPROCS=$SOONG_BUILD_THREADS
export GOGC=${GOGC:-25}
export GOMEMLIMIT=${GOMEMLIMIT:-16GiB}
source build/envsetup.sh
lunch custom_PBAM00-cp2a-userdebug
python3 device/oppo/PBAM00/tools/soong-memory.py
export SOONG_UI_NINJA_ARGS="-f $OUT_DIR/soong/bootstrap.pbam00-memory.ninja"
export GOMEMLIMIT=${PBAM00_NINJA_GOMEMLIMIT:-6GiB}
m -j"${PBAM00_BUILD_JOBS:-24}" \
    pbam00_oplus_bin_hw_vendor_oplus_hardware_charger_V12_service \
    pbam00_oplus_bin_hw_vendor_oplus_hardware_stability_oplus_project_V1_service \
    selinux_policy
