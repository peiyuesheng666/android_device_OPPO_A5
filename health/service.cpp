// SPDX-License-Identifier: Apache-2.0
#include "EmmcHealth.h"

#include <android-base/file.h>
#include <android-base/logging.h>
#include <android-base/stringprintf.h>
#include <android/binder_interface_utils.h>
#include <health-impl/ChargerUtils.h>
#include <health-impl/Health.h>
#include <health/utils.h>

#include <cstdio>
#include <mutex>
#include <sys/stat.h>
#include <unistd.h>

namespace {
using aidl::android::hardware::health::HalHealthLoop;
using aidl::android::hardware::health::Health;
using aidl::android::hardware::health::StorageInfo;
using aidl::android::hardware::health::charger::ChargerCallback;
using aidl::android::hardware::health::charger::ChargerModeMain;
constexpr const char* kEmmc = "/sys/devices/platform/soc/7824900.sdhci/mmc_host/mmc0/mmc0:0001/";
constexpr const char* kLifetime = "/dev/a5-emmc/health_descriptor/life_time_estimation_";

bool PublishLifetime(char suffix, int value) {
    const std::string path = std::string(kLifetime) + suffix;
    const std::string temporary = path + ".tmp";
    if (!android::base::WriteStringToFile(android::base::StringPrintf("%x\n", value), temporary) ||
        chmod(temporary.c_str(), 0644) || rename(temporary.c_str(), path.c_str())) {
        unlink(temporary.c_str());
        return false;
    }
    return true;
}

bool ReadStorage(StorageInfo* info) {
    std::string type, lifetime, eol, revision;
    const std::string base(kEmmc);
    if (!android::base::ReadFileToString(base + "type", &type) ||
        !android::base::ReadFileToString(base + "life_time", &lifetime) ||
        !android::base::ReadFileToString(base + "pre_eol_info", &eol) ||
        !android::base::ReadFileToString(base + "rev", &revision)) return false;
    pbam00::EmmcHealth parsed;
    if (!pbam00::ParseEmmcHealth(type, lifetime, eol, revision, &parsed)) return false;
    StorageInfo result;
    result.lifetimeA = parsed.lifetime_a;
    result.lifetimeB = parsed.lifetime_b;
    result.eol = parsed.pre_eol;
    result.version = android::base::StringPrintf("eMMC EXT_CSD rev 0x%02x", parsed.revision);
    *info = std::move(result);
    return true;
}

class A5Health final : public Health {
  public:
    using Health::Health;
    void OnHealthInfoChanged(const aidl::android::hardware::health::HealthInfo& info) override {
        {
            std::lock_guard lock(publishMutex_);
            StorageInfo storage;
            // Publish the real EXT_CSD endurance bins through vold's existing
            // fstab sysfs_path interface. No synthetic percentage or UFS device.
            if (!ReadStorage(&storage) ||
                !PublishLifetime('a', storage.lifetimeA) ||
                !PublishLifetime('b', storage.lifetimeB)) {
                unlink((std::string(kLifetime) + 'a').c_str());
                unlink((std::string(kLifetime) + 'b').c_str());
                LOG(ERROR) << "Cannot publish real eMMC endurance bins for vold";
            }
        }
        Health::OnHealthInfoChanged(info);
    }
    ndk::ScopedAStatus getStorageInfo(std::vector<StorageInfo>* out) override {
        out->clear();
        StorageInfo info;
        if (!ReadStorage(&info)) return ndk::ScopedAStatus::fromServiceSpecificError(EIO);
        out->push_back(std::move(info));
        return ndk::ScopedAStatus::ok();
    }
  private:
    std::mutex publishMutex_;
};
}  // namespace

int main(int argc, char** argv) {
    // A read-only diagnostic mode exercises the same parser without registering a HAL.
    if (argc == 2 && std::string_view(argv[1]) == "--read-storage") {
        StorageInfo info;
        if (!ReadStorage(&info)) return 1;
        std::printf("%s\n", info.toString().c_str());
        return 0;
    }
    auto config = std::make_unique<healthd_config>();
    android::hardware::health::InitHealthdConfig(config.get());
    auto binder = ndk::SharedRefBase::make<A5Health>("default", std::move(config));
    if (argc >= 2 && std::string_view(argv[1]) == "--charger")
        return ChargerModeMain(binder, std::make_shared<ChargerCallback>(binder));
    LOG(INFO) << "Starting PBAM00 health HAL with real eMMC health data.";
    return std::make_shared<HalHealthLoop>(binder, binder)->StartLoop();
}
