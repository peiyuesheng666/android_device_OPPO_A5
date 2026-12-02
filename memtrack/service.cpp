// SPDX-License-Identifier: Apache-2.0
#include <aidl/android/hardware/memtrack/BnMemtrack.h>
#include <android-base/logging.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <hardware/memtrack.h>
#include <unistd.h>
#include <algorithm>
#include <cerrno>
#include <cstdlib>
#include <mutex>

using namespace aidl::android::hardware::memtrack;

// Preserve the stock KGSL accounting through its actual C HAL. No synthetic
// allocation sizes are returned when the driver cannot answer a request.
class LegacyMemtrack final : public BnMemtrack {
public:
    explicit LegacyMemtrack(const memtrack_module_t* module) : module_(module) {}

    ndk::ScopedAStatus getMemory(int32_t pid, MemtrackType type,
                                std::vector<MemtrackRecord>* result) override {
        result->clear();
        const int kind = static_cast<int>(type);
        if (pid < 0 || kind < MEMTRACK_TYPE_OTHER || kind >= MEMTRACK_NUM_TYPES)
            return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
        std::lock_guard<std::mutex> lock(mutex_);
        size_t count = 0;
        int error = module_->getMemory(module_, pid, kind, nullptr, &count);
        if (error) return failure(error);
        if (count > 1024) return failure(-EOVERFLOW);
        std::vector<memtrack_record> records(count);
        size_t returned = count;
        if (count) {
            error = module_->getMemory(module_, pid, kind, records.data(), &returned);
            if (error) return failure(error);
            if (returned > count) return failure(-EOVERFLOW);
        }
        for (size_t i = 0; i < returned; ++i) {
            MemtrackRecord record;
            record.flags = records[i].flags;
            record.sizeInBytes = records[i].size_in_bytes;
            result->push_back(record);
        }
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus getGpuDeviceInfo(std::vector<DeviceInfo>* result) override {
        result->clear();
        if (access("/sys/class/kgsl/kgsl-3d0", F_OK) != 0)
            return ndk::ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
        DeviceInfo info;
        info.id = 0;
        info.name = "kgsl-3d0";
        result->push_back(info);
        return ndk::ScopedAStatus::ok();
    }

private:
    static ndk::ScopedAStatus failure(int error) {
        if (error == -ENODEV || error == -ENOSYS || error == -EOPNOTSUPP)
            return ndk::ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
        return ndk::ScopedAStatus::fromServiceSpecificError(error);
    }
    const memtrack_module_t* module_;
    std::mutex mutex_;
};

int main() {
    const hw_module_t* hardware = nullptr;
    CHECK_EQ(hw_get_module(MEMTRACK_HARDWARE_MODULE_ID, &hardware), 0);
    const auto* module = reinterpret_cast<const memtrack_module_t*>(hardware);
    CHECK(module->getMemory);
    if (module->init) CHECK_EQ(module->init(module), 0);
    ABinderProcess_setThreadPoolMaxThreadCount(0);
    auto service = ndk::SharedRefBase::make<LegacyMemtrack>(module);
    const std::string instance = std::string(LegacyMemtrack::descriptor) + "/default";
    CHECK_EQ(AServiceManager_addService(service->asBinder().get(), instance.c_str()), STATUS_OK);
    ABinderProcess_joinThreadPool();
    return EXIT_FAILURE;
}
