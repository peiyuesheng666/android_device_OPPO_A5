#include <android/hardware/graphics/allocator/4.0/IAllocator.h>
#include <android/hardware/graphics/mapper/4.0/IMapper.h>
#include <gralloctypes/Gralloc4.h>
#include <dlfcn.h>
#include <cstdio>
#include "gr_priv_handle.h"

using android::hardware::graphics::mapper::V4_0::IMapper;
using android::hardware::graphics::mapper::V4_0::Error;
using android::hardware::graphics::allocator::V4_0::IAllocator;
int main(int argc,char **argv) {
  if(argc!=2)return 2;
  void *library=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);
  if(!library){std::printf("dlopen: %s\n",dlerror());return 3;}
  auto fetch=reinterpret_cast<IMapper *(*)(const char*)>(dlsym(library,"HIDL_FETCH_IMapper"));
  if(!fetch)return 4;
  android::sp<IMapper> mapper=fetch("default");auto allocator=IAllocator::getService();
  if(!mapper||!allocator)return 5;
  int failures=0,checks=0;
  const uint64_t usages[]={0xb00,0x10000b00,0x1b00};
  for(int format:{1,2})for(uint64_t usage:usages){
    IMapper::BufferDescriptorInfo info{};info.name="A5-compression-metadata-probe";
    info.width=720;info.height=1520;info.layerCount=1;info.usage=usage;
    info.format=static_cast<android::hardware::graphics::common::V1_2::PixelFormat>(format);
    android::hardware::hidl_vec<uint8_t> descriptor;Error status=Error::BAD_BUFFER;
    mapper->createDescriptor(info,[&](auto e,const auto &d){status=e;descriptor=d;});
    if(status!=Error::NONE){++failures;continue;}
    void *buffer=nullptr;
    allocator->allocate(descriptor,1,[&](auto e,auto,const auto &buffers){
      if(e!=Error::NONE||buffers.size()!=1)return;
      mapper->importBuffer(buffers[0],[&](auto ie,void*b){status=ie;buffer=b;});
    });
    if(!buffer||status!=Error::NONE){++failures;continue;}
    const auto *handle=static_cast<const private_handle_t*>(buffer);
    uint64_t modifier=~uint64_t(0);int decode=-1;Error got=Error::BAD_BUFFER;
    mapper->get(buffer,android::gralloc4::MetadataType_PixelFormatModifier,[&](auto e,const auto &v){
      got=e;decode=android::gralloc4::decodePixelFormatModifier(v,&modifier);
    });
    aidl::android::hardware::graphics::common::ExtendableType compression{};
    Error ce=Error::BAD_BUFFER;int cd=-1;
    mapper->get(buffer,android::gralloc4::MetadataType_Compression,[&](auto e,const auto &v){
      ce=e;cd=android::gralloc4::decodeCompression(v,&compression);
    });
    const bool ubwc=handle->flags&private_handle_t::PRIV_FLAGS_UBWC_ALIGNED;
    const uint64_t expected=ubwc?0x0500000000000001ULL:0;
    ++checks;
    const bool pass=got==Error::NONE&&decode==0&&ce==Error::NONE&&cd==0&&modifier==expected;
    failures+=!pass;
    std::printf("format=%d usage=%#llx flags=%#x compression=%s/%lld modifier=%#llx expected=%#llx pass=%d get=%d decode=%d\n",
      format,(unsigned long long)usage,handle->flags,compression.name.c_str(),(long long)compression.value,
      (unsigned long long)modifier,(unsigned long long)expected,pass,int(got),decode);
    mapper->freeBuffer(buffer);
  }
  std::printf("COMPRESSION_METADATA_CHECKS=%d FAILURES=%d\n",checks,failures);
  return failures?1:0;
}
