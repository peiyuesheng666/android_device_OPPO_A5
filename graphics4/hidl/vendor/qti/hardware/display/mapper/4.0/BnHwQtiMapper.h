#ifndef HIDL_GENERATED_VENDOR_QTI_HARDWARE_DISPLAY_MAPPER_V4_0_BNHWQTIMAPPER_H
#define HIDL_GENERATED_VENDOR_QTI_HARDWARE_DISPLAY_MAPPER_V4_0_BNHWQTIMAPPER_H

#include <vendor/qti/hardware/display/mapper/4.0/IHwQtiMapper.h>

namespace vendor {
namespace qti {
namespace hardware {
namespace display {
namespace mapper {
namespace V4_0 {

struct BnHwQtiMapper : public ::android::hidl::base::V1_0::BnHwBase {
    explicit BnHwQtiMapper(const ::android::sp<IQtiMapper> &_hidl_impl);
    explicit BnHwQtiMapper(const ::android::sp<IQtiMapper> &_hidl_impl, const std::string& HidlInstrumentor_package, const std::string& HidlInstrumentor_interface);

    virtual ~BnHwQtiMapper();

    ::android::status_t onTransact(
            uint32_t _hidl_code,
            const ::android::hardware::Parcel &_hidl_data,
            ::android::hardware::Parcel *_hidl_reply,
            uint32_t _hidl_flags = 0,
            TransactCallback _hidl_cb = nullptr) override;


    /**
     * The pure class is what this class wraps.
     */
    typedef IQtiMapper Pure;

    /**
     * Type tag for use in template logic that indicates this is a 'native' class.
     */
    typedef ::android::hardware::details::bnhw_tag _hidl_tag;

    ::android::sp<IQtiMapper> getImpl() { return _hidl_mImpl; }
    // Methods from ::vendor::qti::hardware::display::mapper::V4_0::IQtiMapper follow.
    static ::android::status_t _hidl_getMapperExtensions(
            ::android::hidl::base::V1_0::BnHwBase* _hidl_this,
            const ::android::hardware::Parcel &_hidl_data,
            ::android::hardware::Parcel *_hidl_reply,
            TransactCallback _hidl_cb);



private:
    // Methods from ::android::hardware::graphics::mapper::V4_0::IMapper follow.

    // Methods from ::vendor::qti::hardware::display::mapper::V4_0::IQtiMapper follow.

    // Methods from ::android::hidl::base::V1_0::IBase follow.
    ::android::hardware::Return<void> ping();
    using getDebugInfo_cb = ::android::hidl::base::V1_0::IBase::getDebugInfo_cb;
    ::android::hardware::Return<void> getDebugInfo(getDebugInfo_cb _hidl_cb);

    ::android::sp<IQtiMapper> _hidl_mImpl;
};

}  // namespace V4_0
}  // namespace mapper
}  // namespace display
}  // namespace hardware
}  // namespace qti
}  // namespace vendor

#endif  // HIDL_GENERATED_VENDOR_QTI_HARDWARE_DISPLAY_MAPPER_V4_0_BNHWQTIMAPPER_H
