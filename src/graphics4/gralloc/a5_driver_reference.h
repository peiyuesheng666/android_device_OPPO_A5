/* Keep the hardware driver's buffer reference alive for the mapper4 lifetime.
 * The A.35 GPU and HWC use the gralloc1 hardware ABI internally; their final
 * image release otherwise closes/deletes a still-owned mapper4 native handle.
 * This is an ownership bridge, not a mapper frontend or allocation fallback.
 */
#pragma once
#include <hardware/gralloc1.h>
#include <mutex>

namespace gralloc {
class A5DriverReference {
 public:
  static A5DriverReference &Get() { static A5DriverReference instance; return instance; }
  int Retain(buffer_handle_t handle) { return Call(retain_, handle); }
  int Release(buffer_handle_t handle) { return Call(release_, handle); }
 private:
  gralloc1_device_t *device_ = nullptr;
  GRALLOC1_PFN_RETAIN retain_ = nullptr;
  GRALLOC1_PFN_RELEASE release_ = nullptr;
  static uintptr_t Save() {
#if defined(__aarch64__)
    uintptr_t v; __asm__ __volatile__("mov %0, x18" : "=r"(v)); return v;
#else
    return 0;
#endif
  }
  static void Restore(uintptr_t v) {
#if defined(__aarch64__)
    __asm__ __volatile__("mov x18, %0" :: "r"(v) : "memory");
#else
    (void)v;
#endif
  }
  A5DriverReference() {
    const hw_module_t *module = nullptr;
    auto saved = Save();
    int error = hw_get_module(GRALLOC_HARDWARE_MODULE_ID, &module);
    Restore(saved);
    if (error || !module) return;
    saved = Save();
    error = gralloc1_open(module, &device_);
    Restore(saved);
    if (error || !device_) { device_ = nullptr; return; }
    saved = Save();
    retain_ = reinterpret_cast<GRALLOC1_PFN_RETAIN>(device_->getFunction(device_, GRALLOC1_FUNCTION_RETAIN));
    Restore(saved);
    saved = Save();
    release_ = reinterpret_cast<GRALLOC1_PFN_RELEASE>(device_->getFunction(device_, GRALLOC1_FUNCTION_RELEASE));
    Restore(saved);
    ALOGI("A5 mapper4 hardware reference bridge ready=%d", retain_ && release_);
  }
  int Call(GRALLOC1_PFN_RETAIN function, buffer_handle_t handle) {
    if (!device_ || !retain_ || !release_ || !function) return -ENODEV;
    auto saved = Save();
    int result = function(device_, handle);
    Restore(saved);
    return result;
  }
};
}  // namespace gralloc
