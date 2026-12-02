#define LOG_TAG "vendor.qti.hardware.display.mapper@4.0::QtiMapper"

#include <log/log.h>
#include <cutils/trace.h>
#include <hidl/HidlTransportSupport.h>

#include <hidl/Static.h>
#include <hwbinder/ProcessState.h>
#include <utils/Trace.h>
#include <android/hidl/manager/1.0/IServiceManager.h>
#include <vendor/qti/hardware/display/mapper/4.0/BpHwQtiMapper.h>
#include <vendor/qti/hardware/display/mapper/4.0/BnHwQtiMapper.h>
#include <vendor/qti/hardware/display/mapper/4.0/BsQtiMapper.h>
#include <android/hardware/graphics/mapper/4.0/BpHwMapper.h>
#include <android/hidl/base/1.0/BpHwBase.h>
#include <hidl/ServiceManagement.h>

namespace vendor {
namespace qti {
namespace hardware {
namespace display {
namespace mapper {
namespace V4_0 {

const char* IQtiMapper::descriptor("vendor.qti.hardware.display.mapper@4.0::IQtiMapper");

__attribute__((constructor)) static void static_constructor() {
    ::android::hardware::details::getBnConstructorMap().set(IQtiMapper::descriptor,
            [](void *iIntf) -> ::android::sp<::android::hardware::IBinder> {
                return new BnHwQtiMapper(static_cast<IQtiMapper *>(iIntf));
            });
    ::android::hardware::details::getBsConstructorMap().set(IQtiMapper::descriptor,
            [](void *iIntf) -> ::android::sp<::android::hidl::base::V1_0::IBase> {
                return new BsQtiMapper(static_cast<IQtiMapper *>(iIntf));
            });
}

__attribute__((destructor))static void static_destructor() {
    ::android::hardware::details::getBnConstructorMap().erase(IQtiMapper::descriptor);
    ::android::hardware::details::getBsConstructorMap().erase(IQtiMapper::descriptor);
}

// Methods from ::android::hardware::graphics::mapper::V4_0::IMapper follow.
// no default implementation for: ::android::hardware::Return<void> IQtiMapper::createDescriptor(const ::android::hardware::graphics::mapper::V4_0::IMapper::BufferDescriptorInfo& description, createDescriptor_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapper::importBuffer(const ::android::hardware::hidl_handle& rawHandle, importBuffer_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<::android::hardware::graphics::mapper::V4_0::Error> IQtiMapper::freeBuffer(void* buffer)
// no default implementation for: ::android::hardware::Return<::android::hardware::graphics::mapper::V4_0::Error> IQtiMapper::validateBufferSize(void* buffer, const ::android::hardware::graphics::mapper::V4_0::IMapper::BufferDescriptorInfo& description, uint32_t stride)
// no default implementation for: ::android::hardware::Return<void> IQtiMapper::getTransportSize(void* buffer, getTransportSize_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapper::lock(void* buffer, uint64_t cpuUsage, const ::android::hardware::graphics::mapper::V4_0::IMapper::Rect& accessRegion, const ::android::hardware::hidl_handle& acquireFence, lock_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapper::unlock(void* buffer, unlock_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapper::flushLockedBuffer(void* buffer, flushLockedBuffer_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<::android::hardware::graphics::mapper::V4_0::Error> IQtiMapper::rereadLockedBuffer(void* buffer)
// no default implementation for: ::android::hardware::Return<void> IQtiMapper::isSupported(const ::android::hardware::graphics::mapper::V4_0::IMapper::BufferDescriptorInfo& description, isSupported_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapper::get(void* buffer, const ::android::hardware::graphics::mapper::V4_0::IMapper::MetadataType& metadataType, get_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<::android::hardware::graphics::mapper::V4_0::Error> IQtiMapper::set(void* buffer, const ::android::hardware::graphics::mapper::V4_0::IMapper::MetadataType& metadataType, const ::android::hardware::hidl_vec<uint8_t>& metadata)
// no default implementation for: ::android::hardware::Return<void> IQtiMapper::getFromBufferDescriptorInfo(const ::android::hardware::graphics::mapper::V4_0::IMapper::BufferDescriptorInfo& description, const ::android::hardware::graphics::mapper::V4_0::IMapper::MetadataType& metadataType, getFromBufferDescriptorInfo_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapper::listSupportedMetadataTypes(listSupportedMetadataTypes_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapper::dumpBuffer(void* buffer, dumpBuffer_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapper::dumpBuffers(dumpBuffers_cb _hidl_cb)
// no default implementation for: ::android::hardware::Return<void> IQtiMapper::getReservedRegion(void* buffer, getReservedRegion_cb _hidl_cb)

// Methods from ::vendor::qti::hardware::display::mapper::V4_0::IQtiMapper follow.
// no default implementation for: ::android::hardware::Return<void> IQtiMapper::getMapperExtensions(getMapperExtensions_cb _hidl_cb)

// Methods from ::android::hidl::base::V1_0::IBase follow.
::android::hardware::Return<void> IQtiMapper::interfaceChain(interfaceChain_cb _hidl_cb){
    _hidl_cb({
        ::vendor::qti::hardware::display::mapper::V4_0::IQtiMapper::descriptor,
        ::android::hardware::graphics::mapper::V4_0::IMapper::descriptor,
        ::android::hidl::base::V1_0::IBase::descriptor,
    });
    return ::android::hardware::Void();
}

::android::hardware::Return<void> IQtiMapper::debug(const ::android::hardware::hidl_handle& fd, const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& options){
    (void)fd;
    (void)options;
    return ::android::hardware::Void();
}

::android::hardware::Return<void> IQtiMapper::interfaceDescriptor(interfaceDescriptor_cb _hidl_cb){
    _hidl_cb(::vendor::qti::hardware::display::mapper::V4_0::IQtiMapper::descriptor);
    return ::android::hardware::Void();
}

::android::hardware::Return<void> IQtiMapper::getHashChain(getHashChain_cb _hidl_cb){
    _hidl_cb({
        (uint8_t[32]){0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0} /* 0000000000000000000000000000000000000000000000000000000000000000 */,
        (uint8_t[32]){77,103,74,253,196,68,127,97,76,140,196,102,237,69,197,149,90,1,146,250,61,60,112,136,75,17,221,60,136,240,180,104} /* 4d674afdc4447f614c8cc466ed45c5955a0192fa3d3c70884b11dd3c88f0b468 */,
        (uint8_t[32]){236,127,215,158,208,45,250,133,188,73,148,38,173,174,62,190,35,239,5,36,243,205,105,87,19,147,36,184,59,24,202,76} /* ec7fd79ed02dfa85bc499426adae3ebe23ef0524f3cd6957139324b83b18ca4c */});
    return ::android::hardware::Void();
}

::android::hardware::Return<void> IQtiMapper::setHALInstrumentation(){
    return ::android::hardware::Void();
}

::android::hardware::Return<bool> IQtiMapper::linkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient, uint64_t cookie){
    (void)cookie;
    return (recipient != nullptr);
}

::android::hardware::Return<void> IQtiMapper::ping(){
    return ::android::hardware::Void();
}

::android::hardware::Return<void> IQtiMapper::getDebugInfo(getDebugInfo_cb _hidl_cb){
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

::android::hardware::Return<void> IQtiMapper::notifySyspropsChanged(){
    ::android::report_sysprop_change();
    return ::android::hardware::Void();
}

::android::hardware::Return<bool> IQtiMapper::unlinkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient){
    return (recipient != nullptr);
}


::android::hardware::Return<::android::sp<::vendor::qti::hardware::display::mapper::V4_0::IQtiMapper>> IQtiMapper::castFrom(const ::android::sp<::vendor::qti::hardware::display::mapper::V4_0::IQtiMapper>& parent, bool /* emitError */) {
    return parent;
}

::android::hardware::Return<::android::sp<::vendor::qti::hardware::display::mapper::V4_0::IQtiMapper>> IQtiMapper::castFrom(const ::android::sp<::android::hardware::graphics::mapper::V4_0::IMapper>& parent, bool emitError) {
    return ::android::hardware::details::castInterface<IQtiMapper, ::android::hardware::graphics::mapper::V4_0::IMapper, BpHwQtiMapper>(
            parent, "vendor.qti.hardware.display.mapper@4.0::IQtiMapper", emitError);
}

::android::hardware::Return<::android::sp<::vendor::qti::hardware::display::mapper::V4_0::IQtiMapper>> IQtiMapper::castFrom(const ::android::sp<::android::hidl::base::V1_0::IBase>& parent, bool emitError) {
    return ::android::hardware::details::castInterface<IQtiMapper, ::android::hidl::base::V1_0::IBase, BpHwQtiMapper>(
            parent, "vendor.qti.hardware.display.mapper@4.0::IQtiMapper", emitError);
}

BpHwQtiMapper::BpHwQtiMapper(const ::android::sp<::android::hardware::IBinder> &_hidl_impl)
        : BpInterface<IQtiMapper>(_hidl_impl),
          ::android::hardware::details::HidlInstrumentor("vendor.qti.hardware.display.mapper@4.0", "IQtiMapper") {
}

void BpHwQtiMapper::onLastStrongRef(const void* id) {
    {
        std::unique_lock<std::mutex> lock(_hidl_mMutex);
        _hidl_mDeathRecipients.clear();
    }

    BpInterface<IQtiMapper>::onLastStrongRef(id);
}
// Methods from ::vendor::qti::hardware::display::mapper::V4_0::IQtiMapper follow.
::android::hardware::Return<void> BpHwQtiMapper::_hidl_getMapperExtensions(::android::hardware::IInterface *_hidl_this, ::android::hardware::details::HidlInstrumentor *_hidl_this_instrumentor, getMapperExtensions_cb _hidl_cb) {
    #ifdef __ANDROID_DEBUGGABLE__
    bool mEnableInstrumentation = _hidl_this_instrumentor->isInstrumentationEnabled();
    const auto &mInstrumentationCallbacks = _hidl_this_instrumentor->getInstrumentationCallbacks();
    #else
    (void) _hidl_this_instrumentor;
    #endif // __ANDROID_DEBUGGABLE__
    ::android::ScopedTrace PASTE(___tracer, __LINE__) (ATRACE_TAG_HAL, "HIDL::IQtiMapper::getMapperExtensions::client");
    #ifdef __ANDROID_DEBUGGABLE__
    if (UNLIKELY(mEnableInstrumentation)) {
        std::vector<void *> _hidl_args;
        for (const auto &callback: mInstrumentationCallbacks) {
            callback(InstrumentationEvent::CLIENT_API_ENTRY, "vendor.qti.hardware.display.mapper", "4.0", "IQtiMapper", "getMapperExtensions", &_hidl_args);
        }
    }
    #endif // __ANDROID_DEBUGGABLE__

    ::android::hardware::Parcel _hidl_data;
    ::android::hardware::Parcel _hidl_reply;
    ::android::status_t _hidl_err;
    ::android::status_t _hidl_transact_err;
    ::android::hardware::Status _hidl_status;

    _hidl_err = _hidl_data.writeInterfaceToken(BpHwQtiMapper::descriptor);
    if (_hidl_err != ::android::OK) { goto _hidl_error; }

    _hidl_transact_err = ::android::hardware::IInterface::asBinder(_hidl_this)->transact(18 /* getMapperExtensions */, _hidl_data, &_hidl_reply, 0 /* flags */, [&] (::android::hardware::Parcel& _hidl_reply) {
        ::android::hardware::graphics::mapper::V4_0::Error _hidl_out_error;
        ::android::sp<::vendor::qti::hardware::display::mapperextensions::V1_0::IQtiMapperExtensions> _hidl_out_extensions;


        _hidl_err = ::android::hardware::readFromParcel(&_hidl_status, _hidl_reply);
        if (_hidl_err != ::android::OK) { return; }

        if (!_hidl_status.isOk()) { return; }

        _hidl_err = _hidl_reply.readInt32((int32_t *)&_hidl_out_error);
        if (_hidl_err != ::android::OK) { return; }

        {
            ::android::sp<::android::hardware::IBinder> _hidl_binder;
            _hidl_err = _hidl_reply.readNullableStrongBinder(&_hidl_binder);
            if (_hidl_err != ::android::OK) { return; }

            _hidl_out_extensions = ::android::hardware::fromBinder<::vendor::qti::hardware::display::mapperextensions::V1_0::IQtiMapperExtensions,::vendor::qti::hardware::display::mapperextensions::V1_0::BpHwQtiMapperExtensions,::vendor::qti::hardware::display::mapperextensions::V1_0::BnHwQtiMapperExtensions>(_hidl_binder);
        }

        _hidl_cb(_hidl_out_error, _hidl_out_extensions);

        #ifdef __ANDROID_DEBUGGABLE__
        if (UNLIKELY(mEnableInstrumentation)) {
            std::vector<void *> _hidl_args;
            _hidl_args.push_back((void *)&_hidl_out_error);
            _hidl_args.push_back((void *)&_hidl_out_extensions);
            for (const auto &callback: mInstrumentationCallbacks) {
                callback(InstrumentationEvent::CLIENT_API_EXIT, "vendor.qti.hardware.display.mapper", "4.0", "IQtiMapper", "getMapperExtensions", &_hidl_args);
            }
        }
        #endif // __ANDROID_DEBUGGABLE__

    });
    if (_hidl_transact_err != ::android::OK) {
        _hidl_err = _hidl_transact_err;
        goto _hidl_error;
    }

    if (!_hidl_status.isOk()) { return _hidl_status; }
    return ::android::hardware::Return<void>();

_hidl_error:
    _hidl_status.setFromStatusT(_hidl_err);
    return ::android::hardware::Return<void>(_hidl_status);
}


// Methods from ::android::hardware::graphics::mapper::V4_0::IMapper follow.
::android::hardware::Return<void> BpHwQtiMapper::createDescriptor(const ::android::hardware::graphics::mapper::V4_0::IMapper::BufferDescriptorInfo& description, createDescriptor_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hardware::graphics::mapper::V4_0::BpHwMapper::_hidl_createDescriptor(this, this, description, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::importBuffer(const ::android::hardware::hidl_handle& rawHandle, importBuffer_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hardware::graphics::mapper::V4_0::BpHwMapper::_hidl_importBuffer(this, this, rawHandle, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<::android::hardware::graphics::mapper::V4_0::Error> BpHwQtiMapper::freeBuffer(void* buffer){
    ::android::hardware::Return<::android::hardware::graphics::mapper::V4_0::Error>  _hidl_out = ::android::hardware::graphics::mapper::V4_0::BpHwMapper::_hidl_freeBuffer(this, this, buffer);

    return _hidl_out;
}

::android::hardware::Return<::android::hardware::graphics::mapper::V4_0::Error> BpHwQtiMapper::validateBufferSize(void* buffer, const ::android::hardware::graphics::mapper::V4_0::IMapper::BufferDescriptorInfo& description, uint32_t stride){
    ::android::hardware::Return<::android::hardware::graphics::mapper::V4_0::Error>  _hidl_out = ::android::hardware::graphics::mapper::V4_0::BpHwMapper::_hidl_validateBufferSize(this, this, buffer, description, stride);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::getTransportSize(void* buffer, getTransportSize_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hardware::graphics::mapper::V4_0::BpHwMapper::_hidl_getTransportSize(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::lock(void* buffer, uint64_t cpuUsage, const ::android::hardware::graphics::mapper::V4_0::IMapper::Rect& accessRegion, const ::android::hardware::hidl_handle& acquireFence, lock_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hardware::graphics::mapper::V4_0::BpHwMapper::_hidl_lock(this, this, buffer, cpuUsage, accessRegion, acquireFence, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::unlock(void* buffer, unlock_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hardware::graphics::mapper::V4_0::BpHwMapper::_hidl_unlock(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::flushLockedBuffer(void* buffer, flushLockedBuffer_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hardware::graphics::mapper::V4_0::BpHwMapper::_hidl_flushLockedBuffer(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<::android::hardware::graphics::mapper::V4_0::Error> BpHwQtiMapper::rereadLockedBuffer(void* buffer){
    ::android::hardware::Return<::android::hardware::graphics::mapper::V4_0::Error>  _hidl_out = ::android::hardware::graphics::mapper::V4_0::BpHwMapper::_hidl_rereadLockedBuffer(this, this, buffer);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::isSupported(const ::android::hardware::graphics::mapper::V4_0::IMapper::BufferDescriptorInfo& description, isSupported_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hardware::graphics::mapper::V4_0::BpHwMapper::_hidl_isSupported(this, this, description, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::get(void* buffer, const ::android::hardware::graphics::mapper::V4_0::IMapper::MetadataType& metadataType, get_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hardware::graphics::mapper::V4_0::BpHwMapper::_hidl_get(this, this, buffer, metadataType, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<::android::hardware::graphics::mapper::V4_0::Error> BpHwQtiMapper::set(void* buffer, const ::android::hardware::graphics::mapper::V4_0::IMapper::MetadataType& metadataType, const ::android::hardware::hidl_vec<uint8_t>& metadata){
    ::android::hardware::Return<::android::hardware::graphics::mapper::V4_0::Error>  _hidl_out = ::android::hardware::graphics::mapper::V4_0::BpHwMapper::_hidl_set(this, this, buffer, metadataType, metadata);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::getFromBufferDescriptorInfo(const ::android::hardware::graphics::mapper::V4_0::IMapper::BufferDescriptorInfo& description, const ::android::hardware::graphics::mapper::V4_0::IMapper::MetadataType& metadataType, getFromBufferDescriptorInfo_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hardware::graphics::mapper::V4_0::BpHwMapper::_hidl_getFromBufferDescriptorInfo(this, this, description, metadataType, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::listSupportedMetadataTypes(listSupportedMetadataTypes_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hardware::graphics::mapper::V4_0::BpHwMapper::_hidl_listSupportedMetadataTypes(this, this, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::dumpBuffer(void* buffer, dumpBuffer_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hardware::graphics::mapper::V4_0::BpHwMapper::_hidl_dumpBuffer(this, this, buffer, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::dumpBuffers(dumpBuffers_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hardware::graphics::mapper::V4_0::BpHwMapper::_hidl_dumpBuffers(this, this, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::getReservedRegion(void* buffer, getReservedRegion_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hardware::graphics::mapper::V4_0::BpHwMapper::_hidl_getReservedRegion(this, this, buffer, _hidl_cb);

    return _hidl_out;
}


// Methods from ::vendor::qti::hardware::display::mapper::V4_0::IQtiMapper follow.
::android::hardware::Return<void> BpHwQtiMapper::getMapperExtensions(getMapperExtensions_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::vendor::qti::hardware::display::mapper::V4_0::BpHwQtiMapper::_hidl_getMapperExtensions(this, this, _hidl_cb);

    return _hidl_out;
}


// Methods from ::android::hidl::base::V1_0::IBase follow.
::android::hardware::Return<void> BpHwQtiMapper::interfaceChain(interfaceChain_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hidl::base::V1_0::BpHwBase::_hidl_interfaceChain(this, this, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::debug(const ::android::hardware::hidl_handle& fd, const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& options){
    ::android::hardware::Return<void>  _hidl_out = ::android::hidl::base::V1_0::BpHwBase::_hidl_debug(this, this, fd, options);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::interfaceDescriptor(interfaceDescriptor_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hidl::base::V1_0::BpHwBase::_hidl_interfaceDescriptor(this, this, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::getHashChain(getHashChain_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hidl::base::V1_0::BpHwBase::_hidl_getHashChain(this, this, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::setHALInstrumentation(){
    ::android::hardware::Return<void>  _hidl_out = ::android::hidl::base::V1_0::BpHwBase::_hidl_setHALInstrumentation(this, this);

    return _hidl_out;
}

::android::hardware::Return<bool> BpHwQtiMapper::linkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient, uint64_t cookie){
    ::android::hardware::ProcessState::self()->startThreadPool();
    ::android::hardware::hidl_binder_death_recipient *binder_recipient = new ::android::hardware::hidl_binder_death_recipient(recipient, cookie, this);
    std::unique_lock<std::mutex> lock(_hidl_mMutex);
    _hidl_mDeathRecipients.push_back(binder_recipient);
    return (remote()->linkToDeath(binder_recipient) == ::android::OK);
}

::android::hardware::Return<void> BpHwQtiMapper::ping(){
    ::android::hardware::Return<void>  _hidl_out = ::android::hidl::base::V1_0::BpHwBase::_hidl_ping(this, this);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::getDebugInfo(getDebugInfo_cb _hidl_cb){
    ::android::hardware::Return<void>  _hidl_out = ::android::hidl::base::V1_0::BpHwBase::_hidl_getDebugInfo(this, this, _hidl_cb);

    return _hidl_out;
}

::android::hardware::Return<void> BpHwQtiMapper::notifySyspropsChanged(){
    ::android::hardware::Return<void>  _hidl_out = ::android::hidl::base::V1_0::BpHwBase::_hidl_notifySyspropsChanged(this, this);

    return _hidl_out;
}

::android::hardware::Return<bool> BpHwQtiMapper::unlinkToDeath(const ::android::sp<::android::hardware::hidl_death_recipient>& recipient){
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


BnHwQtiMapper::BnHwQtiMapper(const ::android::sp<IQtiMapper> &_hidl_impl)
        : ::android::hidl::base::V1_0::BnHwBase(_hidl_impl, "vendor.qti.hardware.display.mapper@4.0", "IQtiMapper") { 
            _hidl_mImpl = _hidl_impl;
            auto prio = ::android::hardware::getMinSchedulerPolicy(_hidl_impl);
            mSchedPolicy = prio.sched_policy;
            mSchedPriority = prio.prio;
            setRequestingSid(::android::hardware::getRequestingSid(_hidl_impl));
}

BnHwQtiMapper::~BnHwQtiMapper() {
    ::android::hardware::details::gBnMap->eraseIfEqual(_hidl_mImpl.get(), this);
}

// Methods from ::vendor::qti::hardware::display::mapper::V4_0::IQtiMapper follow.
::android::status_t BnHwQtiMapper::_hidl_getMapperExtensions(
        ::android::hidl::base::V1_0::BnHwBase* _hidl_this,
        const ::android::hardware::Parcel &_hidl_data,
        ::android::hardware::Parcel *_hidl_reply,
        TransactCallback _hidl_cb) {
    #ifdef __ANDROID_DEBUGGABLE__
    bool mEnableInstrumentation = _hidl_this->isInstrumentationEnabled();
    const auto &mInstrumentationCallbacks = _hidl_this->getInstrumentationCallbacks();
    #endif // __ANDROID_DEBUGGABLE__

    ::android::status_t _hidl_err = ::android::OK;
    if (!_hidl_data.enforceInterface(BnHwQtiMapper::Pure::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        return _hidl_err;
    }

    atrace_begin(ATRACE_TAG_HAL, "HIDL::IQtiMapper::getMapperExtensions::server");
    #ifdef __ANDROID_DEBUGGABLE__
    if (UNLIKELY(mEnableInstrumentation)) {
        std::vector<void *> _hidl_args;
        for (const auto &callback: mInstrumentationCallbacks) {
            callback(InstrumentationEvent::SERVER_API_ENTRY, "vendor.qti.hardware.display.mapper", "4.0", "IQtiMapper", "getMapperExtensions", &_hidl_args);
        }
    }
    #endif // __ANDROID_DEBUGGABLE__

    bool _hidl_callbackCalled = false;

    ::android::hardware::Return<void> _hidl_ret = static_cast<IQtiMapper*>(_hidl_this->getImpl().get())->getMapperExtensions([&](const auto &_hidl_out_error, const auto &_hidl_out_extensions) {
        if (_hidl_callbackCalled) {
            LOG_ALWAYS_FATAL("getMapperExtensions: _hidl_cb called a second time, but must be called once.");
        }
        _hidl_callbackCalled = true;

        ::android::hardware::writeToParcel(::android::hardware::Status::ok(), _hidl_reply);

        _hidl_err = _hidl_reply->writeInt32((int32_t)_hidl_out_error);
        if (_hidl_err != ::android::OK) { goto _hidl_error; }

        if (_hidl_out_extensions == nullptr) {
            _hidl_err = _hidl_reply->writeStrongBinder(nullptr);
        } else {
            ::android::sp<::android::hardware::IBinder> _hidl_binder = ::android::hardware::getOrCreateCachedBinder(_hidl_out_extensions.get());
            if (_hidl_binder.get() != nullptr) {
                _hidl_err = _hidl_reply->writeStrongBinder(_hidl_binder);
            } else {
                _hidl_err = ::android::UNKNOWN_ERROR;
            }
        }
        if (_hidl_err != ::android::OK) { goto _hidl_error; }

    _hidl_error:
        atrace_end(ATRACE_TAG_HAL);
        #ifdef __ANDROID_DEBUGGABLE__
        if (UNLIKELY(mEnableInstrumentation)) {
            std::vector<void *> _hidl_args;
            _hidl_args.push_back((void *)&_hidl_out_error);
            _hidl_args.push_back((void *)&_hidl_out_extensions);
            for (const auto &callback: mInstrumentationCallbacks) {
                callback(InstrumentationEvent::SERVER_API_EXIT, "vendor.qti.hardware.display.mapper", "4.0", "IQtiMapper", "getMapperExtensions", &_hidl_args);
            }
        }
        #endif // __ANDROID_DEBUGGABLE__

        if (_hidl_err != ::android::OK) { return; }
        _hidl_cb(*_hidl_reply);
    });

    _hidl_ret.assertOk();
    if (!_hidl_callbackCalled) {
        LOG_ALWAYS_FATAL("getMapperExtensions: _hidl_cb not called, but must be called once.");
    }

    return _hidl_err;
}


// Methods from ::android::hardware::graphics::mapper::V4_0::IMapper follow.

// Methods from ::vendor::qti::hardware::display::mapper::V4_0::IQtiMapper follow.

// Methods from ::android::hidl::base::V1_0::IBase follow.
::android::hardware::Return<void> BnHwQtiMapper::ping() {
    return ::android::hardware::Void();
}
::android::hardware::Return<void> BnHwQtiMapper::getDebugInfo(getDebugInfo_cb _hidl_cb) {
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

::android::status_t BnHwQtiMapper::onTransact(
        uint32_t _hidl_code,
        const ::android::hardware::Parcel &_hidl_data,
        ::android::hardware::Parcel *_hidl_reply,
        uint32_t _hidl_flags,
        TransactCallback _hidl_cb) {
    ::android::status_t _hidl_err = ::android::OK;

    switch (_hidl_code) {
        case 1 /* createDescriptor */:
        {
            _hidl_err = ::android::hardware::graphics::mapper::V4_0::BnHwMapper::_hidl_createDescriptor(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 2 /* importBuffer */:
        {
            _hidl_err = ::android::hardware::graphics::mapper::V4_0::BnHwMapper::_hidl_importBuffer(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 3 /* freeBuffer */:
        {
            _hidl_err = ::android::hardware::graphics::mapper::V4_0::BnHwMapper::_hidl_freeBuffer(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 4 /* validateBufferSize */:
        {
            _hidl_err = ::android::hardware::graphics::mapper::V4_0::BnHwMapper::_hidl_validateBufferSize(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 5 /* getTransportSize */:
        {
            _hidl_err = ::android::hardware::graphics::mapper::V4_0::BnHwMapper::_hidl_getTransportSize(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 6 /* lock */:
        {
            _hidl_err = ::android::hardware::graphics::mapper::V4_0::BnHwMapper::_hidl_lock(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 7 /* unlock */:
        {
            _hidl_err = ::android::hardware::graphics::mapper::V4_0::BnHwMapper::_hidl_unlock(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 8 /* flushLockedBuffer */:
        {
            _hidl_err = ::android::hardware::graphics::mapper::V4_0::BnHwMapper::_hidl_flushLockedBuffer(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 9 /* rereadLockedBuffer */:
        {
            _hidl_err = ::android::hardware::graphics::mapper::V4_0::BnHwMapper::_hidl_rereadLockedBuffer(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 10 /* isSupported */:
        {
            _hidl_err = ::android::hardware::graphics::mapper::V4_0::BnHwMapper::_hidl_isSupported(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 11 /* get */:
        {
            _hidl_err = ::android::hardware::graphics::mapper::V4_0::BnHwMapper::_hidl_get(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 12 /* set */:
        {
            _hidl_err = ::android::hardware::graphics::mapper::V4_0::BnHwMapper::_hidl_set(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 13 /* getFromBufferDescriptorInfo */:
        {
            _hidl_err = ::android::hardware::graphics::mapper::V4_0::BnHwMapper::_hidl_getFromBufferDescriptorInfo(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 14 /* listSupportedMetadataTypes */:
        {
            _hidl_err = ::android::hardware::graphics::mapper::V4_0::BnHwMapper::_hidl_listSupportedMetadataTypes(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 15 /* dumpBuffer */:
        {
            _hidl_err = ::android::hardware::graphics::mapper::V4_0::BnHwMapper::_hidl_dumpBuffer(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 16 /* dumpBuffers */:
        {
            _hidl_err = ::android::hardware::graphics::mapper::V4_0::BnHwMapper::_hidl_dumpBuffers(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 17 /* getReservedRegion */:
        {
            _hidl_err = ::android::hardware::graphics::mapper::V4_0::BnHwMapper::_hidl_getReservedRegion(this, _hidl_data, _hidl_reply, _hidl_cb);
            break;
        }

        case 18 /* getMapperExtensions */:
        {
            _hidl_err = ::vendor::qti::hardware::display::mapper::V4_0::BnHwQtiMapper::_hidl_getMapperExtensions(this, _hidl_data, _hidl_reply, _hidl_cb);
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

BsQtiMapper::BsQtiMapper(const ::android::sp<::vendor::qti::hardware::display::mapper::V4_0::IQtiMapper> impl) : ::android::hardware::details::HidlInstrumentor("vendor.qti.hardware.display.mapper@4.0", "IQtiMapper"), mImpl(impl) {
    mOnewayQueue.start(3000 /* similar limit to binderized */);
}

::android::hardware::Return<void> BsQtiMapper::addOnewayTask(std::function<void(void)> fun) {
    if (!mOnewayQueue.push(fun)) {
        return ::android::hardware::Status::fromExceptionCode(
                ::android::hardware::Status::EX_TRANSACTION_FAILED,
                "Passthrough oneway function queue exceeds maximum size.");
    }
    return ::android::hardware::Status();
}

::android::sp<IQtiMapper> IQtiMapper::tryGetService(const std::string &serviceName, const bool getStub) {
    return ::android::hardware::details::getServiceInternal<BpHwQtiMapper>(serviceName, false, getStub);
}

::android::sp<IQtiMapper> IQtiMapper::getService(const std::string &serviceName, const bool getStub) {
    return ::android::hardware::details::getServiceInternal<BpHwQtiMapper>(serviceName, true, getStub);
}

::android::status_t IQtiMapper::registerAsService(const std::string &serviceName) {
    return ::android::hardware::details::registerAsServiceInternal(this, serviceName);
}

bool IQtiMapper::registerForNotifications(
        const std::string &serviceName,
        const ::android::sp<::android::hidl::manager::V1_0::IServiceNotification> &notification) {
    const ::android::sp<::android::hidl::manager::V1_0::IServiceManager> sm
            = ::android::hardware::defaultServiceManager();
    if (sm == nullptr) {
        return false;
    }
    ::android::hardware::Return<bool> success =
            sm->registerForNotifications("vendor.qti.hardware.display.mapper@4.0::IQtiMapper",
                    serviceName, notification);
    return success.isOk() && success;
}

static_assert(sizeof(::android::hardware::MQDescriptor<char, ::android::hardware::kSynchronizedReadWrite>) == 32, "wrong size");
static_assert(sizeof(::android::hardware::hidl_handle) == 16, "wrong size");
static_assert(sizeof(::android::hardware::hidl_memory) == 40, "wrong size");
static_assert(sizeof(::android::hardware::hidl_string) == 16, "wrong size");
static_assert(sizeof(::android::hardware::hidl_vec<char>) == 16, "wrong size");

}  // namespace V4_0
}  // namespace mapper
}  // namespace display
}  // namespace hardware
}  // namespace qti
}  // namespace vendor
