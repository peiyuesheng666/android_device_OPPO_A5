#ifndef HIDL_GENERATED_VENDOR_QTI_HARDWARE_DISPLAY_MAPPEREXTENSIONS_V1_1_BNHWQTIMAPPEREXTENSIONS_H
#define HIDL_GENERATED_VENDOR_QTI_HARDWARE_DISPLAY_MAPPEREXTENSIONS_V1_1_BNHWQTIMAPPEREXTENSIONS_H

#include <vendor/qti/hardware/display/mapperextensions/1.1/IHwQtiMapperExtensions.h>

namespace vendor {
namespace qti {
namespace hardware {
namespace display {
namespace mapperextensions {
namespace V1_1 {

struct BnHwQtiMapperExtensions : public ::android::hidl::base::V1_0::BnHwBase {
    explicit BnHwQtiMapperExtensions(const ::android::sp<IQtiMapperExtensions> &_hidl_impl);
    explicit BnHwQtiMapperExtensions(const ::android::sp<IQtiMapperExtensions> &_hidl_impl, const std::string& HidlInstrumentor_package, const std::string& HidlInstrumentor_interface);

    virtual ~BnHwQtiMapperExtensions();

    ::android::status_t onTransact(
            uint32_t _hidl_code,
            const ::android::hardware::Parcel &_hidl_data,
            ::android::hardware::Parcel *_hidl_reply,
            uint32_t _hidl_flags = 0,
            TransactCallback _hidl_cb = nullptr) override;


    /**
     * The pure class is what this class wraps.
     */
    typedef IQtiMapperExtensions Pure;

    /**
     * Type tag for use in template logic that indicates this is a 'native' class.
     */
    typedef ::android::hardware::details::bnhw_tag _hidl_tag;

    ::android::sp<IQtiMapperExtensions> getImpl() { return _hidl_mImpl; }
    // Methods from ::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions follow.
    static ::android::status_t _hidl_getSurfaceMetadata_V1(
            ::android::hidl::base::V1_0::BnHwBase* _hidl_this,
            const ::android::hardware::Parcel &_hidl_data,
            ::android::hardware::Parcel *_hidl_reply,
            TransactCallback _hidl_cb);



private:
    // Methods from ::vendor::qti::hardware::display::mapperextensions::V1_0::IQtiMapperExtensions follow.

    // Methods from ::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions follow.

    // Methods from ::android::hidl::base::V1_0::IBase follow.
    ::android::hardware::Return<void> ping();
    using getDebugInfo_cb = ::android::hidl::base::V1_0::IBase::getDebugInfo_cb;
    ::android::hardware::Return<void> getDebugInfo(getDebugInfo_cb _hidl_cb);

    ::android::sp<IQtiMapperExtensions> _hidl_mImpl;
};

}  // namespace V1_1
}  // namespace mapperextensions
}  // namespace display
}  // namespace hardware
}  // namespace qti
}  // namespace vendor

#endif  // HIDL_GENERATED_VENDOR_QTI_HARDWARE_DISPLAY_MAPPEREXTENSIONS_V1_1_BNHWQTIMAPPEREXTENSIONS_H
