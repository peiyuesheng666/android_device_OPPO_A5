#define LOG_TAG "vendor.qti.hardware.display.mapperextensions@1.1::QtiMapperExtensions"

#include <log/log.h>
#include <cutils/trace.h>
#include <hidl/HidlTransportSupport.h>

#include <hidl/Static.h>
#include <hwbinder/ProcessState.h>
#include <utils/Trace.h>
#include <android/hidl/manager/1.0/IServiceManager.h>
#include <vendor/qti/hardware/display/mapperextensions/1.1/BpHwQtiMapperExtensions.h>
#include <vendor/qti/hardware/display/mapperextensions/1.1/BnHwQtiMapperExtensions.h>
#include <vendor/qti/hardware/display/mapperextensions/1.1/BsQtiMapperExtensions.h>
#include <vendor/qti/hardware/display/mapperextensions/1.0/BpHwQtiMapperExtensions.h>
#include <android/hidl/base/1.0/BpHwBase.h>
#include <hidl/ServiceManagement.h>

namespace vendor {
namespace qti {
namespace hardware {
namespace display {
namespace mapperextensions {
namespace V1_1 {

const char* IQtiMapperExtensions::descriptor("vendor.qti.hardware.display.mapperextensions@1.1::IQtiMapperExtensions");

__attribute__((constructor)) static void static_constructor() {
    ::android::hardware::details::getBnConstructorMap().set(IQtiMapperExtensions::descriptor,
            [](void *iIntf) -> ::android::sp<::android::hardware::IBinder> {
                return new BnHwQtiMapperExtensions(static_cast<IQtiMapperExtensions *>(iIntf));
            });
    ::android::hardware::details::getBsConstructorMap().set(IQtiMapperExtensions::descriptor,
            [](void *iIntf) -> ::android::sp<::android::hidl::base::V1_0::IBase> {
                return new BsQtiMapperExtensions(static_cast<IQtiMapperExtensions *>(iIntf));
            });
}

__attribute__((destructor))static void static_destructor() {
    ::android::hardware::details::getBnConstructorMap().erase(IQtiMapperExtensions::descriptor);
    ::android::hardware::details::getBsConstructorMap().erase(IQtiMapperExtensions::descriptor);
}

// Methods from ::vendor::qti::hardware::display::mapperextensions::V1_0::IQtiMapperExtensions follow.
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getMapSecureBufferFlag(void* buffer, getMapSecureBufferFlag_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getInterlacedFlag(void* buffer, getInterlacedFlag_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getCustomDimensions(void* buffer, getCustomDimensions_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getRgbDataAddress(void* buffer, getRgbDataAddress_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::calculateBufferAttributes(int32_t width, int32_t height, int32_t format, uint64_t usage, calculateBufferAttributes_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getColorSpace(void* buffer, getColorSpace_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getYuvPlaneInfo(void* buffer, getYuvPlaneInfo_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<::vendor::qti::hardware::display::mapperextensions::V1_0::Error> IQtiMapperExtensions::setSingleBufferMode(void* buffer, bool enable)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getCustomFormatFlags(int32_t format, uint64_t usage, getCustomFormatFlags_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getFd(void* buffer, getFd_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getWidth(void* buffer, getWidth_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getHeight(void* buffer, getHeight_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getOffset(void* buffer, getOffset_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getSize(void* buffer, getSize_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getUnalignedWidth(void* buffer, getUnalignedWidth_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getUnalignedHeight(void* buffer, getUnalignedHeight_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getLayerCount(void* buffer, getLayerCount_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getId(void* buffer, getId_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getUsageFlags(void* buffer, getUsageFlags_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getFormat(void* buffer, getFormat_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getPrivateFlags(void* buffer, getPrivateFlags_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getSurfaceMetadata(void* buffer, getSurfaceMetadata_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapperExtensions::getFormatLayout(int32_t format, uint64_t usage, int32_t flags, int32_t width, int32_t height, getFormatLayout_cb _hidl_cb)

// Methods from ::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions follow.
// no default implementation for: ::android::hardware::Return<::vendor::qti::hardware::display::mapperextensions::V1_0::Error> IQtiMapperExtensions::getSurfaceMetadata_V1(void* buffer, void* metadata)

// Methods from ::android::hidl::base::V1_0::IBase follow.
::android::hardware::Return<void> IQtiMapperExtensions::interfaceChain(interfaceChain_cb _hidl_cb){
    _hidl_cb({
        ::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions::descriptor,
        ::vendor::qti::hardware::display::mapperextensions::V1_0::IQtiMapperExtensions::descriptor,
        ::android::hidl::base::V1_0::IBase::descriptor,
    });
    return ::android::hardware::Void();
}

::android::hardware::Return<void> IQtiMapperExtensions::debug(const ::android::hardware::hidl_handle& fd, const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& options){
    (void)fd;
    (void)options;
    return ::android::hardware::Void();
}

::android::hardware::Return<void> IQtiMapperExtensions::interfaceDescriptor(interfaceDescriptor_cb _hidl_cb){
    _hidl_cb(::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions::descriptor);
    return ::android::hardware::Void();
}

::android::hardware::Return<void> IQtiMapperExtensions::getHashChain(getHashChain_cb _hidl_cb){
    _hidl_cb({
        (uint8_t[32]){0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0} /* 0000000000000000000000000000000000000000000000000000000000000000 */,
        (uint8_t[32]){19,236,162,103,145,108,148,10,212,78,8,238,94,67,226,43,178,79,166,175,231,242,184,36,234,157,108,117,61,23,225,217} /* 13eca267916c940ad44e08ee5e43e22bb24fa6afe7f2b824ea9d6c753d17e1d9 */,
        (uint8_t[32]){236,127,215,158,208,45,250,133,188,73,148,38,173,174,62,190,35,239,5,36,243,205,105,87,19,147,36,184,59,24,202,76} /* ec7fd79ed02dfa85bc499426adae3ebe23ef0524f3cd6957139324b83b18ca4c */});
    return ::android::hardware::Void();
}

::android::hardware::Return<void> IQtiMapperExtensions::setHALInstrumentation(){
    return ::android::hardware::Void();
}

::android::hardware::Return<bool> IQtiMapperExtensions::linkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient, uint64_t cookie){
    (void)cookie;
    return (recipient != nullptr);
}

::android::hardware::Return<void> IQtiMapperExtensions::ping(){
    return ::android::hardware::Void();
}

::android::hardware::Return<void> IQtiMapperExtensions::getDebugInfo(getDebugInfo_cb _hidl_cb){
    ::android::hidl::base::V1_0::DebugInfo info = {};
    info.pid = -1;
    info.ptr = 0;
    info.arch = 
    #if defined(__LP64__)
    ::android::hidl::base::V1_0::DebugInfo::Architecture::IS_64BIT
    #else
    ::android::hidl::base::V1_0::DebugInfo::Architecture::IS_32BIT
    #endif
    ;
    _hidl_cb(info);
    return ::android::hardware::Void();
}

::android::hardware::Return<void> IQtiMapperExtensions::notifySyspropsChanged(){
    ::android::report_sysprop_change();
    return ::android::hardware::Void();
}

::android::hardware::Return<bool> IQtiMapperExtensions::unlinkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient){
    return (recipient != nullptr);
}


::android::hardware::Return<::android::sp<::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions>> IQtiMapperExtensions::castFrom(const ::android::sp<::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions>& parent, bool /* emitError */) {
    return parent;
}

::android::hardware::Return<::android::sp<::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions>> IQtiMapperExtensions::castFrom(const ::android::sp<::vendor::qti::hardware::display::mapperextensions::V1_0::IQtiMapperExtensions>& parent, bool emitError) {
    return ::android::hardware::details::castInterface<IQtiMapperExtensions, ::vendor::qti::hardware::display::mapperextensions::V1_0::IQtiMapperExtensions, BpHwQtiMapperExtensions>(
            parent, "vendor.qti.hardware.display.mapperextensions@1.1::IQtiMapperExtensions", emitError);
}

::android::hardware::Return<::android::sp<::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions>> IQtiMapperExtensions::castFrom(const ::android::sp<::android::hidl::base::V1_0::IBase>& parent, bool emitError) {
    return ::android::hardware::details::castInterface<IQtiMapperExtensions, ::android::hidl::base::V1_0::IBase, BpHwQtiMapperExtensions>(
            parent, "vendor.qti.hardware.display.mapperextensions@1.1::IQtiMapperExtensions", emitError);
}

BpHwQtiMapperExtensions::BpHwQtiMapperExtensions(const ::android::sp<::android::hardware::IBinder> &_hidl_impl)
        : BpInterface<IQtiMapperExtensions>(_hidl_impl),
          ::android::hardware::details::HidlInstrumentor("vendor.qti.hardware.display.mapperextensions@1.1", "IQtiMapperExtensions") {
}

void BpHwQtiMapperExtensions::onLastStrongRef(const void* id) {
    {
        std::unique_lock<std::mutex> lock(_hidl_mMutex);
        _hidl_mDeathRecipients.clear();
    }

    BpInterface<IQtiMapperExtensions>::onLastStrongRef(id);
}
// Methods from ::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions follow.
::android::hardware::Return<::vendor::qti::hardware::display::mapperextensions::V1_0::Error> BpHwQtiMapperExtensions::_hidl_getSurfaceMetadata_V1(::android::hardware::IInterface *_hidl_this, ::android::hardware::details::HidlInstrumentor *_hidl_this_instrumentor, void* buffer, void* metadata) {
    #ifdef __ANDROID_DEBUGGABLE__
    bool mEnableInstrumentation = _hidl_this_instrumentor->isInstrumentationEnabled();
    const auto &mInstrumentationCallbacks = _hidl_this_instrumentor->getInstrumentationCallbacks();
    #else
    (void) _hidl_this_instrumentor;
    #endif // __ANDROID_DEBUGGABLE__
    ::android::ScopedTrace PASTE(___tracer, __LINE__) (ATRACE_TAG_HAL, "HIDL::IQtiMapperExtensions::getSurfaceMetadata_V1::client");
    #ifdef __ANDROID_DEBUGGABLE__
    if (UNLIKELY(mEnableInstrumentation)) {
        std::vector<void *> _hidl_args;
        _hidl_args.push_back((void *)&buffer);
        _hidl_args.push_back((void *)&metadata);
        for (const auto &callback: mInstrumentationCallbacks) {
            callback(InstrumentationEvent::CLIENT_API_ENTRY, "vendor.qti.hardware.display.mapperextensions", "1.1", "IQtiMapperExtensions", "getSurfaceMetadata_V1", &_hidl_args);
        }
    }
    #endif // __ANDROID_DEBUGGABLE__

    ::android::hardware::Parcel _hidl_data;
    ::android::hardware::Parcel _hidl_reply;
    ::android::status_t _hidl_err;
    ::android::status_t _hidl_transact_err;
    ::android::hardware::Status _hidl_status;

    ::vendor::qti::hardware::display::mapperextensions::V1_0::Error _hidl_out_error;

    _hidl_err = _hidl_data.writeInterfaceToken(BpHwQtiMapperExtensions::descriptor);
    if (_hidl_err != ::android::OK) { goto _hidl_error; }

    (void)buffer;
    LOG_ALWAYS_FATAL("Pointer is only supported in passthrough mode");

    if (_hidl_err != ::android::OK) { goto _hidl_error; }

    (void)metadata;
    LOG_ALWAYS_FATAL("Pointer is only supported in passthrough mode");

    if (_hidl_err != ::android::OK) { goto _hidl_error; }

    _hidl_transact_err = ::android::hardware::IInterface::asBinder(_hidl_this)->transact(24 /* getSurfaceMetadata_V1 */, _hidl_data, &_hidl_reply, 0 /* flags */);
    if (_hidl_transact_err != ::android::OK) 
    {
        _hidl_err = _hidl_transact_err;
        goto _hidl_error;
    }

    _hidl_err = ::android::hardware::readFromParcel(&_hidl_status, _hidl_reply);
    if (_hidl_err != ::android::OK) { goto _hidl_error; }

    if (!_hidl_status.isOk()) { return _hidl_status; }

    _hidl_err = _hidl_reply.readInt32((int32_t *)&_hidl_out_error);
    if (_hidl_err != ::android::OK) { goto _hidl_error; }

    #ifdef __ANDROID_DEBUGGABLE__
    if (UNLIKELY(mEnableInstrumentation)) {
        std::vector<void *> _hidl_args;
        _hidl_args.push_back((void *)&_hidl_out_error);
        for (const auto &callback: mInstrumentationCallbacks) {
            callback(InstrumentationEvent::CLIENT_API_EXIT, "vendor.qti.hardware.display.mapperextensions", "1.1", "IQtiMapperExtensions", "getSurfaceMetadata_V1", &_hidl_args);
        }
    }
    #endif // __ANDROID_DEBUGGABLE__

    return ::android::hardware::Return<::vendor::qti::hardware::display::mapperextensions::V1_0::Error>(_hidl_out_error);

_hidl_error:
    _hidl_status.setFromStatusT(_hidl_err);
    return ::android::hardware::Return<::vendor::qti::hardware::display::mapperextensions::V1_0::Error>(_hidl_status);
}


// Methods from ::vendor::qti::hardware::display::mapperextensions::V1_0::IQtiMapperExtensions follow.
::android::hardware::Return<void> BpHwQtiMapperExtensions::getMapSecureBufferFlag(void* buffer, getMapSecureBufferFlag_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getMapSecureBufferFlag(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getInterlacedFlag(void* buffer, getInterlacedFlag_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getInterlacedFlag(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getCustomDimensions(void* buffer, getCustomDimensions_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getCustomDimensions(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getRgbDataAddress(void* buffer, getRgbDataAddress_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getRgbDataAddress(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::calculateBufferAttributes(int32_t width, int32_t height, int32_t format, uint64_t usage, calculateBufferAttributes_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_calculateBufferAttributes(this, this, width, height, format, usage, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getColorSpace(void* buffer, getColorSpace_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getColorSpace(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getYuvPlaneInfo(void* buffer, getYuvPlaneInfo_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getYuvPlaneInfo(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<::vendor::qti::hardware::display::mapperextensions::V1_0::Error> BpHwQtiMapperExtensions::setSingleBufferMode(void* buffer, bool enable){
    ::android::hardware::Return<::vendor::qti::hardware::display::mapperextensions::V1_0::Error>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_setSingleBufferMode(this, this, buffer, enable);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getCustomFormatFlags(int32_t format, uint64_t usage, getCustomFormatFlags_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getCustomFormatFlags(this, this, format, usage, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getFd(void* buffer, getFd_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getFd(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getWidth(void* buffer, getWidth_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getWidth(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getHeight(void* buffer, getHeight_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getHeight(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getOffset(void* buffer, getOffset_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getOffset(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getSize(void* buffer, getSize_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getSize(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getUnalignedWidth(void* buffer, getUnalignedWidth_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getUnalignedWidth(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getUnalignedHeight(void* buffer, getUnalignedHeight_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getUnalignedHeight(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getLayerCount(void* buffer, getLayerCount_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getLayerCount(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getId(void* buffer, getId_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getId(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getUsageFlags(void* buffer, getUsageFlags_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getUsageFlags(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getFormat(void* buffer, getFormat_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getFormat(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getPrivateFlags(void* buffer, getPrivateFlags_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getPrivateFlags(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getSurfaceMetadata(void* buffer, getSurfaceMetadata_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getSurfaceMetadata(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getFormatLayout(int32_t format, uint64_t usage, int32_t flags, int32_t width, int32_t height, getFormatLayout_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions::_hidl_getFormatLayout(this, this, format, usage, flags, width, height, _hidl_cb);

    return _hidl_out;
}


// Methods from ::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions follow.
::android::hardware::Return<::vendor::qti::hardware::display::mapperextensions::V1_0::Error> BpHwQtiMapperExtensions::getSurfaceMetadata_V1(void* buffer, void* metadata){
    ::android::hardware::Return<::vendor::qti::hardware::display::mapperextensions::V1_0::Error>  _hidl_out = ::vendor::qti::hardware::display::mapperextensions::V1_1::BpHwQtiMapperExtensions::_hidl_getSurfaceMetadata_V1(this, this, buffer, metadata);

    return _hidl_out;
}


// Methods from ::android::hidl::base::V1_0::IBase follow.
::android::hardware::Return<void> BpHwQtiMapperExtensions::interfaceChain(interfaceChain_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hidl::base::V1_0::BpHwBase::_hidl_interfaceChain(this, this, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::debug(const ::android::hardware::hidl_handle& fd, const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& options){
    ::android::hardware::Return<void>  _hidl_out = ::android::hidl::base::V1_0::BpHwBase::_hidl_debug(this, this, fd, options);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::interfaceDescriptor(interfaceDescriptor_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hidl::base::V1_0::BpHwBase::_hidl_interfaceDescriptor(this, this, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getHashChain(getHashChain_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hidl::base::V1_0::BpHwBase::_hidl_getHashChain(this, this, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::setHALInstrumentation(){
    ::android::hardware::Return<void>  _hidl_out = ::android::hidl::base::V1_0::BpHwBase::_hidl_setHALInstrumentation(this, this);

    return _hidl_out;
}

::android::hardware::Return<bool> BpHwQtiMapperExtensions::linkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient, uint64_t cookie){
    ::android::hardware::ProcessState::self()->startThreadPool();
    ::android::hardware::hidl_binder_death_recipient *binder_recipient = new ::android::hardware::hidl_binder_death_recipient(recipient, cookie, this);
    std::unique_lock<std::mutex> lock(_hidl_mMutex);
    _hidl_mDeathRecipients.push_back(binder_recipient);
    return (remote()->linkToDeath(binder_recipient) == ::android::OK);
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::ping(){
    ::android::hardware::Return<void>  _hidl_out = ::android::hidl::base::V1_0::BpHwBase::_hidl_ping(this, this);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::getDebugInfo(getDebugInfo_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hidl::base::V1_0::BpHwBase::_hidl_getDebugInfo(this, this, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapperExtensions::notifySyspropsChanged(){
    ::android::hardware::Return<void>  _hidl_out = ::android::hidl::base::V1_0::BpHwBase::_hidl_notifySyspropsChanged(this, this);

    return _hidl_out;
}

::android::hardware::Return<bool> BpHwQtiMapperExtensions::unlinkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient){
    std::unique_lock<std::mutex> lock(_hidl_mMutex);
    for (auto it = _hidl_mDeathRecipients.rbegin();it != _hidl_mDeathRecipients.rend();++it) {
        if ((*it)->getRecipient() == recipient) {
            ::android::status_t status = remote()->unlinkToDeath(*it);
            _hidl_mDeathRecipients.erase(it.base()-1);
            return status == ::android::OK;
        }
    }
    return false;
}


BnHwQtiMapperExtensions::BnHwQtiMapperExtensions(const ::android::sp<IQtiMapperExtensions> &_hidl_impl)
        : ::android::hidl::base::V1_0::BnHwBase(_hidl_impl, "vendor.qti.hardware.display.mapperextensions@1.1", "IQtiMapperExtensions") { 
            _hidl_mImpl = _hidl_impl;
            auto prio = ::android::hardware::getMinSchedulerPolicy(_hidl_impl);
            mSchedPolicy = prio.sched_policy;
            mSchedPriority = prio.prio;
            setRequestingSid(::android::hardware::getRequestingSid(_hidl_impl));
}

BnHwQtiMapperExtensions::~BnHwQtiMapperExtensions() {
    ::android::hardware::details::gBnMap->eraseIfEqual(_hidl_mImpl.get(), this);
}

// Methods from ::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions follow.
::android::status_t BnHwQtiMapperExtensions::_hidl_getSurfaceMetadata_V1(
        ::android::hidl::base::V1_0::BnHwBase* _hidl_this,
        const ::android::hardware::Parcel &_hidl_data,
        ::android::hardware::Parcel *_hidl_reply,
        TransactCallback _hidl_cb) {
    #ifdef __ANDROID_DEBUGGABLE__
    bool mEnableInstrumentation = _hidl_this->isInstrumentationEnabled();
    const auto &mInstrumentationCallbacks = _hidl_this->getInstrumentationCallbacks();
    #endif // __ANDROID_DEBUGGABLE__

    ::android::status_t _hidl_err = ::android::OK;
    if (!_hidl_data.enforceInterface(BnHwQtiMapperExtensions::Pure::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        return _hidl_err;
    }

    void* buffer;
    void* metadata;

    (void)buffer;
    LOG_ALWAYS_FATAL("Pointer is only supported in passthrough mode");

    if (_hidl_err != ::android::OK) { return _hidl_err; }

    (void)metadata;
    LOG_ALWAYS_FATAL("Pointer is only supported in passthrough mode");

    if (_hidl_err != ::android::OK) { return _hidl_err; }

    atrace_begin(ATRACE_TAG_HAL, "HIDL::IQtiMapperExtensions::getSurfaceMetadata_V1::server");
    #ifdef __ANDROID_DEBUGGABLE__
    if (UNLIKELY(mEnableInstrumentation)) {
        std::vector<void *> _hidl_args;
        _hidl_args.push_back((void *)&buffer);
        _hidl_args.push_back((void *)&metadata);
        for (const auto &callback: mInstrumentationCallbacks) {
            callback(InstrumentationEvent::SERVER_API_ENTRY, "vendor.qti.hardware.display.mapperextensions", "1.1", "IQtiMapperExtensions", "getSurfaceMetadata_V1", &_hidl_args);
        }
    }
    #endif // __ANDROID_DEBUGGABLE__

    ::vendor::qti::hardware::display::mapperextensions::V1_0::Error _hidl_out_error = static_cast<IQtiMapperExtensions*>(_hidl_this->getImpl().get())->getSurfaceMetadata_V1(buffer, metadata);

    ::android::hardware::writeToParcel(::android::hardware::Status::ok(), _hidl_reply);

    _hidl_err = _hidl_reply->writeInt32((int32_t)_hidl_out_error);
    if (_hidl_err != ::android::OK) { goto _hidl_error; }

_hidl_error:
    atrace_end(ATRACE_TAG_HAL);
    #ifdef __ANDROID_DEBUGGABLE__
    if (UNLIKELY(mEnableInstrumentation)) {
        std::vector<void *> _hidl_args;
        _hidl_args.push_back((void *)&_hidl_out_error);
        for (const auto &callback: mInstrumentationCallbacks) {
            callback(InstrumentationEvent::SERVER_API_EXIT, "vendor.qti.hardware.display.mapperextensions", "1.1", "IQtiMapperExtensions", "getSurfaceMetadata_V1", &_hidl_args);
        }
    }
    #endif // __ANDROID_DEBUGGABLE__

    if (_hidl_err != ::android::OK) { return _hidl_err; }
    _hidl_cb(*_hidl_reply);
    return _hidl_err;
}


// Methods from ::vendor::qti::hardware::display::mapperextensions::V1_0::IQtiMapperExtensions follow.

// Methods from ::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions follow.

// Methods from ::android::hidl::base::V1_0::IBase follow.
::android::hardware::Return<void> BnHwQtiMapperExtensions::ping() {
    return ::android::hardware::Void();
}
::android::hardware::Return<void> BnHwQtiMapperExtensions::getDebugInfo(getDebugInfo_cb _hidl_cb) {
    ::android::hidl::base::V1_0::DebugInfo info = {};
    info.pid = ::android::hardware::details::getPidIfSharable();
    info.ptr = ::android::hardware::details::debuggable()? reinterpret_cast<uint64_t>(this) : 0;
    info.arch = 
    #if defined(__LP64__)
    ::android::hidl::base::V1_0::DebugInfo::Architecture::IS_64BIT
    #else
    ::android::hidl::base::V1_0::DebugInfo::Architecture::IS_32BIT
    #endif
    ;
    _hidl_cb(info);
    return ::android::hardware::Void();
}

::android::status_t BnHwQtiMapperExtensions::onTransact(
        uint32_t _hidl_code,
        const ::android::hardware::Parcel &_hidl_data,
        ::android::hardware::Parcel *_hidl_reply,
        uint32_t _hidl_flags,
        TransactCallback _hidl_cb) {
    ::android::status_t _hidl_err = ::android::OK;

    switch (_hidl_code) {
        case 1 /* getMapSecureBufferFlag */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getMapSecureBufferFlag(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 2 /* getInterlacedFlag */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getInterlacedFlag(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 3 /* getCustomDimensions */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getCustomDimensions(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 4 /* getRgbDataAddress */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getRgbDataAddress(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 5 /* calculateBufferAttributes */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_calculateBufferAttributes(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 6 /* getColorSpace */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getColorSpace(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 7 /* getYuvPlaneInfo */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getYuvPlaneInfo(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 8 /* setSingleBufferMode */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_setSingleBufferMode(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 9 /* getCustomFormatFlags */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getCustomFormatFlags(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 10 /* getFd */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getFd(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 11 /* getWidth */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getWidth(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 12 /* getHeight */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getHeight(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 13 /* getOffset */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getOffset(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 14 /* getSize */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getSize(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 15 /* getUnalignedWidth */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getUnalignedWidth(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 16 /* getUnalignedHeight */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getUnalignedHeight(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 17 /* getLayerCount */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getLayerCount(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 18 /* getId */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getId(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 19 /* getUsageFlags */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getUsageFlags(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 20 /* getFormat */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getFormat(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 21 /* getPrivateFlags */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getPrivateFlags(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 22 /* getSurfaceMetadata */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getSurfaceMetadata(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 23 /* getFormatLayout */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions::_hidl_getFormatLayout(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 24 /* getSurfaceMetadata_V1 */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapperextensions::V1_1::BnHwQtiMapperExtensions::_hidl_getSurfaceMetadata_V1(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        default:
        {
            return ::android::hidl::base::V1_0::BnHwBase::onTransact(
                    _hidl_code, _hidl_data, _hidl_reply, _hidl_flags, _hidl_cb);
        }
    }

    if (_hidl_err == ::android::UNEXPECTED_NULL) {
        _hidl_err = ::android::hardware::writeToParcel(
                ::android::hardware::Status::fromExceptionCode(::android::hardware::Status::EX_NULL_POINTER),
                _hidl_reply);
    }return _hidl_err;
}

BsQtiMapperExtensions::BsQtiMapperExtensions(const ::android::sp<::vendor::qti::hardware::display::mapperextensions::V1_1::IQtiMapperExtensions> impl) : ::android::hardware::details::HidlInstrumentor("vendor.qti.hardware.display.mapperextensions@1.1", "IQtiMapperExtensions"), mImpl(impl) {
    mOnewayQueue.start(3000 /* similar limit to binderized */);
}

::android::hardware::Return<void> BsQtiMapperExtensions::addOnewayTask(std::function<void(void)> fun) {
    if (!mOnewayQueue.push(fun)) {
        return ::android::hardware::Status::fromExceptionCode(
                ::android::hardware::Status::EX_TRANSACTION_FAILED,
                "Passthrough oneway function queue exceeds maximum size.");
    }
    return ::android::hardware::Status();
}

::android::sp<IQtiMapperExtensions> IQtiMapperExtensions::tryGetService(const std::string &serviceName, const bool getStub) {
    return ::android::hardware::details::getServiceInternal<BpHwQtiMapperExtensions>(serviceName, false, getStub);
}

::android::sp<IQtiMapperExtensions> IQtiMapperExtensions::getService(const std::string &serviceName, const bool getStub) {
    return ::android::hardware::details::getServiceInternal<BpHwQtiMapperExtensions>(serviceName, true, getStub);
}

::android::status_t IQtiMapperExtensions::registerAsService(const std::string &serviceName) {
    return ::android::hardware::details::registerAsServiceInternal(this, serviceName);
}

bool IQtiMapperExtensions::registerForNotifications(
        const std::string &serviceName,
        const ::android::sp<::android::hidl::manager::V1_0::IServiceNotification> &notification) {
    const ::android::sp<::android::hidl::manager::V1_0::IServiceManager> sm
            = ::android::hardware::defaultServiceManager();
    if (sm == nullptr) {
        return false;
    }
    ::android::hardware::Return<bool> success =
            sm->registerForNotifications("vendor.qti.hardware.display.mapperextensions@1.1::IQtiMapperExtensions",
                    serviceName, notification);
    return success.isOk() && success;
}

static_assert(sizeof(::android::hardware::MQDescriptor<char, ::android::hardware::kSynchronizedReadWrite>) == 32, "wrong size");
static_assert(sizeof(::android::hardware::hidl_handle) == 16, "wrong size");
static_assert(sizeof(::android::hardware::hidl_memory) == 40, "wrong size");
static_assert(sizeof(::android::hardware::hidl_string) == 16, "wrong size");
static_assert(sizeof(::android::hardware::hidl_vec<char>) == 16, "wrong size");

}  // namespace V1_1
}  // namespace mapperextensions
}  // namespace display
}  // namespace hardware
}  // namespace qti
}  // namespace vendor
