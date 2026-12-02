#include <android/hardware/graphics/allocator/4.0/IAllocator.h>
#include <android/hardware/graphics/mapper/4.0/IMapper.h>
#include <gralloctypes/Gralloc4.h>
#include <dlfcn.h>
#include <cstdio>

using android::hardware::graphics::mapper::V4_0::IMapper;
using android::hardware::graphics::mapper::V4_0::Error;
using android::hardware::graphics::allocator::V4_0::IAllocator;
using aidl::android::hardware::graphics::common::Dataspace;
int main(int argc, char **argv) {
  if (argc != 2) return 2;
  void *lib = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
  if (!lib) { std::printf("dlopen: %s\n", dlerror()); return 3; }
  auto fetch = reinterpret_cast<IMapper *(*)(const char *)>(dlsym(lib, "HIDL_FETCH_IMapper"));
  if (!fetch) return 4;
  android::sp<IMapper> mapper = fetch("default");
  auto allocator = IAllocator::getService();
  if (!mapper || !allocator) return 5;
  IMapper::BufferDescriptorInfo info{};
  info.name = "A5-dataspace-probe";
  info.width = info.height = 32;
  info.layerCount = 1;
  info.format = android::hardware::graphics::common::V1_2::PixelFormat::RGBA_8888;
  info.usage = 0x100;
  android::hardware::hidl_vec<uint8_t> descriptor;
  Error status = Error::BAD_BUFFER;
  mapper->createDescriptor(info, [&](auto e, const auto &d) { status=e; descriptor=d; });
  if (status != Error::NONE) return 6;
  void *buffer = nullptr;
  allocator->allocate(descriptor, 1, [&](auto e, auto, const auto &buffers) {
    if (e != Error::NONE || buffers.size() != 1) return;
    mapper->importBuffer(buffers[0], [&](auto ie, void *b) {status=ie; buffer=b;});
  });
  if (!buffer || status != Error::NONE) return 7;
  int failures=0;
  for (auto wanted : {Dataspace::SRGB, Dataspace::UNKNOWN, Dataspace::DISPLAY_P3,
                     Dataspace::UNKNOWN, Dataspace::SRGB}) {
    android::hardware::hidl_vec<uint8_t> value;
    android::gralloc4::encodeDataspace(wanted, &value);
    Error se = mapper->set(buffer, android::gralloc4::MetadataType_Dataspace, value);
    for (int i=0;i<8;i++) {
      Dataspace got = static_cast<Dataspace>(-1);
      Error ge = Error::BAD_BUFFER;
      mapper->get(buffer, android::gralloc4::MetadataType_Dataspace, [&](auto e,const auto &v) {
        ge=e; android::gralloc4::decodeDataspace(v, &got);
      });
      std::printf("set=%d get=%d wanted=%#x got=%#x iteration=%d\n", int(se),int(ge),int(wanted),int(got),i);
      if (se!=Error::NONE || ge!=Error::NONE || got!=wanted) failures++;
    }
  }
  mapper->freeBuffer(buffer);
  std::printf("FAILURES=%d\n", failures);
  return failures ? 1 : 0;
}

