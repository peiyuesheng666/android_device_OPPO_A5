#ifndef HIDL_GENERATED_VENDOR_QTI_HARDWARE_DISPLAY_ALLOCATOR_V3_0_BNHWQTIALLOCATOR_H
#define HIDL_GENERATED_VENDOR_QTI_HARDWARE_DISPLAY_ALLOCATOR_V3_0_BNHWQTIALLOCATOR_H

#include <vendor/qti/hardware/display/allocator/3.0/IHwQtiAllocator.h>

namespace vendor {
namespace qti {
namespace hardware {
namespace display {
namespace allocator {
namespace V3_0 {

struct BnHwQtiAllocator : public ::android::hidl::base::V1_0::BnHwBase {
    explicit BnHwQtiAllocator(const ::android::sp<IQtiAllocator> &_hidl_impl);
    explicit BnHwQtiAllocator(const ::android::sp<IQtiAllocator> &_hidl_impl, const std::string& HidlInstrumentor_package, const std::string& HidlInstrumentor_interface);

    virtual ~BnHwQtiAllocator();

    ::android::status_t onTransact(
            uint32_t _hidl_code,
            const ::android::hardware::Parcel &_hidl_data,
            ::android::hardware::Parcel *_hidl_reply,
            uint32_t _hidl_flags = 0,
            TransactCallback _hidl_cb = nullptr) override;


    /**
     * The pure class is what this class wraps.
     */
    typedef IQtiAllocator Pure;

    /**
     * Type tag for use in template logic that indicates this is a 'native' class.
     */
    typedef ::android::hardware::details::bnhw_tag _hidl_tag;

    ::android::sp<IQtiAllocator> getImpl() { return _hidl_mImpl; }

private:
    // Methods from ::android::hardware::graphics::allocator::V3_0::IAllocator follow.

    // Methods from ::android::hidl::base::V1_0::IBase follow.
    ::android::hardware::Return<void> ping();
    using getDebugInfo_cb = ::android::hidl::base::V1_0::IBase::getDebugInfo_cb;
    ::android::hardware::Return<void> getDebugInfo(getDebugInfo_cb _hidl_cb);

    ::android::sp<IQtiAllocator> _hidl_mImpl;
};

}  // namespace V3_0
}  // namespace allocator
}  // namespace display
}  // namespace hardware
}  // namespace qti
}  // namespace vendor

#endif  // HIDL_GENERATED_VENDOR_QTI_HARDWARE_DISPLAY_ALLOCATOR_V3_0_BNHWQTIALLOCATOR_H
