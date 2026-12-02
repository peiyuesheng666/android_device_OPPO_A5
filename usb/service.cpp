// SPDX-License-Identifier: Apache-2.0
#include "Usb.h"
#include <android-base/logging.h>
#include <hidl/HidlTransportSupport.h>

int main() {
    android::hardware::configureRpcThreadpool(2, true);
    android::sp<android::hardware::usb::V1_2::IUsb> service =
            new android::hardware::usb::V1_2::implementation::Usb();
    if (service->registerAsService() != android::OK) {
        LOG(ERROR) << "Cannot register A5 USB port HAL";
        return 1;
    }
    android::hardware::joinRpcThreadpool();
    return 1;
}
