// SPDX-License-Identifier: Apache-2.0
// Keep original display callbacks; route interaction boosts to the real timed perf service.
#include <aidl/android/hardware/power/BnPower.h>
#include <android-base/logging.h>
#include <android-base/file.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <hardware/hardware.h>
#include <hardware/power.h>
#include <cstdlib>
#include <algorithm>
#include <dlfcn.h>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

using namespace aidl::android::hardware::power;
using ndk::ScopedAStatus;

class Power final : public BnPower {
  public:
    explicit Power(power_module_t* module) : module_(module) {
        if (module_->init) module_->init(module_);
        perfClient_ = dlopen("libqti-perfd-client.so", RTLD_NOW | RTLD_LOCAL);
        if (perfClient_) {
            acquire_ = reinterpret_cast<Acquire>(dlsym(perfClient_, "perf_lock_acq"));
            release_ = reinterpret_cast<Release>(dlsym(perfClient_, "perf_lock_rel"));
        }
        if (!acquire_ || !release_) LOG(ERROR) << "Timed interaction perf interface unavailable";
    }

    ScopedAStatus isModeSupported(Mode mode, bool* supported) override {
        *supported = mode == Mode::DOUBLE_TAP_TO_WAKE ||
                (mode == Mode::INTERACTIVE && module_->setInteractive != nullptr);
        return ScopedAStatus::ok();
    }

    ScopedAStatus setMode(Mode mode, bool enabled) override {
        if (mode == Mode::DOUBLE_TAP_TO_WAKE) {
            std::lock_guard lock(mutex_);
            const std::string value = enabled ? "1" : "0";
            std::string actual;
            if (!android::base::WriteStringToFile(value, kDoubleTapPath) ||
                !android::base::ReadFileToString(kDoubleTapPath, &actual) ||
                actual.empty() || actual.front() != value.front()) {
                PLOG(ERROR) << "Touchscreen double tap mode was not applied";
                return ScopedAStatus::fromServiceSpecificError(EIO);
            }
            LOG(INFO) << "Touchscreen double tap wake " << value;
            return ScopedAStatus::ok();
        }
        if (mode != Mode::INTERACTIVE || !module_->setInteractive) return unsupported();
        std::lock_guard lock(mutex_);
        module_->setInteractive(module_, enabled ? 1 : 0);
        return ScopedAStatus::ok();
    }

    ScopedAStatus isBoostSupported(Boost boost, bool* supported) override {
        *supported = boost == Boost::INTERACTION && acquire_ && release_;
        return ScopedAStatus::ok();
    }

    ScopedAStatus setBoost(Boost boost, int32_t durationMs) override {
        if (boost != Boost::INTERACTION || !acquire_ || !release_) return unsupported();
        std::lock_guard lock(mutex_);
        if (durationMs < 0) {
            if (boostHandle_ > 0 && release_(boostHandle_) != 0) {
                LOG(ERROR) << "CPU interaction perf cancellation failed";
                return ScopedAStatus::fromServiceSpecificError(-1);
            }
            boostHandle_ = 0;
            return ScopedAStatus::ok();
        }
        // A.35 power.qcom's interaction() is an empty function. Its perf service
        // still implements real expiring CPU frequency requests; the stock scroll
        // resource is 0x40800100. Both logical clusters share policy0 on this kernel.
        int resources[] = {0x40800100, 1401};
        const int duration = durationMs == 0 ? 200 : std::clamp(durationMs, 1, 5000);
        int handle = acquire_(boostHandle_, duration, resources, 2);
        if (handle <= 0 && boostHandle_ > 0) handle = acquire_(0, duration, resources, 2);
        if (handle <= 0) {
            boostHandle_ = 0;
            LOG(ERROR) << "CPU interaction perf request failed";
            return ScopedAStatus::fromServiceSpecificError(-1);
        }
        boostHandle_ = handle;
        if (!boostVerified_) {
            LOG(INFO) << "Real timed CPU interaction request accepted, handle " << handle;
            boostVerified_ = true;
        }
        return ScopedAStatus::ok();
    }

    ScopedAStatus createHintSession(int32_t, int32_t, const std::vector<int32_t>&,
                                   int64_t, std::shared_ptr<IPowerHintSession>* session) override {
        *session = nullptr;
        return unsupported();
    }

    ScopedAStatus getHintSessionPreferredRate(int64_t* rate) override {
        *rate = 0;
        return unsupported();
    }

  private:
    static constexpr const char* kDoubleTapPath = "/proc/touchpanel/double_tap_enable";
    static ScopedAStatus unsupported() {
        return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
    }
    using Acquire = int (*)(int, int, int*, int);
    using Release = int (*)(int);
    power_module_t* module_;
    void* perfClient_ = nullptr;
    Acquire acquire_ = nullptr;
    Release release_ = nullptr;
    int boostHandle_ = 0;
    bool boostVerified_ = false;
    std::mutex mutex_;
};

int main(int argc, char** argv) {
    (void)argc;
    android::base::InitLogging(argv);
    const hw_module_t* module = nullptr;
    const int result = hw_get_module(POWER_HARDWARE_MODULE_ID, &module);
    CHECK_EQ(result, 0) << "Cannot load the original power.qcom C HAL";
    CHECK(module != nullptr);
    CHECK(module->module_api_version >= POWER_MODULE_API_VERSION_0_2);
    LOG(INFO) << "Loaded original power module: " << module->name;
    auto service = ndk::SharedRefBase::make<Power>(
            reinterpret_cast<power_module_t*>(const_cast<hw_module_t*>(module)));
    ABinderProcess_setThreadPoolMaxThreadCount(0);
    const std::string instance = std::string(Power::descriptor) + "/default";
    CHECK_EQ(AServiceManager_addService(service->asBinder().get(), instance.c_str()), STATUS_OK);
    ABinderProcess_joinThreadPool();
    return EXIT_FAILURE;
}
