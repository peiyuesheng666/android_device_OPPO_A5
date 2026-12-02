// SPDX-License-Identifier: Apache-2.0
// Resolve the actual service for each release. A local HIDL service cannot
// register its own binder death recipient; do not use the old client's cached
// remote-only connection initializer from the timer callback.
#include <vendor/qti/hardware/perf/1.0/IPerf.h>
#include <unistd.h>
extern "C" int perf_lock_rel(int handle) {
    if (handle <= 0) return -1;
    auto service = vendor::qti::hardware::perf::V1_0::IPerf::tryGetService();
    if (service == nullptr) return -1;
    auto result = service->perfLockRelease(handle, gettid());
    return result.isOk() ? 0 : -1;
}
