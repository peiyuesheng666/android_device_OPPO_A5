#!/bin/bash
# Build from the Android checkout root; all board implementation stays in PBAM00.
set -eo pipefail
test -f build/envsetup.sh
# Use Soong's supported native backend to reduce host graph memory.
export SOONG_NINJA=${SOONG_NINJA:-ninja}
exec 9>/tmp/pbam00-full-build.lock
flock -n 9
task_tools=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
export OUT_DIR=${OUT_DIR:-out}
# The split graph/execution stages must not bypass a product-change clean.
# Preserve this project's current out and fail for review instead of deleting it.
task_previous="$OUT_DIR/target/product/PBAM00/previous_build_config.mk"
if test -f "$task_previous" && [ "$(cat "$task_previous")" != 'PREVIOUS_BUILD_CONFIG := custom_PBAM00-userdebug' ]; then
    echo 'A5 previous build configuration changed; preserve out and review' >&2
    exit 1
fi
python3 "$task_tools/stage-oplus.py"
python3 "$task_tools/prepare-kernel.py" kernel/oppo/PBAM00
nproc
free -h
df -h .
task_jobs=${PBAM00_BUILD_JOBS:-$(nproc)}
# Pass explicit concurrency through m; Soong supplies the backend flags.
# Do not hardcode NINJA_ARGS=-j, which is incompatible with Siso overrides.
export SOONG_BUILD_THREADS=${PBAM00_SOONG_JOBS:-16}
export GOMAXPROCS=$SOONG_BUILD_THREADS
# Soong's unbounded Go heap otherwise swaps heavily on this 20GiB builder.
export GOGC=${GOGC:-25}
export GOMEMLIMIT=${GOMEMLIMIT:-14GiB}
# Keep the requested local worker count, but avoid Siso's 512*CPU default
# background fan-out. These native keys are supported by the pinned prebuilt.
if [ "$SOONG_NINJA" = siso ]; then
    export SISO_LIMITS=${SISO_LIMITS:-step=256,preproc=$((task_jobs * 2)),scandeps=$task_jobs,cache=64}
fi
if command -v ccache >/dev/null; then
    export USE_CCACHE=1 CCACHE_EXEC=/usr/bin/ccache
    export CCACHE_DIR=${CCACHE_DIR:-/root/.cache/ccache-pbam00}
    # The sandbox needs an existing directory before binding the cache path.
    mkdir -p "$CCACHE_DIR"
fi
source build/envsetup.sh
lunch custom_PBAM00-cp2a-userdebug
date -Is
# Bootstrap deliberately clears its process environment. Carry the host-only
# Go limits through the existing Ninja argument hook, without editing Soong.
if test ! -s "$OUT_DIR/soong/bootstrap.ninja"; then
    SOONG_UI_NINJA_ARGS=-n m -j"$task_jobs" otapackage || true
fi
python3 "$task_tools/soong-memory.py"
export SOONG_UI_NINJA_ARGS="-f $OUT_DIR/soong/bootstrap.pbam00-memory.ninja"
# Bootstrap retains its recorded cap; only Go-based backends use this heap cap.
export GOMEMLIMIT=${PBAM00_NINJA_GOMEMLIMIT:-6GiB}
if [ "$SOONG_NINJA" = ninja ]; then
    # Generate the complete official Soong/Kati graph, then copy only its rule
    # header with scheduling bindings. All actions and dependency shards remain
    # unchanged. Keep native heavy jobs and JVM jobs in the same two-slot pool.
    test -z "${NINJA_ARGS:-}${NINJA_EXTRA_ARGS:-}"
    export NINJA_HIGHMEM_NUM_JOBS=2
    m --skip-ninja -j"$task_jobs" otapackage
    python3 "$task_tools/ninja-host-memory.py"
    export NINJA_EXTRA_ARGS="-f $OUT_DIR/combined-custom_PBAM00.pbam00-host-memory.ninja"
    # --config-only skips repeated graph generation. The explicit full graph
    # above still includes both Kati graphs and every normal otapackage action;
    # Soong UI keeps its normal environment, sandbox and missing-output checks.
    task_ninja_rc=0
    m --config-only -j"$task_jobs" otapackage || task_ninja_rc=$?
    python3 "$task_tools/ninja-host-memory.py" --restore-combined
    test "$task_ninja_rc" -eq 0 || exit "$task_ninja_rc"
else
    m -j"$task_jobs" otapackage
fi
