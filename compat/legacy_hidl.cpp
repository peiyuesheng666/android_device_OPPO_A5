// SPDX-License-Identifier: Apache-2.0
// Export the canonical generated inline helpers under their old ABI names.
#include <android/hardware/gnss/1.0/IGnssNiCallback.h>
#include <android/hardware/wifi/1.0/IWifiChipEventCallback.h>
#include <hidl/HidlTransportSupport.h>

namespace gnss = android::hardware::gnss::V1_0;
namespace wifi = android::hardware::wifi::V1_0;
using Encoding = gnss::IGnssNiCallback::GnssNiEncodingType;
using Response = gnss::IGnssNiCallback::GnssUserResponseType;
using Flags = gnss::IGnssNiCallback::GnssNiNotifyFlags;

std::string legacyEncoding(Encoding value) asm("_ZN7android8hardware4gnss4V1_08toStringENS2_15IGnssNiCallback18GnssNiEncodingTypeE");
std::string legacyEncoding(Encoding value) { return gnss::toString(value); }
std::string legacyResponse(Response value) asm("_ZN7android8hardware4gnss4V1_08toStringENS2_15IGnssNiCallback20GnssUserResponseTypeE");
std::string legacyResponse(Response value) { return gnss::toString(value); }
std::string legacyFlags(uint32_t value) asm("_ZN7android8hardware4gnss4V1_08toStringINS2_15IGnssNiCallback17GnssNiNotifyFlagsEEENSt3__112basic_stringIcNS6_11char_traitsIcEENS6_9allocatorIcEEEEj");
std::string legacyFlags(uint32_t value) { return gnss::toString<Flags>(value); }

std::string legacyWifiCallback(const android::sp<wifi::IWifiChipEventCallback>& value)
        asm("_ZN7android8hardware4wifi4V1_08toStringERKNS_2spINS2_22IWifiChipEventCallbackEEE");
std::string legacyWifiCallback(const android::sp<wifi::IWifiChipEventCallback>& value) {
    return wifi::toString(value);
}

#if defined(__LP64__)
void legacyConfigureRpcThreadpool(unsigned int count, bool callerWillJoin)
        asm("_ZN7android8hardware22configureRpcThreadpoolEjb");
void legacyConfigureRpcThreadpool(unsigned int count, bool callerWillJoin) {
    android::hardware::configureRpcThreadpool(static_cast<size_t>(count), callerWillJoin);
}
#endif
