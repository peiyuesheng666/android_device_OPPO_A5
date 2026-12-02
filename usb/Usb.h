// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <android/hardware/usb/1.2/IUsb.h>
#include <android/hardware/usb/1.2/IUsbCallback.h>
#include <atomic>
#include <mutex>
#include <thread>

namespace android::hardware::usb::V1_2::implementation {
class Usb final : public IUsb {
  public:
    Usb();
    ~Usb() override;
    Return<void> switchRole(const hidl_string& portName, const V1_0::PortRole& role) override;
    Return<void> setCallback(const sp<V1_0::IUsbCallback>& callback) override;
    Return<void> queryPortStatus() override;
    Return<void> enableContaminantPresenceDetection(const hidl_string&, bool) override;
    Return<void> enableContaminantPresenceProtection(const hidl_string&, bool) override;
  private:
    void monitor();
    // Orders status snapshots, callback replacement and notifications. The HIDL
    // callback methods are oneway; the callback pointer lock is never held in IPC.
    std::mutex mPublishMutex;
    std::mutex mMutex;
    sp<V1_0::IUsbCallback> mCallback;
    std::atomic<bool> mStop{false};
    std::thread mMonitor;
};
}  // namespace android::hardware::usb::V1_2::implementation
