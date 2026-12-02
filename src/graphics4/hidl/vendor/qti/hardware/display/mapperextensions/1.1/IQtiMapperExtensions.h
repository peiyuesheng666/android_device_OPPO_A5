#ifndef HIDL_GENERATED_VENDOR_QTI_HARDWARE_DISPLAY_MAPPEREXTENSIONS_V1_1_IQTIMAPPEREXTENSIONS_H
#define HIDL_GENERATED_VENDOR_QTI_HARDWARE_DISPLAY_MAPPEREXTENSIONS_V1_1_IQTIMAPPEREXTENSIONS_H

#include <vendor/qti/hardware/display/mapperextensions/1.0/IQtiMapperExtensions.h>
#include <vendor/qti/hardware/display/mapperextensions/1.0/types.h>

#include <android/hidl/manager/1.0/IServiceNotification.h>

#include <hidl/HidlSupport.h>
#include <hidl/MQDescriptor.h>
#include <hidl/Status.h>
#include <utils/NativeHandle.h>
#include <utils/misc.h>

namespace vendor {
namespace qti {
namespace hardware {
namespace display {
namespace mapperextensions {
namespace V1_1 {

struct IQtiMapperExtensions : public ::vendor::qti::hardware::display::mapperextensions::V1_0::IQtiMapperExtensions {
    /**
     * Type tag for use in template logic that indicates this is a 'pure' class.
     */
    typedef ::android::hardware::details::i_tag _hidl_tag;

    /**
     * Fully qualified interface name: "vendor.qti.hardware.display.mapperextensions@1.1::IQtiMapperExtensions"
     */
    static const char* descriptor;

    /**
     * Returns whether this object's implementation is outside of the current process.
     */
    virtual bool isRemote() const override { return false; }

    /**
     * Return callback for getMapSecureBufferFlag
     */
    using getMapSecureBufferFlag_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, bool mapSecureBuffer)>;
    /*
     * Check if the secure buffer can be mapped
     */
    virtual ::android::hardware::Return<void> getMapSecureBufferFlag(void* buffer, getMapSecureBufferFlag_cb _hidl_cb) override = 0;

    /**
     * Return callback for getInterlacedFlag
     */
    using getInterlacedFlag_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, bool interlaced)>;
    /*
     * Check if the buffer is interlaced
     */
    virtual ::android::hardware::Return<void> getInterlacedFlag(void* buffer, getInterlacedFlag_cb _hidl_cb) override = 0;

    /**
     * Return callback for getCustomDimensions
     */
    using getCustomDimensions_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, int32_t stride, int32_t height)>;
    /*
     * Get custom dimensions from handle
     * Uses information in the metadata to return
     * custom stride and height
     */
    virtual ::android::hardware::Return<void> getCustomDimensions(void* buffer, getCustomDimensions_cb _hidl_cb) override = 0;

    /**
     * Return callback for getRgbDataAddress
     */
    using getRgbDataAddress_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, void* rgb_data)>;
    /*
     * Get RGB Data address
     */
    virtual ::android::hardware::Return<void> getRgbDataAddress(void* buffer, getRgbDataAddress_cb _hidl_cb) override = 0;

    /**
     * Return callback for calculateBufferAttributes
     */
    using calculateBufferAttributes_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, int32_t aligned_width, int32_t aligned_height, bool ubwc_enabled)>;
    /*
     * Calculate aligned width, aligned height and if UBWC is enabled from
     * the given width, height, format and gralloc usage
     */
    virtual ::android::hardware::Return<void> calculateBufferAttributes(int32_t width, int32_t height, int32_t format, uint64_t usage, calculateBufferAttributes_cb _hidl_cb) override = 0;

    /**
     * Return callback for getColorSpace
     */
    using getColorSpace_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, int32_t color_space)>;
    /*
     * Gets the color space from the gralloc metadata
     */
    virtual ::android::hardware::Return<void> getColorSpace(void* buffer, getColorSpace_cb _hidl_cb) override = 0;

