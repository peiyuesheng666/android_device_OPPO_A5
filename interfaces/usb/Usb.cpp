// SPDX-License-Identifier: Apache-2.0
#define LOG_TAG "android.hardware.usb@1.2-service.pbam00"
#include "Usb.h"
#include "PortState.h"
#include <android-base/logging.h>
#include <android-base/unique_fd.h>
#include <cutils/uevent.h>
#include <poll.h>

namespace android::hardware::usb::V1_2::implementation {
using pbam00::usb::Connection;
using pbam00::usb::readPortState;
using V1_0::PortDataRole;
using V1_0::PortMode;
using V1_0::PortPowerRole;
using V1_0::Status;
namespace {
constexpr char kPort[] = "micro_usb";
void logCallback(const Return<void>& result) {
    if (!result.isOk()) LOG(ERROR) << "USB callback failed: " << result.description();
}
}

Usb::Usb() : mMonitor(&Usb::monitor, this) {}
Usb::~Usb() {
    mStop.store(true);
    mMonitor.join();
}

Return<void> Usb::setCallback(const sp<V1_0::IUsbCallback>& callback) {
    {
        std::lock_guard<std::mutex> publication(mPublishMutex);
        std::lock_guard<std::mutex> lock(mMutex);
        mCallback = callback;
    }
    return queryPortStatus();
}

Return<void> Usb::switchRole(const hidl_string& name, const V1_0::PortRole& role) {
    std::lock_guard<std::mutex> publication(mPublishMutex);
    sp<V1_0::IUsbCallback> callback;
    {
        std::lock_guard<std::mutex> lock(mMutex);
        callback = mCallback;
    }
    // MicroUSB roles follow physical ID/VBUS. No writable swap interface exists.
    // V1.0 switchRole callback has no NOT_SUPPORTED enum, so report ERROR.
    if (callback) logCallback(callback->notifyRoleSwitchStatus(
            name, role, name == kPort ? Status::ERROR : Status::INVALID_ARGUMENT));
    return Void();
}

Return<void> Usb::queryPortStatus() {
    std::lock_guard<std::mutex> publication(mPublishMutex);
    sp<V1_0::IUsbCallback> callback;
    {
        std::lock_guard<std::mutex> lock(mMutex);
        callback = mCallback;
    }
    if (!callback) return Void();
    const auto state = readPortState();
    if (!state.valid) LOG(ERROR) << "Cannot read USB port: " << state.error;
    PortStatus port{};
    auto& legacy = port.status_1_1.status;
    legacy.portName = kPort;
    legacy.supportedModes = PortMode::DRP;
    legacy.currentDataRole = PortDataRole::NONE;
    legacy.currentPowerRole = PortPowerRole::NONE;
    legacy.currentMode = PortMode::NONE;
    // DRP denotes ID-pin-selected UFP/DFP capability, not Type-C/PD or software swapping.
    port.status_1_1.supportedModes = static_cast<uint32_t>(V1_1::PortMode_1_1::DRP);
    port.status_1_1.currentMode = V1_1::PortMode_1_1::NONE;
    if (state.valid && state.connection == Connection::HOST) {
        legacy.currentDataRole = PortDataRole::HOST;
        legacy.currentPowerRole = PortPowerRole::SOURCE;
        legacy.currentMode = PortMode::DFP;
        port.status_1_1.currentMode = V1_1::PortMode_1_1::DFP;
    } else if (state.valid && (state.connection == Connection::DEVICE ||
                              state.connection == Connection::CHARGER)) {
        legacy.currentDataRole = state.connection == Connection::DEVICE
                                        ? PortDataRole::DEVICE : PortDataRole::NONE;
        legacy.currentPowerRole = PortPowerRole::SINK;
        legacy.currentMode = PortMode::UFP;
        port.status_1_1.currentMode = V1_1::PortMode_1_1::UFP;
    }
    port.contaminantProtectionStatus = ContaminantProtectionStatus::NONE;
    port.contaminantDetectionStatus = ContaminantDetectionStatus::NOT_SUPPORTED;
    Status result = state.valid ? Status::SUCCESS : Status::ERROR;
    sp<IUsbCallback> callback12 = IUsbCallback::castFrom(callback);
    sp<V1_1::IUsbCallback> callback11 = V1_1::IUsbCallback::castFrom(callback);
    if (callback12) {
        hidl_vec<PortStatus> ports{port};
        logCallback(callback12->notifyPortStatusChange_1_2(ports, result));
    } else if (callback11) {
        hidl_vec<V1_1::PortStatus_1_1> ports{port.status_1_1};
        logCallback(callback11->notifyPortStatusChange_1_1(ports, result));
    } else {
        hidl_vec<V1_0::PortStatus> ports{legacy};
        logCallback(callback->notifyPortStatusChange(ports, result));
    }
    return Void();
}

Return<void> Usb::enableContaminantPresenceDetection(const hidl_string&, bool) {
    LOG(WARNING) << "Contaminant detection is unsupported by this microUSB hardware";
    return Void();
}
Return<void> Usb::enableContaminantPresenceProtection(const hidl_string&, bool) {
    LOG(WARNING) << "Contaminant protection is unsupported by this microUSB hardware";
    return Void();
}

void Usb::monitor() {
    android::base::unique_fd events(uevent_open_socket(64 * 1024, true));
    if (events.get() < 0) PLOG(ERROR) << "Uevent unavailable; using sysfs polling";
    auto previous = readPortState();
    while (!mStop.load()) {
        pollfd fd{events.get(), POLLIN, 0};
        const int result = poll(&fd, events.get() < 0 ? 0 : 1, 1000);
        if (result > 0 && (fd.revents & (POLLERR | POLLHUP | POLLNVAL))) {
            LOG(ERROR) << "Uevent socket failed; using sysfs polling";
            events.reset();
        }
        if (result > 0 && (fd.revents & POLLIN)) {
            char message[4096];
            // Read through libcutils' credential-checked kernel receiver.
            uevent_kernel_multicast_recv(events.get(), message, sizeof(message));
        }
        // Every wake re-reads real nodes. Polling also covers missed driver uevents.
        auto current = readPortState();
        if (!(current == previous)) {
            LOG(INFO) << "USB state=" << static_cast<int>(current.connection)
                      << " valid=" << current.valid << " evidence=" << current.evidence
                      << " udc=" << current.udcState;
            previous = current;
            queryPortStatus();
        }
    }
}
}  // namespace android::hardware::usb::V1_2::implementation
