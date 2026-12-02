#ifndef HIDL_GENERATED_VENDOR_QTI_HARDWARE_DISPLAY_MAPPEREXTENSIONS_V1_1_BPHWQTIMAPPEREXTENSIONS_H
#define HIDL_GENERATED_VENDOR_QTI_HARDWARE_DISPLAY_MAPPEREXTENSIONS_V1_1_BPHWQTIMAPPEREXTENSIONS_H

#include <hidl/HidlTransportSupport.h>

#include <vendor/qti/hardware/display/mapperextensions/1.1/IHwQtiMapperExtensions.h>

#include <mutex>
namespace vendor {
namespace qti {
namespace hardware {
namespace display {
namespace mapperextensions {
namespace V1_1 {

struct BpHwQtiMapperExtensions : public ::android::hardware::BpInterface<IQtiMapperExtensions>, public ::android::hardware::details::HidlInstrumentor {
    explicit BpHwQtiMapperExtensions(const ::android::sp<::android::hardware::IBinder> &_hidl_impl);

    /**
     * The pure class is what this class wraps.
     */
    typedef IQtiMapperExtensions Pure;

    /**
     * Type tag for use in template logic that indicates this is a 'proxy' class.
     */
    typedef ::android::hardware::details::bphw_tag _hidl_tag;

    virtual bool isRemote() const override { return true; }

    void onLastStrongRef(const void* id) override;

    // Methods from ::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions follow.
    static ::android::hardware::Return<::vendor::qti::hardware::display::mapperextensions::V1_0::Error>  _hidl_getSurfaceMetadata_V1(::android::hardware::IInterface* _hidl_this, ::android::hardware::details::HidlInstrumentor *_hidl_this_instrumentor, void* buffer, void* metadata);

    // Methods from ::vendor::qti::hardware::display::mapperextensions::V1_0::IQtiMapperExtensions follow.
    ::android::hardware::Return<void> getMapSecureBufferFlag(void* buffer, getMapSecureBufferFlag_cb _hidl_cb) override;
    ::android::hardware::Return<void> getInterlacedFlag(void* buffer, getInterlacedFlag_cb _hidl_cb) override;
    ::android::hardware::Return<void> getCustomDimensions(void* buffer, getCustomDimensions_cb _hidl_cb) override;
    ::android::hardware::Return<void> getRgbDataAddress(void* buffer, getRgbDataAddress_cb _hidl_cb) override;
    ::android::hardware::Return<void> calculateBufferAttributes(int32_t width, int32_t height, int32_t format, uint64_t usage, calculateBufferAttributes_cb _hidl_cb) override;
    ::android::hardware::Return<void> getColorSpace(void* buffer, getColorSpace_cb _hidl_cb) override;
    ::android::hardware::Return<void> getYuvPlaneInfo(void* buffer, getYuvPlaneInfo_cb _hidl_cb) override;
    ::android::hardware::Return<::vendor::qti::hardware::display::mapperextensions::V1_0::Error> setSingleBufferMode(void* buffer, bool enable) override;
    ::android::hardware::Return<void> getCustomFormatFlags(int32_t format, uint64_t usage, getCustomFormatFlags_cb _hidl_cb) override;
    ::android::hardware::Return<void> getFd(void* buffer, getFd_cb _hidl_cb) override;
    ::android::hardware::Return<void> getWidth(void* buffer, getWidth_cb _hidl_cb) override;
    ::android::hardware::Return<void> getHeight(void* buffer, getHeight_cb _hidl_cb) override;
    ::android::hardware::Return<void> getOffset(void* buffer, getOffset_cb _hidl_cb) override;
    ::android::hardware::Return<void> getSize(void* buffer, getSize_cb _hidl_cb) override;
    ::android::hardware::Return<void> getUnalignedWidth(void* buffer, getUnalignedWidth_cb _hidl_cb) override;
    ::android::hardware::Return<void> getUnalignedHeight(void* buffer, getUnalignedHeight_cb _hidl_cb) override;
    ::android::hardware::Return<void> getLayerCount(void* buffer, getLayerCount_cb _hidl_cb) override;
    ::android::hardware::Return<void> getId(void* buffer, getId_cb _hidl_cb) override;
    ::android::hardware::Return<void> getUsageFlags(void* buffer, getUsageFlags_cb _hidl_cb) override;
    ::android::hardware::Return<void> getFormat(void* buffer, getFormat_cb _hidl_cb) override;
    ::android::hardware::Return<void> getPrivateFlags(void* buffer, getPrivateFlags_cb _hidl_cb) override;
    ::android::hardware::Return<void> getSurfaceMetadata(void* buffer, getSurfaceMetadata_cb _hidl_cb) override;
    ::android::hardware::Return<void> getFormatLayout(int32_t format, uint64_t usage, int32_t flags, int32_t width, int32_t height, getFormatLayout_cb _hidl_cb) override;

    // Methods from ::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions follow.
    ::android::hardware::Return<::vendor::qti::hardware::display::mapperextensions::V1_0::Error> getSurfaceMetadata_V1(void* buffer, void* metadata) override;

    // Methods from ::android::hidl::base::V1_0::IBase follow.
    ::android::hardware::Return<void> interfaceChain(interfaceChain_cb _hidl_cb) override;
    ::android::hardware::Return<void> debug(const ::android::hardware::hidl_handle& fd, const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& options) override;
    ::android::hardware::Return<void> interfaceDescriptor(interfaceDescriptor_cb _hidl_cb) override;
    ::android::hardware::Return<void> getHashChain(getHashChain_cb _hidl_cb) override;
    ::android::hardware::Return<void> setHALInstrumentation() override;
    ::android::hardware::Return<bool> linkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient, uint64_t cookie) override;
    ::android::hardware::Return<void> ping() override;
    ::android::hardware::Return<void> getDebugInfo(getDebugInfo_cb _hidl_cb) override;
    ::android::hardware::Return<void> notifySyspropsChanged() override;
    ::android::hardware::Return<bool> unlinkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient) override;

private:
    std::mutex _hidl_mMutex;
    std::vector<::android::sp<::android::hardware::hidl_binder_death_recipient>> _hidl_mDeathRecipients;
};

}  // namespace V1_1
}  // namespace mapperextensions
}  // namespace display
}  // namespace hardware
}  // namespace qti
}  // namespace vendor

#endif  // HIDL_GENERATED_VENDOR_QTI_HARDWARE_DISPLAY_MAPPEREXTENSIONS_V1_1_BPHWQTIMAPPEREXTENSIONS_H