    /**
     * Return callback for getYuvPlaneInfo
     */
    using getYuvPlaneInfo_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, const ::android::hardware::hidl_vec<::vendor::qti::hardware::display::mapperextensions::V1_0::YCbCrLayout>& layout)>;
    /*
     * Get YUV plane info
     * Returns a vector of YCbCrLayouts of size 2
     * The second member in the vector is populated if the buffer is interlaced
     */
    virtual ::android::hardware::Return<void> getYuvPlaneInfo(void* buffer, getYuvPlaneInfo_cb _hidl_cb) override = 0;

    /*
     * Set Single buffer mode
     */
    virtual ::android::hardware::Return<::vendor::qti::hardware::display::mapperextensions::V1_0::Error> setSingleBufferMode(void* buffer, bool enable) override = 0;

    /**
     * Return callback for getCustomFormatFlags
     */
    using getCustomFormatFlags_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, int32_t format, uint64_t priv_flags)>;
    /*
     * Get custom format and private handle flags for a given combination of
     * format and usage flags.
     */
    virtual ::android::hardware::Return<void> getCustomFormatFlags(int32_t format, uint64_t usage, getCustomFormatFlags_cb _hidl_cb) override = 0;

    /**
     * Return callback for getFd
     */
    using getFd_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, int32_t fd)>;
    /*
     * Get fd of allocated buffer.
     */
    virtual ::android::hardware::Return<void> getFd(void* buffer, getFd_cb _hidl_cb) override = 0;

    /**
     * Return callback for getWidth
     */
    using getWidth_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, int32_t width)>;
    /*
     * Get width of the actual allocated buffer.
     */
    virtual ::android::hardware::Return<void> getWidth(void* buffer, getWidth_cb _hidl_cb) override = 0;

    /**
     * Return callback for getHeight
     */
    using getHeight_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, int32_t height)>;
    /*
     * Get height of the actual allocated buffer.
     */
    virtual ::android::hardware::Return<void> getHeight(void* buffer, getHeight_cb _hidl_cb) override = 0;

    /**
     * Return callback for getOffset
     */
    using getOffset_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, uint64_t offset)>;
    /*
     * Get offset of allocated buffer.
     */
    virtual ::android::hardware::Return<void> getOffset(void* buffer, getOffset_cb _hidl_cb) override = 0;

    /**
     * Return callback for getSize
     */
    using getSize_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, uint64_t size)>;
    /*
     * Get size of allocated buffer.
     */
    virtual ::android::hardware::Return<void> getSize(void* buffer, getSize_cb _hidl_cb) override = 0;

    /**
     * Return callback for getUnalignedWidth
     */
    using getUnalignedWidth_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, int32_t unaligned_width)>;
    /*
     * Get width ask to allocate.
     */
    virtual ::android::hardware::Return<void> getUnalignedWidth(void* buffer, getUnalignedWidth_cb _hidl_cb) override = 0;

    /**
     * Return callback for getUnalignedHeight
     */
    using getUnalignedHeight_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, int32_t unaligned_height)>;
    /*
     * Get height ask to allocate.
     */
    virtual ::android::hardware::Return<void> getUnalignedHeight(void* buffer, getUnalignedHeight_cb _hidl_cb) override = 0;

    /**
     * Return callback for getLayerCount
     */
    using getLayerCount_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, uint64_t layer_count)>;
    /*
     * Get number of layer.
     */
    virtual ::android::hardware::Return<void> getLayerCount(void* buffer, getLayerCount_cb _hidl_cb) override = 0;

    /**
     * Return callback for getId
     */
    using getId_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, uint64_t id)>;
    /*
     * Get Id of allocated buffer.
     */
    virtual ::android::hardware::Return<void> getId(void* buffer, getId_cb _hidl_cb) override = 0;

    /**
     * Return callback for getUsageFlags
     */
    using getUsageFlags_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, uint64_t usage)>;
    /*
     * Get usage flags of allocated buffer.
     */
    virtual ::android::hardware::Return<void> getUsageFlags(void* buffer, getUsageFlags_cb _hidl_cb) override = 0;

    /**
     * Return callback for getFormat
     */
    using getFormat_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, int32_t format)>;
    /*
     * Get format of allocated buffer.
     */
    virtual ::android::hardware::Return<void> getFormat(void* buffer, getFormat_cb _hidl_cb) override = 0;

    /**
     * Return callback for getPrivateFlags
     */
    using getPrivateFlags_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, int32_t flags)>;
    /*
     * Get private flags of allocated buffer.
     */
    virtual ::android::hardware::Return<void> getPrivateFlags(void* buffer, getPrivateFlags_cb _hidl_cb) override = 0;

    /**
     * Return callback for getSurfaceMetadata
     */
    using getSurfaceMetadata_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, void* metadata)>;
    /*
     * Get graphics surface metadata address
     */
    virtual ::android::hardware::Return<void> getSurfaceMetadata(void* buffer, getSurfaceMetadata_cb _hidl_cb) override = 0;

    /**
     * Return callback for getFormatLayout
     */
    using getFormatLayout_cb = std::function<void(::vendor::qti::hardware::display::mapperextensions::V1_0::Error error, uint64_t size, const ::android::hardware::hidl_vec<::vendor::qti::hardware::display::mapperextensions::V1_0::PlaneLayout>& plane_info)>;
    /*
     * Get per plane layout information for given format, gralloc usage, width and height
     * Returns a vector of PlaneLayout whose size depends on the format
     *  For RGB & RAW formats size is 1
     *  For YUV semiplanar size :
     *   - progressive & compressed size is 4 including meta plane
     *   - progressive & linear size is 2
     *  For YUV semiplanar interlaced compressed size is 8 including meta plane
     *  For YUV planar size is 3
     * Output parameter "size" is representing the total size of the buffer.
     */
    virtual ::android::hardware::Return<void> getFormatLayout(int32_t format, uint64_t usage, int32_t flags, int32_t width, int32_t height, getFormatLayout_cb _hidl_cb) override = 0;

    /*
     * Get graphics surface metadata.
     * Pass a valid pointer to surface metadata.
     */
    virtual ::android::hardware::Return<::vendor::qti::hardware::display::mapperextensions::V1_0::Error> getSurfaceMetadata_V1(void* buffer, void* metadata) = 0;

    /**
     * Return callback for interfaceChain
     */
    using interfaceChain_cb = std::function<void(const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& descriptors)>;
    /*
     * Provides run-time type information for this object.
     * For example, for the following interface definition:
     *     package android.hardware.foo@1.0;
     *     interface IParent {};
     *     interface IChild extends IParent {};
     * Calling interfaceChain on an IChild object must yield the following:
     *     ["android.hardware.foo@1.0::IChild",
     *      "android.hardware.foo@1.0::IParent"
     *      "android.hidl.base@1.0::IBase"]
     *
     * @return descriptors a vector of descriptors of the run-time type of the
     *         object.
     */
    virtual ::android::hardware::Return<void> interfaceChain(interfaceChain_cb _hidl_cb) override;

    /*
     * Emit diagnostic information to the given file.
     *
     * Optionally overriden.
     *
     * @param fd      File descriptor to dump data to.
     *                Must only be used for the duration of this call.
     * @param options Arguments for debugging.
     *                Must support empty for default debug information.
     */
    virtual ::android::hardware::Return<void> debug(const ::android::hardware::hidl_handle& fd, const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& options) override;

    /**
     * Return callback for interfaceDescriptor
     */
    using interfaceDescriptor_cb = std::function<void(const ::android::hardware::hidl_string& descriptor)>;
    /*
     * Provides run-time type information for this object.
     * For example, for the following interface definition:
     *     package android.hardware.foo@1.0;
     *     interface IParent {};
     *     interface IChild extends IParent {};
     * Calling interfaceDescriptor on an IChild object must yield
     *     "android.hardware.foo@1.0::IChild"
     *
     * @return descriptor a descriptor of the run-time type of the
     *         object (the first element of the vector returned by
     *         interfaceChain())
     */
    virtual ::android::hardware::Return<void> interfaceDescriptor(interfaceDescriptor_cb _hidl_cb) override;

    /**
     * Return callback for getHashChain
     */
    using getHashChain_cb = std::function<void(const ::android::hardware::hidl_vec<::android::hardware::hidl_array<uint8_t, 32>>& hashchain)>;
    /*
     * Returns hashes of the source HAL files that define the interfaces of the
     * runtime type information on the object.
     * For example, for the following interface definition:
     *     package android.hardware.foo@1.0;
     *     interface IParent {};
     *     interface IChild extends IParent {};
     * Calling interfaceChain on an IChild object must yield the following:
     *     [(hash of IChild.hal),
     *      (hash of IParent.hal)
     *      (hash of IBase.hal)].
     *
     * SHA-256 is used as the hashing algorithm. Each hash has 32 bytes
     * according to SHA-256 standard.
     *
     * @return hashchain a vector of SHA-1 digests
     */
    virtual ::android::hardware::Return<void> getHashChain(getHashChain_cb _hidl_cb) override;

    /*
     * This method trigger the interface to enable/disable instrumentation based
     * on system property hal.instrumentation.enable.
     */
    virtual ::android::hardware::Return<void> setHALInstrumentation() override;

    /*
     * Registers a death recipient, to be called when the process hosting this
     * interface dies.
     *
     * @param recipient a hidl_death_recipient callback object
     * @param cookie a cookie that must be returned with the callback
     * @return success whether the death recipient was registered successfully.
     */
    virtual ::android::hardware::Return<bool> linkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient, uint64_t cookie) override;

    /*
     * Provides way to determine if interface is running without requesting
     * any functionality.
     */
    virtual ::android::hardware::Return<void> ping() override;

    /**
     * Return callback for getDebugInfo
     */
    using getDebugInfo_cb = std::function<void(const ::android::hidl::base::V1_0::DebugInfo& info)>;
    /*
     * Get debug information on references on this interface.
     * @return info debugging information. See comments of DebugInfo.
     */
    virtual ::android::hardware::Return<void> getDebugInfo(getDebugInfo_cb _hidl_cb) override;

    /*
     * This method notifies the interface that one or more system properties
     * have changed. The default implementation calls
     * (C++)  report_sysprop_change() in libcutils or
     * (Java) android.os.SystemProperties.reportSyspropChanged,
     * which in turn calls a set of registered callbacks (eg to update trace
     * tags).
     */
    virtual ::android::hardware::Return<void> notifySyspropsChanged() override;

    /*
     * Unregisters the registered death recipient. If this service was registered
     * multiple times with the same exact death recipient, this unlinks the most
     * recently registered one.
     *
     * @param recipient a previously registered hidl_death_recipient callback
     * @return success whether the death recipient was unregistered successfully.
     */
    virtual ::android::hardware::Return<bool> unlinkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient) override;

    // cast static functions
    /**
     * This performs a checked cast based on what the underlying implementation actually is.
     */
    static ::android::hardware::Return<::android::sp<::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions>> castFrom(const ::android::sp<::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions>& parent, bool emitError = false);
    /**
     * This performs a checked cast based on what the underlying implementation actually is.
     */
    static ::android::hardware::Return<::android::sp<::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions>> castFrom(const ::android::sp<::vendor::qti::hardware::display::mapperextensions::V1_0::IQtiMapperExtensions>& parent, bool emitError = false);
    /**
     * This performs a checked cast based on what the underlying implementation actually is.
     */
    static ::android::hardware::Return<::android::sp<::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions>> castFrom(const ::android::sp<::android::hidl::base::V1_0::IBase>& parent, bool emitError = false);

    // helper methods for interactions with the hwservicemanager
    /**
     * This gets the service of this type with the specified instance name. If the
     * service is currently not available or not in the VINTF manifest on a Trebilized
     * device, this will return nullptr. This is useful when you don't want to block
     * during device boot. If getStub is true, this will try to return an unwrapped
     * passthrough implementation in the same process. This is useful when getting an
     * implementation from the same partition/compilation group.
     *
     * In general, prefer getService(std::string,bool)
     */
    static ::android::sp<IQtiMapperExtensions> tryGetService(const std::string &serviceName="default", bool getStub=false);
    /**
     * Deprecated. See tryGetService(std::string, bool)
     */
    static ::android::sp<IQtiMapperExtensions> tryGetService(const char serviceName[], bool getStub=false)  { std::string str(serviceName ? serviceName : "");      return tryGetService(str, getStub); }
    /**
     * Deprecated. See tryGetService(std::string, bool)
     */
    static ::android::sp<IQtiMapperExtensions> tryGetService(const ::android::hardware::hidl_string& serviceName, bool getStub=false)  { std::string str(serviceName.c_str());      return tryGetService(str, getStub); }
    /**
     * Calls tryGetService("default", bool). This is the recommended instance name for singleton services.
     */
    static ::android::sp<IQtiMapperExtensions> tryGetService(bool getStub) { return tryGetService("default", getStub); }
    /**
     * This gets the service of this type with the specified instance name. If the
     * service is not in the VINTF manifest on a Trebilized device, this will return
     * nullptr. If the service is not available, this will wait for the service to
     * become available. If the service is a lazy service, this will start the service
     * and return when it becomes available. If getStub is true, this will try to
     * return an unwrapped passthrough implementation in the same process. This is
     * useful when getting an implementation from the same partition/compilation group.
     */
    static ::android::sp<IQtiMapperExtensions> getService(const std::string &serviceName="default", bool getStub=false);
    /**
     * Deprecated. See getService(std::string, bool)
     */
    static ::android::sp<IQtiMapperExtensions> getService(const char serviceName[], bool getStub=false)  { std::string str(serviceName ? serviceName : "");      return getService(str, getStub); }
    /**
     * Deprecated. See getService(std::string, bool)
     */
    static ::android::sp<IQtiMapperExtensions> getService(const ::android::hardware::hidl_string& serviceName, bool getStub=false)  { std::string str(serviceName.c_str());      return getService(str, getStub); }
    /**
     * Calls getService("default", bool). This is the recommended instance name for singleton services.
     */
    static ::android::sp<IQtiMapperExtensions> getService(bool getStub) { return getService("default", getStub); }
    /**
     * Registers a service with the service manager. For Trebilized devices, the service
     * must also be in the VINTF manifest.
     */
    __attribute__ ((warn_unused_result))::android::status_t registerAsService(const std::string &serviceName="default");
    /**
     * Registers for notifications for when a service is registered.
     */
    static bool registerForNotifications(
            const std::string &serviceName,
            const ::android::sp<::android::hidl::manager::V1_0::IServiceNotification> &notification);
};

//
// type declarations for package
//

static inline std::string toString(const ::android::sp<::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions>& o);

//
// type header definitions for package
//

static inline std::string toString(const ::android::sp<::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions>& o) {
    std::string os = "[class or subclass of ";
    os += ::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions::descriptor;
    os += "]";
    os += o->isRemote() ? "@remote" : "@local";
    return os;
}


}  // namespace V1_1
}  // namespace mapperextensions
}  // namespace display
}  // namespace hardware
}  // namespace qti
}  // namespace vendor

//
// global type declarations for package
//


#endif  // HIDL_GENERATED_VENDOR_QTI_HARDWARE_DISPLAY_MAPPEREXTENSIONS_V1_1_IQTIMAPPEREXTENSIONS_H
