// A5 diagnostic only: compare allocator4 hardware layout with the original
// gralloc hardware allocator. Never replaces the production mapper frontend.
#include <android/hardware/graphics/allocator/4.0/IAllocator.h>
#include <android/hardware/graphics/mapper/4.0/IMapper.h>
#include <hardware/gralloc1.h>
#include <cstdio>
#include <dlfcn.h>
#include "gr_priv_handle.h"
using android::hardware::graphics::mapper::V4_0::IMapper;
using android::hardware::graphics::mapper::V4_0::Error;
using android::hardware::graphics::allocator::V4_0::IAllocator;
template<class F,class... A> auto call(F fn,A... args) {
 uintptr_t saved;asm volatile("mov %0, x18":"=r"(saved));
 auto result=fn(args...);
 asm volatile("mov x18, %0"::"r"(saved):"memory");
 return result;
}
static void dump(const char *kind,const private_handle_t *h) {
 printf("%s v/f/i=%d/%d/%d wh=%dx%d unaligned=%dx%d size=%u flags=%#x format=%d type=%d layers=%u producer=%#llx consumer=%#llx\n",
 kind,h->version,h->numFds,h->numInts,h->width,h->height,h->unaligned_width,h->unaligned_height,h->size,h->flags,h->format,h->buffer_type,h->layer_count,
 (unsigned long long)h->producer_usage,(unsigned long long)h->consumer_usage);
}
int main(int argc,char **argv) {
 setbuf(stdout,nullptr);if(argc!=2)return 2;
 auto library=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);if(!library){puts(dlerror());return 3;}
 auto fetch=(IMapper *(*)(const char*))dlsym(library,"HIDL_FETCH_IMapper");
 if(!fetch)return 4;
 android::sp<IMapper> mapper=fetch("default");auto allocator=IAllocator::getService();
 if(!mapper||!allocator)return 5;
 const hw_module_t *module=nullptr;gralloc1_device_t *device=nullptr;
 if(call(hw_get_module,GRALLOC_HARDWARE_MODULE_ID,&module)||!module)return 6;
 if(call(gralloc1_open,module,&device)||!device)return 7;
#define FN(var,type,id) auto var=(type)call(device->getFunction,device,id);if(!var)return 8
 FN(create,GRALLOC1_PFN_CREATE_DESCRIPTOR,GRALLOC1_FUNCTION_CREATE_DESCRIPTOR);
 FN(destroy,GRALLOC1_PFN_DESTROY_DESCRIPTOR,GRALLOC1_FUNCTION_DESTROY_DESCRIPTOR);
 FN(dim,GRALLOC1_PFN_SET_DIMENSIONS,GRALLOC1_FUNCTION_SET_DIMENSIONS);
 FN(fmt,GRALLOC1_PFN_SET_FORMAT,GRALLOC1_FUNCTION_SET_FORMAT);
 FN(producer,GRALLOC1_PFN_SET_PRODUCER_USAGE,GRALLOC1_FUNCTION_SET_PRODUCER_USAGE);
 FN(consumer,GRALLOC1_PFN_SET_CONSUMER_USAGE,GRALLOC1_FUNCTION_SET_CONSUMER_USAGE);
 FN(allocate,GRALLOC1_PFN_ALLOCATE,GRALLOC1_FUNCTION_ALLOCATE);
 FN(release,GRALLOC1_PFN_RELEASE,GRALLOC1_FUNCTION_RELEASE);
 int checks=0,mismatches=0,failures=0;
 struct Scene{unsigned w,h;uint64_t usage;};
 const Scene scenes[]={{32,32,0x100},{720,1520,0xb00},{720,1520,0x10000b00},{720,1520,0x1b00},{720,1520,0x333},{720,170,0xb00}};
 for(auto scene:scenes)for(int format:{1,2}) {
  printf("SCENE w=%u h=%u usage=%#llx format=%d\n",scene.w,scene.h,(unsigned long long)scene.usage,format);
  gralloc1_buffer_descriptor_t olddesc=0;buffer_handle_t oldbuffer=nullptr;
  int status=call(create,device,&olddesc);
  if(!status)status=call(dim,device,olddesc,scene.w,scene.h);
  if(!status)status=call(fmt,device,olddesc,format);
  if(!status)status=call(producer,device,olddesc,private_handle_t::ProducerUsage(scene.usage));
  if(!status)status=call(consumer,device,olddesc,private_handle_t::ConsumerUsage(scene.usage));
  if(!status)status=call(allocate,device,1u,&olddesc,&oldbuffer);
  call(destroy,device,olddesc);
  if(status||!oldbuffer){printf("ORIGINAL_ALLOCATE_FAILED=%d\n",status);++failures;continue;}
  IMapper::BufferDescriptorInfo info{};info.name="A5-layout-compare";info.width=scene.w;info.height=scene.h;info.layerCount=1;info.usage=scene.usage;
  info.format=static_cast<android::hardware::graphics::common::V1_2::PixelFormat>(format);
  android::hardware::hidl_vec<uint8_t> descriptor;Error err=Error::BAD_BUFFER;
  mapper->createDescriptor(info,[&](auto e,const auto &d){err=e;descriptor=d;});
  void *buffer=nullptr;
  if(err==Error::NONE)allocator->allocate(descriptor,1,[&](auto e,auto,const auto &buffers){
   if(e==Error::NONE&&buffers.size()==1)mapper->importBuffer(buffers[0],[&](auto e,void *b){err=e;buffer=b;});
  });
  if(!buffer||err!=Error::NONE){printf("NEW_ALLOCATE_FAILED=%d\n",int(err));++failures;call(release,device,oldbuffer);continue;}
  const auto *oldh=static_cast<const private_handle_t*>(oldbuffer),*newh=static_cast<const private_handle_t*>(buffer);
  dump("original",oldh);dump("allocator4",newh);
  bool same=oldh->width==newh->width&&oldh->height==newh->height&&oldh->size==newh->size&&oldh->format==newh->format&&oldh->buffer_type==newh->buffer_type&&oldh->layer_count==newh->layer_count;
  // CLIENT_ALLOCATED differs by design: allocator4 imports the transported handle.
  const unsigned layout_flags=private_handle_t::PRIV_FLAGS_UBWC_ALIGNED|private_handle_t::PRIV_FLAGS_TILE_RENDERED|private_handle_t::PRIV_FLAGS_CACHED|private_handle_t::PRIV_FLAGS_SECURE_BUFFER;
  same&=(oldh->flags&layout_flags)==(newh->flags&layout_flags);
  ++checks;mismatches+=!same;printf("LAYOUT_MATCH=%d\n",same);
  mapper->freeBuffer(buffer);call(release,device,oldbuffer);
 }
 call(gralloc1_close,device);
 printf("LAYOUT_CHECKS=%d MISMATCHES=%d FAILURES=%d\n",checks,mismatches,failures);
 return failures || mismatches || checks != 12 ? 1 : 0;
}
