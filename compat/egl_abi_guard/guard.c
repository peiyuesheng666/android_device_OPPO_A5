// SPDX-License-Identifier: Apache-2.0
// Typed A5 ABI boundaries preserve Android's reserved x18 around A.35 drivers.
// API signatures are generated from the AOSP-vendored Khronos registries.
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES/gl.h>
#include <GLES/glext.h>
#include <GLES3/gl32.h>
#include <GLES2/gl2ext.h>
#include <android/log.h>
#include <dlfcn.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
static _Atomic(uintptr_t) targets[1271];
static _Atomic(uintptr_t) gles1_targets[1271];
static _Thread_local int a5_client_version=2;
static inline uintptr_t a5_gl_target(unsigned index) {
 return atomic_load_explicit(a5_client_version==1 ? &gles1_targets[index] : &targets[index],memory_order_acquire);
}
static void* a5_get_proc(const char* name);
static inline uintptr_t read_x18(void) { uintptr_t v; __asm__ __volatile__("mov %0, x18" : "=r"(v)); return v; }
static inline void restore_x18(uintptr_t v) { __asm__ __volatile__("mov x18, %0" :: "r"(v) : "memory"); }
extern uintptr_t a5_guard_call(void*, const uintptr_t*, uintptr_t*);
static uintptr_t guarded2(void* fn, uintptr_t a, uintptr_t b) { uintptr_t args[6]={a,b,0,0,0,0},capture[2]; return a5_guard_call(fn,args,capture); }
#include "image_trace.h"
#include "bootanim_trace.h"

__attribute__((visibility("default"))) EGLBoolean eglBindAPI(EGLenum api) {
 EGLBoolean (*fn)(EGLenum api)=(EGLBoolean (*)(EGLenum api))atomic_load_explicit(&targets[0],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglBindAPI"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(api);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglBindTexImage(EGLDisplay dpy, EGLSurface surface, EGLint buffer) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLint buffer)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLint buffer))atomic_load_explicit(&targets[1],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglBindTexImage"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, buffer);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglChooseConfig(EGLDisplay dpy, const EGLint *attrib_list, EGLConfig *configs, EGLint config_size, EGLint *num_config) {
 EGLBoolean (*fn)(EGLDisplay dpy, const EGLint *attrib_list, EGLConfig *configs, EGLint config_size, EGLint *num_config)=(EGLBoolean (*)(EGLDisplay dpy, const EGLint *attrib_list, EGLConfig *configs, EGLint config_size, EGLint *num_config))atomic_load_explicit(&targets[2],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglChooseConfig"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, attrib_list, configs, config_size, num_config);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglClientSignalSyncEXT(EGLDisplay dpy, EGLSync sync, const EGLAttrib *attrib_list) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSync sync, const EGLAttrib *attrib_list)=(EGLBoolean (*)(EGLDisplay dpy, EGLSync sync, const EGLAttrib *attrib_list))atomic_load_explicit(&targets[3],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglClientSignalSyncEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, sync, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLint a5_eglClientWaitSync(EGLDisplay dpy, EGLSync sync, EGLint flags, EGLTime timeout) {
 EGLint (*fn)(EGLDisplay dpy, EGLSync sync, EGLint flags, EGLTime timeout)=(EGLint (*)(EGLDisplay dpy, EGLSync sync, EGLint flags, EGLTime timeout))atomic_load_explicit(&targets[4],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglClientWaitSync"); abort(); }
 uintptr_t saved=read_x18();
 EGLint result=fn(dpy, sync, flags, timeout);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLint eglClientWaitSyncKHR(EGLDisplay dpy, EGLSyncKHR sync, EGLint flags, EGLTimeKHR timeout) {
 EGLint (*fn)(EGLDisplay dpy, EGLSyncKHR sync, EGLint flags, EGLTimeKHR timeout)=(EGLint (*)(EGLDisplay dpy, EGLSyncKHR sync, EGLint flags, EGLTimeKHR timeout))atomic_load_explicit(&targets[5],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglClientWaitSyncKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLint result=fn(dpy, sync, flags, timeout);
 restore_x18(saved);
 return result;
}
static EGLint a5_eglClientWaitSyncNV(EGLSyncNV sync, EGLint flags, EGLTimeNV timeout) {
 EGLint (*fn)(EGLSyncNV sync, EGLint flags, EGLTimeNV timeout)=(EGLint (*)(EGLSyncNV sync, EGLint flags, EGLTimeNV timeout))atomic_load_explicit(&targets[6],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglClientWaitSyncNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLint result=fn(sync, flags, timeout);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglCompositorBindTexWindowEXT(EGLint external_win_id) {
 EGLBoolean (*fn)(EGLint external_win_id)=(EGLBoolean (*)(EGLint external_win_id))atomic_load_explicit(&targets[7],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCompositorBindTexWindowEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(external_win_id);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglCompositorSetContextAttributesEXT(EGLint external_ref_id, const EGLint *context_attributes, EGLint num_entries) {
 EGLBoolean (*fn)(EGLint external_ref_id, const EGLint *context_attributes, EGLint num_entries)=(EGLBoolean (*)(EGLint external_ref_id, const EGLint *context_attributes, EGLint num_entries))atomic_load_explicit(&targets[8],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCompositorSetContextAttributesEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(external_ref_id, context_attributes, num_entries);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglCompositorSetContextListEXT(const EGLint *external_ref_ids, EGLint num_entries) {
 EGLBoolean (*fn)(const EGLint *external_ref_ids, EGLint num_entries)=(EGLBoolean (*)(const EGLint *external_ref_ids, EGLint num_entries))atomic_load_explicit(&targets[9],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCompositorSetContextListEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(external_ref_ids, num_entries);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglCompositorSetSizeEXT(EGLint external_win_id, EGLint width, EGLint height) {
 EGLBoolean (*fn)(EGLint external_win_id, EGLint width, EGLint height)=(EGLBoolean (*)(EGLint external_win_id, EGLint width, EGLint height))atomic_load_explicit(&targets[10],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCompositorSetSizeEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(external_win_id, width, height);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglCompositorSetWindowAttributesEXT(EGLint external_win_id, const EGLint *window_attributes, EGLint num_entries) {
 EGLBoolean (*fn)(EGLint external_win_id, const EGLint *window_attributes, EGLint num_entries)=(EGLBoolean (*)(EGLint external_win_id, const EGLint *window_attributes, EGLint num_entries))atomic_load_explicit(&targets[11],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCompositorSetWindowAttributesEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(external_win_id, window_attributes, num_entries);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglCompositorSetWindowListEXT(EGLint external_ref_id, const EGLint *external_win_ids, EGLint num_entries) {
 EGLBoolean (*fn)(EGLint external_ref_id, const EGLint *external_win_ids, EGLint num_entries)=(EGLBoolean (*)(EGLint external_ref_id, const EGLint *external_win_ids, EGLint num_entries))atomic_load_explicit(&targets[12],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCompositorSetWindowListEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(external_ref_id, external_win_ids, num_entries);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglCompositorSwapPolicyEXT(EGLint external_win_id, EGLint policy) {
 EGLBoolean (*fn)(EGLint external_win_id, EGLint policy)=(EGLBoolean (*)(EGLint external_win_id, EGLint policy))atomic_load_explicit(&targets[13],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCompositorSwapPolicyEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(external_win_id, policy);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglCopyBuffers(EGLDisplay dpy, EGLSurface surface, EGLNativePixmapType target) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLNativePixmapType target)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLNativePixmapType target))atomic_load_explicit(&targets[14],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCopyBuffers"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, target);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLContext eglCreateContext(EGLDisplay dpy, EGLConfig config, EGLContext share_context, const EGLint *attrib_list) {
 EGLContext (*fn)(EGLDisplay dpy, EGLConfig config, EGLContext share_context, const EGLint *attrib_list)=(EGLContext (*)(EGLDisplay dpy, EGLConfig config, EGLContext share_context, const EGLint *attrib_list))atomic_load_explicit(&targets[15],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreateContext"); abort(); }
 uintptr_t saved=read_x18();
 EGLContext result=fn(dpy, config, share_context, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLImageKHR a5_eglCreateDRMImageMESA(EGLDisplay dpy, const EGLint *attrib_list) {
 EGLImageKHR (*fn)(EGLDisplay dpy, const EGLint *attrib_list)=(EGLImageKHR (*)(EGLDisplay dpy, const EGLint *attrib_list))atomic_load_explicit(&targets[16],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreateDRMImageMESA"); abort(); }
 uintptr_t saved=read_x18();
 EGLImageKHR result=fn(dpy, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLSyncNV a5_eglCreateFenceSyncNV(EGLDisplay dpy, EGLenum condition, const EGLint *attrib_list) {
 EGLSyncNV (*fn)(EGLDisplay dpy, EGLenum condition, const EGLint *attrib_list)=(EGLSyncNV (*)(EGLDisplay dpy, EGLenum condition, const EGLint *attrib_list))atomic_load_explicit(&targets[17],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreateFenceSyncNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLSyncNV result=fn(dpy, condition, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLImage a5_eglCreateImage(EGLDisplay dpy, EGLContext ctx, EGLenum target, EGLClientBuffer buffer, const EGLAttrib *attrib_list) {
 EGLImage (*fn)(EGLDisplay dpy, EGLContext ctx, EGLenum target, EGLClientBuffer buffer, const EGLAttrib *attrib_list)=(EGLImage (*)(EGLDisplay dpy, EGLContext ctx, EGLenum target, EGLClientBuffer buffer, const EGLAttrib *attrib_list))atomic_load_explicit(&targets[18],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreateImage"); abort(); }
 uintptr_t saved=read_x18();
 EGLImage result=fn(dpy, ctx, target, buffer, attrib_list);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLImageKHR eglCreateImageKHR(EGLDisplay dpy, EGLContext ctx, EGLenum target, EGLClientBuffer buffer, const EGLint *attrib_list) {
 EGLImageKHR (*fn)(EGLDisplay dpy, EGLContext ctx, EGLenum target, EGLClientBuffer buffer, const EGLint *attrib_list)=(EGLImageKHR (*)(EGLDisplay dpy, EGLContext ctx, EGLenum target, EGLClientBuffer buffer, const EGLint *attrib_list))atomic_load_explicit(&targets[19],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreateImageKHR"); abort(); }
 uintptr_t saved=read_x18();
 unsigned a5_sequence=a5_trace_image_begin(target,buffer);
 EGLImageKHR result=fn(dpy, ctx, target, buffer, attrib_list);
 restore_x18(saved);
 a5_trace_image_end(a5_sequence,buffer,result);
 return result;
}
static EGLClientBuffer a5_eglCreateNativeClientBufferANDROID(const EGLint *attrib_list) {
 EGLClientBuffer (*fn)(const EGLint *attrib_list)=(EGLClientBuffer (*)(const EGLint *attrib_list))atomic_load_explicit(&targets[20],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreateNativeClientBufferANDROID"); abort(); }
 uintptr_t saved=read_x18();
 EGLClientBuffer result=fn(attrib_list);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLSurface eglCreatePbufferFromClientBuffer(EGLDisplay dpy, EGLenum buftype, EGLClientBuffer buffer, EGLConfig config, const EGLint *attrib_list) {
 EGLSurface (*fn)(EGLDisplay dpy, EGLenum buftype, EGLClientBuffer buffer, EGLConfig config, const EGLint *attrib_list)=(EGLSurface (*)(EGLDisplay dpy, EGLenum buftype, EGLClientBuffer buffer, EGLConfig config, const EGLint *attrib_list))atomic_load_explicit(&targets[21],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreatePbufferFromClientBuffer"); abort(); }
 uintptr_t saved=read_x18();
 EGLSurface result=fn(dpy, buftype, buffer, config, attrib_list);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLSurface eglCreatePbufferSurface(EGLDisplay dpy, EGLConfig config, const EGLint *attrib_list) {
 EGLSurface (*fn)(EGLDisplay dpy, EGLConfig config, const EGLint *attrib_list)=(EGLSurface (*)(EGLDisplay dpy, EGLConfig config, const EGLint *attrib_list))atomic_load_explicit(&targets[22],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreatePbufferSurface"); abort(); }
 uintptr_t saved=read_x18();
 EGLSurface result=fn(dpy, config, attrib_list);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLSurface eglCreatePixmapSurface(EGLDisplay dpy, EGLConfig config, EGLNativePixmapType pixmap, const EGLint *attrib_list) {
 EGLSurface (*fn)(EGLDisplay dpy, EGLConfig config, EGLNativePixmapType pixmap, const EGLint *attrib_list)=(EGLSurface (*)(EGLDisplay dpy, EGLConfig config, EGLNativePixmapType pixmap, const EGLint *attrib_list))atomic_load_explicit(&targets[23],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreatePixmapSurface"); abort(); }
 uintptr_t saved=read_x18();
 EGLSurface result=fn(dpy, config, pixmap, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLSurface a5_eglCreatePixmapSurfaceHI(EGLDisplay dpy, EGLConfig config, struct EGLClientPixmapHI *pixmap) {
 EGLSurface (*fn)(EGLDisplay dpy, EGLConfig config, struct EGLClientPixmapHI *pixmap)=(EGLSurface (*)(EGLDisplay dpy, EGLConfig config, struct EGLClientPixmapHI *pixmap))atomic_load_explicit(&targets[24],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreatePixmapSurfaceHI"); abort(); }
 uintptr_t saved=read_x18();
 EGLSurface result=fn(dpy, config, pixmap);
 restore_x18(saved);
 return result;
}
static EGLSurface a5_eglCreatePlatformPixmapSurface(EGLDisplay dpy, EGLConfig config, void *native_pixmap, const EGLAttrib *attrib_list) {
 EGLSurface (*fn)(EGLDisplay dpy, EGLConfig config, void *native_pixmap, const EGLAttrib *attrib_list)=(EGLSurface (*)(EGLDisplay dpy, EGLConfig config, void *native_pixmap, const EGLAttrib *attrib_list))atomic_load_explicit(&targets[25],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreatePlatformPixmapSurface"); abort(); }
 uintptr_t saved=read_x18();
 EGLSurface result=fn(dpy, config, native_pixmap, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLSurface a5_eglCreatePlatformPixmapSurfaceEXT(EGLDisplay dpy, EGLConfig config, void *native_pixmap, const EGLint *attrib_list) {
 EGLSurface (*fn)(EGLDisplay dpy, EGLConfig config, void *native_pixmap, const EGLint *attrib_list)=(EGLSurface (*)(EGLDisplay dpy, EGLConfig config, void *native_pixmap, const EGLint *attrib_list))atomic_load_explicit(&targets[26],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreatePlatformPixmapSurfaceEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLSurface result=fn(dpy, config, native_pixmap, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLSurface a5_eglCreatePlatformWindowSurface(EGLDisplay dpy, EGLConfig config, void *native_window, const EGLAttrib *attrib_list) {
 EGLSurface (*fn)(EGLDisplay dpy, EGLConfig config, void *native_window, const EGLAttrib *attrib_list)=(EGLSurface (*)(EGLDisplay dpy, EGLConfig config, void *native_window, const EGLAttrib *attrib_list))atomic_load_explicit(&targets[27],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreatePlatformWindowSurface"); abort(); }
 uintptr_t saved=read_x18();
 EGLSurface result=fn(dpy, config, native_window, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLSurface a5_eglCreatePlatformWindowSurfaceEXT(EGLDisplay dpy, EGLConfig config, void *native_window, const EGLint *attrib_list) {
 EGLSurface (*fn)(EGLDisplay dpy, EGLConfig config, void *native_window, const EGLint *attrib_list)=(EGLSurface (*)(EGLDisplay dpy, EGLConfig config, void *native_window, const EGLint *attrib_list))atomic_load_explicit(&targets[28],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreatePlatformWindowSurfaceEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLSurface result=fn(dpy, config, native_window, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLStreamKHR a5_eglCreateStreamAttribKHR(EGLDisplay dpy, const EGLAttrib *attrib_list) {
 EGLStreamKHR (*fn)(EGLDisplay dpy, const EGLAttrib *attrib_list)=(EGLStreamKHR (*)(EGLDisplay dpy, const EGLAttrib *attrib_list))atomic_load_explicit(&targets[29],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreateStreamAttribKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLStreamKHR result=fn(dpy, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLStreamKHR a5_eglCreateStreamFromFileDescriptorKHR(EGLDisplay dpy, EGLNativeFileDescriptorKHR file_descriptor) {
 EGLStreamKHR (*fn)(EGLDisplay dpy, EGLNativeFileDescriptorKHR file_descriptor)=(EGLStreamKHR (*)(EGLDisplay dpy, EGLNativeFileDescriptorKHR file_descriptor))atomic_load_explicit(&targets[30],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreateStreamFromFileDescriptorKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLStreamKHR result=fn(dpy, file_descriptor);
 restore_x18(saved);
 return result;
}
static EGLStreamKHR a5_eglCreateStreamKHR(EGLDisplay dpy, const EGLint *attrib_list) {
 EGLStreamKHR (*fn)(EGLDisplay dpy, const EGLint *attrib_list)=(EGLStreamKHR (*)(EGLDisplay dpy, const EGLint *attrib_list))atomic_load_explicit(&targets[31],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreateStreamKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLStreamKHR result=fn(dpy, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLSurface a5_eglCreateStreamProducerSurfaceKHR(EGLDisplay dpy, EGLConfig config, EGLStreamKHR stream, const EGLint *attrib_list) {
 EGLSurface (*fn)(EGLDisplay dpy, EGLConfig config, EGLStreamKHR stream, const EGLint *attrib_list)=(EGLSurface (*)(EGLDisplay dpy, EGLConfig config, EGLStreamKHR stream, const EGLint *attrib_list))atomic_load_explicit(&targets[32],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreateStreamProducerSurfaceKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLSurface result=fn(dpy, config, stream, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLSyncKHR a5_eglCreateStreamSyncNV(EGLDisplay dpy, EGLStreamKHR stream, EGLenum type, const EGLint *attrib_list) {
 EGLSyncKHR (*fn)(EGLDisplay dpy, EGLStreamKHR stream, EGLenum type, const EGLint *attrib_list)=(EGLSyncKHR (*)(EGLDisplay dpy, EGLStreamKHR stream, EGLenum type, const EGLint *attrib_list))atomic_load_explicit(&targets[33],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreateStreamSyncNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLSyncKHR result=fn(dpy, stream, type, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLSync a5_eglCreateSync(EGLDisplay dpy, EGLenum type, const EGLAttrib *attrib_list) {
 EGLSync (*fn)(EGLDisplay dpy, EGLenum type, const EGLAttrib *attrib_list)=(EGLSync (*)(EGLDisplay dpy, EGLenum type, const EGLAttrib *attrib_list))atomic_load_explicit(&targets[34],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreateSync"); abort(); }
 uintptr_t saved=read_x18();
 EGLSync result=fn(dpy, type, attrib_list);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLSyncKHR eglCreateSync64KHR(EGLDisplay dpy, EGLenum type, const EGLAttribKHR *attrib_list) {
 EGLSyncKHR (*fn)(EGLDisplay dpy, EGLenum type, const EGLAttribKHR *attrib_list)=(EGLSyncKHR (*)(EGLDisplay dpy, EGLenum type, const EGLAttribKHR *attrib_list))atomic_load_explicit(&targets[35],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreateSync64KHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLSyncKHR result=fn(dpy, type, attrib_list);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLSyncKHR eglCreateSyncKHR(EGLDisplay dpy, EGLenum type, const EGLint *attrib_list) {
 EGLSyncKHR (*fn)(EGLDisplay dpy, EGLenum type, const EGLint *attrib_list)=(EGLSyncKHR (*)(EGLDisplay dpy, EGLenum type, const EGLint *attrib_list))atomic_load_explicit(&targets[36],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreateSyncKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLSyncKHR result=fn(dpy, type, attrib_list);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLSurface eglCreateWindowSurface(EGLDisplay dpy, EGLConfig config, EGLNativeWindowType win, const EGLint *attrib_list) {
 EGLSurface (*fn)(EGLDisplay dpy, EGLConfig config, EGLNativeWindowType win, const EGLint *attrib_list)=(EGLSurface (*)(EGLDisplay dpy, EGLConfig config, EGLNativeWindowType win, const EGLint *attrib_list))atomic_load_explicit(&targets[37],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglCreateWindowSurface"); abort(); }
 uintptr_t saved=read_x18();
 EGLSurface result=fn(dpy, config, win, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLint a5_eglDebugMessageControlKHR(EGLDEBUGPROCKHR callback, const EGLAttrib *attrib_list) {
 EGLint (*fn)(EGLDEBUGPROCKHR callback, const EGLAttrib *attrib_list)=(EGLint (*)(EGLDEBUGPROCKHR callback, const EGLAttrib *attrib_list))atomic_load_explicit(&targets[38],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglDebugMessageControlKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLint result=fn(callback, attrib_list);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglDestroyContext(EGLDisplay dpy, EGLContext ctx) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLContext ctx)=(EGLBoolean (*)(EGLDisplay dpy, EGLContext ctx))atomic_load_explicit(&targets[39],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglDestroyContext"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, ctx);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglDestroyImage(EGLDisplay dpy, EGLImage image) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLImage image)=(EGLBoolean (*)(EGLDisplay dpy, EGLImage image))atomic_load_explicit(&targets[40],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglDestroyImage"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, image);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglDestroyImageKHR(EGLDisplay dpy, EGLImageKHR image) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLImageKHR image)=(EGLBoolean (*)(EGLDisplay dpy, EGLImageKHR image))atomic_load_explicit(&targets[41],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglDestroyImageKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, image);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglDestroyStreamKHR(EGLDisplay dpy, EGLStreamKHR stream) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream))atomic_load_explicit(&targets[42],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglDestroyStreamKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglDestroySurface(EGLDisplay dpy, EGLSurface surface) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface))atomic_load_explicit(&targets[43],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglDestroySurface"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglDestroySync(EGLDisplay dpy, EGLSync sync) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSync sync)=(EGLBoolean (*)(EGLDisplay dpy, EGLSync sync))atomic_load_explicit(&targets[44],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglDestroySync"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, sync);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglDestroySyncKHR(EGLDisplay dpy, EGLSyncKHR sync) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSyncKHR sync)=(EGLBoolean (*)(EGLDisplay dpy, EGLSyncKHR sync))atomic_load_explicit(&targets[45],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglDestroySyncKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, sync);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglDestroySyncNV(EGLSyncNV sync) {
 EGLBoolean (*fn)(EGLSyncNV sync)=(EGLBoolean (*)(EGLSyncNV sync))atomic_load_explicit(&targets[46],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglDestroySyncNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(sync);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLint eglDupNativeFenceFDANDROID(EGLDisplay dpy, EGLSyncKHR sync) {
 EGLint (*fn)(EGLDisplay dpy, EGLSyncKHR sync)=(EGLint (*)(EGLDisplay dpy, EGLSyncKHR sync))atomic_load_explicit(&targets[47],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglDupNativeFenceFDANDROID"); abort(); }
 uintptr_t saved=read_x18();
 EGLint result=fn(dpy, sync);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglExportDMABUFImageMESA(EGLDisplay dpy, EGLImageKHR image, int *fds, EGLint *strides, EGLint *offsets) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLImageKHR image, int *fds, EGLint *strides, EGLint *offsets)=(EGLBoolean (*)(EGLDisplay dpy, EGLImageKHR image, int *fds, EGLint *strides, EGLint *offsets))atomic_load_explicit(&targets[48],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglExportDMABUFImageMESA"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, image, fds, strides, offsets);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglExportDMABUFImageQueryMESA(EGLDisplay dpy, EGLImageKHR image, int *fourcc, int *num_planes, EGLuint64KHR *modifiers) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLImageKHR image, int *fourcc, int *num_planes, EGLuint64KHR *modifiers)=(EGLBoolean (*)(EGLDisplay dpy, EGLImageKHR image, int *fourcc, int *num_planes, EGLuint64KHR *modifiers))atomic_load_explicit(&targets[49],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglExportDMABUFImageQueryMESA"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, image, fourcc, num_planes, modifiers);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglExportDRMImageMESA(EGLDisplay dpy, EGLImageKHR image, EGLint *name, EGLint *handle, EGLint *stride) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLImageKHR image, EGLint *name, EGLint *handle, EGLint *stride)=(EGLBoolean (*)(EGLDisplay dpy, EGLImageKHR image, EGLint *name, EGLint *handle, EGLint *stride))atomic_load_explicit(&targets[50],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglExportDRMImageMESA"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, image, name, handle, stride);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglFenceNV(EGLSyncNV sync) {
 EGLBoolean (*fn)(EGLSyncNV sync)=(EGLBoolean (*)(EGLSyncNV sync))atomic_load_explicit(&targets[51],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglFenceNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(sync);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglGetCompositorTimingANDROID(EGLDisplay dpy, EGLSurface surface, EGLint numTimestamps, const EGLint *names, EGLnsecsANDROID *values) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLint numTimestamps, const EGLint *names, EGLnsecsANDROID *values)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLint numTimestamps, const EGLint *names, EGLnsecsANDROID *values))atomic_load_explicit(&targets[52],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetCompositorTimingANDROID"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, numTimestamps, names, values);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglGetCompositorTimingSupportedANDROID(EGLDisplay dpy, EGLSurface surface, EGLint name) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLint name)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLint name))atomic_load_explicit(&targets[53],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetCompositorTimingSupportedANDROID"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, name);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglGetConfigAttrib(EGLDisplay dpy, EGLConfig config, EGLint attribute, EGLint *value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLConfig config, EGLint attribute, EGLint *value)=(EGLBoolean (*)(EGLDisplay dpy, EGLConfig config, EGLint attribute, EGLint *value))atomic_load_explicit(&targets[54],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetConfigAttrib"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, config, attribute, value);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglGetConfigs(EGLDisplay dpy, EGLConfig *configs, EGLint config_size, EGLint *num_config) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLConfig *configs, EGLint config_size, EGLint *num_config)=(EGLBoolean (*)(EGLDisplay dpy, EGLConfig *configs, EGLint config_size, EGLint *num_config))atomic_load_explicit(&targets[55],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetConfigs"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, configs, config_size, num_config);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLContext eglGetCurrentContext(void) {
 EGLContext (*fn)(void)=(EGLContext (*)(void))atomic_load_explicit(&targets[56],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetCurrentContext"); abort(); }
 uintptr_t saved=read_x18();
 EGLContext result=fn();
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLDisplay eglGetCurrentDisplay(void) {
 EGLDisplay (*fn)(void)=(EGLDisplay (*)(void))atomic_load_explicit(&targets[57],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetCurrentDisplay"); abort(); }
 uintptr_t saved=read_x18();
 EGLDisplay result=fn();
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLSurface eglGetCurrentSurface(EGLint readdraw) {
 EGLSurface (*fn)(EGLint readdraw)=(EGLSurface (*)(EGLint readdraw))atomic_load_explicit(&targets[58],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetCurrentSurface"); abort(); }
 uintptr_t saved=read_x18();
 EGLSurface result=fn(readdraw);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLDisplay eglGetDisplay(EGLNativeDisplayType display_id) {
 EGLDisplay (*fn)(EGLNativeDisplayType display_id)=(EGLDisplay (*)(EGLNativeDisplayType display_id))atomic_load_explicit(&targets[59],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetDisplay"); abort(); }
 uintptr_t saved=read_x18();
 EGLDisplay result=fn(display_id);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLint eglGetError(void) {
 EGLint (*fn)(void)=(EGLint (*)(void))atomic_load_explicit(&targets[60],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetError"); abort(); }
 uintptr_t saved=read_x18();
 EGLint result=fn();
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglGetFrameTimestampSupportedANDROID(EGLDisplay dpy, EGLSurface surface, EGLint timestamp) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLint timestamp)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLint timestamp))atomic_load_explicit(&targets[61],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetFrameTimestampSupportedANDROID"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, timestamp);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglGetFrameTimestampsANDROID(EGLDisplay dpy, EGLSurface surface, EGLuint64KHR frameId, EGLint numTimestamps, const EGLint *timestamps, EGLnsecsANDROID *values) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLuint64KHR frameId, EGLint numTimestamps, const EGLint *timestamps, EGLnsecsANDROID *values)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLuint64KHR frameId, EGLint numTimestamps, const EGLint *timestamps, EGLnsecsANDROID *values))atomic_load_explicit(&targets[62],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetFrameTimestampsANDROID"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, frameId, numTimestamps, timestamps, values);
 restore_x18(saved);
 return result;
}
static EGLClientBuffer a5_eglGetNativeClientBufferANDROID(const struct AHardwareBuffer *buffer) {
 EGLClientBuffer (*fn)(const struct AHardwareBuffer *buffer)=(EGLClientBuffer (*)(const struct AHardwareBuffer *buffer))atomic_load_explicit(&targets[63],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetNativeClientBufferANDROID"); abort(); }
 uintptr_t saved=read_x18();
 EGLClientBuffer result=fn(buffer);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglGetNextFrameIdANDROID(EGLDisplay dpy, EGLSurface surface, EGLuint64KHR *frameId) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLuint64KHR *frameId)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLuint64KHR *frameId))atomic_load_explicit(&targets[64],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetNextFrameIdANDROID"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, frameId);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglGetOutputLayersEXT(EGLDisplay dpy, const EGLAttrib *attrib_list, EGLOutputLayerEXT *layers, EGLint max_layers, EGLint *num_layers) {
 EGLBoolean (*fn)(EGLDisplay dpy, const EGLAttrib *attrib_list, EGLOutputLayerEXT *layers, EGLint max_layers, EGLint *num_layers)=(EGLBoolean (*)(EGLDisplay dpy, const EGLAttrib *attrib_list, EGLOutputLayerEXT *layers, EGLint max_layers, EGLint *num_layers))atomic_load_explicit(&targets[65],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetOutputLayersEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, attrib_list, layers, max_layers, num_layers);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglGetOutputPortsEXT(EGLDisplay dpy, const EGLAttrib *attrib_list, EGLOutputPortEXT *ports, EGLint max_ports, EGLint *num_ports) {
 EGLBoolean (*fn)(EGLDisplay dpy, const EGLAttrib *attrib_list, EGLOutputPortEXT *ports, EGLint max_ports, EGLint *num_ports)=(EGLBoolean (*)(EGLDisplay dpy, const EGLAttrib *attrib_list, EGLOutputPortEXT *ports, EGLint max_ports, EGLint *num_ports))atomic_load_explicit(&targets[66],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetOutputPortsEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, attrib_list, ports, max_ports, num_ports);
 restore_x18(saved);
 return result;
}
static EGLDisplay a5_eglGetPlatformDisplay(EGLenum platform, void *native_display, const EGLAttrib *attrib_list) {
 EGLDisplay (*fn)(EGLenum platform, void *native_display, const EGLAttrib *attrib_list)=(EGLDisplay (*)(EGLenum platform, void *native_display, const EGLAttrib *attrib_list))atomic_load_explicit(&targets[67],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetPlatformDisplay"); abort(); }
 uintptr_t saved=read_x18();
 EGLDisplay result=fn(platform, native_display, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLDisplay a5_eglGetPlatformDisplayEXT(EGLenum platform, void *native_display, const EGLint *attrib_list) {
 EGLDisplay (*fn)(EGLenum platform, void *native_display, const EGLint *attrib_list)=(EGLDisplay (*)(EGLenum platform, void *native_display, const EGLint *attrib_list))atomic_load_explicit(&targets[68],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetPlatformDisplayEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLDisplay result=fn(platform, native_display, attrib_list);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) __eglMustCastToProperFunctionPointerType eglGetProcAddress(const char *procname) {
 return (__eglMustCastToProperFunctionPointerType)a5_get_proc(procname);
}
static EGLNativeFileDescriptorKHR a5_eglGetStreamFileDescriptorKHR(EGLDisplay dpy, EGLStreamKHR stream) {
 EGLNativeFileDescriptorKHR (*fn)(EGLDisplay dpy, EGLStreamKHR stream)=(EGLNativeFileDescriptorKHR (*)(EGLDisplay dpy, EGLStreamKHR stream))atomic_load_explicit(&targets[70],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetStreamFileDescriptorKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLNativeFileDescriptorKHR result=fn(dpy, stream);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglGetSyncAttrib(EGLDisplay dpy, EGLSync sync, EGLint attribute, EGLAttrib *value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSync sync, EGLint attribute, EGLAttrib *value)=(EGLBoolean (*)(EGLDisplay dpy, EGLSync sync, EGLint attribute, EGLAttrib *value))atomic_load_explicit(&targets[71],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetSyncAttrib"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, sync, attribute, value);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglGetSyncAttribKHR(EGLDisplay dpy, EGLSyncKHR sync, EGLint attribute, EGLint *value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSyncKHR sync, EGLint attribute, EGLint *value)=(EGLBoolean (*)(EGLDisplay dpy, EGLSyncKHR sync, EGLint attribute, EGLint *value))atomic_load_explicit(&targets[72],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetSyncAttribKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, sync, attribute, value);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglGetSyncAttribNV(EGLSyncNV sync, EGLint attribute, EGLint *value) {
 EGLBoolean (*fn)(EGLSyncNV sync, EGLint attribute, EGLint *value)=(EGLBoolean (*)(EGLSyncNV sync, EGLint attribute, EGLint *value))atomic_load_explicit(&targets[73],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetSyncAttribNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(sync, attribute, value);
 restore_x18(saved);
 return result;
}
static EGLuint64NV a5_eglGetSystemTimeFrequencyNV(void) {
 EGLuint64NV (*fn)(void)=(EGLuint64NV (*)(void))atomic_load_explicit(&targets[74],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetSystemTimeFrequencyNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLuint64NV result=fn();
 restore_x18(saved);
 return result;
}
static EGLuint64NV a5_eglGetSystemTimeNV(void) {
 EGLuint64NV (*fn)(void)=(EGLuint64NV (*)(void))atomic_load_explicit(&targets[75],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglGetSystemTimeNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLuint64NV result=fn();
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglInitialize(EGLDisplay dpy, EGLint *major, EGLint *minor) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLint *major, EGLint *minor)=(EGLBoolean (*)(EGLDisplay dpy, EGLint *major, EGLint *minor))atomic_load_explicit(&targets[76],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglInitialize"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, major, minor);
 restore_x18(saved);
 return result;
}
static EGLint a5_eglLabelObjectKHR(EGLDisplay display, EGLenum objectType, EGLObjectKHR object, EGLLabelKHR label) {
 EGLint (*fn)(EGLDisplay display, EGLenum objectType, EGLObjectKHR object, EGLLabelKHR label)=(EGLint (*)(EGLDisplay display, EGLenum objectType, EGLObjectKHR object, EGLLabelKHR label))atomic_load_explicit(&targets[77],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglLabelObjectKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLint result=fn(display, objectType, object, label);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglLockSurfaceKHR(EGLDisplay dpy, EGLSurface surface, const EGLint *attrib_list) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, const EGLint *attrib_list)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, const EGLint *attrib_list))atomic_load_explicit(&targets[78],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglLockSurfaceKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, attrib_list);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglMakeCurrent(EGLDisplay dpy, EGLSurface draw, EGLSurface read, EGLContext ctx) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface draw, EGLSurface read, EGLContext ctx)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface draw, EGLSurface read, EGLContext ctx))atomic_load_explicit(&targets[79],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglMakeCurrent"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, draw, read, ctx);
 restore_x18(saved);
 if(result) {
  EGLint version=2;
  if(ctx!=EGL_NO_CONTEXT) {
   EGLBoolean (*query)(EGLDisplay,EGLContext,EGLint,EGLint*)=(void*)atomic_load_explicit(&targets[85],memory_order_acquire);
   if(query) { query(dpy,ctx,EGL_CONTEXT_CLIENT_VERSION,&version); restore_x18(saved); }
  }
  a5_client_version=version;
 }
 return result;
}
static EGLBoolean a5_eglOutputLayerAttribEXT(EGLDisplay dpy, EGLOutputLayerEXT layer, EGLint attribute, EGLAttrib value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLOutputLayerEXT layer, EGLint attribute, EGLAttrib value)=(EGLBoolean (*)(EGLDisplay dpy, EGLOutputLayerEXT layer, EGLint attribute, EGLAttrib value))atomic_load_explicit(&targets[80],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglOutputLayerAttribEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, layer, attribute, value);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglOutputPortAttribEXT(EGLDisplay dpy, EGLOutputPortEXT port, EGLint attribute, EGLAttrib value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLOutputPortEXT port, EGLint attribute, EGLAttrib value)=(EGLBoolean (*)(EGLDisplay dpy, EGLOutputPortEXT port, EGLint attribute, EGLAttrib value))atomic_load_explicit(&targets[81],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglOutputPortAttribEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, port, attribute, value);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglPostSubBufferNV(EGLDisplay dpy, EGLSurface surface, EGLint x, EGLint y, EGLint width, EGLint height) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLint x, EGLint y, EGLint width, EGLint height)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLint x, EGLint y, EGLint width, EGLint height))atomic_load_explicit(&targets[82],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglPostSubBufferNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, x, y, width, height);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglPresentationTimeANDROID(EGLDisplay dpy, EGLSurface surface, EGLnsecsANDROID time) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLnsecsANDROID time)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLnsecsANDROID time))atomic_load_explicit(&targets[83],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglPresentationTimeANDROID"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, time);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLenum eglQueryAPI(void) {
 EGLenum (*fn)(void)=(EGLenum (*)(void))atomic_load_explicit(&targets[84],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryAPI"); abort(); }
 uintptr_t saved=read_x18();
 EGLenum result=fn();
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglQueryContext(EGLDisplay dpy, EGLContext ctx, EGLint attribute, EGLint *value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLContext ctx, EGLint attribute, EGLint *value)=(EGLBoolean (*)(EGLDisplay dpy, EGLContext ctx, EGLint attribute, EGLint *value))atomic_load_explicit(&targets[85],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryContext"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, ctx, attribute, value);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryDebugKHR(EGLint attribute, EGLAttrib *value) {
 EGLBoolean (*fn)(EGLint attribute, EGLAttrib *value)=(EGLBoolean (*)(EGLint attribute, EGLAttrib *value))atomic_load_explicit(&targets[86],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryDebugKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(attribute, value);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryDeviceAttribEXT(EGLDeviceEXT device, EGLint attribute, EGLAttrib *value) {
 EGLBoolean (*fn)(EGLDeviceEXT device, EGLint attribute, EGLAttrib *value)=(EGLBoolean (*)(EGLDeviceEXT device, EGLint attribute, EGLAttrib *value))atomic_load_explicit(&targets[87],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryDeviceAttribEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(device, attribute, value);
 restore_x18(saved);
 return result;
}
static const char * a5_eglQueryDeviceStringEXT(EGLDeviceEXT device, EGLint name) {
 const char * (*fn)(EGLDeviceEXT device, EGLint name)=(const char * (*)(EGLDeviceEXT device, EGLint name))atomic_load_explicit(&targets[88],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryDeviceStringEXT"); abort(); }
 uintptr_t saved=read_x18();
 const char * result=fn(device, name);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryDevicesEXT(EGLint max_devices, EGLDeviceEXT *devices, EGLint *num_devices) {
 EGLBoolean (*fn)(EGLint max_devices, EGLDeviceEXT *devices, EGLint *num_devices)=(EGLBoolean (*)(EGLint max_devices, EGLDeviceEXT *devices, EGLint *num_devices))atomic_load_explicit(&targets[89],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryDevicesEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(max_devices, devices, num_devices);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryDisplayAttribEXT(EGLDisplay dpy, EGLint attribute, EGLAttrib *value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLint attribute, EGLAttrib *value)=(EGLBoolean (*)(EGLDisplay dpy, EGLint attribute, EGLAttrib *value))atomic_load_explicit(&targets[90],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryDisplayAttribEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, attribute, value);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryDisplayAttribKHR(EGLDisplay dpy, EGLint name, EGLAttrib *value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLint name, EGLAttrib *value)=(EGLBoolean (*)(EGLDisplay dpy, EGLint name, EGLAttrib *value))atomic_load_explicit(&targets[91],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryDisplayAttribKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, name, value);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryDisplayAttribNV(EGLDisplay dpy, EGLint attribute, EGLAttrib *value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLint attribute, EGLAttrib *value)=(EGLBoolean (*)(EGLDisplay dpy, EGLint attribute, EGLAttrib *value))atomic_load_explicit(&targets[92],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryDisplayAttribNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, attribute, value);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryDmaBufFormatsEXT(EGLDisplay dpy, EGLint max_formats, EGLint *formats, EGLint *num_formats) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLint max_formats, EGLint *formats, EGLint *num_formats)=(EGLBoolean (*)(EGLDisplay dpy, EGLint max_formats, EGLint *formats, EGLint *num_formats))atomic_load_explicit(&targets[93],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryDmaBufFormatsEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, max_formats, formats, num_formats);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryDmaBufModifiersEXT(EGLDisplay dpy, EGLint format, EGLint max_modifiers, EGLuint64KHR *modifiers, EGLBoolean *external_only, EGLint *num_modifiers) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLint format, EGLint max_modifiers, EGLuint64KHR *modifiers, EGLBoolean *external_only, EGLint *num_modifiers)=(EGLBoolean (*)(EGLDisplay dpy, EGLint format, EGLint max_modifiers, EGLuint64KHR *modifiers, EGLBoolean *external_only, EGLint *num_modifiers))atomic_load_explicit(&targets[94],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryDmaBufModifiersEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, format, max_modifiers, modifiers, external_only, num_modifiers);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryNativeDisplayNV(EGLDisplay dpy, EGLNativeDisplayType *display_id) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLNativeDisplayType *display_id)=(EGLBoolean (*)(EGLDisplay dpy, EGLNativeDisplayType *display_id))atomic_load_explicit(&targets[95],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryNativeDisplayNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, display_id);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryNativePixmapNV(EGLDisplay dpy, EGLSurface surf, EGLNativePixmapType *pixmap) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surf, EGLNativePixmapType *pixmap)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surf, EGLNativePixmapType *pixmap))atomic_load_explicit(&targets[96],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryNativePixmapNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surf, pixmap);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryNativeWindowNV(EGLDisplay dpy, EGLSurface surf, EGLNativeWindowType *window) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surf, EGLNativeWindowType *window)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surf, EGLNativeWindowType *window))atomic_load_explicit(&targets[97],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryNativeWindowNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surf, window);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryOutputLayerAttribEXT(EGLDisplay dpy, EGLOutputLayerEXT layer, EGLint attribute, EGLAttrib *value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLOutputLayerEXT layer, EGLint attribute, EGLAttrib *value)=(EGLBoolean (*)(EGLDisplay dpy, EGLOutputLayerEXT layer, EGLint attribute, EGLAttrib *value))atomic_load_explicit(&targets[98],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryOutputLayerAttribEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, layer, attribute, value);
 restore_x18(saved);
 return result;
}
static const char * a5_eglQueryOutputLayerStringEXT(EGLDisplay dpy, EGLOutputLayerEXT layer, EGLint name) {
 const char * (*fn)(EGLDisplay dpy, EGLOutputLayerEXT layer, EGLint name)=(const char * (*)(EGLDisplay dpy, EGLOutputLayerEXT layer, EGLint name))atomic_load_explicit(&targets[99],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryOutputLayerStringEXT"); abort(); }
 uintptr_t saved=read_x18();
 const char * result=fn(dpy, layer, name);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryOutputPortAttribEXT(EGLDisplay dpy, EGLOutputPortEXT port, EGLint attribute, EGLAttrib *value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLOutputPortEXT port, EGLint attribute, EGLAttrib *value)=(EGLBoolean (*)(EGLDisplay dpy, EGLOutputPortEXT port, EGLint attribute, EGLAttrib *value))atomic_load_explicit(&targets[100],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryOutputPortAttribEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, port, attribute, value);
 restore_x18(saved);
 return result;
}
static const char * a5_eglQueryOutputPortStringEXT(EGLDisplay dpy, EGLOutputPortEXT port, EGLint name) {
 const char * (*fn)(EGLDisplay dpy, EGLOutputPortEXT port, EGLint name)=(const char * (*)(EGLDisplay dpy, EGLOutputPortEXT port, EGLint name))atomic_load_explicit(&targets[101],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryOutputPortStringEXT"); abort(); }
 uintptr_t saved=read_x18();
 const char * result=fn(dpy, port, name);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryStreamAttribKHR(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLAttrib *value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLAttrib *value)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLAttrib *value))atomic_load_explicit(&targets[102],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryStreamAttribKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream, attribute, value);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryStreamKHR(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLint *value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLint *value)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLint *value))atomic_load_explicit(&targets[103],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryStreamKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream, attribute, value);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryStreamMetadataNV(EGLDisplay dpy, EGLStreamKHR stream, EGLenum name, EGLint n, EGLint offset, EGLint size, void *data) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream, EGLenum name, EGLint n, EGLint offset, EGLint size, void *data)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream, EGLenum name, EGLint n, EGLint offset, EGLint size, void *data))atomic_load_explicit(&targets[104],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryStreamMetadataNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream, name, n, offset, size, data);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryStreamTimeKHR(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLTimeKHR *value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLTimeKHR *value)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLTimeKHR *value))atomic_load_explicit(&targets[105],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryStreamTimeKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream, attribute, value);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQueryStreamu64KHR(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLuint64KHR *value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLuint64KHR *value)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLuint64KHR *value))atomic_load_explicit(&targets[106],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryStreamu64KHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream, attribute, value);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) const char * eglQueryString(EGLDisplay dpy, EGLint name) {
 const char * (*fn)(EGLDisplay dpy, EGLint name)=(const char * (*)(EGLDisplay dpy, EGLint name))atomic_load_explicit(&targets[107],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQueryString"); abort(); }
 uintptr_t saved=read_x18();
 const char * result=fn(dpy, name);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglQuerySurface(EGLDisplay dpy, EGLSurface surface, EGLint attribute, EGLint *value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLint attribute, EGLint *value)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLint attribute, EGLint *value))atomic_load_explicit(&targets[108],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQuerySurface"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, attribute, value);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglQuerySurface64KHR(EGLDisplay dpy, EGLSurface surface, EGLint attribute, EGLAttribKHR *value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLint attribute, EGLAttribKHR *value)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLint attribute, EGLAttribKHR *value))atomic_load_explicit(&targets[109],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQuerySurface64KHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, attribute, value);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglQuerySurfacePointerANGLE(EGLDisplay dpy, EGLSurface surface, EGLint attribute, void **value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLint attribute, void **value)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLint attribute, void **value))atomic_load_explicit(&targets[110],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglQuerySurfacePointerANGLE"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, attribute, value);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglReleaseTexImage(EGLDisplay dpy, EGLSurface surface, EGLint buffer) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLint buffer)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLint buffer))atomic_load_explicit(&targets[111],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglReleaseTexImage"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, buffer);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglReleaseThread(void) {
 EGLBoolean (*fn)(void)=(EGLBoolean (*)(void))atomic_load_explicit(&targets[112],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglReleaseThread"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn();
 restore_x18(saved);
 if(result) a5_client_version=2;
 return result;
}
static EGLBoolean a5_eglResetStreamNV(EGLDisplay dpy, EGLStreamKHR stream) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream))atomic_load_explicit(&targets[113],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglResetStreamNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void eglSetBlobCacheFuncsANDROID(EGLDisplay dpy, EGLSetBlobFuncANDROID set, EGLGetBlobFuncANDROID get) {
 void (*fn)(EGLDisplay dpy, EGLSetBlobFuncANDROID set, EGLGetBlobFuncANDROID get)=(void (*)(EGLDisplay dpy, EGLSetBlobFuncANDROID set, EGLGetBlobFuncANDROID get))atomic_load_explicit(&targets[114],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglSetBlobCacheFuncsANDROID"); abort(); }
 uintptr_t saved=read_x18();
 fn(dpy, set, get);
 restore_x18(saved);
}
__attribute__((visibility("default"))) EGLBoolean eglSetDamageRegionKHR(EGLDisplay dpy, EGLSurface surface, EGLint *rects, EGLint n_rects) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLint *rects, EGLint n_rects)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLint *rects, EGLint n_rects))atomic_load_explicit(&targets[115],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglSetDamageRegionKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, rects, n_rects);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglSetStreamAttribKHR(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLAttrib value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLAttrib value)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLAttrib value))atomic_load_explicit(&targets[116],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglSetStreamAttribKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream, attribute, value);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglSetStreamMetadataNV(EGLDisplay dpy, EGLStreamKHR stream, EGLint n, EGLint offset, EGLint size, const void *data) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream, EGLint n, EGLint offset, EGLint size, const void *data)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream, EGLint n, EGLint offset, EGLint size, const void *data))atomic_load_explicit(&targets[117],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglSetStreamMetadataNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream, n, offset, size, data);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglSignalSyncKHR(EGLDisplay dpy, EGLSyncKHR sync, EGLenum mode) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSyncKHR sync, EGLenum mode)=(EGLBoolean (*)(EGLDisplay dpy, EGLSyncKHR sync, EGLenum mode))atomic_load_explicit(&targets[118],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglSignalSyncKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, sync, mode);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglSignalSyncNV(EGLSyncNV sync, EGLenum mode) {
 EGLBoolean (*fn)(EGLSyncNV sync, EGLenum mode)=(EGLBoolean (*)(EGLSyncNV sync, EGLenum mode))atomic_load_explicit(&targets[119],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglSignalSyncNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(sync, mode);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglStreamAttribKHR(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLint value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLint value)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream, EGLenum attribute, EGLint value))atomic_load_explicit(&targets[120],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglStreamAttribKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream, attribute, value);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglStreamConsumerAcquireAttribKHR(EGLDisplay dpy, EGLStreamKHR stream, const EGLAttrib *attrib_list) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream, const EGLAttrib *attrib_list)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream, const EGLAttrib *attrib_list))atomic_load_explicit(&targets[121],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglStreamConsumerAcquireAttribKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglStreamConsumerAcquireKHR(EGLDisplay dpy, EGLStreamKHR stream) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream))atomic_load_explicit(&targets[122],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglStreamConsumerAcquireKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglStreamConsumerGLTextureExternalAttribsNV(EGLDisplay dpy, EGLStreamKHR stream, const EGLAttrib *attrib_list) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream, const EGLAttrib *attrib_list)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream, const EGLAttrib *attrib_list))atomic_load_explicit(&targets[123],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglStreamConsumerGLTextureExternalAttribsNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglStreamConsumerGLTextureExternalKHR(EGLDisplay dpy, EGLStreamKHR stream) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream))atomic_load_explicit(&targets[124],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglStreamConsumerGLTextureExternalKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglStreamConsumerOutputEXT(EGLDisplay dpy, EGLStreamKHR stream, EGLOutputLayerEXT layer) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream, EGLOutputLayerEXT layer)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream, EGLOutputLayerEXT layer))atomic_load_explicit(&targets[125],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglStreamConsumerOutputEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream, layer);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglStreamConsumerReleaseAttribKHR(EGLDisplay dpy, EGLStreamKHR stream, const EGLAttrib *attrib_list) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream, const EGLAttrib *attrib_list)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream, const EGLAttrib *attrib_list))atomic_load_explicit(&targets[126],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglStreamConsumerReleaseAttribKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream, attrib_list);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglStreamConsumerReleaseKHR(EGLDisplay dpy, EGLStreamKHR stream) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream))atomic_load_explicit(&targets[127],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglStreamConsumerReleaseKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglStreamFlushNV(EGLDisplay dpy, EGLStreamKHR stream) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLStreamKHR stream)=(EGLBoolean (*)(EGLDisplay dpy, EGLStreamKHR stream))atomic_load_explicit(&targets[128],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglStreamFlushNV"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, stream);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglSurfaceAttrib(EGLDisplay dpy, EGLSurface surface, EGLint attribute, EGLint value) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLint attribute, EGLint value)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLint attribute, EGLint value))atomic_load_explicit(&targets[129],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglSurfaceAttrib"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, attribute, value);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface))atomic_load_explicit(&targets[130],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglSwapBuffers"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglSwapBuffersRegion2NOK(EGLDisplay dpy, EGLSurface surface, EGLint numRects, const EGLint *rects) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLint numRects, const EGLint *rects)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLint numRects, const EGLint *rects))atomic_load_explicit(&targets[131],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglSwapBuffersRegion2NOK"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, numRects, rects);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglSwapBuffersRegionNOK(EGLDisplay dpy, EGLSurface surface, EGLint numRects, const EGLint *rects) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLint numRects, const EGLint *rects)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLint numRects, const EGLint *rects))atomic_load_explicit(&targets[132],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglSwapBuffersRegionNOK"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, numRects, rects);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglSwapBuffersWithDamageEXT(EGLDisplay dpy, EGLSurface surface, EGLint *rects, EGLint n_rects) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLint *rects, EGLint n_rects)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLint *rects, EGLint n_rects))atomic_load_explicit(&targets[133],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglSwapBuffersWithDamageEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, rects, n_rects);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglSwapBuffersWithDamageKHR(EGLDisplay dpy, EGLSurface surface, EGLint *rects, EGLint n_rects) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface, EGLint *rects, EGLint n_rects)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface, EGLint *rects, EGLint n_rects))atomic_load_explicit(&targets[134],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglSwapBuffersWithDamageKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface, rects, n_rects);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglSwapInterval(EGLDisplay dpy, EGLint interval) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLint interval)=(EGLBoolean (*)(EGLDisplay dpy, EGLint interval))atomic_load_explicit(&targets[135],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglSwapInterval"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, interval);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglTerminate(EGLDisplay dpy) {
 EGLBoolean (*fn)(EGLDisplay dpy)=(EGLBoolean (*)(EGLDisplay dpy))atomic_load_explicit(&targets[136],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglTerminate"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglUnlockSurfaceKHR(EGLDisplay dpy, EGLSurface surface) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSurface surface)=(EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface))atomic_load_explicit(&targets[137],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglUnlockSurfaceKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, surface);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglUnsignalSyncEXT(EGLDisplay dpy, EGLSync sync, const EGLAttrib *attrib_list) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSync sync, const EGLAttrib *attrib_list)=(EGLBoolean (*)(EGLDisplay dpy, EGLSync sync, const EGLAttrib *attrib_list))atomic_load_explicit(&targets[138],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglUnsignalSyncEXT"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, sync, attrib_list);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglWaitClient(void) {
 EGLBoolean (*fn)(void)=(EGLBoolean (*)(void))atomic_load_explicit(&targets[139],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglWaitClient"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn();
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglWaitGL(void) {
 EGLBoolean (*fn)(void)=(EGLBoolean (*)(void))atomic_load_explicit(&targets[140],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglWaitGL"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn();
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLBoolean eglWaitNative(EGLint engine) {
 EGLBoolean (*fn)(EGLint engine)=(EGLBoolean (*)(EGLint engine))atomic_load_explicit(&targets[141],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglWaitNative"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(engine);
 restore_x18(saved);
 return result;
}
static EGLBoolean a5_eglWaitSync(EGLDisplay dpy, EGLSync sync, EGLint flags) {
 EGLBoolean (*fn)(EGLDisplay dpy, EGLSync sync, EGLint flags)=(EGLBoolean (*)(EGLDisplay dpy, EGLSync sync, EGLint flags))atomic_load_explicit(&targets[142],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglWaitSync"); abort(); }
 uintptr_t saved=read_x18();
 EGLBoolean result=fn(dpy, sync, flags);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) EGLint eglWaitSyncKHR(EGLDisplay dpy, EGLSyncKHR sync, EGLint flags) {
 EGLint (*fn)(EGLDisplay dpy, EGLSyncKHR sync, EGLint flags)=(EGLint (*)(EGLDisplay dpy, EGLSyncKHR sync, EGLint flags))atomic_load_explicit(&targets[143],memory_order_acquire);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: eglWaitSyncKHR"); abort(); }
 uintptr_t saved=read_x18();
 EGLint result=fn(dpy, sync, flags);
 restore_x18(saved);
 return result;
}
static void a5_glAccumxOES(GLenum op, GLfixed value) {
 void (*fn)(GLenum op, GLfixed value)=(void (*)(GLenum op, GLfixed value))a5_gl_target(144);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glAccumxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(op, value);
 restore_x18(saved);
}
static GLboolean a5_glAcquireKeyedMutexWin32EXT(GLuint memory, GLuint64 key, GLuint timeout) {
 GLboolean (*fn)(GLuint memory, GLuint64 key, GLuint timeout)=(GLboolean (*)(GLuint memory, GLuint64 key, GLuint timeout))a5_gl_target(145);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glAcquireKeyedMutexWin32EXT"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(memory, key, timeout);
 restore_x18(saved);
 return result;
}
static void a5_glActiveProgramEXT(GLuint program) {
 void (*fn)(GLuint program)=(void (*)(GLuint program))a5_gl_target(146);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glActiveProgramEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glActiveShaderProgram(GLuint pipeline, GLuint program) {
 void (*fn)(GLuint pipeline, GLuint program)=(void (*)(GLuint pipeline, GLuint program))a5_gl_target(147);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glActiveShaderProgram"); abort(); }
 uintptr_t saved=read_x18();
 fn(pipeline, program);
 restore_x18(saved);
}
static void a5_glActiveShaderProgramEXT(GLuint pipeline, GLuint program) {
 void (*fn)(GLuint pipeline, GLuint program)=(void (*)(GLuint pipeline, GLuint program))a5_gl_target(148);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glActiveShaderProgramEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(pipeline, program);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glActiveTexture(GLenum texture) {
 void (*fn)(GLenum texture)=(void (*)(GLenum texture))a5_gl_target(149);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glActiveTexture"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glAlphaFunc(GLenum func, GLfloat ref) {
 void (*fn)(GLenum func, GLfloat ref)=(void (*)(GLenum func, GLfloat ref))a5_gl_target(150);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glAlphaFunc"); abort(); }
 uintptr_t saved=read_x18();
 fn(func, ref);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glAlphaFuncQCOM(GLenum func, GLclampf ref) {
 void (*fn)(GLenum func, GLclampf ref)=(void (*)(GLenum func, GLclampf ref))a5_gl_target(151);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glAlphaFuncQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(func, ref);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glAlphaFuncx(GLenum func, GLfixed ref) {
 void (*fn)(GLenum func, GLfixed ref)=(void (*)(GLenum func, GLfixed ref))a5_gl_target(152);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glAlphaFuncx"); abort(); }
 uintptr_t saved=read_x18();
 fn(func, ref);
 restore_x18(saved);
}
static void a5_glAlphaFuncxOES(GLenum func, GLfixed ref) {
 void (*fn)(GLenum func, GLfixed ref)=(void (*)(GLenum func, GLfixed ref))a5_gl_target(153);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glAlphaFuncxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(func, ref);
 restore_x18(saved);
}
static void a5_glApplyFramebufferAttachmentCMAAINTEL(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(154);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glApplyFramebufferAttachmentCMAAINTEL"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glAttachShader(GLuint program, GLuint shader) {
 void (*fn)(GLuint program, GLuint shader)=(void (*)(GLuint program, GLuint shader))a5_gl_target(155);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glAttachShader"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, shader);
 restore_x18(saved);
}
static void a5_glBeginConditionalRenderNV(GLuint id, GLenum mode) {
 void (*fn)(GLuint id, GLenum mode)=(void (*)(GLuint id, GLenum mode))a5_gl_target(156);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBeginConditionalRenderNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(id, mode);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBeginPerfMonitorAMD(GLuint monitor) {
 void (*fn)(GLuint monitor)=(void (*)(GLuint monitor))a5_gl_target(157);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBeginPerfMonitorAMD"); abort(); }
 uintptr_t saved=read_x18();
 fn(monitor);
 restore_x18(saved);
}
static void a5_glBeginPerfQueryINTEL(GLuint queryHandle) {
 void (*fn)(GLuint queryHandle)=(void (*)(GLuint queryHandle))a5_gl_target(158);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBeginPerfQueryINTEL"); abort(); }
 uintptr_t saved=read_x18();
 fn(queryHandle);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBeginQuery(GLenum target, GLuint id) {
 void (*fn)(GLenum target, GLuint id)=(void (*)(GLenum target, GLuint id))a5_gl_target(159);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBeginQuery"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, id);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBeginQueryEXT(GLenum target, GLuint id) {
 void (*fn)(GLenum target, GLuint id)=(void (*)(GLenum target, GLuint id))a5_gl_target(160);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBeginQueryEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, id);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBeginTransformFeedback(GLenum primitiveMode) {
 void (*fn)(GLenum primitiveMode)=(void (*)(GLenum primitiveMode))a5_gl_target(161);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBeginTransformFeedback"); abort(); }
 uintptr_t saved=read_x18();
 fn(primitiveMode);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBindAttribLocation(GLuint program, GLuint index, const GLchar *name) {
 void (*fn)(GLuint program, GLuint index, const GLchar *name)=(void (*)(GLuint program, GLuint index, const GLchar *name))a5_gl_target(162);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindAttribLocation"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, index, name);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBindBuffer(GLenum target, GLuint buffer) {
 void (*fn)(GLenum target, GLuint buffer)=(void (*)(GLenum target, GLuint buffer))a5_gl_target(163);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindBuffer"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, buffer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBindBufferBase(GLenum target, GLuint index, GLuint buffer) {
 void (*fn)(GLenum target, GLuint index, GLuint buffer)=(void (*)(GLenum target, GLuint index, GLuint buffer))a5_gl_target(164);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindBufferBase"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, index, buffer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBindBufferRange(GLenum target, GLuint index, GLuint buffer, GLintptr offset, GLsizeiptr size) {
 void (*fn)(GLenum target, GLuint index, GLuint buffer, GLintptr offset, GLsizeiptr size)=(void (*)(GLenum target, GLuint index, GLuint buffer, GLintptr offset, GLsizeiptr size))a5_gl_target(165);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindBufferRange"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, index, buffer, offset, size);
 restore_x18(saved);
}
static void a5_glBindFragDataLocationEXT(GLuint program, GLuint color, const GLchar *name) {
 void (*fn)(GLuint program, GLuint color, const GLchar *name)=(void (*)(GLuint program, GLuint color, const GLchar *name))a5_gl_target(166);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindFragDataLocationEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, color, name);
 restore_x18(saved);
}
static void a5_glBindFragDataLocationIndexedEXT(GLuint program, GLuint colorNumber, GLuint index, const GLchar *name) {
 void (*fn)(GLuint program, GLuint colorNumber, GLuint index, const GLchar *name)=(void (*)(GLuint program, GLuint colorNumber, GLuint index, const GLchar *name))a5_gl_target(167);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindFragDataLocationIndexedEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, colorNumber, index, name);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBindFramebuffer(GLenum target, GLuint framebuffer) {
 void (*fn)(GLenum target, GLuint framebuffer)=(void (*)(GLenum target, GLuint framebuffer))a5_gl_target(168);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindFramebuffer"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, framebuffer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBindFramebufferOES(GLenum target, GLuint framebuffer) {
 void (*fn)(GLenum target, GLuint framebuffer)=(void (*)(GLenum target, GLuint framebuffer))a5_gl_target(169);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindFramebufferOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, framebuffer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBindImageTexture(GLuint unit, GLuint texture, GLint level, GLboolean layered, GLint layer, GLenum access, GLenum format) {
 void (*fn)(GLuint unit, GLuint texture, GLint level, GLboolean layered, GLint layer, GLenum access, GLenum format)=(void (*)(GLuint unit, GLuint texture, GLint level, GLboolean layered, GLint layer, GLenum access, GLenum format))a5_gl_target(170);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindImageTexture"); abort(); }
 uintptr_t saved=read_x18();
 fn(unit, texture, level, layered, layer, access, format);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBindProgramPipeline(GLuint pipeline) {
 void (*fn)(GLuint pipeline)=(void (*)(GLuint pipeline))a5_gl_target(171);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindProgramPipeline"); abort(); }
 uintptr_t saved=read_x18();
 fn(pipeline);
 restore_x18(saved);
}
static void a5_glBindProgramPipelineEXT(GLuint pipeline) {
 void (*fn)(GLuint pipeline)=(void (*)(GLuint pipeline))a5_gl_target(172);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindProgramPipelineEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(pipeline);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBindRenderbuffer(GLenum target, GLuint renderbuffer) {
 void (*fn)(GLenum target, GLuint renderbuffer)=(void (*)(GLenum target, GLuint renderbuffer))a5_gl_target(173);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindRenderbuffer"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, renderbuffer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBindRenderbufferOES(GLenum target, GLuint renderbuffer) {
 void (*fn)(GLenum target, GLuint renderbuffer)=(void (*)(GLenum target, GLuint renderbuffer))a5_gl_target(174);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindRenderbufferOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, renderbuffer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBindSampler(GLuint unit, GLuint sampler) {
 void (*fn)(GLuint unit, GLuint sampler)=(void (*)(GLuint unit, GLuint sampler))a5_gl_target(175);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindSampler"); abort(); }
 uintptr_t saved=read_x18();
 fn(unit, sampler);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBindTexture(GLenum target, GLuint texture) {
 void (*fn)(GLenum target, GLuint texture)=(void (*)(GLenum target, GLuint texture))a5_gl_target(176);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindTexture"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, texture);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBindTransformFeedback(GLenum target, GLuint id) {
 void (*fn)(GLenum target, GLuint id)=(void (*)(GLenum target, GLuint id))a5_gl_target(177);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindTransformFeedback"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, id);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBindVertexArray(GLuint array) {
 void (*fn)(GLuint array)=(void (*)(GLuint array))a5_gl_target(178);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindVertexArray"); abort(); }
 uintptr_t saved=read_x18();
 fn(array);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBindVertexArrayOES(GLuint array) {
 void (*fn)(GLuint array)=(void (*)(GLuint array))a5_gl_target(179);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindVertexArrayOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(array);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBindVertexBuffer(GLuint bindingindex, GLuint buffer, GLintptr offset, GLsizei stride) {
 void (*fn)(GLuint bindingindex, GLuint buffer, GLintptr offset, GLsizei stride)=(void (*)(GLuint bindingindex, GLuint buffer, GLintptr offset, GLsizei stride))a5_gl_target(180);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBindVertexBuffer"); abort(); }
 uintptr_t saved=read_x18();
 fn(bindingindex, buffer, offset, stride);
 restore_x18(saved);
}
static void a5_glBitmapxOES(GLsizei width, GLsizei height, GLfixed xorig, GLfixed yorig, GLfixed xmove, GLfixed ymove, const GLubyte *bitmap) {
 void (*fn)(GLsizei width, GLsizei height, GLfixed xorig, GLfixed yorig, GLfixed xmove, GLfixed ymove, const GLubyte *bitmap)=(void (*)(GLsizei width, GLsizei height, GLfixed xorig, GLfixed yorig, GLfixed xmove, GLfixed ymove, const GLubyte *bitmap))a5_gl_target(181);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBitmapxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(width, height, xorig, yorig, xmove, ymove, bitmap);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendBarrier(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(182);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendBarrier"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendBarrierKHR(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(183);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendBarrierKHR"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
static void a5_glBlendBarrierNV(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(184);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendBarrierNV"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha) {
 void (*fn)(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)=(void (*)(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha))a5_gl_target(185);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendColor"); abort(); }
 uintptr_t saved=read_x18();
 fn(red, green, blue, alpha);
 restore_x18(saved);
}
static void a5_glBlendColorxOES(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha) {
 void (*fn)(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha)=(void (*)(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha))a5_gl_target(186);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendColorxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(red, green, blue, alpha);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendEquation(GLenum mode) {
 void (*fn)(GLenum mode)=(void (*)(GLenum mode))a5_gl_target(187);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendEquation"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode);
 restore_x18(saved);
}
static void a5_glBlendEquationEXT(GLenum mode) {
 void (*fn)(GLenum mode)=(void (*)(GLenum mode))a5_gl_target(188);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendEquationEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendEquationOES(GLenum mode) {
 void (*fn)(GLenum mode)=(void (*)(GLenum mode))a5_gl_target(189);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendEquationOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendEquationSeparate(GLenum modeRGB, GLenum modeAlpha) {
 void (*fn)(GLenum modeRGB, GLenum modeAlpha)=(void (*)(GLenum modeRGB, GLenum modeAlpha))a5_gl_target(190);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendEquationSeparate"); abort(); }
 uintptr_t saved=read_x18();
 fn(modeRGB, modeAlpha);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendEquationSeparateOES(GLenum modeRGB, GLenum modeAlpha) {
 void (*fn)(GLenum modeRGB, GLenum modeAlpha)=(void (*)(GLenum modeRGB, GLenum modeAlpha))a5_gl_target(191);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendEquationSeparateOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(modeRGB, modeAlpha);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendEquationSeparatei(GLuint buf, GLenum modeRGB, GLenum modeAlpha) {
 void (*fn)(GLuint buf, GLenum modeRGB, GLenum modeAlpha)=(void (*)(GLuint buf, GLenum modeRGB, GLenum modeAlpha))a5_gl_target(192);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendEquationSeparatei"); abort(); }
 uintptr_t saved=read_x18();
 fn(buf, modeRGB, modeAlpha);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendEquationSeparateiEXT(GLuint buf, GLenum modeRGB, GLenum modeAlpha) {
 void (*fn)(GLuint buf, GLenum modeRGB, GLenum modeAlpha)=(void (*)(GLuint buf, GLenum modeRGB, GLenum modeAlpha))a5_gl_target(193);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendEquationSeparateiEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(buf, modeRGB, modeAlpha);
 restore_x18(saved);
}
static void a5_glBlendEquationSeparateiOES(GLuint buf, GLenum modeRGB, GLenum modeAlpha) {
 void (*fn)(GLuint buf, GLenum modeRGB, GLenum modeAlpha)=(void (*)(GLuint buf, GLenum modeRGB, GLenum modeAlpha))a5_gl_target(194);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendEquationSeparateiOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(buf, modeRGB, modeAlpha);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendEquationi(GLuint buf, GLenum mode) {
 void (*fn)(GLuint buf, GLenum mode)=(void (*)(GLuint buf, GLenum mode))a5_gl_target(195);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendEquationi"); abort(); }
 uintptr_t saved=read_x18();
 fn(buf, mode);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendEquationiEXT(GLuint buf, GLenum mode) {
 void (*fn)(GLuint buf, GLenum mode)=(void (*)(GLuint buf, GLenum mode))a5_gl_target(196);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendEquationiEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(buf, mode);
 restore_x18(saved);
}
static void a5_glBlendEquationiOES(GLuint buf, GLenum mode) {
 void (*fn)(GLuint buf, GLenum mode)=(void (*)(GLuint buf, GLenum mode))a5_gl_target(197);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendEquationiOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(buf, mode);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendFunc(GLenum sfactor, GLenum dfactor) {
 void (*fn)(GLenum sfactor, GLenum dfactor)=(void (*)(GLenum sfactor, GLenum dfactor))a5_gl_target(198);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendFunc"); abort(); }
 uintptr_t saved=read_x18();
 fn(sfactor, dfactor);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendFuncSeparate(GLenum sfactorRGB, GLenum dfactorRGB, GLenum sfactorAlpha, GLenum dfactorAlpha) {
 void (*fn)(GLenum sfactorRGB, GLenum dfactorRGB, GLenum sfactorAlpha, GLenum dfactorAlpha)=(void (*)(GLenum sfactorRGB, GLenum dfactorRGB, GLenum sfactorAlpha, GLenum dfactorAlpha))a5_gl_target(199);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendFuncSeparate"); abort(); }
 uintptr_t saved=read_x18();
 fn(sfactorRGB, dfactorRGB, sfactorAlpha, dfactorAlpha);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendFuncSeparateOES(GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha) {
 void (*fn)(GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha)=(void (*)(GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha))a5_gl_target(200);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendFuncSeparateOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(srcRGB, dstRGB, srcAlpha, dstAlpha);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendFuncSeparatei(GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha) {
 void (*fn)(GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha)=(void (*)(GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha))a5_gl_target(201);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendFuncSeparatei"); abort(); }
 uintptr_t saved=read_x18();
 fn(buf, srcRGB, dstRGB, srcAlpha, dstAlpha);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendFuncSeparateiEXT(GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha) {
 void (*fn)(GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha)=(void (*)(GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha))a5_gl_target(202);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendFuncSeparateiEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(buf, srcRGB, dstRGB, srcAlpha, dstAlpha);
 restore_x18(saved);
}
static void a5_glBlendFuncSeparateiOES(GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha) {
 void (*fn)(GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha)=(void (*)(GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha))a5_gl_target(203);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendFuncSeparateiOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(buf, srcRGB, dstRGB, srcAlpha, dstAlpha);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendFunci(GLuint buf, GLenum src, GLenum dst) {
 void (*fn)(GLuint buf, GLenum src, GLenum dst)=(void (*)(GLuint buf, GLenum src, GLenum dst))a5_gl_target(204);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendFunci"); abort(); }
 uintptr_t saved=read_x18();
 fn(buf, src, dst);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlendFunciEXT(GLuint buf, GLenum src, GLenum dst) {
 void (*fn)(GLuint buf, GLenum src, GLenum dst)=(void (*)(GLuint buf, GLenum src, GLenum dst))a5_gl_target(205);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendFunciEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(buf, src, dst);
 restore_x18(saved);
}
static void a5_glBlendFunciOES(GLuint buf, GLenum src, GLenum dst) {
 void (*fn)(GLuint buf, GLenum src, GLenum dst)=(void (*)(GLuint buf, GLenum src, GLenum dst))a5_gl_target(206);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendFunciOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(buf, src, dst);
 restore_x18(saved);
}
static void a5_glBlendParameteriNV(GLenum pname, GLint value) {
 void (*fn)(GLenum pname, GLint value)=(void (*)(GLenum pname, GLint value))a5_gl_target(207);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlendParameteriNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBlitFramebuffer(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter) {
 void (*fn)(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter)=(void (*)(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter))a5_gl_target(208);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlitFramebuffer"); abort(); }
 uintptr_t saved=read_x18();
 fn(srcX0, srcY0, srcX1, srcY1, dstX0, dstY0, dstX1, dstY1, mask, filter);
 restore_x18(saved);
}
static void a5_glBlitFramebufferANGLE(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter) {
 void (*fn)(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter)=(void (*)(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter))a5_gl_target(209);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlitFramebufferANGLE"); abort(); }
 uintptr_t saved=read_x18();
 fn(srcX0, srcY0, srcX1, srcY1, dstX0, dstY0, dstX1, dstY1, mask, filter);
 restore_x18(saved);
}
static void a5_glBlitFramebufferNV(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter) {
 void (*fn)(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter)=(void (*)(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter))a5_gl_target(210);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBlitFramebufferNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(srcX0, srcY0, srcX1, srcY1, dstX0, dstY0, dstX1, dstY1, mask, filter);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBufferData(GLenum target, GLsizeiptr size, const void *data, GLenum usage) {
 void (*fn)(GLenum target, GLsizeiptr size, const void *data, GLenum usage)=(void (*)(GLenum target, GLsizeiptr size, const void *data, GLenum usage))a5_gl_target(211);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBufferData"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, size, data, usage);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBufferStorageEXT(GLenum target, GLsizeiptr size, const void *data, GLbitfield flags) {
 void (*fn)(GLenum target, GLsizeiptr size, const void *data, GLbitfield flags)=(void (*)(GLenum target, GLsizeiptr size, const void *data, GLbitfield flags))a5_gl_target(212);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBufferStorageEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, size, data, flags);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBufferStorageExternalEXT(GLenum target, GLintptr offset, GLsizeiptr size, GLeglClientBufferEXT clientBuffer, GLbitfield flags) {
 void (*fn)(GLenum target, GLintptr offset, GLsizeiptr size, GLeglClientBufferEXT clientBuffer, GLbitfield flags)=(void (*)(GLenum target, GLintptr offset, GLsizeiptr size, GLeglClientBufferEXT clientBuffer, GLbitfield flags))a5_gl_target(213);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBufferStorageExternalEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, offset, size, clientBuffer, flags);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBufferStorageMemEXT(GLenum target, GLsizeiptr size, GLuint memory, GLuint64 offset) {
 void (*fn)(GLenum target, GLsizeiptr size, GLuint memory, GLuint64 offset)=(void (*)(GLenum target, GLsizeiptr size, GLuint memory, GLuint64 offset))a5_gl_target(214);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBufferStorageMemEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, size, memory, offset);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, const void *data) {
 void (*fn)(GLenum target, GLintptr offset, GLsizeiptr size, const void *data)=(void (*)(GLenum target, GLintptr offset, GLsizeiptr size, const void *data))a5_gl_target(215);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glBufferSubData"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, offset, size, data);
 restore_x18(saved);
}
__attribute__((visibility("default"))) GLenum glCheckFramebufferStatus(GLenum target) {
 GLenum (*fn)(GLenum target)=(GLenum (*)(GLenum target))a5_gl_target(216);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCheckFramebufferStatus"); abort(); }
 uintptr_t saved=read_x18();
 GLenum result=fn(target);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLenum glCheckFramebufferStatusOES(GLenum target) {
 GLenum (*fn)(GLenum target)=(GLenum (*)(GLenum target))a5_gl_target(217);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCheckFramebufferStatusOES"); abort(); }
 uintptr_t saved=read_x18();
 GLenum result=fn(target);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glClear(GLbitfield mask) {
 void (*fn)(GLbitfield mask)=(void (*)(GLbitfield mask))a5_gl_target(218);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClear"); abort(); }
 uintptr_t saved=read_x18();
 fn(mask);
 restore_x18(saved);
}
static void a5_glClearAccumxOES(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha) {
 void (*fn)(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha)=(void (*)(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha))a5_gl_target(219);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClearAccumxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(red, green, blue, alpha);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glClearBufferfi(GLenum buffer, GLint drawbuffer, GLfloat depth, GLint stencil) {
 void (*fn)(GLenum buffer, GLint drawbuffer, GLfloat depth, GLint stencil)=(void (*)(GLenum buffer, GLint drawbuffer, GLfloat depth, GLint stencil))a5_gl_target(220);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClearBufferfi"); abort(); }
 uintptr_t saved=read_x18();
 fn(buffer, drawbuffer, depth, stencil);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glClearBufferfv(GLenum buffer, GLint drawbuffer, const GLfloat *value) {
 void (*fn)(GLenum buffer, GLint drawbuffer, const GLfloat *value)=(void (*)(GLenum buffer, GLint drawbuffer, const GLfloat *value))a5_gl_target(221);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClearBufferfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(buffer, drawbuffer, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glClearBufferiv(GLenum buffer, GLint drawbuffer, const GLint *value) {
 void (*fn)(GLenum buffer, GLint drawbuffer, const GLint *value)=(void (*)(GLenum buffer, GLint drawbuffer, const GLint *value))a5_gl_target(222);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClearBufferiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(buffer, drawbuffer, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glClearBufferuiv(GLenum buffer, GLint drawbuffer, const GLuint *value) {
 void (*fn)(GLenum buffer, GLint drawbuffer, const GLuint *value)=(void (*)(GLenum buffer, GLint drawbuffer, const GLuint *value))a5_gl_target(223);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClearBufferuiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(buffer, drawbuffer, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glClearColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha) {
 void (*fn)(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)=(void (*)(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha))a5_gl_target(224);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClearColor"); abort(); }
 uintptr_t saved=read_x18();
 fn(red, green, blue, alpha);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glClearColorx(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha) {
 void (*fn)(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha)=(void (*)(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha))a5_gl_target(225);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClearColorx"); abort(); }
 uintptr_t saved=read_x18();
 fn(red, green, blue, alpha);
 restore_x18(saved);
}
static void a5_glClearColorxOES(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha) {
 void (*fn)(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha)=(void (*)(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha))a5_gl_target(226);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClearColorxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(red, green, blue, alpha);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glClearDepthf(GLfloat d) {
 void (*fn)(GLfloat d)=(void (*)(GLfloat d))a5_gl_target(227);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClearDepthf"); abort(); }
 uintptr_t saved=read_x18();
 fn(d);
 restore_x18(saved);
}
static void a5_glClearDepthfOES(GLclampf depth) {
 void (*fn)(GLclampf depth)=(void (*)(GLclampf depth))a5_gl_target(228);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClearDepthfOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(depth);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glClearDepthx(GLfixed depth) {
 void (*fn)(GLfixed depth)=(void (*)(GLfixed depth))a5_gl_target(229);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClearDepthx"); abort(); }
 uintptr_t saved=read_x18();
 fn(depth);
 restore_x18(saved);
}
static void a5_glClearDepthxOES(GLfixed depth) {
 void (*fn)(GLfixed depth)=(void (*)(GLfixed depth))a5_gl_target(230);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClearDepthxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(depth);
 restore_x18(saved);
}
static void a5_glClearPixelLocalStorageuiEXT(GLsizei offset, GLsizei n, const GLuint *values) {
 void (*fn)(GLsizei offset, GLsizei n, const GLuint *values)=(void (*)(GLsizei offset, GLsizei n, const GLuint *values))a5_gl_target(231);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClearPixelLocalStorageuiEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(offset, n, values);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glClearStencil(GLint s) {
 void (*fn)(GLint s)=(void (*)(GLint s))a5_gl_target(232);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClearStencil"); abort(); }
 uintptr_t saved=read_x18();
 fn(s);
 restore_x18(saved);
}
static void a5_glClearTexImageEXT(GLuint texture, GLint level, GLenum format, GLenum type, const void *data) {
 void (*fn)(GLuint texture, GLint level, GLenum format, GLenum type, const void *data)=(void (*)(GLuint texture, GLint level, GLenum format, GLenum type, const void *data))a5_gl_target(233);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClearTexImageEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, level, format, type, data);
 restore_x18(saved);
}
static void a5_glClearTexSubImageEXT(GLuint texture, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const void *data) {
 void (*fn)(GLuint texture, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const void *data)=(void (*)(GLuint texture, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const void *data))a5_gl_target(234);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClearTexSubImageEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, level, xoffset, yoffset, zoffset, width, height, depth, format, type, data);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glClientActiveTexture(GLenum texture) {
 void (*fn)(GLenum texture)=(void (*)(GLenum texture))a5_gl_target(235);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClientActiveTexture"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture);
 restore_x18(saved);
}
__attribute__((visibility("default"))) GLenum glClientWaitSync(GLsync sync, GLbitfield flags, GLuint64 timeout) {
 GLenum (*fn)(GLsync sync, GLbitfield flags, GLuint64 timeout)=(GLenum (*)(GLsync sync, GLbitfield flags, GLuint64 timeout))a5_gl_target(236);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClientWaitSync"); abort(); }
 uintptr_t saved=read_x18();
 GLenum result=fn(sync, flags, timeout);
 restore_x18(saved);
 return result;
}
static GLenum a5_glClientWaitSyncAPPLE(GLsync sync, GLbitfield flags, GLuint64 timeout) {
 GLenum (*fn)(GLsync sync, GLbitfield flags, GLuint64 timeout)=(GLenum (*)(GLsync sync, GLbitfield flags, GLuint64 timeout))a5_gl_target(237);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClientWaitSyncAPPLE"); abort(); }
 uintptr_t saved=read_x18();
 GLenum result=fn(sync, flags, timeout);
 restore_x18(saved);
 return result;
}
static void a5_glClipControlEXT(GLenum origin, GLenum depth) {
 void (*fn)(GLenum origin, GLenum depth)=(void (*)(GLenum origin, GLenum depth))a5_gl_target(238);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClipControlEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(origin, depth);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glClipPlanef(GLenum p, const GLfloat *eqn) {
 void (*fn)(GLenum p, const GLfloat *eqn)=(void (*)(GLenum p, const GLfloat *eqn))a5_gl_target(239);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClipPlanef"); abort(); }
 uintptr_t saved=read_x18();
 fn(p, eqn);
 restore_x18(saved);
}
static void a5_glClipPlanefIMG(GLenum p, const GLfloat *eqn) {
 void (*fn)(GLenum p, const GLfloat *eqn)=(void (*)(GLenum p, const GLfloat *eqn))a5_gl_target(240);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClipPlanefIMG"); abort(); }
 uintptr_t saved=read_x18();
 fn(p, eqn);
 restore_x18(saved);
}
static void a5_glClipPlanefOES(GLenum plane, const GLfloat *equation) {
 void (*fn)(GLenum plane, const GLfloat *equation)=(void (*)(GLenum plane, const GLfloat *equation))a5_gl_target(241);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClipPlanefOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(plane, equation);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glClipPlanex(GLenum plane, const GLfixed *equation) {
 void (*fn)(GLenum plane, const GLfixed *equation)=(void (*)(GLenum plane, const GLfixed *equation))a5_gl_target(242);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClipPlanex"); abort(); }
 uintptr_t saved=read_x18();
 fn(plane, equation);
 restore_x18(saved);
}
static void a5_glClipPlanexIMG(GLenum p, const GLfixed *eqn) {
 void (*fn)(GLenum p, const GLfixed *eqn)=(void (*)(GLenum p, const GLfixed *eqn))a5_gl_target(243);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClipPlanexIMG"); abort(); }
 uintptr_t saved=read_x18();
 fn(p, eqn);
 restore_x18(saved);
}
static void a5_glClipPlanexOES(GLenum plane, const GLfixed *equation) {
 void (*fn)(GLenum plane, const GLfixed *equation)=(void (*)(GLenum plane, const GLfixed *equation))a5_gl_target(244);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glClipPlanexOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(plane, equation);
 restore_x18(saved);
}
static void a5_glColor3xOES(GLfixed red, GLfixed green, GLfixed blue) {
 void (*fn)(GLfixed red, GLfixed green, GLfixed blue)=(void (*)(GLfixed red, GLfixed green, GLfixed blue))a5_gl_target(245);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glColor3xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(red, green, blue);
 restore_x18(saved);
}
static void a5_glColor3xvOES(const GLfixed *components) {
 void (*fn)(const GLfixed *components)=(void (*)(const GLfixed *components))a5_gl_target(246);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glColor3xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(components);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glColor4f(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha) {
 void (*fn)(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)=(void (*)(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha))a5_gl_target(247);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glColor4f"); abort(); }
 uintptr_t saved=read_x18();
 fn(red, green, blue, alpha);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glColor4ub(GLubyte red, GLubyte green, GLubyte blue, GLubyte alpha) {
 void (*fn)(GLubyte red, GLubyte green, GLubyte blue, GLubyte alpha)=(void (*)(GLubyte red, GLubyte green, GLubyte blue, GLubyte alpha))a5_gl_target(248);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glColor4ub"); abort(); }
 uintptr_t saved=read_x18();
 fn(red, green, blue, alpha);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glColor4x(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha) {
 void (*fn)(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha)=(void (*)(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha))a5_gl_target(249);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glColor4x"); abort(); }
 uintptr_t saved=read_x18();
 fn(red, green, blue, alpha);
 restore_x18(saved);
}
static void a5_glColor4xOES(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha) {
 void (*fn)(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha)=(void (*)(GLfixed red, GLfixed green, GLfixed blue, GLfixed alpha))a5_gl_target(250);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glColor4xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(red, green, blue, alpha);
 restore_x18(saved);
}
static void a5_glColor4xvOES(const GLfixed *components) {
 void (*fn)(const GLfixed *components)=(void (*)(const GLfixed *components))a5_gl_target(251);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glColor4xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(components);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glColorMask(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha) {
 void (*fn)(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha)=(void (*)(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha))a5_gl_target(252);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glColorMask"); abort(); }
 uintptr_t saved=read_x18();
 fn(red, green, blue, alpha);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glColorMaski(GLuint index, GLboolean r, GLboolean g, GLboolean b, GLboolean a) {
 void (*fn)(GLuint index, GLboolean r, GLboolean g, GLboolean b, GLboolean a)=(void (*)(GLuint index, GLboolean r, GLboolean g, GLboolean b, GLboolean a))a5_gl_target(253);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glColorMaski"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, r, g, b, a);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glColorMaskiEXT(GLuint index, GLboolean r, GLboolean g, GLboolean b, GLboolean a) {
 void (*fn)(GLuint index, GLboolean r, GLboolean g, GLboolean b, GLboolean a)=(void (*)(GLuint index, GLboolean r, GLboolean g, GLboolean b, GLboolean a))a5_gl_target(254);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glColorMaskiEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, r, g, b, a);
 restore_x18(saved);
}
static void a5_glColorMaskiOES(GLuint index, GLboolean r, GLboolean g, GLboolean b, GLboolean a) {
 void (*fn)(GLuint index, GLboolean r, GLboolean g, GLboolean b, GLboolean a)=(void (*)(GLuint index, GLboolean r, GLboolean g, GLboolean b, GLboolean a))a5_gl_target(255);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glColorMaskiOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, r, g, b, a);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glColorPointer(GLint size, GLenum type, GLsizei stride, const void *pointer) {
 void (*fn)(GLint size, GLenum type, GLsizei stride, const void *pointer)=(void (*)(GLint size, GLenum type, GLsizei stride, const void *pointer))a5_gl_target(256);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glColorPointer"); abort(); }
 uintptr_t saved=read_x18();
 fn(size, type, stride, pointer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glCompileShader(GLuint shader) {
 void (*fn)(GLuint shader)=(void (*)(GLuint shader))a5_gl_target(257);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCompileShader"); abort(); }
 uintptr_t saved=read_x18();
 fn(shader);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glCompressedTexImage2D(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const void *data) {
 void (*fn)(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const void *data)=(void (*)(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const void *data))a5_gl_target(258);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCompressedTexImage2D"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, internalformat, width, height, border, imageSize, data);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glCompressedTexImage3D(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLsizei imageSize, const void *data) {
 void (*fn)(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLsizei imageSize, const void *data)=(void (*)(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLsizei imageSize, const void *data))a5_gl_target(259);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCompressedTexImage3D"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, internalformat, width, height, depth, border, imageSize, data);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glCompressedTexImage3DOES(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLsizei imageSize, const void *data) {
 void (*fn)(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLsizei imageSize, const void *data)=(void (*)(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLsizei imageSize, const void *data))a5_gl_target(260);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCompressedTexImage3DOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, internalformat, width, height, depth, border, imageSize, data);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glCompressedTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const void *data) {
 void (*fn)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const void *data)=(void (*)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const void *data))a5_gl_target(261);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCompressedTexSubImage2D"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, xoffset, yoffset, width, height, format, imageSize, data);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glCompressedTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLsizei imageSize, const void *data) {
 void (*fn)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLsizei imageSize, const void *data)=(void (*)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLsizei imageSize, const void *data))a5_gl_target(262);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCompressedTexSubImage3D"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, xoffset, yoffset, zoffset, width, height, depth, format, imageSize, data);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glCompressedTexSubImage3DOES(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLsizei imageSize, const void *data) {
 void (*fn)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLsizei imageSize, const void *data)=(void (*)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLsizei imageSize, const void *data))a5_gl_target(263);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCompressedTexSubImage3DOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, xoffset, yoffset, zoffset, width, height, depth, format, imageSize, data);
 restore_x18(saved);
}
static void a5_glConservativeRasterParameteriNV(GLenum pname, GLint param) {
 void (*fn)(GLenum pname, GLint param)=(void (*)(GLenum pname, GLint param))a5_gl_target(264);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glConservativeRasterParameteriNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, param);
 restore_x18(saved);
}
static void a5_glConvolutionParameterxOES(GLenum target, GLenum pname, GLfixed param) {
 void (*fn)(GLenum target, GLenum pname, GLfixed param)=(void (*)(GLenum target, GLenum pname, GLfixed param))a5_gl_target(265);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glConvolutionParameterxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, param);
 restore_x18(saved);
}
static void a5_glConvolutionParameterxvOES(GLenum target, GLenum pname, const GLfixed *params) {
 void (*fn)(GLenum target, GLenum pname, const GLfixed *params)=(void (*)(GLenum target, GLenum pname, const GLfixed *params))a5_gl_target(266);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glConvolutionParameterxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glCopyBufferSubData(GLenum readTarget, GLenum writeTarget, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr size) {
 void (*fn)(GLenum readTarget, GLenum writeTarget, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr size)=(void (*)(GLenum readTarget, GLenum writeTarget, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr size))a5_gl_target(267);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCopyBufferSubData"); abort(); }
 uintptr_t saved=read_x18();
 fn(readTarget, writeTarget, readOffset, writeOffset, size);
 restore_x18(saved);
}
static void a5_glCopyBufferSubDataNV(GLenum readTarget, GLenum writeTarget, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr size) {
 void (*fn)(GLenum readTarget, GLenum writeTarget, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr size)=(void (*)(GLenum readTarget, GLenum writeTarget, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr size))a5_gl_target(268);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCopyBufferSubDataNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(readTarget, writeTarget, readOffset, writeOffset, size);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glCopyImageSubData(GLuint srcName, GLenum srcTarget, GLint srcLevel, GLint srcX, GLint srcY, GLint srcZ, GLuint dstName, GLenum dstTarget, GLint dstLevel, GLint dstX, GLint dstY, GLint dstZ, GLsizei srcWidth, GLsizei srcHeight, GLsizei srcDepth) {
 void (*fn)(GLuint srcName, GLenum srcTarget, GLint srcLevel, GLint srcX, GLint srcY, GLint srcZ, GLuint dstName, GLenum dstTarget, GLint dstLevel, GLint dstX, GLint dstY, GLint dstZ, GLsizei srcWidth, GLsizei srcHeight, GLsizei srcDepth)=(void (*)(GLuint srcName, GLenum srcTarget, GLint srcLevel, GLint srcX, GLint srcY, GLint srcZ, GLuint dstName, GLenum dstTarget, GLint dstLevel, GLint dstX, GLint dstY, GLint dstZ, GLsizei srcWidth, GLsizei srcHeight, GLsizei srcDepth))a5_gl_target(269);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCopyImageSubData"); abort(); }
 uintptr_t saved=read_x18();
 fn(srcName, srcTarget, srcLevel, srcX, srcY, srcZ, dstName, dstTarget, dstLevel, dstX, dstY, dstZ, srcWidth, srcHeight, srcDepth);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glCopyImageSubDataEXT(GLuint srcName, GLenum srcTarget, GLint srcLevel, GLint srcX, GLint srcY, GLint srcZ, GLuint dstName, GLenum dstTarget, GLint dstLevel, GLint dstX, GLint dstY, GLint dstZ, GLsizei srcWidth, GLsizei srcHeight, GLsizei srcDepth) {
 void (*fn)(GLuint srcName, GLenum srcTarget, GLint srcLevel, GLint srcX, GLint srcY, GLint srcZ, GLuint dstName, GLenum dstTarget, GLint dstLevel, GLint dstX, GLint dstY, GLint dstZ, GLsizei srcWidth, GLsizei srcHeight, GLsizei srcDepth)=(void (*)(GLuint srcName, GLenum srcTarget, GLint srcLevel, GLint srcX, GLint srcY, GLint srcZ, GLuint dstName, GLenum dstTarget, GLint dstLevel, GLint dstX, GLint dstY, GLint dstZ, GLsizei srcWidth, GLsizei srcHeight, GLsizei srcDepth))a5_gl_target(270);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCopyImageSubDataEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(srcName, srcTarget, srcLevel, srcX, srcY, srcZ, dstName, dstTarget, dstLevel, dstX, dstY, dstZ, srcWidth, srcHeight, srcDepth);
 restore_x18(saved);
}
static void a5_glCopyImageSubDataOES(GLuint srcName, GLenum srcTarget, GLint srcLevel, GLint srcX, GLint srcY, GLint srcZ, GLuint dstName, GLenum dstTarget, GLint dstLevel, GLint dstX, GLint dstY, GLint dstZ, GLsizei srcWidth, GLsizei srcHeight, GLsizei srcDepth) {
 void (*fn)(GLuint srcName, GLenum srcTarget, GLint srcLevel, GLint srcX, GLint srcY, GLint srcZ, GLuint dstName, GLenum dstTarget, GLint dstLevel, GLint dstX, GLint dstY, GLint dstZ, GLsizei srcWidth, GLsizei srcHeight, GLsizei srcDepth)=(void (*)(GLuint srcName, GLenum srcTarget, GLint srcLevel, GLint srcX, GLint srcY, GLint srcZ, GLuint dstName, GLenum dstTarget, GLint dstLevel, GLint dstX, GLint dstY, GLint dstZ, GLsizei srcWidth, GLsizei srcHeight, GLsizei srcDepth))a5_gl_target(271);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCopyImageSubDataOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(srcName, srcTarget, srcLevel, srcX, srcY, srcZ, dstName, dstTarget, dstLevel, dstX, dstY, dstZ, srcWidth, srcHeight, srcDepth);
 restore_x18(saved);
}
static void a5_glCopyPathNV(GLuint resultPath, GLuint srcPath) {
 void (*fn)(GLuint resultPath, GLuint srcPath)=(void (*)(GLuint resultPath, GLuint srcPath))a5_gl_target(272);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCopyPathNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(resultPath, srcPath);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glCopyTexImage2D(GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width, GLsizei height, GLint border) {
 void (*fn)(GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width, GLsizei height, GLint border)=(void (*)(GLenum target, GLint level, GLenum internalformat, GLint x, GLint y, GLsizei width, GLsizei height, GLint border))a5_gl_target(273);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCopyTexImage2D"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, internalformat, x, y, width, height, border);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glCopyTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint x, GLint y, GLsizei width, GLsizei height) {
 void (*fn)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint x, GLint y, GLsizei width, GLsizei height)=(void (*)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint x, GLint y, GLsizei width, GLsizei height))a5_gl_target(274);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCopyTexSubImage2D"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, xoffset, yoffset, x, y, width, height);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glCopyTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLint x, GLint y, GLsizei width, GLsizei height) {
 void (*fn)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLint x, GLint y, GLsizei width, GLsizei height)=(void (*)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLint x, GLint y, GLsizei width, GLsizei height))a5_gl_target(275);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCopyTexSubImage3D"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, xoffset, yoffset, zoffset, x, y, width, height);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glCopyTexSubImage3DOES(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLint x, GLint y, GLsizei width, GLsizei height) {
 void (*fn)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLint x, GLint y, GLsizei width, GLsizei height)=(void (*)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLint x, GLint y, GLsizei width, GLsizei height))a5_gl_target(276);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCopyTexSubImage3DOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, xoffset, yoffset, zoffset, x, y, width, height);
 restore_x18(saved);
}
static void a5_glCopyTextureLevelsAPPLE(GLuint destinationTexture, GLuint sourceTexture, GLint sourceBaseLevel, GLsizei sourceLevelCount) {
 void (*fn)(GLuint destinationTexture, GLuint sourceTexture, GLint sourceBaseLevel, GLsizei sourceLevelCount)=(void (*)(GLuint destinationTexture, GLuint sourceTexture, GLint sourceBaseLevel, GLsizei sourceLevelCount))a5_gl_target(277);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCopyTextureLevelsAPPLE"); abort(); }
 uintptr_t saved=read_x18();
 fn(destinationTexture, sourceTexture, sourceBaseLevel, sourceLevelCount);
 restore_x18(saved);
}
static void a5_glCoverFillPathInstancedNV(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLenum coverMode, GLenum transformType, const GLfloat *transformValues) {
 void (*fn)(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLenum coverMode, GLenum transformType, const GLfloat *transformValues)=(void (*)(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLenum coverMode, GLenum transformType, const GLfloat *transformValues))a5_gl_target(278);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCoverFillPathInstancedNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(numPaths, pathNameType, paths, pathBase, coverMode, transformType, transformValues);
 restore_x18(saved);
}
static void a5_glCoverFillPathNV(GLuint path, GLenum coverMode) {
 void (*fn)(GLuint path, GLenum coverMode)=(void (*)(GLuint path, GLenum coverMode))a5_gl_target(279);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCoverFillPathNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, coverMode);
 restore_x18(saved);
}
static void a5_glCoverStrokePathInstancedNV(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLenum coverMode, GLenum transformType, const GLfloat *transformValues) {
 void (*fn)(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLenum coverMode, GLenum transformType, const GLfloat *transformValues)=(void (*)(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLenum coverMode, GLenum transformType, const GLfloat *transformValues))a5_gl_target(280);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCoverStrokePathInstancedNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(numPaths, pathNameType, paths, pathBase, coverMode, transformType, transformValues);
 restore_x18(saved);
}
static void a5_glCoverStrokePathNV(GLuint path, GLenum coverMode) {
 void (*fn)(GLuint path, GLenum coverMode)=(void (*)(GLuint path, GLenum coverMode))a5_gl_target(281);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCoverStrokePathNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, coverMode);
 restore_x18(saved);
}
static void a5_glCoverageMaskNV(GLboolean mask) {
 void (*fn)(GLboolean mask)=(void (*)(GLboolean mask))a5_gl_target(282);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCoverageMaskNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(mask);
 restore_x18(saved);
}
static void a5_glCoverageModulationNV(GLenum components) {
 void (*fn)(GLenum components)=(void (*)(GLenum components))a5_gl_target(283);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCoverageModulationNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(components);
 restore_x18(saved);
}
static void a5_glCoverageModulationTableNV(GLsizei n, const GLfloat *v) {
 void (*fn)(GLsizei n, const GLfloat *v)=(void (*)(GLsizei n, const GLfloat *v))a5_gl_target(284);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCoverageModulationTableNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, v);
 restore_x18(saved);
}
static void a5_glCoverageOperationNV(GLenum operation) {
 void (*fn)(GLenum operation)=(void (*)(GLenum operation))a5_gl_target(285);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCoverageOperationNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(operation);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glCreateMemoryObjectsEXT(GLsizei n, GLuint *memoryObjects) {
 void (*fn)(GLsizei n, GLuint *memoryObjects)=(void (*)(GLsizei n, GLuint *memoryObjects))a5_gl_target(286);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCreateMemoryObjectsEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, memoryObjects);
 restore_x18(saved);
}
static void a5_glCreatePerfQueryINTEL(GLuint queryId, GLuint *queryHandle) {
 void (*fn)(GLuint queryId, GLuint *queryHandle)=(void (*)(GLuint queryId, GLuint *queryHandle))a5_gl_target(287);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCreatePerfQueryINTEL"); abort(); }
 uintptr_t saved=read_x18();
 fn(queryId, queryHandle);
 restore_x18(saved);
}
__attribute__((visibility("default"))) GLuint glCreateProgram(void) {
 GLuint (*fn)(void)=(GLuint (*)(void))a5_gl_target(288);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCreateProgram"); abort(); }
 uintptr_t saved=read_x18();
 GLuint result=fn();
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLuint glCreateShader(GLenum type) {
 GLuint (*fn)(GLenum type)=(GLuint (*)(GLenum type))a5_gl_target(289);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCreateShader"); abort(); }
 uintptr_t saved=read_x18();
 GLuint result=fn(type);
 restore_x18(saved);
 return result;
}
static GLuint a5_glCreateShaderProgramEXT(GLenum type, const GLchar *string) {
 GLuint (*fn)(GLenum type, const GLchar *string)=(GLuint (*)(GLenum type, const GLchar *string))a5_gl_target(290);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCreateShaderProgramEXT"); abort(); }
 uintptr_t saved=read_x18();
 GLuint result=fn(type, string);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLuint glCreateShaderProgramv(GLenum type, GLsizei count, const GLchar *const*strings) {
 GLuint (*fn)(GLenum type, GLsizei count, const GLchar *const*strings)=(GLuint (*)(GLenum type, GLsizei count, const GLchar *const*strings))a5_gl_target(291);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCreateShaderProgramv"); abort(); }
 uintptr_t saved=read_x18();
 GLuint result=fn(type, count, strings);
 restore_x18(saved);
 return result;
}
static GLuint a5_glCreateShaderProgramvEXT(GLenum type, GLsizei count, const GLchar **strings) {
 GLuint (*fn)(GLenum type, GLsizei count, const GLchar **strings)=(GLuint (*)(GLenum type, GLsizei count, const GLchar **strings))a5_gl_target(292);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCreateShaderProgramvEXT"); abort(); }
 uintptr_t saved=read_x18();
 GLuint result=fn(type, count, strings);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glCullFace(GLenum mode) {
 void (*fn)(GLenum mode)=(void (*)(GLenum mode))a5_gl_target(293);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCullFace"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glCurrentPaletteMatrixOES(GLuint matrixpaletteindex) {
 void (*fn)(GLuint matrixpaletteindex)=(void (*)(GLuint matrixpaletteindex))a5_gl_target(294);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glCurrentPaletteMatrixOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(matrixpaletteindex);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDebugMessageCallback(GLDEBUGPROC callback, const void *userParam) {
 void (*fn)(GLDEBUGPROC callback, const void *userParam)=(void (*)(GLDEBUGPROC callback, const void *userParam))a5_gl_target(295);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDebugMessageCallback"); abort(); }
 uintptr_t saved=read_x18();
 fn(callback, userParam);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDebugMessageCallbackKHR(GLDEBUGPROCKHR callback, const void *userParam) {
 void (*fn)(GLDEBUGPROCKHR callback, const void *userParam)=(void (*)(GLDEBUGPROCKHR callback, const void *userParam))a5_gl_target(296);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDebugMessageCallbackKHR"); abort(); }
 uintptr_t saved=read_x18();
 fn(callback, userParam);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDebugMessageControl(GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint *ids, GLboolean enabled) {
 void (*fn)(GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint *ids, GLboolean enabled)=(void (*)(GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint *ids, GLboolean enabled))a5_gl_target(297);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDebugMessageControl"); abort(); }
 uintptr_t saved=read_x18();
 fn(source, type, severity, count, ids, enabled);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDebugMessageControlKHR(GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint *ids, GLboolean enabled) {
 void (*fn)(GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint *ids, GLboolean enabled)=(void (*)(GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint *ids, GLboolean enabled))a5_gl_target(298);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDebugMessageControlKHR"); abort(); }
 uintptr_t saved=read_x18();
 fn(source, type, severity, count, ids, enabled);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDebugMessageInsert(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *buf) {
 void (*fn)(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *buf)=(void (*)(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *buf))a5_gl_target(299);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDebugMessageInsert"); abort(); }
 uintptr_t saved=read_x18();
 fn(source, type, id, severity, length, buf);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDebugMessageInsertKHR(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *buf) {
 void (*fn)(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *buf)=(void (*)(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *buf))a5_gl_target(300);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDebugMessageInsertKHR"); abort(); }
 uintptr_t saved=read_x18();
 fn(source, type, id, severity, length, buf);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeleteBuffers(GLsizei n, const GLuint *buffers) {
 void (*fn)(GLsizei n, const GLuint *buffers)=(void (*)(GLsizei n, const GLuint *buffers))a5_gl_target(301);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteBuffers"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, buffers);
 restore_x18(saved);
}
static void a5_glDeleteFencesNV(GLsizei n, const GLuint *fences) {
 void (*fn)(GLsizei n, const GLuint *fences)=(void (*)(GLsizei n, const GLuint *fences))a5_gl_target(302);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteFencesNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, fences);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeleteFramebuffers(GLsizei n, const GLuint *framebuffers) {
 void (*fn)(GLsizei n, const GLuint *framebuffers)=(void (*)(GLsizei n, const GLuint *framebuffers))a5_gl_target(303);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteFramebuffers"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, framebuffers);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeleteFramebuffersOES(GLsizei n, const GLuint *framebuffers) {
 void (*fn)(GLsizei n, const GLuint *framebuffers)=(void (*)(GLsizei n, const GLuint *framebuffers))a5_gl_target(304);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteFramebuffersOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, framebuffers);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeleteMemoryObjectsEXT(GLsizei n, const GLuint *memoryObjects) {
 void (*fn)(GLsizei n, const GLuint *memoryObjects)=(void (*)(GLsizei n, const GLuint *memoryObjects))a5_gl_target(305);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteMemoryObjectsEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, memoryObjects);
 restore_x18(saved);
}
static void a5_glDeletePathsNV(GLuint path, GLsizei range) {
 void (*fn)(GLuint path, GLsizei range)=(void (*)(GLuint path, GLsizei range))a5_gl_target(306);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeletePathsNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, range);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeletePerfMonitorsAMD(GLsizei n, GLuint *monitors) {
 void (*fn)(GLsizei n, GLuint *monitors)=(void (*)(GLsizei n, GLuint *monitors))a5_gl_target(307);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeletePerfMonitorsAMD"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, monitors);
 restore_x18(saved);
}
static void a5_glDeletePerfQueryINTEL(GLuint queryHandle) {
 void (*fn)(GLuint queryHandle)=(void (*)(GLuint queryHandle))a5_gl_target(308);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeletePerfQueryINTEL"); abort(); }
 uintptr_t saved=read_x18();
 fn(queryHandle);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeleteProgram(GLuint program) {
 void (*fn)(GLuint program)=(void (*)(GLuint program))a5_gl_target(309);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteProgram"); abort(); }
 uintptr_t saved=read_x18();
 fn(program);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeleteProgramPipelines(GLsizei n, const GLuint *pipelines) {
 void (*fn)(GLsizei n, const GLuint *pipelines)=(void (*)(GLsizei n, const GLuint *pipelines))a5_gl_target(310);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteProgramPipelines"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, pipelines);
 restore_x18(saved);
}
static void a5_glDeleteProgramPipelinesEXT(GLsizei n, const GLuint *pipelines) {
 void (*fn)(GLsizei n, const GLuint *pipelines)=(void (*)(GLsizei n, const GLuint *pipelines))a5_gl_target(311);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteProgramPipelinesEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, pipelines);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeleteQueries(GLsizei n, const GLuint *ids) {
 void (*fn)(GLsizei n, const GLuint *ids)=(void (*)(GLsizei n, const GLuint *ids))a5_gl_target(312);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteQueries"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, ids);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeleteQueriesEXT(GLsizei n, const GLuint *ids) {
 void (*fn)(GLsizei n, const GLuint *ids)=(void (*)(GLsizei n, const GLuint *ids))a5_gl_target(313);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteQueriesEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, ids);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeleteRenderbuffers(GLsizei n, const GLuint *renderbuffers) {
 void (*fn)(GLsizei n, const GLuint *renderbuffers)=(void (*)(GLsizei n, const GLuint *renderbuffers))a5_gl_target(314);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteRenderbuffers"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, renderbuffers);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeleteRenderbuffersOES(GLsizei n, const GLuint *renderbuffers) {
 void (*fn)(GLsizei n, const GLuint *renderbuffers)=(void (*)(GLsizei n, const GLuint *renderbuffers))a5_gl_target(315);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteRenderbuffersOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, renderbuffers);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeleteSamplers(GLsizei count, const GLuint *samplers) {
 void (*fn)(GLsizei count, const GLuint *samplers)=(void (*)(GLsizei count, const GLuint *samplers))a5_gl_target(316);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteSamplers"); abort(); }
 uintptr_t saved=read_x18();
 fn(count, samplers);
 restore_x18(saved);
}
static void a5_glDeleteSemaphoresEXT(GLsizei n, const GLuint *semaphores) {
 void (*fn)(GLsizei n, const GLuint *semaphores)=(void (*)(GLsizei n, const GLuint *semaphores))a5_gl_target(317);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteSemaphoresEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, semaphores);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeleteShader(GLuint shader) {
 void (*fn)(GLuint shader)=(void (*)(GLuint shader))a5_gl_target(318);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteShader"); abort(); }
 uintptr_t saved=read_x18();
 fn(shader);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeleteSync(GLsync sync) {
 void (*fn)(GLsync sync)=(void (*)(GLsync sync))a5_gl_target(319);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteSync"); abort(); }
 uintptr_t saved=read_x18();
 fn(sync);
 restore_x18(saved);
}
static void a5_glDeleteSyncAPPLE(GLsync sync) {
 void (*fn)(GLsync sync)=(void (*)(GLsync sync))a5_gl_target(320);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteSyncAPPLE"); abort(); }
 uintptr_t saved=read_x18();
 fn(sync);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeleteTextures(GLsizei n, const GLuint *textures) {
 void (*fn)(GLsizei n, const GLuint *textures)=(void (*)(GLsizei n, const GLuint *textures))a5_gl_target(321);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteTextures"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, textures);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeleteTransformFeedbacks(GLsizei n, const GLuint *ids) {
 void (*fn)(GLsizei n, const GLuint *ids)=(void (*)(GLsizei n, const GLuint *ids))a5_gl_target(322);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteTransformFeedbacks"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, ids);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeleteVertexArrays(GLsizei n, const GLuint *arrays) {
 void (*fn)(GLsizei n, const GLuint *arrays)=(void (*)(GLsizei n, const GLuint *arrays))a5_gl_target(323);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteVertexArrays"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, arrays);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDeleteVertexArraysOES(GLsizei n, const GLuint *arrays) {
 void (*fn)(GLsizei n, const GLuint *arrays)=(void (*)(GLsizei n, const GLuint *arrays))a5_gl_target(324);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDeleteVertexArraysOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, arrays);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDepthFunc(GLenum func) {
 void (*fn)(GLenum func)=(void (*)(GLenum func))a5_gl_target(325);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDepthFunc"); abort(); }
 uintptr_t saved=read_x18();
 fn(func);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDepthMask(GLboolean flag) {
 void (*fn)(GLboolean flag)=(void (*)(GLboolean flag))a5_gl_target(326);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDepthMask"); abort(); }
 uintptr_t saved=read_x18();
 fn(flag);
 restore_x18(saved);
}
static void a5_glDepthRangeArrayfvNV(GLuint first, GLsizei count, const GLfloat *v) {
 void (*fn)(GLuint first, GLsizei count, const GLfloat *v)=(void (*)(GLuint first, GLsizei count, const GLfloat *v))a5_gl_target(327);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDepthRangeArrayfvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(first, count, v);
 restore_x18(saved);
}
static void a5_glDepthRangeArrayfvOES(GLuint first, GLsizei count, const GLfloat *v) {
 void (*fn)(GLuint first, GLsizei count, const GLfloat *v)=(void (*)(GLuint first, GLsizei count, const GLfloat *v))a5_gl_target(328);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDepthRangeArrayfvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(first, count, v);
 restore_x18(saved);
}
static void a5_glDepthRangeIndexedfNV(GLuint index, GLfloat n, GLfloat f) {
 void (*fn)(GLuint index, GLfloat n, GLfloat f)=(void (*)(GLuint index, GLfloat n, GLfloat f))a5_gl_target(329);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDepthRangeIndexedfNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, n, f);
 restore_x18(saved);
}
static void a5_glDepthRangeIndexedfOES(GLuint index, GLfloat n, GLfloat f) {
 void (*fn)(GLuint index, GLfloat n, GLfloat f)=(void (*)(GLuint index, GLfloat n, GLfloat f))a5_gl_target(330);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDepthRangeIndexedfOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, n, f);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDepthRangef(GLfloat n, GLfloat f) {
 void (*fn)(GLfloat n, GLfloat f)=(void (*)(GLfloat n, GLfloat f))a5_gl_target(331);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDepthRangef"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, f);
 restore_x18(saved);
}
static void a5_glDepthRangefOES(GLclampf n, GLclampf f) {
 void (*fn)(GLclampf n, GLclampf f)=(void (*)(GLclampf n, GLclampf f))a5_gl_target(332);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDepthRangefOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, f);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDepthRangex(GLfixed n, GLfixed f) {
 void (*fn)(GLfixed n, GLfixed f)=(void (*)(GLfixed n, GLfixed f))a5_gl_target(333);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDepthRangex"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, f);
 restore_x18(saved);
}
static void a5_glDepthRangexOES(GLfixed n, GLfixed f) {
 void (*fn)(GLfixed n, GLfixed f)=(void (*)(GLfixed n, GLfixed f))a5_gl_target(334);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDepthRangexOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, f);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDetachShader(GLuint program, GLuint shader) {
 void (*fn)(GLuint program, GLuint shader)=(void (*)(GLuint program, GLuint shader))a5_gl_target(335);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDetachShader"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, shader);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDisable(GLenum cap) {
 void (*fn)(GLenum cap)=(void (*)(GLenum cap))a5_gl_target(336);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDisable"); abort(); }
 uintptr_t saved=read_x18();
 fn(cap);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDisableClientState(GLenum array) {
 void (*fn)(GLenum array)=(void (*)(GLenum array))a5_gl_target(337);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDisableClientState"); abort(); }
 uintptr_t saved=read_x18();
 fn(array);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDisableDriverControlQCOM(GLuint driverControl) {
 void (*fn)(GLuint driverControl)=(void (*)(GLuint driverControl))a5_gl_target(338);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDisableDriverControlQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(driverControl);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDisableVertexAttribArray(GLuint index) {
 void (*fn)(GLuint index)=(void (*)(GLuint index))a5_gl_target(339);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDisableVertexAttribArray"); abort(); }
 uintptr_t saved=read_x18();
 fn(index);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDisablei(GLenum target, GLuint index) {
 void (*fn)(GLenum target, GLuint index)=(void (*)(GLenum target, GLuint index))a5_gl_target(340);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDisablei"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, index);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDisableiEXT(GLenum target, GLuint index) {
 void (*fn)(GLenum target, GLuint index)=(void (*)(GLenum target, GLuint index))a5_gl_target(341);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDisableiEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, index);
 restore_x18(saved);
}
static void a5_glDisableiNV(GLenum target, GLuint index) {
 void (*fn)(GLenum target, GLuint index)=(void (*)(GLenum target, GLuint index))a5_gl_target(342);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDisableiNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, index);
 restore_x18(saved);
}
static void a5_glDisableiOES(GLenum target, GLuint index) {
 void (*fn)(GLenum target, GLuint index)=(void (*)(GLenum target, GLuint index))a5_gl_target(343);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDisableiOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, index);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDiscardFramebufferEXT(GLenum target, GLsizei numAttachments, const GLenum *attachments) {
 void (*fn)(GLenum target, GLsizei numAttachments, const GLenum *attachments)=(void (*)(GLenum target, GLsizei numAttachments, const GLenum *attachments))a5_gl_target(344);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDiscardFramebufferEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, numAttachments, attachments);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDispatchCompute(GLuint num_groups_x, GLuint num_groups_y, GLuint num_groups_z) {
 void (*fn)(GLuint num_groups_x, GLuint num_groups_y, GLuint num_groups_z)=(void (*)(GLuint num_groups_x, GLuint num_groups_y, GLuint num_groups_z))a5_gl_target(345);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDispatchCompute"); abort(); }
 uintptr_t saved=read_x18();
 fn(num_groups_x, num_groups_y, num_groups_z);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDispatchComputeIndirect(GLintptr indirect) {
 void (*fn)(GLintptr indirect)=(void (*)(GLintptr indirect))a5_gl_target(346);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDispatchComputeIndirect"); abort(); }
 uintptr_t saved=read_x18();
 fn(indirect);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDrawArrays(GLenum mode, GLint first, GLsizei count) {
 void (*fn)(GLenum mode, GLint first, GLsizei count)=(void (*)(GLenum mode, GLint first, GLsizei count))a5_gl_target(347);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawArrays"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, first, count);
 restore_x18(saved);
 a5_gl_record("DrawArrays",mode,first,count,0,0,0);
}
__attribute__((visibility("default"))) void glDrawArraysIndirect(GLenum mode, const void *indirect) {
 void (*fn)(GLenum mode, const void *indirect)=(void (*)(GLenum mode, const void *indirect))a5_gl_target(348);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawArraysIndirect"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, indirect);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDrawArraysInstanced(GLenum mode, GLint first, GLsizei count, GLsizei instancecount) {
 void (*fn)(GLenum mode, GLint first, GLsizei count, GLsizei instancecount)=(void (*)(GLenum mode, GLint first, GLsizei count, GLsizei instancecount))a5_gl_target(349);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawArraysInstanced"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, first, count, instancecount);
 restore_x18(saved);
}
static void a5_glDrawArraysInstancedANGLE(GLenum mode, GLint first, GLsizei count, GLsizei primcount) {
 void (*fn)(GLenum mode, GLint first, GLsizei count, GLsizei primcount)=(void (*)(GLenum mode, GLint first, GLsizei count, GLsizei primcount))a5_gl_target(350);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawArraysInstancedANGLE"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, first, count, primcount);
 restore_x18(saved);
}
static void a5_glDrawArraysInstancedBaseInstanceEXT(GLenum mode, GLint first, GLsizei count, GLsizei instancecount, GLuint baseinstance) {
 void (*fn)(GLenum mode, GLint first, GLsizei count, GLsizei instancecount, GLuint baseinstance)=(void (*)(GLenum mode, GLint first, GLsizei count, GLsizei instancecount, GLuint baseinstance))a5_gl_target(351);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawArraysInstancedBaseInstanceEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, first, count, instancecount, baseinstance);
 restore_x18(saved);
}
static void a5_glDrawArraysInstancedEXT(GLenum mode, GLint start, GLsizei count, GLsizei primcount) {
 void (*fn)(GLenum mode, GLint start, GLsizei count, GLsizei primcount)=(void (*)(GLenum mode, GLint start, GLsizei count, GLsizei primcount))a5_gl_target(352);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawArraysInstancedEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, start, count, primcount);
 restore_x18(saved);
}
static void a5_glDrawArraysInstancedNV(GLenum mode, GLint first, GLsizei count, GLsizei primcount) {
 void (*fn)(GLenum mode, GLint first, GLsizei count, GLsizei primcount)=(void (*)(GLenum mode, GLint first, GLsizei count, GLsizei primcount))a5_gl_target(353);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawArraysInstancedNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, first, count, primcount);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDrawBuffers(GLsizei n, const GLenum *bufs) {
 void (*fn)(GLsizei n, const GLenum *bufs)=(void (*)(GLsizei n, const GLenum *bufs))a5_gl_target(354);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawBuffers"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, bufs);
 restore_x18(saved);
}
static void a5_glDrawBuffersEXT(GLsizei n, const GLenum *bufs) {
 void (*fn)(GLsizei n, const GLenum *bufs)=(void (*)(GLsizei n, const GLenum *bufs))a5_gl_target(355);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawBuffersEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, bufs);
 restore_x18(saved);
}
static void a5_glDrawBuffersIndexedEXT(GLint n, const GLenum *location, const GLint *indices) {
 void (*fn)(GLint n, const GLenum *location, const GLint *indices)=(void (*)(GLint n, const GLenum *location, const GLint *indices))a5_gl_target(356);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawBuffersIndexedEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, location, indices);
 restore_x18(saved);
}
static void a5_glDrawBuffersNV(GLsizei n, const GLenum *bufs) {
 void (*fn)(GLsizei n, const GLenum *bufs)=(void (*)(GLsizei n, const GLenum *bufs))a5_gl_target(357);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawBuffersNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, bufs);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDrawElements(GLenum mode, GLsizei count, GLenum type, const void *indices) {
 void (*fn)(GLenum mode, GLsizei count, GLenum type, const void *indices)=(void (*)(GLenum mode, GLsizei count, GLenum type, const void *indices))a5_gl_target(358);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawElements"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, count, type, indices);
 restore_x18(saved);
 a5_gl_record("DrawElements",mode,count,type,0,0,0);
}
__attribute__((visibility("default"))) void glDrawElementsBaseVertex(GLenum mode, GLsizei count, GLenum type, const void *indices, GLint basevertex) {
 void (*fn)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLint basevertex)=(void (*)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLint basevertex))a5_gl_target(359);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawElementsBaseVertex"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, count, type, indices, basevertex);
 restore_x18(saved);
}
static void a5_glDrawElementsBaseVertexEXT(GLenum mode, GLsizei count, GLenum type, const void *indices, GLint basevertex) {
 void (*fn)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLint basevertex)=(void (*)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLint basevertex))a5_gl_target(360);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawElementsBaseVertexEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, count, type, indices, basevertex);
 restore_x18(saved);
}
static void a5_glDrawElementsBaseVertexOES(GLenum mode, GLsizei count, GLenum type, const void *indices, GLint basevertex) {
 void (*fn)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLint basevertex)=(void (*)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLint basevertex))a5_gl_target(361);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawElementsBaseVertexOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, count, type, indices, basevertex);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDrawElementsIndirect(GLenum mode, GLenum type, const void *indirect) {
 void (*fn)(GLenum mode, GLenum type, const void *indirect)=(void (*)(GLenum mode, GLenum type, const void *indirect))a5_gl_target(362);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawElementsIndirect"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, type, indirect);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDrawElementsInstanced(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount) {
 void (*fn)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount)=(void (*)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount))a5_gl_target(363);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawElementsInstanced"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, count, type, indices, instancecount);
 restore_x18(saved);
}
static void a5_glDrawElementsInstancedANGLE(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei primcount) {
 void (*fn)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei primcount)=(void (*)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei primcount))a5_gl_target(364);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawElementsInstancedANGLE"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, count, type, indices, primcount);
 restore_x18(saved);
}
static void a5_glDrawElementsInstancedBaseInstanceEXT(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount, GLuint baseinstance) {
 void (*fn)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount, GLuint baseinstance)=(void (*)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount, GLuint baseinstance))a5_gl_target(365);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawElementsInstancedBaseInstanceEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, count, type, indices, instancecount, baseinstance);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDrawElementsInstancedBaseVertex(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount, GLint basevertex) {
 void (*fn)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount, GLint basevertex)=(void (*)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount, GLint basevertex))a5_gl_target(366);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawElementsInstancedBaseVertex"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, count, type, indices, instancecount, basevertex);
 restore_x18(saved);
}
static void a5_glDrawElementsInstancedBaseVertexBaseInstanceEXT(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount, GLint basevertex, GLuint baseinstance) {
 void (*fn)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount, GLint basevertex, GLuint baseinstance)=(void (*)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount, GLint basevertex, GLuint baseinstance))a5_gl_target(367);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawElementsInstancedBaseVertexBaseInstanceEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, count, type, indices, instancecount, basevertex, baseinstance);
 restore_x18(saved);
}
static void a5_glDrawElementsInstancedBaseVertexEXT(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount, GLint basevertex) {
 void (*fn)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount, GLint basevertex)=(void (*)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount, GLint basevertex))a5_gl_target(368);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawElementsInstancedBaseVertexEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, count, type, indices, instancecount, basevertex);
 restore_x18(saved);
}
static void a5_glDrawElementsInstancedBaseVertexOES(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount, GLint basevertex) {
 void (*fn)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount, GLint basevertex)=(void (*)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount, GLint basevertex))a5_gl_target(369);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawElementsInstancedBaseVertexOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, count, type, indices, instancecount, basevertex);
 restore_x18(saved);
}
static void a5_glDrawElementsInstancedEXT(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei primcount) {
 void (*fn)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei primcount)=(void (*)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei primcount))a5_gl_target(370);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawElementsInstancedEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, count, type, indices, primcount);
 restore_x18(saved);
}
static void a5_glDrawElementsInstancedNV(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei primcount) {
 void (*fn)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei primcount)=(void (*)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei primcount))a5_gl_target(371);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawElementsInstancedNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, count, type, indices, primcount);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDrawRangeElements(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void *indices) {
 void (*fn)(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void *indices)=(void (*)(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void *indices))a5_gl_target(372);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawRangeElements"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, start, end, count, type, indices);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDrawRangeElementsBaseVertex(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void *indices, GLint basevertex) {
 void (*fn)(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void *indices, GLint basevertex)=(void (*)(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void *indices, GLint basevertex))a5_gl_target(373);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawRangeElementsBaseVertex"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, start, end, count, type, indices, basevertex);
 restore_x18(saved);
}
static void a5_glDrawRangeElementsBaseVertexEXT(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void *indices, GLint basevertex) {
 void (*fn)(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void *indices, GLint basevertex)=(void (*)(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void *indices, GLint basevertex))a5_gl_target(374);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawRangeElementsBaseVertexEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, start, end, count, type, indices, basevertex);
 restore_x18(saved);
}
static void a5_glDrawRangeElementsBaseVertexOES(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void *indices, GLint basevertex) {
 void (*fn)(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void *indices, GLint basevertex)=(void (*)(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void *indices, GLint basevertex))a5_gl_target(375);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawRangeElementsBaseVertexOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, start, end, count, type, indices, basevertex);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDrawTexfOES(GLfloat x, GLfloat y, GLfloat z, GLfloat width, GLfloat height) {
 void (*fn)(GLfloat x, GLfloat y, GLfloat z, GLfloat width, GLfloat height)=(void (*)(GLfloat x, GLfloat y, GLfloat z, GLfloat width, GLfloat height))a5_gl_target(376);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawTexfOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, z, width, height);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDrawTexfvOES(const GLfloat *coords) {
 void (*fn)(const GLfloat *coords)=(void (*)(const GLfloat *coords))a5_gl_target(377);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawTexfvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDrawTexiOES(GLint x, GLint y, GLint z, GLint width, GLint height) {
 void (*fn)(GLint x, GLint y, GLint z, GLint width, GLint height)=(void (*)(GLint x, GLint y, GLint z, GLint width, GLint height))a5_gl_target(378);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawTexiOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, z, width, height);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDrawTexivOES(const GLint *coords) {
 void (*fn)(const GLint *coords)=(void (*)(const GLint *coords))a5_gl_target(379);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawTexivOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDrawTexsOES(GLshort x, GLshort y, GLshort z, GLshort width, GLshort height) {
 void (*fn)(GLshort x, GLshort y, GLshort z, GLshort width, GLshort height)=(void (*)(GLshort x, GLshort y, GLshort z, GLshort width, GLshort height))a5_gl_target(380);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawTexsOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, z, width, height);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDrawTexsvOES(const GLshort *coords) {
 void (*fn)(const GLshort *coords)=(void (*)(const GLshort *coords))a5_gl_target(381);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawTexsvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDrawTexxOES(GLfixed x, GLfixed y, GLfixed z, GLfixed width, GLfixed height) {
 void (*fn)(GLfixed x, GLfixed y, GLfixed z, GLfixed width, GLfixed height)=(void (*)(GLfixed x, GLfixed y, GLfixed z, GLfixed width, GLfixed height))a5_gl_target(382);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawTexxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, z, width, height);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glDrawTexxvOES(const GLfixed *coords) {
 void (*fn)(const GLfixed *coords)=(void (*)(const GLfixed *coords))a5_gl_target(383);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawTexxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
static void a5_glDrawTransformFeedbackEXT(GLenum mode, GLuint id) {
 void (*fn)(GLenum mode, GLuint id)=(void (*)(GLenum mode, GLuint id))a5_gl_target(384);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawTransformFeedbackEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, id);
 restore_x18(saved);
}
static void a5_glDrawTransformFeedbackInstancedEXT(GLenum mode, GLuint id, GLsizei instancecount) {
 void (*fn)(GLenum mode, GLuint id, GLsizei instancecount)=(void (*)(GLenum mode, GLuint id, GLsizei instancecount))a5_gl_target(385);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawTransformFeedbackInstancedEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, id, instancecount);
 restore_x18(saved);
}
static void a5_glDrawVkImageNV(GLuint64 vkImage, GLuint sampler, GLfloat x0, GLfloat y0, GLfloat x1, GLfloat y1, GLfloat z, GLfloat s0, GLfloat t0, GLfloat s1, GLfloat t1) {
 void (*fn)(GLuint64 vkImage, GLuint sampler, GLfloat x0, GLfloat y0, GLfloat x1, GLfloat y1, GLfloat z, GLfloat s0, GLfloat t0, GLfloat s1, GLfloat t1)=(void (*)(GLuint64 vkImage, GLuint sampler, GLfloat x0, GLfloat y0, GLfloat x1, GLfloat y1, GLfloat z, GLfloat s0, GLfloat t0, GLfloat s1, GLfloat t1))a5_gl_target(386);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glDrawVkImageNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(vkImage, sampler, x0, y0, x1, y1, z, s0, t0, s1, t1);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glEGLImageTargetRenderbufferStorageOES(GLenum target, GLeglImageOES image) {
 void (*fn)(GLenum target, GLeglImageOES image)=(void (*)(GLenum target, GLeglImageOES image))a5_gl_target(387);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEGLImageTargetRenderbufferStorageOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, image);
 restore_x18(saved);
}
static void a5_glEGLImageTargetTexStorageEXT(GLenum target, GLeglImageOES image, const GLint* attrib_list) {
 void (*fn)(GLenum target, GLeglImageOES image, const GLint* attrib_list)=(void (*)(GLenum target, GLeglImageOES image, const GLint* attrib_list))a5_gl_target(388);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEGLImageTargetTexStorageEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, image, attrib_list);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glEGLImageTargetTexture2DOES(GLenum target, GLeglImageOES image) {
 void (*fn)(GLenum target, GLeglImageOES image)=(void (*)(GLenum target, GLeglImageOES image))a5_gl_target(389);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEGLImageTargetTexture2DOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, image);
 restore_x18(saved);
}
static void a5_glEGLImageTargetTextureStorageEXT(GLuint texture, GLeglImageOES image, const GLint* attrib_list) {
 void (*fn)(GLuint texture, GLeglImageOES image, const GLint* attrib_list)=(void (*)(GLuint texture, GLeglImageOES image, const GLint* attrib_list))a5_gl_target(390);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEGLImageTargetTextureStorageEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, image, attrib_list);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glEnable(GLenum cap) {
 void (*fn)(GLenum cap)=(void (*)(GLenum cap))a5_gl_target(391);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEnable"); abort(); }
 uintptr_t saved=read_x18();
 fn(cap);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glEnableClientState(GLenum array) {
 void (*fn)(GLenum array)=(void (*)(GLenum array))a5_gl_target(392);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEnableClientState"); abort(); }
 uintptr_t saved=read_x18();
 fn(array);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glEnableDriverControlQCOM(GLuint driverControl) {
 void (*fn)(GLuint driverControl)=(void (*)(GLuint driverControl))a5_gl_target(393);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEnableDriverControlQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(driverControl);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glEnableVertexAttribArray(GLuint index) {
 void (*fn)(GLuint index)=(void (*)(GLuint index))a5_gl_target(394);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEnableVertexAttribArray"); abort(); }
 uintptr_t saved=read_x18();
 fn(index);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glEnablei(GLenum target, GLuint index) {
 void (*fn)(GLenum target, GLuint index)=(void (*)(GLenum target, GLuint index))a5_gl_target(395);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEnablei"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, index);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glEnableiEXT(GLenum target, GLuint index) {
 void (*fn)(GLenum target, GLuint index)=(void (*)(GLenum target, GLuint index))a5_gl_target(396);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEnableiEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, index);
 restore_x18(saved);
}
static void a5_glEnableiNV(GLenum target, GLuint index) {
 void (*fn)(GLenum target, GLuint index)=(void (*)(GLenum target, GLuint index))a5_gl_target(397);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEnableiNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, index);
 restore_x18(saved);
}
static void a5_glEnableiOES(GLenum target, GLuint index) {
 void (*fn)(GLenum target, GLuint index)=(void (*)(GLenum target, GLuint index))a5_gl_target(398);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEnableiOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, index);
 restore_x18(saved);
}
static void a5_glEndConditionalRenderNV(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(399);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEndConditionalRenderNV"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glEndPerfMonitorAMD(GLuint monitor) {
 void (*fn)(GLuint monitor)=(void (*)(GLuint monitor))a5_gl_target(400);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEndPerfMonitorAMD"); abort(); }
 uintptr_t saved=read_x18();
 fn(monitor);
 restore_x18(saved);
}
static void a5_glEndPerfQueryINTEL(GLuint queryHandle) {
 void (*fn)(GLuint queryHandle)=(void (*)(GLuint queryHandle))a5_gl_target(401);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEndPerfQueryINTEL"); abort(); }
 uintptr_t saved=read_x18();
 fn(queryHandle);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glEndQuery(GLenum target) {
 void (*fn)(GLenum target)=(void (*)(GLenum target))a5_gl_target(402);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEndQuery"); abort(); }
 uintptr_t saved=read_x18();
 fn(target);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glEndQueryEXT(GLenum target) {
 void (*fn)(GLenum target)=(void (*)(GLenum target))a5_gl_target(403);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEndQueryEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glEndTilingQCOM(GLbitfield preserveMask) {
 void (*fn)(GLbitfield preserveMask)=(void (*)(GLbitfield preserveMask))a5_gl_target(404);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEndTilingQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(preserveMask);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glEndTransformFeedback(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(405);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEndTransformFeedback"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
static void a5_glEvalCoord1xOES(GLfixed u) {
 void (*fn)(GLfixed u)=(void (*)(GLfixed u))a5_gl_target(406);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEvalCoord1xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(u);
 restore_x18(saved);
}
static void a5_glEvalCoord1xvOES(const GLfixed *coords) {
 void (*fn)(const GLfixed *coords)=(void (*)(const GLfixed *coords))a5_gl_target(407);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEvalCoord1xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
static void a5_glEvalCoord2xOES(GLfixed u, GLfixed v) {
 void (*fn)(GLfixed u, GLfixed v)=(void (*)(GLfixed u, GLfixed v))a5_gl_target(408);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEvalCoord2xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(u, v);
 restore_x18(saved);
}
static void a5_glEvalCoord2xvOES(const GLfixed *coords) {
 void (*fn)(const GLfixed *coords)=(void (*)(const GLfixed *coords))a5_gl_target(409);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glEvalCoord2xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glExtGetBufferPointervQCOM(GLenum target, void **params) {
 void (*fn)(GLenum target, void **params)=(void (*)(GLenum target, void **params))a5_gl_target(410);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glExtGetBufferPointervQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glExtGetBuffersQCOM(GLuint *buffers, GLint maxBuffers, GLint *numBuffers) {
 void (*fn)(GLuint *buffers, GLint maxBuffers, GLint *numBuffers)=(void (*)(GLuint *buffers, GLint maxBuffers, GLint *numBuffers))a5_gl_target(411);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glExtGetBuffersQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(buffers, maxBuffers, numBuffers);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glExtGetFramebuffersQCOM(GLuint *framebuffers, GLint maxFramebuffers, GLint *numFramebuffers) {
 void (*fn)(GLuint *framebuffers, GLint maxFramebuffers, GLint *numFramebuffers)=(void (*)(GLuint *framebuffers, GLint maxFramebuffers, GLint *numFramebuffers))a5_gl_target(412);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glExtGetFramebuffersQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(framebuffers, maxFramebuffers, numFramebuffers);
 restore_x18(saved);
}
static void a5_glExtGetProgramBinarySourceQCOM(GLuint program, GLenum shadertype, GLchar *source, GLint *length) {
 void (*fn)(GLuint program, GLenum shadertype, GLchar *source, GLint *length)=(void (*)(GLuint program, GLenum shadertype, GLchar *source, GLint *length))a5_gl_target(413);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glExtGetProgramBinarySourceQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, shadertype, source, length);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glExtGetProgramsQCOM(GLuint *programs, GLint maxPrograms, GLint *numPrograms) {
 void (*fn)(GLuint *programs, GLint maxPrograms, GLint *numPrograms)=(void (*)(GLuint *programs, GLint maxPrograms, GLint *numPrograms))a5_gl_target(414);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glExtGetProgramsQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(programs, maxPrograms, numPrograms);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glExtGetRenderbuffersQCOM(GLuint *renderbuffers, GLint maxRenderbuffers, GLint *numRenderbuffers) {
 void (*fn)(GLuint *renderbuffers, GLint maxRenderbuffers, GLint *numRenderbuffers)=(void (*)(GLuint *renderbuffers, GLint maxRenderbuffers, GLint *numRenderbuffers))a5_gl_target(415);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glExtGetRenderbuffersQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(renderbuffers, maxRenderbuffers, numRenderbuffers);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glExtGetShadersQCOM(GLuint *shaders, GLint maxShaders, GLint *numShaders) {
 void (*fn)(GLuint *shaders, GLint maxShaders, GLint *numShaders)=(void (*)(GLuint *shaders, GLint maxShaders, GLint *numShaders))a5_gl_target(416);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glExtGetShadersQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(shaders, maxShaders, numShaders);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glExtGetTexLevelParameterivQCOM(GLuint texture, GLenum face, GLint level, GLenum pname, GLint *params) {
 void (*fn)(GLuint texture, GLenum face, GLint level, GLenum pname, GLint *params)=(void (*)(GLuint texture, GLenum face, GLint level, GLenum pname, GLint *params))a5_gl_target(417);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glExtGetTexLevelParameterivQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, face, level, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glExtGetTexSubImageQCOM(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, void *texels) {
 void (*fn)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, void *texels)=(void (*)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, void *texels))a5_gl_target(418);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glExtGetTexSubImageQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, xoffset, yoffset, zoffset, width, height, depth, format, type, texels);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glExtGetTexturesQCOM(GLuint *textures, GLint maxTextures, GLint *numTextures) {
 void (*fn)(GLuint *textures, GLint maxTextures, GLint *numTextures)=(void (*)(GLuint *textures, GLint maxTextures, GLint *numTextures))a5_gl_target(419);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glExtGetTexturesQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(textures, maxTextures, numTextures);
 restore_x18(saved);
}
__attribute__((visibility("default"))) GLboolean glExtIsProgramBinaryQCOM(GLuint program) {
 GLboolean (*fn)(GLuint program)=(GLboolean (*)(GLuint program))a5_gl_target(420);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glExtIsProgramBinaryQCOM"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(program);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glExtTexObjectStateOverrideiQCOM(GLenum target, GLenum pname, GLint param) {
 void (*fn)(GLenum target, GLenum pname, GLint param)=(void (*)(GLenum target, GLenum pname, GLint param))a5_gl_target(421);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glExtTexObjectStateOverrideiQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, param);
 restore_x18(saved);
}
static void a5_glFeedbackBufferxOES(GLsizei n, GLenum type, const GLfixed *buffer) {
 void (*fn)(GLsizei n, GLenum type, const GLfixed *buffer)=(void (*)(GLsizei n, GLenum type, const GLfixed *buffer))a5_gl_target(422);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFeedbackBufferxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, type, buffer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) GLsync glFenceSync(GLenum condition, GLbitfield flags) {
 GLsync (*fn)(GLenum condition, GLbitfield flags)=(GLsync (*)(GLenum condition, GLbitfield flags))a5_gl_target(423);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFenceSync"); abort(); }
 uintptr_t saved=read_x18();
 GLsync result=fn(condition, flags);
 restore_x18(saved);
 return result;
}
static GLsync a5_glFenceSyncAPPLE(GLenum condition, GLbitfield flags) {
 GLsync (*fn)(GLenum condition, GLbitfield flags)=(GLsync (*)(GLenum condition, GLbitfield flags))a5_gl_target(424);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFenceSyncAPPLE"); abort(); }
 uintptr_t saved=read_x18();
 GLsync result=fn(condition, flags);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glFinish(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(425);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFinish"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
static void a5_glFinishFenceNV(GLuint fence) {
 void (*fn)(GLuint fence)=(void (*)(GLuint fence))a5_gl_target(426);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFinishFenceNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(fence);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFlush(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(427);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFlush"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFlushMappedBufferRange(GLenum target, GLintptr offset, GLsizeiptr length) {
 void (*fn)(GLenum target, GLintptr offset, GLsizeiptr length)=(void (*)(GLenum target, GLintptr offset, GLsizeiptr length))a5_gl_target(428);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFlushMappedBufferRange"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, offset, length);
 restore_x18(saved);
}
static void a5_glFlushMappedBufferRangeEXT(GLenum target, GLintptr offset, GLsizeiptr length) {
 void (*fn)(GLenum target, GLintptr offset, GLsizeiptr length)=(void (*)(GLenum target, GLintptr offset, GLsizeiptr length))a5_gl_target(429);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFlushMappedBufferRangeEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, offset, length);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFogCoordf(GLfloat coord) {
 void (*fn)(GLfloat coord)=(void (*)(GLfloat coord))a5_gl_target(430);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFogCoordf"); abort(); }
 uintptr_t saved=read_x18();
 fn(coord);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFogf(GLenum pname, GLfloat param) {
 void (*fn)(GLenum pname, GLfloat param)=(void (*)(GLenum pname, GLfloat param))a5_gl_target(431);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFogf"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFogfv(GLenum pname, const GLfloat *params) {
 void (*fn)(GLenum pname, const GLfloat *params)=(void (*)(GLenum pname, const GLfloat *params))a5_gl_target(432);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFogfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFogx(GLenum pname, GLfixed param) {
 void (*fn)(GLenum pname, GLfixed param)=(void (*)(GLenum pname, GLfixed param))a5_gl_target(433);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFogx"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, param);
 restore_x18(saved);
}
static void a5_glFogxOES(GLenum pname, GLfixed param) {
 void (*fn)(GLenum pname, GLfixed param)=(void (*)(GLenum pname, GLfixed param))a5_gl_target(434);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFogxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFogxv(GLenum pname, const GLfixed *param) {
 void (*fn)(GLenum pname, const GLfixed *param)=(void (*)(GLenum pname, const GLfixed *param))a5_gl_target(435);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFogxv"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, param);
 restore_x18(saved);
}
static void a5_glFogxvOES(GLenum pname, const GLfixed *param) {
 void (*fn)(GLenum pname, const GLfixed *param)=(void (*)(GLenum pname, const GLfixed *param))a5_gl_target(436);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFogxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, param);
 restore_x18(saved);
}
static void a5_glFragmentCoverageColorNV(GLuint color) {
 void (*fn)(GLuint color)=(void (*)(GLuint color))a5_gl_target(437);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFragmentCoverageColorNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(color);
 restore_x18(saved);
}
static void a5_glFramebufferFetchBarrierEXT(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(438);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferFetchBarrierEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFramebufferFetchBarrierQCOM(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(439);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferFetchBarrierQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
static void a5_glFramebufferFoveationConfigQCOM(GLuint framebuffer, GLuint numLayers, GLuint focalPointsPerLayer, GLuint requestedFeatures, GLuint *providedFeatures) {
 void (*fn)(GLuint framebuffer, GLuint numLayers, GLuint focalPointsPerLayer, GLuint requestedFeatures, GLuint *providedFeatures)=(void (*)(GLuint framebuffer, GLuint numLayers, GLuint focalPointsPerLayer, GLuint requestedFeatures, GLuint *providedFeatures))a5_gl_target(440);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferFoveationConfigQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(framebuffer, numLayers, focalPointsPerLayer, requestedFeatures, providedFeatures);
 restore_x18(saved);
}
static void a5_glFramebufferFoveationParametersQCOM(GLuint framebuffer, GLuint layer, GLuint focalPoint, GLfloat focalX, GLfloat focalY, GLfloat gainX, GLfloat gainY, GLfloat foveaArea) {
 void (*fn)(GLuint framebuffer, GLuint layer, GLuint focalPoint, GLfloat focalX, GLfloat focalY, GLfloat gainX, GLfloat gainY, GLfloat foveaArea)=(void (*)(GLuint framebuffer, GLuint layer, GLuint focalPoint, GLfloat focalX, GLfloat focalY, GLfloat gainX, GLfloat gainY, GLfloat foveaArea))a5_gl_target(441);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferFoveationParametersQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(framebuffer, layer, focalPoint, focalX, focalY, gainX, gainY, foveaArea);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFramebufferParameteri(GLenum target, GLenum pname, GLint param) {
 void (*fn)(GLenum target, GLenum pname, GLint param)=(void (*)(GLenum target, GLenum pname, GLint param))a5_gl_target(442);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferParameteri"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, param);
 restore_x18(saved);
}
static void a5_glFramebufferPixelLocalStorageSizeEXT(GLuint target, GLsizei size) {
 void (*fn)(GLuint target, GLsizei size)=(void (*)(GLuint target, GLsizei size))a5_gl_target(443);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferPixelLocalStorageSizeEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, size);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFramebufferRenderbuffer(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer) {
 void (*fn)(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer)=(void (*)(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer))a5_gl_target(444);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferRenderbuffer"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, attachment, renderbuffertarget, renderbuffer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFramebufferRenderbufferOES(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer) {
 void (*fn)(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer)=(void (*)(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer))a5_gl_target(445);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferRenderbufferOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, attachment, renderbuffertarget, renderbuffer);
 restore_x18(saved);
}
static void a5_glFramebufferSampleLocationsfvNV(GLenum target, GLuint start, GLsizei count, const GLfloat *v) {
 void (*fn)(GLenum target, GLuint start, GLsizei count, const GLfloat *v)=(void (*)(GLenum target, GLuint start, GLsizei count, const GLfloat *v))a5_gl_target(446);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferSampleLocationsfvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, start, count, v);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFramebufferTexture(GLenum target, GLenum attachment, GLuint texture, GLint level) {
 void (*fn)(GLenum target, GLenum attachment, GLuint texture, GLint level)=(void (*)(GLenum target, GLenum attachment, GLuint texture, GLint level))a5_gl_target(447);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferTexture"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, attachment, texture, level);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFramebufferTexture2D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level) {
 void (*fn)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level)=(void (*)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level))a5_gl_target(448);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferTexture2D"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, attachment, textarget, texture, level);
 restore_x18(saved);
}
static void a5_glFramebufferTexture2DDownsampleIMG(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLint xscale, GLint yscale) {
 void (*fn)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLint xscale, GLint yscale)=(void (*)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLint xscale, GLint yscale))a5_gl_target(449);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferTexture2DDownsampleIMG"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, attachment, textarget, texture, level, xscale, yscale);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFramebufferTexture2DMultisampleEXT(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLsizei samples) {
 void (*fn)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLsizei samples)=(void (*)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLsizei samples))a5_gl_target(450);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferTexture2DMultisampleEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, attachment, textarget, texture, level, samples);
 restore_x18(saved);
}
static void a5_glFramebufferTexture2DMultisampleIMG(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLsizei samples) {
 void (*fn)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLsizei samples)=(void (*)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLsizei samples))a5_gl_target(451);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferTexture2DMultisampleIMG"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, attachment, textarget, texture, level, samples);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFramebufferTexture2DOES(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level) {
 void (*fn)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level)=(void (*)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level))a5_gl_target(452);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferTexture2DOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, attachment, textarget, texture, level);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFramebufferTexture3DOES(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLint zoffset) {
 void (*fn)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLint zoffset)=(void (*)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLint zoffset))a5_gl_target(453);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferTexture3DOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, attachment, textarget, texture, level, zoffset);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFramebufferTextureEXT(GLenum target, GLenum attachment, GLuint texture, GLint level) {
 void (*fn)(GLenum target, GLenum attachment, GLuint texture, GLint level)=(void (*)(GLenum target, GLenum attachment, GLuint texture, GLint level))a5_gl_target(454);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferTextureEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, attachment, texture, level);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFramebufferTextureLayer(GLenum target, GLenum attachment, GLuint texture, GLint level, GLint layer) {
 void (*fn)(GLenum target, GLenum attachment, GLuint texture, GLint level, GLint layer)=(void (*)(GLenum target, GLenum attachment, GLuint texture, GLint level, GLint layer))a5_gl_target(455);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferTextureLayer"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, attachment, texture, level, layer);
 restore_x18(saved);
}
static void a5_glFramebufferTextureLayerDownsampleIMG(GLenum target, GLenum attachment, GLuint texture, GLint level, GLint layer, GLint xscale, GLint yscale) {
 void (*fn)(GLenum target, GLenum attachment, GLuint texture, GLint level, GLint layer, GLint xscale, GLint yscale)=(void (*)(GLenum target, GLenum attachment, GLuint texture, GLint level, GLint layer, GLint xscale, GLint yscale))a5_gl_target(456);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferTextureLayerDownsampleIMG"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, attachment, texture, level, layer, xscale, yscale);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFramebufferTextureMultisampleMultiviewOVR(GLenum target, GLenum attachment, GLuint texture, GLint level, GLsizei samples, GLint baseViewIndex, GLsizei numViews) {
 void (*fn)(GLenum target, GLenum attachment, GLuint texture, GLint level, GLsizei samples, GLint baseViewIndex, GLsizei numViews)=(void (*)(GLenum target, GLenum attachment, GLuint texture, GLint level, GLsizei samples, GLint baseViewIndex, GLsizei numViews))a5_gl_target(457);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferTextureMultisampleMultiviewOVR"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, attachment, texture, level, samples, baseViewIndex, numViews);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFramebufferTextureMultiviewOVR(GLenum target, GLenum attachment, GLuint texture, GLint level, GLint baseViewIndex, GLsizei numViews) {
 void (*fn)(GLenum target, GLenum attachment, GLuint texture, GLint level, GLint baseViewIndex, GLsizei numViews)=(void (*)(GLenum target, GLenum attachment, GLuint texture, GLint level, GLint baseViewIndex, GLsizei numViews))a5_gl_target(458);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferTextureMultiviewOVR"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, attachment, texture, level, baseViewIndex, numViews);
 restore_x18(saved);
}
static void a5_glFramebufferTextureOES(GLenum target, GLenum attachment, GLuint texture, GLint level) {
 void (*fn)(GLenum target, GLenum attachment, GLuint texture, GLint level)=(void (*)(GLenum target, GLenum attachment, GLuint texture, GLint level))a5_gl_target(459);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFramebufferTextureOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, attachment, texture, level);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFrontFace(GLenum mode) {
 void (*fn)(GLenum mode)=(void (*)(GLenum mode))a5_gl_target(460);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFrontFace"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFrustumf(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f) {
 void (*fn)(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f)=(void (*)(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f))a5_gl_target(461);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFrustumf"); abort(); }
 uintptr_t saved=read_x18();
 fn(l, r, b, t, n, f);
 restore_x18(saved);
}
static void a5_glFrustumfOES(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f) {
 void (*fn)(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f)=(void (*)(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f))a5_gl_target(462);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFrustumfOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(l, r, b, t, n, f);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glFrustumx(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f) {
 void (*fn)(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f)=(void (*)(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f))a5_gl_target(463);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFrustumx"); abort(); }
 uintptr_t saved=read_x18();
 fn(l, r, b, t, n, f);
 restore_x18(saved);
}
static void a5_glFrustumxOES(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f) {
 void (*fn)(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f)=(void (*)(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f))a5_gl_target(464);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glFrustumxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(l, r, b, t, n, f);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGenBuffers(GLsizei n, GLuint *buffers) {
 void (*fn)(GLsizei n, GLuint *buffers)=(void (*)(GLsizei n, GLuint *buffers))a5_gl_target(465);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenBuffers"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, buffers);
 restore_x18(saved);
}
static void a5_glGenFencesNV(GLsizei n, GLuint *fences) {
 void (*fn)(GLsizei n, GLuint *fences)=(void (*)(GLsizei n, GLuint *fences))a5_gl_target(466);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenFencesNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, fences);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGenFramebuffers(GLsizei n, GLuint *framebuffers) {
 void (*fn)(GLsizei n, GLuint *framebuffers)=(void (*)(GLsizei n, GLuint *framebuffers))a5_gl_target(467);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenFramebuffers"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, framebuffers);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGenFramebuffersOES(GLsizei n, GLuint *framebuffers) {
 void (*fn)(GLsizei n, GLuint *framebuffers)=(void (*)(GLsizei n, GLuint *framebuffers))a5_gl_target(468);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenFramebuffersOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, framebuffers);
 restore_x18(saved);
}
static GLuint a5_glGenPathsNV(GLsizei range) {
 GLuint (*fn)(GLsizei range)=(GLuint (*)(GLsizei range))a5_gl_target(469);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenPathsNV"); abort(); }
 uintptr_t saved=read_x18();
 GLuint result=fn(range);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glGenPerfMonitorsAMD(GLsizei n, GLuint *monitors) {
 void (*fn)(GLsizei n, GLuint *monitors)=(void (*)(GLsizei n, GLuint *monitors))a5_gl_target(470);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenPerfMonitorsAMD"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, monitors);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGenProgramPipelines(GLsizei n, GLuint *pipelines) {
 void (*fn)(GLsizei n, GLuint *pipelines)=(void (*)(GLsizei n, GLuint *pipelines))a5_gl_target(471);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenProgramPipelines"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, pipelines);
 restore_x18(saved);
}
static void a5_glGenProgramPipelinesEXT(GLsizei n, GLuint *pipelines) {
 void (*fn)(GLsizei n, GLuint *pipelines)=(void (*)(GLsizei n, GLuint *pipelines))a5_gl_target(472);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenProgramPipelinesEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, pipelines);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGenQueries(GLsizei n, GLuint *ids) {
 void (*fn)(GLsizei n, GLuint *ids)=(void (*)(GLsizei n, GLuint *ids))a5_gl_target(473);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenQueries"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, ids);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGenQueriesEXT(GLsizei n, GLuint *ids) {
 void (*fn)(GLsizei n, GLuint *ids)=(void (*)(GLsizei n, GLuint *ids))a5_gl_target(474);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenQueriesEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, ids);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGenRenderbuffers(GLsizei n, GLuint *renderbuffers) {
 void (*fn)(GLsizei n, GLuint *renderbuffers)=(void (*)(GLsizei n, GLuint *renderbuffers))a5_gl_target(475);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenRenderbuffers"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, renderbuffers);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGenRenderbuffersOES(GLsizei n, GLuint *renderbuffers) {
 void (*fn)(GLsizei n, GLuint *renderbuffers)=(void (*)(GLsizei n, GLuint *renderbuffers))a5_gl_target(476);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenRenderbuffersOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, renderbuffers);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGenSamplers(GLsizei count, GLuint *samplers) {
 void (*fn)(GLsizei count, GLuint *samplers)=(void (*)(GLsizei count, GLuint *samplers))a5_gl_target(477);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenSamplers"); abort(); }
 uintptr_t saved=read_x18();
 fn(count, samplers);
 restore_x18(saved);
}
static void a5_glGenSemaphoresEXT(GLsizei n, GLuint *semaphores) {
 void (*fn)(GLsizei n, GLuint *semaphores)=(void (*)(GLsizei n, GLuint *semaphores))a5_gl_target(478);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenSemaphoresEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, semaphores);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGenTextures(GLsizei n, GLuint *textures) {
 void (*fn)(GLsizei n, GLuint *textures)=(void (*)(GLsizei n, GLuint *textures))a5_gl_target(479);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenTextures"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, textures);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGenTransformFeedbacks(GLsizei n, GLuint *ids) {
 void (*fn)(GLsizei n, GLuint *ids)=(void (*)(GLsizei n, GLuint *ids))a5_gl_target(480);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenTransformFeedbacks"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, ids);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGenVertexArrays(GLsizei n, GLuint *arrays) {
 void (*fn)(GLsizei n, GLuint *arrays)=(void (*)(GLsizei n, GLuint *arrays))a5_gl_target(481);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenVertexArrays"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, arrays);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGenVertexArraysOES(GLsizei n, GLuint *arrays) {
 void (*fn)(GLsizei n, GLuint *arrays)=(void (*)(GLsizei n, GLuint *arrays))a5_gl_target(482);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenVertexArraysOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, arrays);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGenerateMipmap(GLenum target) {
 void (*fn)(GLenum target)=(void (*)(GLenum target))a5_gl_target(483);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenerateMipmap"); abort(); }
 uintptr_t saved=read_x18();
 fn(target);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGenerateMipmapOES(GLenum target) {
 void (*fn)(GLenum target)=(void (*)(GLenum target))a5_gl_target(484);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGenerateMipmapOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetActiveAttrib(GLuint program, GLuint index, GLsizei bufSize, GLsizei *length, GLint *size, GLenum *type, GLchar *name) {
 void (*fn)(GLuint program, GLuint index, GLsizei bufSize, GLsizei *length, GLint *size, GLenum *type, GLchar *name)=(void (*)(GLuint program, GLuint index, GLsizei bufSize, GLsizei *length, GLint *size, GLenum *type, GLchar *name))a5_gl_target(485);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetActiveAttrib"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, index, bufSize, length, size, type, name);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetActiveUniform(GLuint program, GLuint index, GLsizei bufSize, GLsizei *length, GLint *size, GLenum *type, GLchar *name) {
 void (*fn)(GLuint program, GLuint index, GLsizei bufSize, GLsizei *length, GLint *size, GLenum *type, GLchar *name)=(void (*)(GLuint program, GLuint index, GLsizei bufSize, GLsizei *length, GLint *size, GLenum *type, GLchar *name))a5_gl_target(486);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetActiveUniform"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, index, bufSize, length, size, type, name);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetActiveUniformBlockName(GLuint program, GLuint uniformBlockIndex, GLsizei bufSize, GLsizei *length, GLchar *uniformBlockName) {
 void (*fn)(GLuint program, GLuint uniformBlockIndex, GLsizei bufSize, GLsizei *length, GLchar *uniformBlockName)=(void (*)(GLuint program, GLuint uniformBlockIndex, GLsizei bufSize, GLsizei *length, GLchar *uniformBlockName))a5_gl_target(487);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetActiveUniformBlockName"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, uniformBlockIndex, bufSize, length, uniformBlockName);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetActiveUniformBlockiv(GLuint program, GLuint uniformBlockIndex, GLenum pname, GLint *params) {
 void (*fn)(GLuint program, GLuint uniformBlockIndex, GLenum pname, GLint *params)=(void (*)(GLuint program, GLuint uniformBlockIndex, GLenum pname, GLint *params))a5_gl_target(488);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetActiveUniformBlockiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, uniformBlockIndex, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetActiveUniformsiv(GLuint program, GLsizei uniformCount, const GLuint *uniformIndices, GLenum pname, GLint *params) {
 void (*fn)(GLuint program, GLsizei uniformCount, const GLuint *uniformIndices, GLenum pname, GLint *params)=(void (*)(GLuint program, GLsizei uniformCount, const GLuint *uniformIndices, GLenum pname, GLint *params))a5_gl_target(489);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetActiveUniformsiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, uniformCount, uniformIndices, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetAttachedShaders(GLuint program, GLsizei maxCount, GLsizei *count, GLuint *shaders) {
 void (*fn)(GLuint program, GLsizei maxCount, GLsizei *count, GLuint *shaders)=(void (*)(GLuint program, GLsizei maxCount, GLsizei *count, GLuint *shaders))a5_gl_target(490);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetAttachedShaders"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, maxCount, count, shaders);
 restore_x18(saved);
}
__attribute__((visibility("default"))) GLint glGetAttribLocation(GLuint program, const GLchar *name) {
 GLint (*fn)(GLuint program, const GLchar *name)=(GLint (*)(GLuint program, const GLchar *name))a5_gl_target(491);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetAttribLocation"); abort(); }
 uintptr_t saved=read_x18();
 GLint result=fn(program, name);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glGetBooleani_v(GLenum target, GLuint index, GLboolean *data) {
 void (*fn)(GLenum target, GLuint index, GLboolean *data)=(void (*)(GLenum target, GLuint index, GLboolean *data))a5_gl_target(492);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetBooleani_v"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, index, data);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetBooleanv(GLenum pname, GLboolean *data) {
 void (*fn)(GLenum pname, GLboolean *data)=(void (*)(GLenum pname, GLboolean *data))a5_gl_target(493);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetBooleanv"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, data);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetBufferParameteri64v(GLenum target, GLenum pname, GLint64 *params) {
 void (*fn)(GLenum target, GLenum pname, GLint64 *params)=(void (*)(GLenum target, GLenum pname, GLint64 *params))a5_gl_target(494);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetBufferParameteri64v"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetBufferParameteriv(GLenum target, GLenum pname, GLint *params) {
 void (*fn)(GLenum target, GLenum pname, GLint *params)=(void (*)(GLenum target, GLenum pname, GLint *params))a5_gl_target(495);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetBufferParameteriv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetBufferPointerv(GLenum target, GLenum pname, void **params) {
 void (*fn)(GLenum target, GLenum pname, void **params)=(void (*)(GLenum target, GLenum pname, void **params))a5_gl_target(496);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetBufferPointerv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
static void a5_glGetBufferPointervOES(GLenum target, GLenum pname, void **params) {
 void (*fn)(GLenum target, GLenum pname, void **params)=(void (*)(GLenum target, GLenum pname, void **params))a5_gl_target(497);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetBufferPointervOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetClipPlanef(GLenum plane, GLfloat *equation) {
 void (*fn)(GLenum plane, GLfloat *equation)=(void (*)(GLenum plane, GLfloat *equation))a5_gl_target(498);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetClipPlanef"); abort(); }
 uintptr_t saved=read_x18();
 fn(plane, equation);
 restore_x18(saved);
}
static void a5_glGetClipPlanefOES(GLenum plane, GLfloat *equation) {
 void (*fn)(GLenum plane, GLfloat *equation)=(void (*)(GLenum plane, GLfloat *equation))a5_gl_target(499);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetClipPlanefOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(plane, equation);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetClipPlanex(GLenum plane, GLfixed *equation) {
 void (*fn)(GLenum plane, GLfixed *equation)=(void (*)(GLenum plane, GLfixed *equation))a5_gl_target(500);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetClipPlanex"); abort(); }
 uintptr_t saved=read_x18();
 fn(plane, equation);
 restore_x18(saved);
}
static void a5_glGetClipPlanexOES(GLenum plane, GLfixed *equation) {
 void (*fn)(GLenum plane, GLfixed *equation)=(void (*)(GLenum plane, GLfixed *equation))a5_gl_target(501);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetClipPlanexOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(plane, equation);
 restore_x18(saved);
}
static void a5_glGetConvolutionParameterxvOES(GLenum target, GLenum pname, GLfixed *params) {
 void (*fn)(GLenum target, GLenum pname, GLfixed *params)=(void (*)(GLenum target, GLenum pname, GLfixed *params))a5_gl_target(502);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetConvolutionParameterxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
static void a5_glGetCoverageModulationTableNV(GLsizei bufsize, GLfloat *v) {
 void (*fn)(GLsizei bufsize, GLfloat *v)=(void (*)(GLsizei bufsize, GLfloat *v))a5_gl_target(503);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetCoverageModulationTableNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(bufsize, v);
 restore_x18(saved);
}
__attribute__((visibility("default"))) GLuint glGetDebugMessageLog(GLuint count, GLsizei bufSize, GLenum *sources, GLenum *types, GLuint *ids, GLenum *severities, GLsizei *lengths, GLchar *messageLog) {
 GLuint (*fn)(GLuint count, GLsizei bufSize, GLenum *sources, GLenum *types, GLuint *ids, GLenum *severities, GLsizei *lengths, GLchar *messageLog)=(GLuint (*)(GLuint count, GLsizei bufSize, GLenum *sources, GLenum *types, GLuint *ids, GLenum *severities, GLsizei *lengths, GLchar *messageLog))a5_gl_target(504);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetDebugMessageLog"); abort(); }
 uintptr_t saved=read_x18();
 GLuint result=fn(count, bufSize, sources, types, ids, severities, lengths, messageLog);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLuint glGetDebugMessageLogKHR(GLuint count, GLsizei bufSize, GLenum *sources, GLenum *types, GLuint *ids, GLenum *severities, GLsizei *lengths, GLchar *messageLog) {
 GLuint (*fn)(GLuint count, GLsizei bufSize, GLenum *sources, GLenum *types, GLuint *ids, GLenum *severities, GLsizei *lengths, GLchar *messageLog)=(GLuint (*)(GLuint count, GLsizei bufSize, GLenum *sources, GLenum *types, GLuint *ids, GLenum *severities, GLsizei *lengths, GLchar *messageLog))a5_gl_target(505);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetDebugMessageLogKHR"); abort(); }
 uintptr_t saved=read_x18();
 GLuint result=fn(count, bufSize, sources, types, ids, severities, lengths, messageLog);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glGetDriverControlStringQCOM(GLuint driverControl, GLsizei bufSize, GLsizei *length, GLchar *driverControlString) {
 void (*fn)(GLuint driverControl, GLsizei bufSize, GLsizei *length, GLchar *driverControlString)=(void (*)(GLuint driverControl, GLsizei bufSize, GLsizei *length, GLchar *driverControlString))a5_gl_target(506);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetDriverControlStringQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(driverControl, bufSize, length, driverControlString);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetDriverControlsQCOM(GLint *num, GLsizei size, GLuint *driverControls) {
 void (*fn)(GLint *num, GLsizei size, GLuint *driverControls)=(void (*)(GLint *num, GLsizei size, GLuint *driverControls))a5_gl_target(507);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetDriverControlsQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(num, size, driverControls);
 restore_x18(saved);
}
__attribute__((visibility("default"))) GLenum glGetError(void) {
 GLenum (*fn)(void)=(GLenum (*)(void))a5_gl_target(508);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetError"); abort(); }
 uintptr_t saved=read_x18();
 GLenum result=fn();
 restore_x18(saved);
 if(result) a5_gl_record("GetError",result,0,0,0,0,0);
 return result;
}
static void a5_glGetFenceivNV(GLuint fence, GLenum pname, GLint *params) {
 void (*fn)(GLuint fence, GLenum pname, GLint *params)=(void (*)(GLuint fence, GLenum pname, GLint *params))a5_gl_target(509);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetFenceivNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(fence, pname, params);
 restore_x18(saved);
}
static void a5_glGetFirstPerfQueryIdINTEL(GLuint *queryId) {
 void (*fn)(GLuint *queryId)=(void (*)(GLuint *queryId))a5_gl_target(510);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetFirstPerfQueryIdINTEL"); abort(); }
 uintptr_t saved=read_x18();
 fn(queryId);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetFixedv(GLenum pname, GLfixed *params) {
 void (*fn)(GLenum pname, GLfixed *params)=(void (*)(GLenum pname, GLfixed *params))a5_gl_target(511);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetFixedv"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, params);
 restore_x18(saved);
}
static void a5_glGetFixedvOES(GLenum pname, GLfixed *params) {
 void (*fn)(GLenum pname, GLfixed *params)=(void (*)(GLenum pname, GLfixed *params))a5_gl_target(512);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetFixedvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, params);
 restore_x18(saved);
}
static void a5_glGetFloati_vNV(GLenum target, GLuint index, GLfloat *data) {
 void (*fn)(GLenum target, GLuint index, GLfloat *data)=(void (*)(GLenum target, GLuint index, GLfloat *data))a5_gl_target(513);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetFloati_vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, index, data);
 restore_x18(saved);
}
static void a5_glGetFloati_vOES(GLenum target, GLuint index, GLfloat *data) {
 void (*fn)(GLenum target, GLuint index, GLfloat *data)=(void (*)(GLenum target, GLuint index, GLfloat *data))a5_gl_target(514);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetFloati_vOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, index, data);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetFloatv(GLenum pname, GLfloat *data) {
 void (*fn)(GLenum pname, GLfloat *data)=(void (*)(GLenum pname, GLfloat *data))a5_gl_target(515);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetFloatv"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, data);
 restore_x18(saved);
}
static GLint a5_glGetFragDataIndexEXT(GLuint program, const GLchar *name) {
 GLint (*fn)(GLuint program, const GLchar *name)=(GLint (*)(GLuint program, const GLchar *name))a5_gl_target(516);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetFragDataIndexEXT"); abort(); }
 uintptr_t saved=read_x18();
 GLint result=fn(program, name);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLint glGetFragDataLocation(GLuint program, const GLchar *name) {
 GLint (*fn)(GLuint program, const GLchar *name)=(GLint (*)(GLuint program, const GLchar *name))a5_gl_target(517);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetFragDataLocation"); abort(); }
 uintptr_t saved=read_x18();
 GLint result=fn(program, name);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glGetFramebufferAttachmentParameteriv(GLenum target, GLenum attachment, GLenum pname, GLint *params) {
 void (*fn)(GLenum target, GLenum attachment, GLenum pname, GLint *params)=(void (*)(GLenum target, GLenum attachment, GLenum pname, GLint *params))a5_gl_target(518);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetFramebufferAttachmentParameteriv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, attachment, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetFramebufferAttachmentParameterivOES(GLenum target, GLenum attachment, GLenum pname, GLint *params) {
 void (*fn)(GLenum target, GLenum attachment, GLenum pname, GLint *params)=(void (*)(GLenum target, GLenum attachment, GLenum pname, GLint *params))a5_gl_target(519);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetFramebufferAttachmentParameterivOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, attachment, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetFramebufferParameteriv(GLenum target, GLenum pname, GLint *params) {
 void (*fn)(GLenum target, GLenum pname, GLint *params)=(void (*)(GLenum target, GLenum pname, GLint *params))a5_gl_target(520);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetFramebufferParameteriv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
static GLsizei a5_glGetFramebufferPixelLocalStorageSizeEXT(GLuint target) {
 GLsizei (*fn)(GLuint target)=(GLsizei (*)(GLuint target))a5_gl_target(521);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetFramebufferPixelLocalStorageSizeEXT"); abort(); }
 uintptr_t saved=read_x18();
 GLsizei result=fn(target);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLenum glGetGraphicsResetStatus(void) {
 GLenum (*fn)(void)=(GLenum (*)(void))a5_gl_target(522);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetGraphicsResetStatus"); abort(); }
 uintptr_t saved=read_x18();
 GLenum result=fn();
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLenum glGetGraphicsResetStatusEXT(void) {
 GLenum (*fn)(void)=(GLenum (*)(void))a5_gl_target(523);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetGraphicsResetStatusEXT"); abort(); }
 uintptr_t saved=read_x18();
 GLenum result=fn();
 restore_x18(saved);
 return result;
}
static GLenum a5_glGetGraphicsResetStatusKHR(void) {
 GLenum (*fn)(void)=(GLenum (*)(void))a5_gl_target(524);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetGraphicsResetStatusKHR"); abort(); }
 uintptr_t saved=read_x18();
 GLenum result=fn();
 restore_x18(saved);
 return result;
}
static void a5_glGetHistogramParameterxvOES(GLenum target, GLenum pname, GLfixed *params) {
 void (*fn)(GLenum target, GLenum pname, GLfixed *params)=(void (*)(GLenum target, GLenum pname, GLfixed *params))a5_gl_target(525);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetHistogramParameterxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
static GLuint64 a5_glGetImageHandleNV(GLuint texture, GLint level, GLboolean layered, GLint layer, GLenum format) {
 GLuint64 (*fn)(GLuint texture, GLint level, GLboolean layered, GLint layer, GLenum format)=(GLuint64 (*)(GLuint texture, GLint level, GLboolean layered, GLint layer, GLenum format))a5_gl_target(526);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetImageHandleNV"); abort(); }
 uintptr_t saved=read_x18();
 GLuint64 result=fn(texture, level, layered, layer, format);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glGetInteger64i_v(GLenum target, GLuint index, GLint64 *data) {
 void (*fn)(GLenum target, GLuint index, GLint64 *data)=(void (*)(GLenum target, GLuint index, GLint64 *data))a5_gl_target(527);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetInteger64i_v"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, index, data);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetInteger64v(GLenum pname, GLint64 *data) {
 void (*fn)(GLenum pname, GLint64 *data)=(void (*)(GLenum pname, GLint64 *data))a5_gl_target(528);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetInteger64v"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, data);
 restore_x18(saved);
}
static void a5_glGetInteger64vAPPLE(GLenum pname, GLint64 *params) {
 void (*fn)(GLenum pname, GLint64 *params)=(void (*)(GLenum pname, GLint64 *params))a5_gl_target(529);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetInteger64vAPPLE"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetIntegeri_v(GLenum target, GLuint index, GLint *data) {
 void (*fn)(GLenum target, GLuint index, GLint *data)=(void (*)(GLenum target, GLuint index, GLint *data))a5_gl_target(530);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetIntegeri_v"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, index, data);
 restore_x18(saved);
}
static void a5_glGetIntegeri_vEXT(GLenum target, GLuint index, GLint *data) {
 void (*fn)(GLenum target, GLuint index, GLint *data)=(void (*)(GLenum target, GLuint index, GLint *data))a5_gl_target(531);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetIntegeri_vEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, index, data);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetIntegerv(GLenum pname, GLint *data) {
 void (*fn)(GLenum pname, GLint *data)=(void (*)(GLenum pname, GLint *data))a5_gl_target(532);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetIntegerv"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, data);
 restore_x18(saved);
}
static void a5_glGetInternalformatSampleivNV(GLenum target, GLenum internalformat, GLsizei samples, GLenum pname, GLsizei bufSize, GLint *params) {
 void (*fn)(GLenum target, GLenum internalformat, GLsizei samples, GLenum pname, GLsizei bufSize, GLint *params)=(void (*)(GLenum target, GLenum internalformat, GLsizei samples, GLenum pname, GLsizei bufSize, GLint *params))a5_gl_target(533);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetInternalformatSampleivNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, internalformat, samples, pname, bufSize, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetInternalformativ(GLenum target, GLenum internalformat, GLenum pname, GLsizei bufSize, GLint *params) {
 void (*fn)(GLenum target, GLenum internalformat, GLenum pname, GLsizei bufSize, GLint *params)=(void (*)(GLenum target, GLenum internalformat, GLenum pname, GLsizei bufSize, GLint *params))a5_gl_target(534);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetInternalformativ"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, internalformat, pname, bufSize, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetLightfv(GLenum light, GLenum pname, GLfloat *params) {
 void (*fn)(GLenum light, GLenum pname, GLfloat *params)=(void (*)(GLenum light, GLenum pname, GLfloat *params))a5_gl_target(535);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetLightfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(light, pname, params);
 restore_x18(saved);
}
static void a5_glGetLightxOES(GLenum light, GLenum pname, GLfixed *params) {
 void (*fn)(GLenum light, GLenum pname, GLfixed *params)=(void (*)(GLenum light, GLenum pname, GLfixed *params))a5_gl_target(536);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetLightxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(light, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetLightxv(GLenum light, GLenum pname, GLfixed *params) {
 void (*fn)(GLenum light, GLenum pname, GLfixed *params)=(void (*)(GLenum light, GLenum pname, GLfixed *params))a5_gl_target(537);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetLightxv"); abort(); }
 uintptr_t saved=read_x18();
 fn(light, pname, params);
 restore_x18(saved);
}
static void a5_glGetLightxvOES(GLenum light, GLenum pname, GLfixed *params) {
 void (*fn)(GLenum light, GLenum pname, GLfixed *params)=(void (*)(GLenum light, GLenum pname, GLfixed *params))a5_gl_target(538);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetLightxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(light, pname, params);
 restore_x18(saved);
}
static void a5_glGetMapxvOES(GLenum target, GLenum query, GLfixed *v) {
 void (*fn)(GLenum target, GLenum query, GLfixed *v)=(void (*)(GLenum target, GLenum query, GLfixed *v))a5_gl_target(539);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetMapxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, query, v);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetMaterialfv(GLenum face, GLenum pname, GLfloat *params) {
 void (*fn)(GLenum face, GLenum pname, GLfloat *params)=(void (*)(GLenum face, GLenum pname, GLfloat *params))a5_gl_target(540);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetMaterialfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(face, pname, params);
 restore_x18(saved);
}
static void a5_glGetMaterialxOES(GLenum face, GLenum pname, GLfixed param) {
 void (*fn)(GLenum face, GLenum pname, GLfixed param)=(void (*)(GLenum face, GLenum pname, GLfixed param))a5_gl_target(541);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetMaterialxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(face, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetMaterialxv(GLenum face, GLenum pname, GLfixed *params) {
 void (*fn)(GLenum face, GLenum pname, GLfixed *params)=(void (*)(GLenum face, GLenum pname, GLfixed *params))a5_gl_target(542);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetMaterialxv"); abort(); }
 uintptr_t saved=read_x18();
 fn(face, pname, params);
 restore_x18(saved);
}
static void a5_glGetMaterialxvOES(GLenum face, GLenum pname, GLfixed *params) {
 void (*fn)(GLenum face, GLenum pname, GLfixed *params)=(void (*)(GLenum face, GLenum pname, GLfixed *params))a5_gl_target(543);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetMaterialxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(face, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetMemoryObjectParameterivEXT(GLuint memoryObject, GLenum pname, GLint *params) {
 void (*fn)(GLuint memoryObject, GLenum pname, GLint *params)=(void (*)(GLuint memoryObject, GLenum pname, GLint *params))a5_gl_target(544);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetMemoryObjectParameterivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(memoryObject, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetMultisamplefv(GLenum pname, GLuint index, GLfloat *val) {
 void (*fn)(GLenum pname, GLuint index, GLfloat *val)=(void (*)(GLenum pname, GLuint index, GLfloat *val))a5_gl_target(545);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetMultisamplefv"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, index, val);
 restore_x18(saved);
}
static void a5_glGetNextPerfQueryIdINTEL(GLuint queryId, GLuint *nextQueryId) {
 void (*fn)(GLuint queryId, GLuint *nextQueryId)=(void (*)(GLuint queryId, GLuint *nextQueryId))a5_gl_target(546);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetNextPerfQueryIdINTEL"); abort(); }
 uintptr_t saved=read_x18();
 fn(queryId, nextQueryId);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetObjectLabel(GLenum identifier, GLuint name, GLsizei bufSize, GLsizei *length, GLchar *label) {
 void (*fn)(GLenum identifier, GLuint name, GLsizei bufSize, GLsizei *length, GLchar *label)=(void (*)(GLenum identifier, GLuint name, GLsizei bufSize, GLsizei *length, GLchar *label))a5_gl_target(547);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetObjectLabel"); abort(); }
 uintptr_t saved=read_x18();
 fn(identifier, name, bufSize, length, label);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetObjectLabelEXT(GLenum type, GLuint object, GLsizei bufSize, GLsizei *length, GLchar *label) {
 void (*fn)(GLenum type, GLuint object, GLsizei bufSize, GLsizei *length, GLchar *label)=(void (*)(GLenum type, GLuint object, GLsizei bufSize, GLsizei *length, GLchar *label))a5_gl_target(548);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetObjectLabelEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(type, object, bufSize, length, label);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetObjectLabelKHR(GLenum identifier, GLuint name, GLsizei bufSize, GLsizei *length, GLchar *label) {
 void (*fn)(GLenum identifier, GLuint name, GLsizei bufSize, GLsizei *length, GLchar *label)=(void (*)(GLenum identifier, GLuint name, GLsizei bufSize, GLsizei *length, GLchar *label))a5_gl_target(549);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetObjectLabelKHR"); abort(); }
 uintptr_t saved=read_x18();
 fn(identifier, name, bufSize, length, label);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetObjectPtrLabel(const void *ptr, GLsizei bufSize, GLsizei *length, GLchar *label) {
 void (*fn)(const void *ptr, GLsizei bufSize, GLsizei *length, GLchar *label)=(void (*)(const void *ptr, GLsizei bufSize, GLsizei *length, GLchar *label))a5_gl_target(550);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetObjectPtrLabel"); abort(); }
 uintptr_t saved=read_x18();
 fn(ptr, bufSize, length, label);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetObjectPtrLabelKHR(const void *ptr, GLsizei bufSize, GLsizei *length, GLchar *label) {
 void (*fn)(const void *ptr, GLsizei bufSize, GLsizei *length, GLchar *label)=(void (*)(const void *ptr, GLsizei bufSize, GLsizei *length, GLchar *label))a5_gl_target(551);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetObjectPtrLabelKHR"); abort(); }
 uintptr_t saved=read_x18();
 fn(ptr, bufSize, length, label);
 restore_x18(saved);
}
static void a5_glGetPathColorGenfvNV(GLenum color, GLenum pname, GLfloat *value) {
 void (*fn)(GLenum color, GLenum pname, GLfloat *value)=(void (*)(GLenum color, GLenum pname, GLfloat *value))a5_gl_target(552);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPathColorGenfvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(color, pname, value);
 restore_x18(saved);
}
static void a5_glGetPathColorGenivNV(GLenum color, GLenum pname, GLint *value) {
 void (*fn)(GLenum color, GLenum pname, GLint *value)=(void (*)(GLenum color, GLenum pname, GLint *value))a5_gl_target(553);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPathColorGenivNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(color, pname, value);
 restore_x18(saved);
}
static void a5_glGetPathCommandsNV(GLuint path, GLubyte *commands) {
 void (*fn)(GLuint path, GLubyte *commands)=(void (*)(GLuint path, GLubyte *commands))a5_gl_target(554);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPathCommandsNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, commands);
 restore_x18(saved);
}
static void a5_glGetPathCoordsNV(GLuint path, GLfloat *coords) {
 void (*fn)(GLuint path, GLfloat *coords)=(void (*)(GLuint path, GLfloat *coords))a5_gl_target(555);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPathCoordsNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, coords);
 restore_x18(saved);
}
static void a5_glGetPathDashArrayNV(GLuint path, GLfloat *dashArray) {
 void (*fn)(GLuint path, GLfloat *dashArray)=(void (*)(GLuint path, GLfloat *dashArray))a5_gl_target(556);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPathDashArrayNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, dashArray);
 restore_x18(saved);
}
static GLfloat a5_glGetPathLengthNV(GLuint path, GLsizei startSegment, GLsizei numSegments) {
 GLfloat (*fn)(GLuint path, GLsizei startSegment, GLsizei numSegments)=(GLfloat (*)(GLuint path, GLsizei startSegment, GLsizei numSegments))a5_gl_target(557);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPathLengthNV"); abort(); }
 uintptr_t saved=read_x18();
 GLfloat result=fn(path, startSegment, numSegments);
 restore_x18(saved);
 return result;
}
static void a5_glGetPathMetricRangeNV(GLbitfield metricQueryMask, GLuint firstPathName, GLsizei numPaths, GLsizei stride, GLfloat *metrics) {
 void (*fn)(GLbitfield metricQueryMask, GLuint firstPathName, GLsizei numPaths, GLsizei stride, GLfloat *metrics)=(void (*)(GLbitfield metricQueryMask, GLuint firstPathName, GLsizei numPaths, GLsizei stride, GLfloat *metrics))a5_gl_target(558);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPathMetricRangeNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(metricQueryMask, firstPathName, numPaths, stride, metrics);
 restore_x18(saved);
}
static void a5_glGetPathMetricsNV(GLbitfield metricQueryMask, GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLsizei stride, GLfloat *metrics) {
 void (*fn)(GLbitfield metricQueryMask, GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLsizei stride, GLfloat *metrics)=(void (*)(GLbitfield metricQueryMask, GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLsizei stride, GLfloat *metrics))a5_gl_target(559);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPathMetricsNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(metricQueryMask, numPaths, pathNameType, paths, pathBase, stride, metrics);
 restore_x18(saved);
}
static void a5_glGetPathParameterfvNV(GLuint path, GLenum pname, GLfloat *value) {
 void (*fn)(GLuint path, GLenum pname, GLfloat *value)=(void (*)(GLuint path, GLenum pname, GLfloat *value))a5_gl_target(560);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPathParameterfvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, pname, value);
 restore_x18(saved);
}
static void a5_glGetPathParameterivNV(GLuint path, GLenum pname, GLint *value) {
 void (*fn)(GLuint path, GLenum pname, GLint *value)=(void (*)(GLuint path, GLenum pname, GLint *value))a5_gl_target(561);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPathParameterivNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, pname, value);
 restore_x18(saved);
}
static void a5_glGetPathSpacingNV(GLenum pathListMode, GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLfloat advanceScale, GLfloat kerningScale, GLenum transformType, GLfloat *returnedSpacing) {
 void (*fn)(GLenum pathListMode, GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLfloat advanceScale, GLfloat kerningScale, GLenum transformType, GLfloat *returnedSpacing)=(void (*)(GLenum pathListMode, GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLfloat advanceScale, GLfloat kerningScale, GLenum transformType, GLfloat *returnedSpacing))a5_gl_target(562);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPathSpacingNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(pathListMode, numPaths, pathNameType, paths, pathBase, advanceScale, kerningScale, transformType, returnedSpacing);
 restore_x18(saved);
}
static void a5_glGetPathTexGenfvNV(GLenum texCoordSet, GLenum pname, GLfloat *value) {
 void (*fn)(GLenum texCoordSet, GLenum pname, GLfloat *value)=(void (*)(GLenum texCoordSet, GLenum pname, GLfloat *value))a5_gl_target(563);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPathTexGenfvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(texCoordSet, pname, value);
 restore_x18(saved);
}
static void a5_glGetPathTexGenivNV(GLenum texCoordSet, GLenum pname, GLint *value) {
 void (*fn)(GLenum texCoordSet, GLenum pname, GLint *value)=(void (*)(GLenum texCoordSet, GLenum pname, GLint *value))a5_gl_target(564);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPathTexGenivNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(texCoordSet, pname, value);
 restore_x18(saved);
}
static void a5_glGetPerfCounterInfoINTEL(GLuint queryId, GLuint counterId, GLuint counterNameLength, GLchar *counterName, GLuint counterDescLength, GLchar *counterDesc, GLuint *counterOffset, GLuint *counterDataSize, GLuint *counterTypeEnum, GLuint *counterDataTypeEnum, GLuint64 *rawCounterMaxValue) {
 void (*fn)(GLuint queryId, GLuint counterId, GLuint counterNameLength, GLchar *counterName, GLuint counterDescLength, GLchar *counterDesc, GLuint *counterOffset, GLuint *counterDataSize, GLuint *counterTypeEnum, GLuint *counterDataTypeEnum, GLuint64 *rawCounterMaxValue)=(void (*)(GLuint queryId, GLuint counterId, GLuint counterNameLength, GLchar *counterName, GLuint counterDescLength, GLchar *counterDesc, GLuint *counterOffset, GLuint *counterDataSize, GLuint *counterTypeEnum, GLuint *counterDataTypeEnum, GLuint64 *rawCounterMaxValue))a5_gl_target(565);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPerfCounterInfoINTEL"); abort(); }
 uintptr_t saved=read_x18();
 fn(queryId, counterId, counterNameLength, counterName, counterDescLength, counterDesc, counterOffset, counterDataSize, counterTypeEnum, counterDataTypeEnum, rawCounterMaxValue);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetPerfMonitorCounterDataAMD(GLuint monitor, GLenum pname, GLsizei dataSize, GLuint *data, GLint *bytesWritten) {
 void (*fn)(GLuint monitor, GLenum pname, GLsizei dataSize, GLuint *data, GLint *bytesWritten)=(void (*)(GLuint monitor, GLenum pname, GLsizei dataSize, GLuint *data, GLint *bytesWritten))a5_gl_target(566);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPerfMonitorCounterDataAMD"); abort(); }
 uintptr_t saved=read_x18();
 fn(monitor, pname, dataSize, data, bytesWritten);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetPerfMonitorCounterInfoAMD(GLuint group, GLuint counter, GLenum pname, void *data) {
 void (*fn)(GLuint group, GLuint counter, GLenum pname, void *data)=(void (*)(GLuint group, GLuint counter, GLenum pname, void *data))a5_gl_target(567);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPerfMonitorCounterInfoAMD"); abort(); }
 uintptr_t saved=read_x18();
 fn(group, counter, pname, data);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetPerfMonitorCounterStringAMD(GLuint group, GLuint counter, GLsizei bufSize, GLsizei *length, GLchar *counterString) {
 void (*fn)(GLuint group, GLuint counter, GLsizei bufSize, GLsizei *length, GLchar *counterString)=(void (*)(GLuint group, GLuint counter, GLsizei bufSize, GLsizei *length, GLchar *counterString))a5_gl_target(568);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPerfMonitorCounterStringAMD"); abort(); }
 uintptr_t saved=read_x18();
 fn(group, counter, bufSize, length, counterString);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetPerfMonitorCountersAMD(GLuint group, GLint *numCounters, GLint *maxActiveCounters, GLsizei counterSize, GLuint *counters) {
 void (*fn)(GLuint group, GLint *numCounters, GLint *maxActiveCounters, GLsizei counterSize, GLuint *counters)=(void (*)(GLuint group, GLint *numCounters, GLint *maxActiveCounters, GLsizei counterSize, GLuint *counters))a5_gl_target(569);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPerfMonitorCountersAMD"); abort(); }
 uintptr_t saved=read_x18();
 fn(group, numCounters, maxActiveCounters, counterSize, counters);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetPerfMonitorGroupStringAMD(GLuint group, GLsizei bufSize, GLsizei *length, GLchar *groupString) {
 void (*fn)(GLuint group, GLsizei bufSize, GLsizei *length, GLchar *groupString)=(void (*)(GLuint group, GLsizei bufSize, GLsizei *length, GLchar *groupString))a5_gl_target(570);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPerfMonitorGroupStringAMD"); abort(); }
 uintptr_t saved=read_x18();
 fn(group, bufSize, length, groupString);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetPerfMonitorGroupsAMD(GLint *numGroups, GLsizei groupsSize, GLuint *groups) {
 void (*fn)(GLint *numGroups, GLsizei groupsSize, GLuint *groups)=(void (*)(GLint *numGroups, GLsizei groupsSize, GLuint *groups))a5_gl_target(571);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPerfMonitorGroupsAMD"); abort(); }
 uintptr_t saved=read_x18();
 fn(numGroups, groupsSize, groups);
 restore_x18(saved);
}
static void a5_glGetPerfQueryDataINTEL(GLuint queryHandle, GLuint flags, GLsizei dataSize, void *data, GLuint *bytesWritten) {
 void (*fn)(GLuint queryHandle, GLuint flags, GLsizei dataSize, void *data, GLuint *bytesWritten)=(void (*)(GLuint queryHandle, GLuint flags, GLsizei dataSize, void *data, GLuint *bytesWritten))a5_gl_target(572);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPerfQueryDataINTEL"); abort(); }
 uintptr_t saved=read_x18();
 fn(queryHandle, flags, dataSize, data, bytesWritten);
 restore_x18(saved);
}
static void a5_glGetPerfQueryIdByNameINTEL(GLchar *queryName, GLuint *queryId) {
 void (*fn)(GLchar *queryName, GLuint *queryId)=(void (*)(GLchar *queryName, GLuint *queryId))a5_gl_target(573);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPerfQueryIdByNameINTEL"); abort(); }
 uintptr_t saved=read_x18();
 fn(queryName, queryId);
 restore_x18(saved);
}
static void a5_glGetPerfQueryInfoINTEL(GLuint queryId, GLuint queryNameLength, GLchar *queryName, GLuint *dataSize, GLuint *noCounters, GLuint *noInstances, GLuint *capsMask) {
 void (*fn)(GLuint queryId, GLuint queryNameLength, GLchar *queryName, GLuint *dataSize, GLuint *noCounters, GLuint *noInstances, GLuint *capsMask)=(void (*)(GLuint queryId, GLuint queryNameLength, GLchar *queryName, GLuint *dataSize, GLuint *noCounters, GLuint *noInstances, GLuint *capsMask))a5_gl_target(574);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPerfQueryInfoINTEL"); abort(); }
 uintptr_t saved=read_x18();
 fn(queryId, queryNameLength, queryName, dataSize, noCounters, noInstances, capsMask);
 restore_x18(saved);
}
static void a5_glGetPixelMapxv(GLenum map, GLint size, GLfixed *values) {
 void (*fn)(GLenum map, GLint size, GLfixed *values)=(void (*)(GLenum map, GLint size, GLfixed *values))a5_gl_target(575);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPixelMapxv"); abort(); }
 uintptr_t saved=read_x18();
 fn(map, size, values);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetPointerv(GLenum pname, void **params) {
 void (*fn)(GLenum pname, void **params)=(void (*)(GLenum pname, void **params))a5_gl_target(576);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPointerv"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetPointervKHR(GLenum pname, void **params) {
 void (*fn)(GLenum pname, void **params)=(void (*)(GLenum pname, void **params))a5_gl_target(577);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetPointervKHR"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetProgramBinary(GLuint program, GLsizei bufSize, GLsizei *length, GLenum *binaryFormat, void *binary) {
 void (*fn)(GLuint program, GLsizei bufSize, GLsizei *length, GLenum *binaryFormat, void *binary)=(void (*)(GLuint program, GLsizei bufSize, GLsizei *length, GLenum *binaryFormat, void *binary))a5_gl_target(578);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetProgramBinary"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, bufSize, length, binaryFormat, binary);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetProgramBinaryOES(GLuint program, GLsizei bufSize, GLsizei *length, GLenum *binaryFormat, void *binary) {
 void (*fn)(GLuint program, GLsizei bufSize, GLsizei *length, GLenum *binaryFormat, void *binary)=(void (*)(GLuint program, GLsizei bufSize, GLsizei *length, GLenum *binaryFormat, void *binary))a5_gl_target(579);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetProgramBinaryOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, bufSize, length, binaryFormat, binary);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetProgramInfoLog(GLuint program, GLsizei bufSize, GLsizei *length, GLchar *infoLog) {
 void (*fn)(GLuint program, GLsizei bufSize, GLsizei *length, GLchar *infoLog)=(void (*)(GLuint program, GLsizei bufSize, GLsizei *length, GLchar *infoLog))a5_gl_target(580);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetProgramInfoLog"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, bufSize, length, infoLog);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetProgramInterfaceiv(GLuint program, GLenum programInterface, GLenum pname, GLint *params) {
 void (*fn)(GLuint program, GLenum programInterface, GLenum pname, GLint *params)=(void (*)(GLuint program, GLenum programInterface, GLenum pname, GLint *params))a5_gl_target(581);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetProgramInterfaceiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, programInterface, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetProgramPipelineInfoLog(GLuint pipeline, GLsizei bufSize, GLsizei *length, GLchar *infoLog) {
 void (*fn)(GLuint pipeline, GLsizei bufSize, GLsizei *length, GLchar *infoLog)=(void (*)(GLuint pipeline, GLsizei bufSize, GLsizei *length, GLchar *infoLog))a5_gl_target(582);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetProgramPipelineInfoLog"); abort(); }
 uintptr_t saved=read_x18();
 fn(pipeline, bufSize, length, infoLog);
 restore_x18(saved);
}
static void a5_glGetProgramPipelineInfoLogEXT(GLuint pipeline, GLsizei bufSize, GLsizei *length, GLchar *infoLog) {
 void (*fn)(GLuint pipeline, GLsizei bufSize, GLsizei *length, GLchar *infoLog)=(void (*)(GLuint pipeline, GLsizei bufSize, GLsizei *length, GLchar *infoLog))a5_gl_target(583);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetProgramPipelineInfoLogEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(pipeline, bufSize, length, infoLog);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetProgramPipelineiv(GLuint pipeline, GLenum pname, GLint *params) {
 void (*fn)(GLuint pipeline, GLenum pname, GLint *params)=(void (*)(GLuint pipeline, GLenum pname, GLint *params))a5_gl_target(584);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetProgramPipelineiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(pipeline, pname, params);
 restore_x18(saved);
}
static void a5_glGetProgramPipelineivEXT(GLuint pipeline, GLenum pname, GLint *params) {
 void (*fn)(GLuint pipeline, GLenum pname, GLint *params)=(void (*)(GLuint pipeline, GLenum pname, GLint *params))a5_gl_target(585);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetProgramPipelineivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(pipeline, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) GLuint glGetProgramResourceIndex(GLuint program, GLenum programInterface, const GLchar *name) {
 GLuint (*fn)(GLuint program, GLenum programInterface, const GLchar *name)=(GLuint (*)(GLuint program, GLenum programInterface, const GLchar *name))a5_gl_target(586);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetProgramResourceIndex"); abort(); }
 uintptr_t saved=read_x18();
 GLuint result=fn(program, programInterface, name);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLint glGetProgramResourceLocation(GLuint program, GLenum programInterface, const GLchar *name) {
 GLint (*fn)(GLuint program, GLenum programInterface, const GLchar *name)=(GLint (*)(GLuint program, GLenum programInterface, const GLchar *name))a5_gl_target(587);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetProgramResourceLocation"); abort(); }
 uintptr_t saved=read_x18();
 GLint result=fn(program, programInterface, name);
 restore_x18(saved);
 return result;
}
static GLint a5_glGetProgramResourceLocationIndexEXT(GLuint program, GLenum programInterface, const GLchar *name) {
 GLint (*fn)(GLuint program, GLenum programInterface, const GLchar *name)=(GLint (*)(GLuint program, GLenum programInterface, const GLchar *name))a5_gl_target(588);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetProgramResourceLocationIndexEXT"); abort(); }
 uintptr_t saved=read_x18();
 GLint result=fn(program, programInterface, name);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glGetProgramResourceName(GLuint program, GLenum programInterface, GLuint index, GLsizei bufSize, GLsizei *length, GLchar *name) {
 void (*fn)(GLuint program, GLenum programInterface, GLuint index, GLsizei bufSize, GLsizei *length, GLchar *name)=(void (*)(GLuint program, GLenum programInterface, GLuint index, GLsizei bufSize, GLsizei *length, GLchar *name))a5_gl_target(589);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetProgramResourceName"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, programInterface, index, bufSize, length, name);
 restore_x18(saved);
}
static void a5_glGetProgramResourcefvNV(GLuint program, GLenum programInterface, GLuint index, GLsizei propCount, const GLenum *props, GLsizei bufSize, GLsizei *length, GLfloat *params) {
 void (*fn)(GLuint program, GLenum programInterface, GLuint index, GLsizei propCount, const GLenum *props, GLsizei bufSize, GLsizei *length, GLfloat *params)=(void (*)(GLuint program, GLenum programInterface, GLuint index, GLsizei propCount, const GLenum *props, GLsizei bufSize, GLsizei *length, GLfloat *params))a5_gl_target(590);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetProgramResourcefvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, programInterface, index, propCount, props, bufSize, length, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetProgramResourceiv(GLuint program, GLenum programInterface, GLuint index, GLsizei propCount, const GLenum *props, GLsizei bufSize, GLsizei *length, GLint *params) {
 void (*fn)(GLuint program, GLenum programInterface, GLuint index, GLsizei propCount, const GLenum *props, GLsizei bufSize, GLsizei *length, GLint *params)=(void (*)(GLuint program, GLenum programInterface, GLuint index, GLsizei propCount, const GLenum *props, GLsizei bufSize, GLsizei *length, GLint *params))a5_gl_target(591);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetProgramResourceiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, programInterface, index, propCount, props, bufSize, length, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetProgramiv(GLuint program, GLenum pname, GLint *params) {
 void (*fn)(GLuint program, GLenum pname, GLint *params)=(void (*)(GLuint program, GLenum pname, GLint *params))a5_gl_target(592);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetProgramiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, pname, params);
 restore_x18(saved);
 if(pname==0x8b82) a5_gl_record("ProgramLink",program,*params,0,0,0,0);
}
__attribute__((visibility("default"))) void glGetQueryObjecti64vEXT(GLuint id, GLenum pname, GLint64 *params) {
 void (*fn)(GLuint id, GLenum pname, GLint64 *params)=(void (*)(GLuint id, GLenum pname, GLint64 *params))a5_gl_target(593);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetQueryObjecti64vEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(id, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetQueryObjectivEXT(GLuint id, GLenum pname, GLint *params) {
 void (*fn)(GLuint id, GLenum pname, GLint *params)=(void (*)(GLuint id, GLenum pname, GLint *params))a5_gl_target(594);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetQueryObjectivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(id, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetQueryObjectui64vEXT(GLuint id, GLenum pname, GLuint64 *params) {
 void (*fn)(GLuint id, GLenum pname, GLuint64 *params)=(void (*)(GLuint id, GLenum pname, GLuint64 *params))a5_gl_target(595);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetQueryObjectui64vEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(id, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetQueryObjectuiv(GLuint id, GLenum pname, GLuint *params) {
 void (*fn)(GLuint id, GLenum pname, GLuint *params)=(void (*)(GLuint id, GLenum pname, GLuint *params))a5_gl_target(596);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetQueryObjectuiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(id, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetQueryObjectuivEXT(GLuint id, GLenum pname, GLuint *params) {
 void (*fn)(GLuint id, GLenum pname, GLuint *params)=(void (*)(GLuint id, GLenum pname, GLuint *params))a5_gl_target(597);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetQueryObjectuivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(id, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetQueryiv(GLenum target, GLenum pname, GLint *params) {
 void (*fn)(GLenum target, GLenum pname, GLint *params)=(void (*)(GLenum target, GLenum pname, GLint *params))a5_gl_target(598);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetQueryiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetQueryivEXT(GLenum target, GLenum pname, GLint *params) {
 void (*fn)(GLenum target, GLenum pname, GLint *params)=(void (*)(GLenum target, GLenum pname, GLint *params))a5_gl_target(599);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetQueryivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetRenderbufferParameteriv(GLenum target, GLenum pname, GLint *params) {
 void (*fn)(GLenum target, GLenum pname, GLint *params)=(void (*)(GLenum target, GLenum pname, GLint *params))a5_gl_target(600);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetRenderbufferParameteriv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetRenderbufferParameterivOES(GLenum target, GLenum pname, GLint *params) {
 void (*fn)(GLenum target, GLenum pname, GLint *params)=(void (*)(GLenum target, GLenum pname, GLint *params))a5_gl_target(601);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetRenderbufferParameterivOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetSamplerParameterIiv(GLuint sampler, GLenum pname, GLint *params) {
 void (*fn)(GLuint sampler, GLenum pname, GLint *params)=(void (*)(GLuint sampler, GLenum pname, GLint *params))a5_gl_target(602);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetSamplerParameterIiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetSamplerParameterIivEXT(GLuint sampler, GLenum pname, GLint *params) {
 void (*fn)(GLuint sampler, GLenum pname, GLint *params)=(void (*)(GLuint sampler, GLenum pname, GLint *params))a5_gl_target(603);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetSamplerParameterIivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, params);
 restore_x18(saved);
}
static void a5_glGetSamplerParameterIivOES(GLuint sampler, GLenum pname, GLint *params) {
 void (*fn)(GLuint sampler, GLenum pname, GLint *params)=(void (*)(GLuint sampler, GLenum pname, GLint *params))a5_gl_target(604);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetSamplerParameterIivOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetSamplerParameterIuiv(GLuint sampler, GLenum pname, GLuint *params) {
 void (*fn)(GLuint sampler, GLenum pname, GLuint *params)=(void (*)(GLuint sampler, GLenum pname, GLuint *params))a5_gl_target(605);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetSamplerParameterIuiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetSamplerParameterIuivEXT(GLuint sampler, GLenum pname, GLuint *params) {
 void (*fn)(GLuint sampler, GLenum pname, GLuint *params)=(void (*)(GLuint sampler, GLenum pname, GLuint *params))a5_gl_target(606);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetSamplerParameterIuivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, params);
 restore_x18(saved);
}
static void a5_glGetSamplerParameterIuivOES(GLuint sampler, GLenum pname, GLuint *params) {
 void (*fn)(GLuint sampler, GLenum pname, GLuint *params)=(void (*)(GLuint sampler, GLenum pname, GLuint *params))a5_gl_target(607);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetSamplerParameterIuivOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetSamplerParameterfv(GLuint sampler, GLenum pname, GLfloat *params) {
 void (*fn)(GLuint sampler, GLenum pname, GLfloat *params)=(void (*)(GLuint sampler, GLenum pname, GLfloat *params))a5_gl_target(608);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetSamplerParameterfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetSamplerParameteriv(GLuint sampler, GLenum pname, GLint *params) {
 void (*fn)(GLuint sampler, GLenum pname, GLint *params)=(void (*)(GLuint sampler, GLenum pname, GLint *params))a5_gl_target(609);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetSamplerParameteriv"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, params);
 restore_x18(saved);
}
static void a5_glGetSemaphoreParameterui64vEXT(GLuint semaphore, GLenum pname, GLuint64 *params) {
 void (*fn)(GLuint semaphore, GLenum pname, GLuint64 *params)=(void (*)(GLuint semaphore, GLenum pname, GLuint64 *params))a5_gl_target(610);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetSemaphoreParameterui64vEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(semaphore, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetShaderInfoLog(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *infoLog) {
 void (*fn)(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *infoLog)=(void (*)(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *infoLog))a5_gl_target(611);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetShaderInfoLog"); abort(); }
 uintptr_t saved=read_x18();
 fn(shader, bufSize, length, infoLog);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetShaderPrecisionFormat(GLenum shadertype, GLenum precisiontype, GLint *range, GLint *precision) {
 void (*fn)(GLenum shadertype, GLenum precisiontype, GLint *range, GLint *precision)=(void (*)(GLenum shadertype, GLenum precisiontype, GLint *range, GLint *precision))a5_gl_target(612);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetShaderPrecisionFormat"); abort(); }
 uintptr_t saved=read_x18();
 fn(shadertype, precisiontype, range, precision);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetShaderSource(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *source) {
 void (*fn)(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *source)=(void (*)(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *source))a5_gl_target(613);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetShaderSource"); abort(); }
 uintptr_t saved=read_x18();
 fn(shader, bufSize, length, source);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetShaderiv(GLuint shader, GLenum pname, GLint *params) {
 void (*fn)(GLuint shader, GLenum pname, GLint *params)=(void (*)(GLuint shader, GLenum pname, GLint *params))a5_gl_target(614);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetShaderiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(shader, pname, params);
 restore_x18(saved);
 if(pname==0x8b81) a5_gl_record("ShaderCompile",shader,*params,0,0,0,0);
}
__attribute__((visibility("default"))) const GLubyte * glGetString(GLenum name) {
 const GLubyte * (*fn)(GLenum name)=(const GLubyte * (*)(GLenum name))a5_gl_target(615);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetString"); abort(); }
 uintptr_t saved=read_x18();
 const GLubyte * result=fn(name);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) const GLubyte * glGetStringi(GLenum name, GLuint index) {
 const GLubyte * (*fn)(GLenum name, GLuint index)=(const GLubyte * (*)(GLenum name, GLuint index))a5_gl_target(616);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetStringi"); abort(); }
 uintptr_t saved=read_x18();
 const GLubyte * result=fn(name, index);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glGetSynciv(GLsync sync, GLenum pname, GLsizei bufSize, GLsizei *length, GLint *values) {
 void (*fn)(GLsync sync, GLenum pname, GLsizei bufSize, GLsizei *length, GLint *values)=(void (*)(GLsync sync, GLenum pname, GLsizei bufSize, GLsizei *length, GLint *values))a5_gl_target(617);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetSynciv"); abort(); }
 uintptr_t saved=read_x18();
 fn(sync, pname, bufSize, length, values);
 restore_x18(saved);
}
static void a5_glGetSyncivAPPLE(GLsync sync, GLenum pname, GLsizei bufSize, GLsizei *length, GLint *values) {
 void (*fn)(GLsync sync, GLenum pname, GLsizei bufSize, GLsizei *length, GLint *values)=(void (*)(GLsync sync, GLenum pname, GLsizei bufSize, GLsizei *length, GLint *values))a5_gl_target(618);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetSyncivAPPLE"); abort(); }
 uintptr_t saved=read_x18();
 fn(sync, pname, bufSize, length, values);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetTexEnvfv(GLenum target, GLenum pname, GLfloat *params) {
 void (*fn)(GLenum target, GLenum pname, GLfloat *params)=(void (*)(GLenum target, GLenum pname, GLfloat *params))a5_gl_target(619);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexEnvfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetTexEnviv(GLenum target, GLenum pname, GLint *params) {
 void (*fn)(GLenum target, GLenum pname, GLint *params)=(void (*)(GLenum target, GLenum pname, GLint *params))a5_gl_target(620);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexEnviv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetTexEnvxv(GLenum target, GLenum pname, GLfixed *params) {
 void (*fn)(GLenum target, GLenum pname, GLfixed *params)=(void (*)(GLenum target, GLenum pname, GLfixed *params))a5_gl_target(621);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexEnvxv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
static void a5_glGetTexEnvxvOES(GLenum target, GLenum pname, GLfixed *params) {
 void (*fn)(GLenum target, GLenum pname, GLfixed *params)=(void (*)(GLenum target, GLenum pname, GLfixed *params))a5_gl_target(622);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexEnvxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetTexGenfvOES(GLenum coord, GLenum pname, GLfloat *params) {
 void (*fn)(GLenum coord, GLenum pname, GLfloat *params)=(void (*)(GLenum coord, GLenum pname, GLfloat *params))a5_gl_target(623);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexGenfvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coord, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetTexGenivOES(GLenum coord, GLenum pname, GLint *params) {
 void (*fn)(GLenum coord, GLenum pname, GLint *params)=(void (*)(GLenum coord, GLenum pname, GLint *params))a5_gl_target(624);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexGenivOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coord, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetTexGenxvOES(GLenum coord, GLenum pname, GLfixed *params) {
 void (*fn)(GLenum coord, GLenum pname, GLfixed *params)=(void (*)(GLenum coord, GLenum pname, GLfixed *params))a5_gl_target(625);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexGenxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coord, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetTexLevelParameterfv(GLenum target, GLint level, GLenum pname, GLfloat *params) {
 void (*fn)(GLenum target, GLint level, GLenum pname, GLfloat *params)=(void (*)(GLenum target, GLint level, GLenum pname, GLfloat *params))a5_gl_target(626);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexLevelParameterfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetTexLevelParameteriv(GLenum target, GLint level, GLenum pname, GLint *params) {
 void (*fn)(GLenum target, GLint level, GLenum pname, GLint *params)=(void (*)(GLenum target, GLint level, GLenum pname, GLint *params))a5_gl_target(627);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexLevelParameteriv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, pname, params);
 restore_x18(saved);
}
static void a5_glGetTexLevelParameterxvOES(GLenum target, GLint level, GLenum pname, GLfixed *params) {
 void (*fn)(GLenum target, GLint level, GLenum pname, GLfixed *params)=(void (*)(GLenum target, GLint level, GLenum pname, GLfixed *params))a5_gl_target(628);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexLevelParameterxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetTexParameterIiv(GLenum target, GLenum pname, GLint *params) {
 void (*fn)(GLenum target, GLenum pname, GLint *params)=(void (*)(GLenum target, GLenum pname, GLint *params))a5_gl_target(629);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexParameterIiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetTexParameterIivEXT(GLenum target, GLenum pname, GLint *params) {
 void (*fn)(GLenum target, GLenum pname, GLint *params)=(void (*)(GLenum target, GLenum pname, GLint *params))a5_gl_target(630);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexParameterIivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
static void a5_glGetTexParameterIivOES(GLenum target, GLenum pname, GLint *params) {
 void (*fn)(GLenum target, GLenum pname, GLint *params)=(void (*)(GLenum target, GLenum pname, GLint *params))a5_gl_target(631);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexParameterIivOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetTexParameterIuiv(GLenum target, GLenum pname, GLuint *params) {
 void (*fn)(GLenum target, GLenum pname, GLuint *params)=(void (*)(GLenum target, GLenum pname, GLuint *params))a5_gl_target(632);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexParameterIuiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetTexParameterIuivEXT(GLenum target, GLenum pname, GLuint *params) {
 void (*fn)(GLenum target, GLenum pname, GLuint *params)=(void (*)(GLenum target, GLenum pname, GLuint *params))a5_gl_target(633);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexParameterIuivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
static void a5_glGetTexParameterIuivOES(GLenum target, GLenum pname, GLuint *params) {
 void (*fn)(GLenum target, GLenum pname, GLuint *params)=(void (*)(GLenum target, GLenum pname, GLuint *params))a5_gl_target(634);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexParameterIuivOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetTexParameterfv(GLenum target, GLenum pname, GLfloat *params) {
 void (*fn)(GLenum target, GLenum pname, GLfloat *params)=(void (*)(GLenum target, GLenum pname, GLfloat *params))a5_gl_target(635);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexParameterfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetTexParameteriv(GLenum target, GLenum pname, GLint *params) {
 void (*fn)(GLenum target, GLenum pname, GLint *params)=(void (*)(GLenum target, GLenum pname, GLint *params))a5_gl_target(636);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexParameteriv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetTexParameterxv(GLenum target, GLenum pname, GLfixed *params) {
 void (*fn)(GLenum target, GLenum pname, GLfixed *params)=(void (*)(GLenum target, GLenum pname, GLfixed *params))a5_gl_target(637);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexParameterxv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
static void a5_glGetTexParameterxvOES(GLenum target, GLenum pname, GLfixed *params) {
 void (*fn)(GLenum target, GLenum pname, GLfixed *params)=(void (*)(GLenum target, GLenum pname, GLfixed *params))a5_gl_target(638);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTexParameterxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
static GLuint64 a5_glGetTextureHandleIMG(GLuint texture) {
 GLuint64 (*fn)(GLuint texture)=(GLuint64 (*)(GLuint texture))a5_gl_target(639);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTextureHandleIMG"); abort(); }
 uintptr_t saved=read_x18();
 GLuint64 result=fn(texture);
 restore_x18(saved);
 return result;
}
static GLuint64 a5_glGetTextureHandleNV(GLuint texture) {
 GLuint64 (*fn)(GLuint texture)=(GLuint64 (*)(GLuint texture))a5_gl_target(640);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTextureHandleNV"); abort(); }
 uintptr_t saved=read_x18();
 GLuint64 result=fn(texture);
 restore_x18(saved);
 return result;
}
static GLuint64 a5_glGetTextureSamplerHandleIMG(GLuint texture, GLuint sampler) {
 GLuint64 (*fn)(GLuint texture, GLuint sampler)=(GLuint64 (*)(GLuint texture, GLuint sampler))a5_gl_target(641);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTextureSamplerHandleIMG"); abort(); }
 uintptr_t saved=read_x18();
 GLuint64 result=fn(texture, sampler);
 restore_x18(saved);
 return result;
}
static GLuint64 a5_glGetTextureSamplerHandleNV(GLuint texture, GLuint sampler) {
 GLuint64 (*fn)(GLuint texture, GLuint sampler)=(GLuint64 (*)(GLuint texture, GLuint sampler))a5_gl_target(642);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTextureSamplerHandleNV"); abort(); }
 uintptr_t saved=read_x18();
 GLuint64 result=fn(texture, sampler);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glGetTransformFeedbackVarying(GLuint program, GLuint index, GLsizei bufSize, GLsizei *length, GLsizei *size, GLenum *type, GLchar *name) {
 void (*fn)(GLuint program, GLuint index, GLsizei bufSize, GLsizei *length, GLsizei *size, GLenum *type, GLchar *name)=(void (*)(GLuint program, GLuint index, GLsizei bufSize, GLsizei *length, GLsizei *size, GLenum *type, GLchar *name))a5_gl_target(643);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTransformFeedbackVarying"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, index, bufSize, length, size, type, name);
 restore_x18(saved);
}
static void a5_glGetTranslatedShaderSourceANGLE(GLuint shader, GLsizei bufsize, GLsizei *length, GLchar *source) {
 void (*fn)(GLuint shader, GLsizei bufsize, GLsizei *length, GLchar *source)=(void (*)(GLuint shader, GLsizei bufsize, GLsizei *length, GLchar *source))a5_gl_target(644);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetTranslatedShaderSourceANGLE"); abort(); }
 uintptr_t saved=read_x18();
 fn(shader, bufsize, length, source);
 restore_x18(saved);
}
__attribute__((visibility("default"))) GLuint glGetUniformBlockIndex(GLuint program, const GLchar *uniformBlockName) {
 GLuint (*fn)(GLuint program, const GLchar *uniformBlockName)=(GLuint (*)(GLuint program, const GLchar *uniformBlockName))a5_gl_target(645);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetUniformBlockIndex"); abort(); }
 uintptr_t saved=read_x18();
 GLuint result=fn(program, uniformBlockName);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glGetUniformIndices(GLuint program, GLsizei uniformCount, const GLchar *const*uniformNames, GLuint *uniformIndices) {
 void (*fn)(GLuint program, GLsizei uniformCount, const GLchar *const*uniformNames, GLuint *uniformIndices)=(void (*)(GLuint program, GLsizei uniformCount, const GLchar *const*uniformNames, GLuint *uniformIndices))a5_gl_target(646);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetUniformIndices"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, uniformCount, uniformNames, uniformIndices);
 restore_x18(saved);
}
__attribute__((visibility("default"))) GLint glGetUniformLocation(GLuint program, const GLchar *name) {
 GLint (*fn)(GLuint program, const GLchar *name)=(GLint (*)(GLuint program, const GLchar *name))a5_gl_target(647);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetUniformLocation"); abort(); }
 uintptr_t saved=read_x18();
 GLint result=fn(program, name);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glGetUniformfv(GLuint program, GLint location, GLfloat *params) {
 void (*fn)(GLuint program, GLint location, GLfloat *params)=(void (*)(GLuint program, GLint location, GLfloat *params))a5_gl_target(648);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetUniformfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, params);
 restore_x18(saved);
}
static void a5_glGetUniformi64vNV(GLuint program, GLint location, GLint64EXT *params) {
 void (*fn)(GLuint program, GLint location, GLint64EXT *params)=(void (*)(GLuint program, GLint location, GLint64EXT *params))a5_gl_target(649);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetUniformi64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetUniformiv(GLuint program, GLint location, GLint *params) {
 void (*fn)(GLuint program, GLint location, GLint *params)=(void (*)(GLuint program, GLint location, GLint *params))a5_gl_target(650);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetUniformiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetUniformuiv(GLuint program, GLint location, GLuint *params) {
 void (*fn)(GLuint program, GLint location, GLuint *params)=(void (*)(GLuint program, GLint location, GLuint *params))a5_gl_target(651);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetUniformuiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetUnsignedBytei_vEXT(GLenum target, GLuint index, GLubyte *data) {
 void (*fn)(GLenum target, GLuint index, GLubyte *data)=(void (*)(GLenum target, GLuint index, GLubyte *data))a5_gl_target(652);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetUnsignedBytei_vEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, index, data);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetUnsignedBytevEXT(GLenum pname, GLubyte *data) {
 void (*fn)(GLenum pname, GLubyte *data)=(void (*)(GLenum pname, GLubyte *data))a5_gl_target(653);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetUnsignedBytevEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, data);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetVertexAttribIiv(GLuint index, GLenum pname, GLint *params) {
 void (*fn)(GLuint index, GLenum pname, GLint *params)=(void (*)(GLuint index, GLenum pname, GLint *params))a5_gl_target(654);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetVertexAttribIiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetVertexAttribIuiv(GLuint index, GLenum pname, GLuint *params) {
 void (*fn)(GLuint index, GLenum pname, GLuint *params)=(void (*)(GLuint index, GLenum pname, GLuint *params))a5_gl_target(655);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetVertexAttribIuiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetVertexAttribPointerv(GLuint index, GLenum pname, void **pointer) {
 void (*fn)(GLuint index, GLenum pname, void **pointer)=(void (*)(GLuint index, GLenum pname, void **pointer))a5_gl_target(656);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetVertexAttribPointerv"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, pname, pointer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetVertexAttribfv(GLuint index, GLenum pname, GLfloat *params) {
 void (*fn)(GLuint index, GLenum pname, GLfloat *params)=(void (*)(GLuint index, GLenum pname, GLfloat *params))a5_gl_target(657);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetVertexAttribfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetVertexAttribiv(GLuint index, GLenum pname, GLint *params) {
 void (*fn)(GLuint index, GLenum pname, GLint *params)=(void (*)(GLuint index, GLenum pname, GLint *params))a5_gl_target(658);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetVertexAttribiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, pname, params);
 restore_x18(saved);
}
static GLVULKANPROCNV a5_glGetVkProcAddrNV(const GLchar *name) {
 GLVULKANPROCNV (*fn)(const GLchar *name)=(GLVULKANPROCNV (*)(const GLchar *name))a5_gl_target(659);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetVkProcAddrNV"); abort(); }
 uintptr_t saved=read_x18();
 GLVULKANPROCNV result=fn(name);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glGetnUniformfv(GLuint program, GLint location, GLsizei bufSize, GLfloat *params) {
 void (*fn)(GLuint program, GLint location, GLsizei bufSize, GLfloat *params)=(void (*)(GLuint program, GLint location, GLsizei bufSize, GLfloat *params))a5_gl_target(660);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetnUniformfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, bufSize, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetnUniformfvEXT(GLuint program, GLint location, GLsizei bufSize, GLfloat *params) {
 void (*fn)(GLuint program, GLint location, GLsizei bufSize, GLfloat *params)=(void (*)(GLuint program, GLint location, GLsizei bufSize, GLfloat *params))a5_gl_target(661);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetnUniformfvEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, bufSize, params);
 restore_x18(saved);
}
static void a5_glGetnUniformfvKHR(GLuint program, GLint location, GLsizei bufSize, GLfloat *params) {
 void (*fn)(GLuint program, GLint location, GLsizei bufSize, GLfloat *params)=(void (*)(GLuint program, GLint location, GLsizei bufSize, GLfloat *params))a5_gl_target(662);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetnUniformfvKHR"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, bufSize, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetnUniformiv(GLuint program, GLint location, GLsizei bufSize, GLint *params) {
 void (*fn)(GLuint program, GLint location, GLsizei bufSize, GLint *params)=(void (*)(GLuint program, GLint location, GLsizei bufSize, GLint *params))a5_gl_target(663);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetnUniformiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, bufSize, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetnUniformivEXT(GLuint program, GLint location, GLsizei bufSize, GLint *params) {
 void (*fn)(GLuint program, GLint location, GLsizei bufSize, GLint *params)=(void (*)(GLuint program, GLint location, GLsizei bufSize, GLint *params))a5_gl_target(664);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetnUniformivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, bufSize, params);
 restore_x18(saved);
}
static void a5_glGetnUniformivKHR(GLuint program, GLint location, GLsizei bufSize, GLint *params) {
 void (*fn)(GLuint program, GLint location, GLsizei bufSize, GLint *params)=(void (*)(GLuint program, GLint location, GLsizei bufSize, GLint *params))a5_gl_target(665);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetnUniformivKHR"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, bufSize, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glGetnUniformuiv(GLuint program, GLint location, GLsizei bufSize, GLuint *params) {
 void (*fn)(GLuint program, GLint location, GLsizei bufSize, GLuint *params)=(void (*)(GLuint program, GLint location, GLsizei bufSize, GLuint *params))a5_gl_target(666);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetnUniformuiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, bufSize, params);
 restore_x18(saved);
}
static void a5_glGetnUniformuivKHR(GLuint program, GLint location, GLsizei bufSize, GLuint *params) {
 void (*fn)(GLuint program, GLint location, GLsizei bufSize, GLuint *params)=(void (*)(GLuint program, GLint location, GLsizei bufSize, GLuint *params))a5_gl_target(667);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glGetnUniformuivKHR"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, bufSize, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glHint(GLenum target, GLenum mode) {
 void (*fn)(GLenum target, GLenum mode)=(void (*)(GLenum target, GLenum mode))a5_gl_target(668);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glHint"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, mode);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glImportMemoryFdEXT(GLuint memory, GLuint64 size, GLenum handleType, GLint fd) {
 void (*fn)(GLuint memory, GLuint64 size, GLenum handleType, GLint fd)=(void (*)(GLuint memory, GLuint64 size, GLenum handleType, GLint fd))a5_gl_target(669);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glImportMemoryFdEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(memory, size, handleType, fd);
 restore_x18(saved);
}
static void a5_glImportMemoryWin32HandleEXT(GLuint memory, GLuint64 size, GLenum handleType, void *handle) {
 void (*fn)(GLuint memory, GLuint64 size, GLenum handleType, void *handle)=(void (*)(GLuint memory, GLuint64 size, GLenum handleType, void *handle))a5_gl_target(670);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glImportMemoryWin32HandleEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(memory, size, handleType, handle);
 restore_x18(saved);
}
static void a5_glImportMemoryWin32NameEXT(GLuint memory, GLuint64 size, GLenum handleType, const void *name) {
 void (*fn)(GLuint memory, GLuint64 size, GLenum handleType, const void *name)=(void (*)(GLuint memory, GLuint64 size, GLenum handleType, const void *name))a5_gl_target(671);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glImportMemoryWin32NameEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(memory, size, handleType, name);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glImportSemaphoreFdEXT(GLuint semaphore, GLenum handleType, GLint fd) {
 void (*fn)(GLuint semaphore, GLenum handleType, GLint fd)=(void (*)(GLuint semaphore, GLenum handleType, GLint fd))a5_gl_target(672);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glImportSemaphoreFdEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(semaphore, handleType, fd);
 restore_x18(saved);
}
static void a5_glImportSemaphoreWin32HandleEXT(GLuint semaphore, GLenum handleType, void *handle) {
 void (*fn)(GLuint semaphore, GLenum handleType, void *handle)=(void (*)(GLuint semaphore, GLenum handleType, void *handle))a5_gl_target(673);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glImportSemaphoreWin32HandleEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(semaphore, handleType, handle);
 restore_x18(saved);
}
static void a5_glImportSemaphoreWin32NameEXT(GLuint semaphore, GLenum handleType, const void *name) {
 void (*fn)(GLuint semaphore, GLenum handleType, const void *name)=(void (*)(GLuint semaphore, GLenum handleType, const void *name))a5_gl_target(674);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glImportSemaphoreWin32NameEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(semaphore, handleType, name);
 restore_x18(saved);
}
static void a5_glIndexxOES(GLfixed component) {
 void (*fn)(GLfixed component)=(void (*)(GLfixed component))a5_gl_target(675);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIndexxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(component);
 restore_x18(saved);
}
static void a5_glIndexxvOES(const GLfixed *component) {
 void (*fn)(const GLfixed *component)=(void (*)(const GLfixed *component))a5_gl_target(676);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIndexxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(component);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glInsertEventMarkerEXT(GLsizei length, const GLchar *marker) {
 void (*fn)(GLsizei length, const GLchar *marker)=(void (*)(GLsizei length, const GLchar *marker))a5_gl_target(677);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glInsertEventMarkerEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(length, marker);
 restore_x18(saved);
}
static void a5_glInterpolatePathsNV(GLuint resultPath, GLuint pathA, GLuint pathB, GLfloat weight) {
 void (*fn)(GLuint resultPath, GLuint pathA, GLuint pathB, GLfloat weight)=(void (*)(GLuint resultPath, GLuint pathA, GLuint pathB, GLfloat weight))a5_gl_target(678);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glInterpolatePathsNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(resultPath, pathA, pathB, weight);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glInvalidateFramebuffer(GLenum target, GLsizei numAttachments, const GLenum *attachments) {
 void (*fn)(GLenum target, GLsizei numAttachments, const GLenum *attachments)=(void (*)(GLenum target, GLsizei numAttachments, const GLenum *attachments))a5_gl_target(679);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glInvalidateFramebuffer"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, numAttachments, attachments);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glInvalidateSubFramebuffer(GLenum target, GLsizei numAttachments, const GLenum *attachments, GLint x, GLint y, GLsizei width, GLsizei height) {
 void (*fn)(GLenum target, GLsizei numAttachments, const GLenum *attachments, GLint x, GLint y, GLsizei width, GLsizei height)=(void (*)(GLenum target, GLsizei numAttachments, const GLenum *attachments, GLint x, GLint y, GLsizei width, GLsizei height))a5_gl_target(680);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glInvalidateSubFramebuffer"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, numAttachments, attachments, x, y, width, height);
 restore_x18(saved);
}
__attribute__((visibility("default"))) GLboolean glIsBuffer(GLuint buffer) {
 GLboolean (*fn)(GLuint buffer)=(GLboolean (*)(GLuint buffer))a5_gl_target(681);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsBuffer"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(buffer);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsEnabled(GLenum cap) {
 GLboolean (*fn)(GLenum cap)=(GLboolean (*)(GLenum cap))a5_gl_target(682);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsEnabled"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(cap);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsEnabledi(GLenum target, GLuint index) {
 GLboolean (*fn)(GLenum target, GLuint index)=(GLboolean (*)(GLenum target, GLuint index))a5_gl_target(683);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsEnabledi"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(target, index);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsEnablediEXT(GLenum target, GLuint index) {
 GLboolean (*fn)(GLenum target, GLuint index)=(GLboolean (*)(GLenum target, GLuint index))a5_gl_target(684);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsEnablediEXT"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(target, index);
 restore_x18(saved);
 return result;
}
static GLboolean a5_glIsEnablediNV(GLenum target, GLuint index) {
 GLboolean (*fn)(GLenum target, GLuint index)=(GLboolean (*)(GLenum target, GLuint index))a5_gl_target(685);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsEnablediNV"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(target, index);
 restore_x18(saved);
 return result;
}
static GLboolean a5_glIsEnablediOES(GLenum target, GLuint index) {
 GLboolean (*fn)(GLenum target, GLuint index)=(GLboolean (*)(GLenum target, GLuint index))a5_gl_target(686);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsEnablediOES"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(target, index);
 restore_x18(saved);
 return result;
}
static GLboolean a5_glIsFenceNV(GLuint fence) {
 GLboolean (*fn)(GLuint fence)=(GLboolean (*)(GLuint fence))a5_gl_target(687);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsFenceNV"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(fence);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsFramebuffer(GLuint framebuffer) {
 GLboolean (*fn)(GLuint framebuffer)=(GLboolean (*)(GLuint framebuffer))a5_gl_target(688);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsFramebuffer"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(framebuffer);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsFramebufferOES(GLuint framebuffer) {
 GLboolean (*fn)(GLuint framebuffer)=(GLboolean (*)(GLuint framebuffer))a5_gl_target(689);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsFramebufferOES"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(framebuffer);
 restore_x18(saved);
 return result;
}
static GLboolean a5_glIsImageHandleResidentNV(GLuint64 handle) {
 GLboolean (*fn)(GLuint64 handle)=(GLboolean (*)(GLuint64 handle))a5_gl_target(690);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsImageHandleResidentNV"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(handle);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsMemoryObjectEXT(GLuint memoryObject) {
 GLboolean (*fn)(GLuint memoryObject)=(GLboolean (*)(GLuint memoryObject))a5_gl_target(691);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsMemoryObjectEXT"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(memoryObject);
 restore_x18(saved);
 return result;
}
static GLboolean a5_glIsPathNV(GLuint path) {
 GLboolean (*fn)(GLuint path)=(GLboolean (*)(GLuint path))a5_gl_target(692);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsPathNV"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(path);
 restore_x18(saved);
 return result;
}
static GLboolean a5_glIsPointInFillPathNV(GLuint path, GLuint mask, GLfloat x, GLfloat y) {
 GLboolean (*fn)(GLuint path, GLuint mask, GLfloat x, GLfloat y)=(GLboolean (*)(GLuint path, GLuint mask, GLfloat x, GLfloat y))a5_gl_target(693);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsPointInFillPathNV"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(path, mask, x, y);
 restore_x18(saved);
 return result;
}
static GLboolean a5_glIsPointInStrokePathNV(GLuint path, GLfloat x, GLfloat y) {
 GLboolean (*fn)(GLuint path, GLfloat x, GLfloat y)=(GLboolean (*)(GLuint path, GLfloat x, GLfloat y))a5_gl_target(694);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsPointInStrokePathNV"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(path, x, y);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsProgram(GLuint program) {
 GLboolean (*fn)(GLuint program)=(GLboolean (*)(GLuint program))a5_gl_target(695);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsProgram"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(program);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsProgramPipeline(GLuint pipeline) {
 GLboolean (*fn)(GLuint pipeline)=(GLboolean (*)(GLuint pipeline))a5_gl_target(696);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsProgramPipeline"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(pipeline);
 restore_x18(saved);
 return result;
}
static GLboolean a5_glIsProgramPipelineEXT(GLuint pipeline) {
 GLboolean (*fn)(GLuint pipeline)=(GLboolean (*)(GLuint pipeline))a5_gl_target(697);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsProgramPipelineEXT"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(pipeline);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsQuery(GLuint id) {
 GLboolean (*fn)(GLuint id)=(GLboolean (*)(GLuint id))a5_gl_target(698);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsQuery"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(id);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsQueryEXT(GLuint id) {
 GLboolean (*fn)(GLuint id)=(GLboolean (*)(GLuint id))a5_gl_target(699);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsQueryEXT"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(id);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsRenderbuffer(GLuint renderbuffer) {
 GLboolean (*fn)(GLuint renderbuffer)=(GLboolean (*)(GLuint renderbuffer))a5_gl_target(700);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsRenderbuffer"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(renderbuffer);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsRenderbufferOES(GLuint renderbuffer) {
 GLboolean (*fn)(GLuint renderbuffer)=(GLboolean (*)(GLuint renderbuffer))a5_gl_target(701);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsRenderbufferOES"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(renderbuffer);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsSampler(GLuint sampler) {
 GLboolean (*fn)(GLuint sampler)=(GLboolean (*)(GLuint sampler))a5_gl_target(702);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsSampler"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(sampler);
 restore_x18(saved);
 return result;
}
static GLboolean a5_glIsSemaphoreEXT(GLuint semaphore) {
 GLboolean (*fn)(GLuint semaphore)=(GLboolean (*)(GLuint semaphore))a5_gl_target(703);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsSemaphoreEXT"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(semaphore);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsShader(GLuint shader) {
 GLboolean (*fn)(GLuint shader)=(GLboolean (*)(GLuint shader))a5_gl_target(704);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsShader"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(shader);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsSync(GLsync sync) {
 GLboolean (*fn)(GLsync sync)=(GLboolean (*)(GLsync sync))a5_gl_target(705);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsSync"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(sync);
 restore_x18(saved);
 return result;
}
static GLboolean a5_glIsSyncAPPLE(GLsync sync) {
 GLboolean (*fn)(GLsync sync)=(GLboolean (*)(GLsync sync))a5_gl_target(706);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsSyncAPPLE"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(sync);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsTexture(GLuint texture) {
 GLboolean (*fn)(GLuint texture)=(GLboolean (*)(GLuint texture))a5_gl_target(707);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsTexture"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(texture);
 restore_x18(saved);
 return result;
}
static GLboolean a5_glIsTextureHandleResidentNV(GLuint64 handle) {
 GLboolean (*fn)(GLuint64 handle)=(GLboolean (*)(GLuint64 handle))a5_gl_target(708);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsTextureHandleResidentNV"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(handle);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsTransformFeedback(GLuint id) {
 GLboolean (*fn)(GLuint id)=(GLboolean (*)(GLuint id))a5_gl_target(709);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsTransformFeedback"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(id);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsVertexArray(GLuint array) {
 GLboolean (*fn)(GLuint array)=(GLboolean (*)(GLuint array))a5_gl_target(710);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsVertexArray"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(array);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) GLboolean glIsVertexArrayOES(GLuint array) {
 GLboolean (*fn)(GLuint array)=(GLboolean (*)(GLuint array))a5_gl_target(711);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glIsVertexArrayOES"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(array);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glLabelObjectEXT(GLenum type, GLuint object, GLsizei length, const GLchar *label) {
 void (*fn)(GLenum type, GLuint object, GLsizei length, const GLchar *label)=(void (*)(GLenum type, GLuint object, GLsizei length, const GLchar *label))a5_gl_target(712);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLabelObjectEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(type, object, length, label);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glLightModelf(GLenum pname, GLfloat param) {
 void (*fn)(GLenum pname, GLfloat param)=(void (*)(GLenum pname, GLfloat param))a5_gl_target(713);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLightModelf"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glLightModelfv(GLenum pname, const GLfloat *params) {
 void (*fn)(GLenum pname, const GLfloat *params)=(void (*)(GLenum pname, const GLfloat *params))a5_gl_target(714);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLightModelfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glLightModelx(GLenum pname, GLfixed param) {
 void (*fn)(GLenum pname, GLfixed param)=(void (*)(GLenum pname, GLfixed param))a5_gl_target(715);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLightModelx"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, param);
 restore_x18(saved);
}
static void a5_glLightModelxOES(GLenum pname, GLfixed param) {
 void (*fn)(GLenum pname, GLfixed param)=(void (*)(GLenum pname, GLfixed param))a5_gl_target(716);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLightModelxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glLightModelxv(GLenum pname, const GLfixed *param) {
 void (*fn)(GLenum pname, const GLfixed *param)=(void (*)(GLenum pname, const GLfixed *param))a5_gl_target(717);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLightModelxv"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, param);
 restore_x18(saved);
}
static void a5_glLightModelxvOES(GLenum pname, const GLfixed *param) {
 void (*fn)(GLenum pname, const GLfixed *param)=(void (*)(GLenum pname, const GLfixed *param))a5_gl_target(718);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLightModelxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glLightf(GLenum light, GLenum pname, GLfloat param) {
 void (*fn)(GLenum light, GLenum pname, GLfloat param)=(void (*)(GLenum light, GLenum pname, GLfloat param))a5_gl_target(719);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLightf"); abort(); }
 uintptr_t saved=read_x18();
 fn(light, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glLightfv(GLenum light, GLenum pname, const GLfloat *params) {
 void (*fn)(GLenum light, GLenum pname, const GLfloat *params)=(void (*)(GLenum light, GLenum pname, const GLfloat *params))a5_gl_target(720);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLightfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(light, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glLightx(GLenum light, GLenum pname, GLfixed param) {
 void (*fn)(GLenum light, GLenum pname, GLfixed param)=(void (*)(GLenum light, GLenum pname, GLfixed param))a5_gl_target(721);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLightx"); abort(); }
 uintptr_t saved=read_x18();
 fn(light, pname, param);
 restore_x18(saved);
}
static void a5_glLightxOES(GLenum light, GLenum pname, GLfixed param) {
 void (*fn)(GLenum light, GLenum pname, GLfixed param)=(void (*)(GLenum light, GLenum pname, GLfixed param))a5_gl_target(722);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLightxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(light, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glLightxv(GLenum light, GLenum pname, const GLfixed *params) {
 void (*fn)(GLenum light, GLenum pname, const GLfixed *params)=(void (*)(GLenum light, GLenum pname, const GLfixed *params))a5_gl_target(723);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLightxv"); abort(); }
 uintptr_t saved=read_x18();
 fn(light, pname, params);
 restore_x18(saved);
}
static void a5_glLightxvOES(GLenum light, GLenum pname, const GLfixed *params) {
 void (*fn)(GLenum light, GLenum pname, const GLfixed *params)=(void (*)(GLenum light, GLenum pname, const GLfixed *params))a5_gl_target(724);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLightxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(light, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glLineWidth(GLfloat width) {
 void (*fn)(GLfloat width)=(void (*)(GLfloat width))a5_gl_target(725);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLineWidth"); abort(); }
 uintptr_t saved=read_x18();
 fn(width);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glLineWidthx(GLfixed width) {
 void (*fn)(GLfixed width)=(void (*)(GLfixed width))a5_gl_target(726);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLineWidthx"); abort(); }
 uintptr_t saved=read_x18();
 fn(width);
 restore_x18(saved);
}
static void a5_glLineWidthxOES(GLfixed width) {
 void (*fn)(GLfixed width)=(void (*)(GLfixed width))a5_gl_target(727);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLineWidthxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(width);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glLinkProgram(GLuint program) {
 void (*fn)(GLuint program)=(void (*)(GLuint program))a5_gl_target(728);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLinkProgram"); abort(); }
 uintptr_t saved=read_x18();
 fn(program);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glLoadIdentity(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(729);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLoadIdentity"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glLoadMatrixf(const GLfloat *m) {
 void (*fn)(const GLfloat *m)=(void (*)(const GLfloat *m))a5_gl_target(730);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLoadMatrixf"); abort(); }
 uintptr_t saved=read_x18();
 fn(m);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glLoadMatrixx(const GLfixed *m) {
 void (*fn)(const GLfixed *m)=(void (*)(const GLfixed *m))a5_gl_target(731);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLoadMatrixx"); abort(); }
 uintptr_t saved=read_x18();
 fn(m);
 restore_x18(saved);
}
static void a5_glLoadMatrixxOES(const GLfixed *m) {
 void (*fn)(const GLfixed *m)=(void (*)(const GLfixed *m))a5_gl_target(732);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLoadMatrixxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(m);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glLoadPaletteFromModelViewMatrixOES(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(733);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLoadPaletteFromModelViewMatrixOES"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
static void a5_glLoadTransposeMatrixxOES(const GLfixed *m) {
 void (*fn)(const GLfixed *m)=(void (*)(const GLfixed *m))a5_gl_target(734);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLoadTransposeMatrixxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(m);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glLogicOp(GLenum opcode) {
 void (*fn)(GLenum opcode)=(void (*)(GLenum opcode))a5_gl_target(735);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glLogicOp"); abort(); }
 uintptr_t saved=read_x18();
 fn(opcode);
 restore_x18(saved);
}
static void a5_glMakeImageHandleNonResidentNV(GLuint64 handle) {
 void (*fn)(GLuint64 handle)=(void (*)(GLuint64 handle))a5_gl_target(736);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMakeImageHandleNonResidentNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(handle);
 restore_x18(saved);
}
static void a5_glMakeImageHandleResidentNV(GLuint64 handle, GLenum access) {
 void (*fn)(GLuint64 handle, GLenum access)=(void (*)(GLuint64 handle, GLenum access))a5_gl_target(737);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMakeImageHandleResidentNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(handle, access);
 restore_x18(saved);
}
static void a5_glMakeTextureHandleNonResidentNV(GLuint64 handle) {
 void (*fn)(GLuint64 handle)=(void (*)(GLuint64 handle))a5_gl_target(738);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMakeTextureHandleNonResidentNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(handle);
 restore_x18(saved);
}
static void a5_glMakeTextureHandleResidentNV(GLuint64 handle) {
 void (*fn)(GLuint64 handle)=(void (*)(GLuint64 handle))a5_gl_target(739);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMakeTextureHandleResidentNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(handle);
 restore_x18(saved);
}
static void a5_glMap1xOES(GLenum target, GLfixed u1, GLfixed u2, GLint stride, GLint order, GLfixed points) {
 void (*fn)(GLenum target, GLfixed u1, GLfixed u2, GLint stride, GLint order, GLfixed points)=(void (*)(GLenum target, GLfixed u1, GLfixed u2, GLint stride, GLint order, GLfixed points))a5_gl_target(740);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMap1xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, u1, u2, stride, order, points);
 restore_x18(saved);
}
static void a5_glMap2xOES(GLenum target, GLfixed u1, GLfixed u2, GLint ustride, GLint uorder, GLfixed v1, GLfixed v2, GLint vstride, GLint vorder, GLfixed points) {
 void (*fn)(GLenum target, GLfixed u1, GLfixed u2, GLint ustride, GLint uorder, GLfixed v1, GLfixed v2, GLint vstride, GLint vorder, GLfixed points)=(void (*)(GLenum target, GLfixed u1, GLfixed u2, GLint ustride, GLint uorder, GLfixed v1, GLfixed v2, GLint vstride, GLint vorder, GLfixed points))a5_gl_target(741);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMap2xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, u1, u2, ustride, uorder, v1, v2, vstride, vorder, points);
 restore_x18(saved);
}
static void * a5_glMapBufferOES(GLenum target, GLenum access) {
 void * (*fn)(GLenum target, GLenum access)=(void * (*)(GLenum target, GLenum access))a5_gl_target(742);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMapBufferOES"); abort(); }
 uintptr_t saved=read_x18();
 void * result=fn(target, access);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void * glMapBufferRange(GLenum target, GLintptr offset, GLsizeiptr length, GLbitfield access) {
 void * (*fn)(GLenum target, GLintptr offset, GLsizeiptr length, GLbitfield access)=(void * (*)(GLenum target, GLintptr offset, GLsizeiptr length, GLbitfield access))a5_gl_target(743);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMapBufferRange"); abort(); }
 uintptr_t saved=read_x18();
 void * result=fn(target, offset, length, access);
 restore_x18(saved);
 return result;
}
static void * a5_glMapBufferRangeEXT(GLenum target, GLintptr offset, GLsizeiptr length, GLbitfield access) {
 void * (*fn)(GLenum target, GLintptr offset, GLsizeiptr length, GLbitfield access)=(void * (*)(GLenum target, GLintptr offset, GLsizeiptr length, GLbitfield access))a5_gl_target(744);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMapBufferRangeEXT"); abort(); }
 uintptr_t saved=read_x18();
 void * result=fn(target, offset, length, access);
 restore_x18(saved);
 return result;
}
static void a5_glMapGrid1xOES(GLint n, GLfixed u1, GLfixed u2) {
 void (*fn)(GLint n, GLfixed u1, GLfixed u2)=(void (*)(GLint n, GLfixed u1, GLfixed u2))a5_gl_target(745);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMapGrid1xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, u1, u2);
 restore_x18(saved);
}
static void a5_glMapGrid2xOES(GLint n, GLfixed u1, GLfixed u2, GLfixed v1, GLfixed v2) {
 void (*fn)(GLint n, GLfixed u1, GLfixed u2, GLfixed v1, GLfixed v2)=(void (*)(GLint n, GLfixed u1, GLfixed u2, GLfixed v1, GLfixed v2))a5_gl_target(746);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMapGrid2xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, u1, u2, v1, v2);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glMaterialf(GLenum face, GLenum pname, GLfloat param) {
 void (*fn)(GLenum face, GLenum pname, GLfloat param)=(void (*)(GLenum face, GLenum pname, GLfloat param))a5_gl_target(747);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMaterialf"); abort(); }
 uintptr_t saved=read_x18();
 fn(face, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glMaterialfv(GLenum face, GLenum pname, const GLfloat *params) {
 void (*fn)(GLenum face, GLenum pname, const GLfloat *params)=(void (*)(GLenum face, GLenum pname, const GLfloat *params))a5_gl_target(748);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMaterialfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(face, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glMaterialx(GLenum face, GLenum pname, GLfixed param) {
 void (*fn)(GLenum face, GLenum pname, GLfixed param)=(void (*)(GLenum face, GLenum pname, GLfixed param))a5_gl_target(749);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMaterialx"); abort(); }
 uintptr_t saved=read_x18();
 fn(face, pname, param);
 restore_x18(saved);
}
static void a5_glMaterialxOES(GLenum face, GLenum pname, GLfixed param) {
 void (*fn)(GLenum face, GLenum pname, GLfixed param)=(void (*)(GLenum face, GLenum pname, GLfixed param))a5_gl_target(750);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMaterialxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(face, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glMaterialxv(GLenum face, GLenum pname, const GLfixed *param) {
 void (*fn)(GLenum face, GLenum pname, const GLfixed *param)=(void (*)(GLenum face, GLenum pname, const GLfixed *param))a5_gl_target(751);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMaterialxv"); abort(); }
 uintptr_t saved=read_x18();
 fn(face, pname, param);
 restore_x18(saved);
}
static void a5_glMaterialxvOES(GLenum face, GLenum pname, const GLfixed *param) {
 void (*fn)(GLenum face, GLenum pname, const GLfixed *param)=(void (*)(GLenum face, GLenum pname, const GLfixed *param))a5_gl_target(752);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMaterialxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(face, pname, param);
 restore_x18(saved);
}
static void a5_glMatrixFrustumEXT(GLenum mode, GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble zNear, GLdouble zFar) {
 void (*fn)(GLenum mode, GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble zNear, GLdouble zFar)=(void (*)(GLenum mode, GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble zNear, GLdouble zFar))a5_gl_target(753);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixFrustumEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, left, right, bottom, top, zNear, zFar);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glMatrixIndexPointerOES(GLint size, GLenum type, GLsizei stride, const void *pointer) {
 void (*fn)(GLint size, GLenum type, GLsizei stride, const void *pointer)=(void (*)(GLint size, GLenum type, GLsizei stride, const void *pointer))a5_gl_target(754);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixIndexPointerOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(size, type, stride, pointer);
 restore_x18(saved);
}
static void a5_glMatrixLoad3x2fNV(GLenum matrixMode, const GLfloat *m) {
 void (*fn)(GLenum matrixMode, const GLfloat *m)=(void (*)(GLenum matrixMode, const GLfloat *m))a5_gl_target(755);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixLoad3x2fNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(matrixMode, m);
 restore_x18(saved);
}
static void a5_glMatrixLoad3x3fNV(GLenum matrixMode, const GLfloat *m) {
 void (*fn)(GLenum matrixMode, const GLfloat *m)=(void (*)(GLenum matrixMode, const GLfloat *m))a5_gl_target(756);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixLoad3x3fNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(matrixMode, m);
 restore_x18(saved);
}
static void a5_glMatrixLoadIdentityEXT(GLenum mode) {
 void (*fn)(GLenum mode)=(void (*)(GLenum mode))a5_gl_target(757);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixLoadIdentityEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode);
 restore_x18(saved);
}
static void a5_glMatrixLoadTranspose3x3fNV(GLenum matrixMode, const GLfloat *m) {
 void (*fn)(GLenum matrixMode, const GLfloat *m)=(void (*)(GLenum matrixMode, const GLfloat *m))a5_gl_target(758);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixLoadTranspose3x3fNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(matrixMode, m);
 restore_x18(saved);
}
static void a5_glMatrixLoadTransposedEXT(GLenum mode, const GLdouble *m) {
 void (*fn)(GLenum mode, const GLdouble *m)=(void (*)(GLenum mode, const GLdouble *m))a5_gl_target(759);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixLoadTransposedEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, m);
 restore_x18(saved);
}
static void a5_glMatrixLoadTransposefEXT(GLenum mode, const GLfloat *m) {
 void (*fn)(GLenum mode, const GLfloat *m)=(void (*)(GLenum mode, const GLfloat *m))a5_gl_target(760);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixLoadTransposefEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, m);
 restore_x18(saved);
}
static void a5_glMatrixLoaddEXT(GLenum mode, const GLdouble *m) {
 void (*fn)(GLenum mode, const GLdouble *m)=(void (*)(GLenum mode, const GLdouble *m))a5_gl_target(761);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixLoaddEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, m);
 restore_x18(saved);
}
static void a5_glMatrixLoadfEXT(GLenum mode, const GLfloat *m) {
 void (*fn)(GLenum mode, const GLfloat *m)=(void (*)(GLenum mode, const GLfloat *m))a5_gl_target(762);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixLoadfEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, m);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glMatrixMode(GLenum mode) {
 void (*fn)(GLenum mode)=(void (*)(GLenum mode))a5_gl_target(763);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixMode"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode);
 restore_x18(saved);
}
static void a5_glMatrixMult3x2fNV(GLenum matrixMode, const GLfloat *m) {
 void (*fn)(GLenum matrixMode, const GLfloat *m)=(void (*)(GLenum matrixMode, const GLfloat *m))a5_gl_target(764);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixMult3x2fNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(matrixMode, m);
 restore_x18(saved);
}
static void a5_glMatrixMult3x3fNV(GLenum matrixMode, const GLfloat *m) {
 void (*fn)(GLenum matrixMode, const GLfloat *m)=(void (*)(GLenum matrixMode, const GLfloat *m))a5_gl_target(765);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixMult3x3fNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(matrixMode, m);
 restore_x18(saved);
}
static void a5_glMatrixMultTranspose3x3fNV(GLenum matrixMode, const GLfloat *m) {
 void (*fn)(GLenum matrixMode, const GLfloat *m)=(void (*)(GLenum matrixMode, const GLfloat *m))a5_gl_target(766);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixMultTranspose3x3fNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(matrixMode, m);
 restore_x18(saved);
}
static void a5_glMatrixMultTransposedEXT(GLenum mode, const GLdouble *m) {
 void (*fn)(GLenum mode, const GLdouble *m)=(void (*)(GLenum mode, const GLdouble *m))a5_gl_target(767);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixMultTransposedEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, m);
 restore_x18(saved);
}
static void a5_glMatrixMultTransposefEXT(GLenum mode, const GLfloat *m) {
 void (*fn)(GLenum mode, const GLfloat *m)=(void (*)(GLenum mode, const GLfloat *m))a5_gl_target(768);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixMultTransposefEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, m);
 restore_x18(saved);
}
static void a5_glMatrixMultdEXT(GLenum mode, const GLdouble *m) {
 void (*fn)(GLenum mode, const GLdouble *m)=(void (*)(GLenum mode, const GLdouble *m))a5_gl_target(769);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixMultdEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, m);
 restore_x18(saved);
}
static void a5_glMatrixMultfEXT(GLenum mode, const GLfloat *m) {
 void (*fn)(GLenum mode, const GLfloat *m)=(void (*)(GLenum mode, const GLfloat *m))a5_gl_target(770);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixMultfEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, m);
 restore_x18(saved);
}
static void a5_glMatrixOrthoEXT(GLenum mode, GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble zNear, GLdouble zFar) {
 void (*fn)(GLenum mode, GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble zNear, GLdouble zFar)=(void (*)(GLenum mode, GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble zNear, GLdouble zFar))a5_gl_target(771);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixOrthoEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, left, right, bottom, top, zNear, zFar);
 restore_x18(saved);
}
static void a5_glMatrixPopEXT(GLenum mode) {
 void (*fn)(GLenum mode)=(void (*)(GLenum mode))a5_gl_target(772);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixPopEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode);
 restore_x18(saved);
}
static void a5_glMatrixPushEXT(GLenum mode) {
 void (*fn)(GLenum mode)=(void (*)(GLenum mode))a5_gl_target(773);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixPushEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode);
 restore_x18(saved);
}
static void a5_glMatrixRotatedEXT(GLenum mode, GLdouble angle, GLdouble x, GLdouble y, GLdouble z) {
 void (*fn)(GLenum mode, GLdouble angle, GLdouble x, GLdouble y, GLdouble z)=(void (*)(GLenum mode, GLdouble angle, GLdouble x, GLdouble y, GLdouble z))a5_gl_target(774);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixRotatedEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, angle, x, y, z);
 restore_x18(saved);
}
static void a5_glMatrixRotatefEXT(GLenum mode, GLfloat angle, GLfloat x, GLfloat y, GLfloat z) {
 void (*fn)(GLenum mode, GLfloat angle, GLfloat x, GLfloat y, GLfloat z)=(void (*)(GLenum mode, GLfloat angle, GLfloat x, GLfloat y, GLfloat z))a5_gl_target(775);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixRotatefEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, angle, x, y, z);
 restore_x18(saved);
}
static void a5_glMatrixScaledEXT(GLenum mode, GLdouble x, GLdouble y, GLdouble z) {
 void (*fn)(GLenum mode, GLdouble x, GLdouble y, GLdouble z)=(void (*)(GLenum mode, GLdouble x, GLdouble y, GLdouble z))a5_gl_target(776);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixScaledEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, x, y, z);
 restore_x18(saved);
}
static void a5_glMatrixScalefEXT(GLenum mode, GLfloat x, GLfloat y, GLfloat z) {
 void (*fn)(GLenum mode, GLfloat x, GLfloat y, GLfloat z)=(void (*)(GLenum mode, GLfloat x, GLfloat y, GLfloat z))a5_gl_target(777);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixScalefEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, x, y, z);
 restore_x18(saved);
}
static void a5_glMatrixTranslatedEXT(GLenum mode, GLdouble x, GLdouble y, GLdouble z) {
 void (*fn)(GLenum mode, GLdouble x, GLdouble y, GLdouble z)=(void (*)(GLenum mode, GLdouble x, GLdouble y, GLdouble z))a5_gl_target(778);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixTranslatedEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, x, y, z);
 restore_x18(saved);
}
static void a5_glMatrixTranslatefEXT(GLenum mode, GLfloat x, GLfloat y, GLfloat z) {
 void (*fn)(GLenum mode, GLfloat x, GLfloat y, GLfloat z)=(void (*)(GLenum mode, GLfloat x, GLfloat y, GLfloat z))a5_gl_target(779);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMatrixTranslatefEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, x, y, z);
 restore_x18(saved);
}
static void a5_glMaxShaderCompilerThreadsKHR(GLuint count) {
 void (*fn)(GLuint count)=(void (*)(GLuint count))a5_gl_target(780);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMaxShaderCompilerThreadsKHR"); abort(); }
 uintptr_t saved=read_x18();
 fn(count);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glMemoryBarrier(GLbitfield barriers) {
 void (*fn)(GLbitfield barriers)=(void (*)(GLbitfield barriers))a5_gl_target(781);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMemoryBarrier"); abort(); }
 uintptr_t saved=read_x18();
 fn(barriers);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glMemoryBarrierByRegion(GLbitfield barriers) {
 void (*fn)(GLbitfield barriers)=(void (*)(GLbitfield barriers))a5_gl_target(782);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMemoryBarrierByRegion"); abort(); }
 uintptr_t saved=read_x18();
 fn(barriers);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glMemoryObjectParameterivEXT(GLuint memoryObject, GLenum pname, const GLint *params) {
 void (*fn)(GLuint memoryObject, GLenum pname, const GLint *params)=(void (*)(GLuint memoryObject, GLenum pname, const GLint *params))a5_gl_target(783);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMemoryObjectParameterivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(memoryObject, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glMinSampleShading(GLfloat value) {
 void (*fn)(GLfloat value)=(void (*)(GLfloat value))a5_gl_target(784);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMinSampleShading"); abort(); }
 uintptr_t saved=read_x18();
 fn(value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glMinSampleShadingOES(GLfloat value) {
 void (*fn)(GLfloat value)=(void (*)(GLfloat value))a5_gl_target(785);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMinSampleShadingOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glMultMatrixf(const GLfloat *m) {
 void (*fn)(const GLfloat *m)=(void (*)(const GLfloat *m))a5_gl_target(786);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultMatrixf"); abort(); }
 uintptr_t saved=read_x18();
 fn(m);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glMultMatrixx(const GLfixed *m) {
 void (*fn)(const GLfixed *m)=(void (*)(const GLfixed *m))a5_gl_target(787);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultMatrixx"); abort(); }
 uintptr_t saved=read_x18();
 fn(m);
 restore_x18(saved);
}
static void a5_glMultMatrixxOES(const GLfixed *m) {
 void (*fn)(const GLfixed *m)=(void (*)(const GLfixed *m))a5_gl_target(788);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultMatrixxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(m);
 restore_x18(saved);
}
static void a5_glMultTransposeMatrixxOES(const GLfixed *m) {
 void (*fn)(const GLfixed *m)=(void (*)(const GLfixed *m))a5_gl_target(789);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultTransposeMatrixxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(m);
 restore_x18(saved);
}
static void a5_glMultiDrawArraysEXT(GLenum mode, const GLint *first, const GLsizei *count, GLsizei primcount) {
 void (*fn)(GLenum mode, const GLint *first, const GLsizei *count, GLsizei primcount)=(void (*)(GLenum mode, const GLint *first, const GLsizei *count, GLsizei primcount))a5_gl_target(790);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiDrawArraysEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, first, count, primcount);
 restore_x18(saved);
}
static void a5_glMultiDrawArraysIndirectEXT(GLenum mode, const void *indirect, GLsizei drawcount, GLsizei stride) {
 void (*fn)(GLenum mode, const void *indirect, GLsizei drawcount, GLsizei stride)=(void (*)(GLenum mode, const void *indirect, GLsizei drawcount, GLsizei stride))a5_gl_target(791);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiDrawArraysIndirectEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, indirect, drawcount, stride);
 restore_x18(saved);
}
static void a5_glMultiDrawElementsBaseVertexEXT(GLenum mode, const GLsizei *count, GLenum type, const void *const*indices, GLsizei primcount, const GLint *basevertex) {
 void (*fn)(GLenum mode, const GLsizei *count, GLenum type, const void *const*indices, GLsizei primcount, const GLint *basevertex)=(void (*)(GLenum mode, const GLsizei *count, GLenum type, const void *const*indices, GLsizei primcount, const GLint *basevertex))a5_gl_target(792);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiDrawElementsBaseVertexEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, count, type, indices, primcount, basevertex);
 restore_x18(saved);
}
static void a5_glMultiDrawElementsEXT(GLenum mode, const GLsizei *count, GLenum type, const void *const*indices, GLsizei primcount) {
 void (*fn)(GLenum mode, const GLsizei *count, GLenum type, const void *const*indices, GLsizei primcount)=(void (*)(GLenum mode, const GLsizei *count, GLenum type, const void *const*indices, GLsizei primcount))a5_gl_target(793);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiDrawElementsEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, count, type, indices, primcount);
 restore_x18(saved);
}
static void a5_glMultiDrawElementsIndirectEXT(GLenum mode, GLenum type, const void *indirect, GLsizei drawcount, GLsizei stride) {
 void (*fn)(GLenum mode, GLenum type, const void *indirect, GLsizei drawcount, GLsizei stride)=(void (*)(GLenum mode, GLenum type, const void *indirect, GLsizei drawcount, GLsizei stride))a5_gl_target(794);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiDrawElementsIndirectEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, type, indirect, drawcount, stride);
 restore_x18(saved);
}
static void a5_glMultiTexCoord1bOES(GLenum texture, GLbyte s) {
 void (*fn)(GLenum texture, GLbyte s)=(void (*)(GLenum texture, GLbyte s))a5_gl_target(795);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord1bOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, s);
 restore_x18(saved);
}
static void a5_glMultiTexCoord1bvOES(GLenum texture, const GLbyte *coords) {
 void (*fn)(GLenum texture, const GLbyte *coords)=(void (*)(GLenum texture, const GLbyte *coords))a5_gl_target(796);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord1bvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, coords);
 restore_x18(saved);
}
static void a5_glMultiTexCoord1xOES(GLenum texture, GLfixed s) {
 void (*fn)(GLenum texture, GLfixed s)=(void (*)(GLenum texture, GLfixed s))a5_gl_target(797);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord1xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, s);
 restore_x18(saved);
}
static void a5_glMultiTexCoord1xvOES(GLenum texture, const GLfixed *coords) {
 void (*fn)(GLenum texture, const GLfixed *coords)=(void (*)(GLenum texture, const GLfixed *coords))a5_gl_target(798);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord1xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, coords);
 restore_x18(saved);
}
static void a5_glMultiTexCoord2bOES(GLenum texture, GLbyte s, GLbyte t) {
 void (*fn)(GLenum texture, GLbyte s, GLbyte t)=(void (*)(GLenum texture, GLbyte s, GLbyte t))a5_gl_target(799);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord2bOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, s, t);
 restore_x18(saved);
}
static void a5_glMultiTexCoord2bvOES(GLenum texture, const GLbyte *coords) {
 void (*fn)(GLenum texture, const GLbyte *coords)=(void (*)(GLenum texture, const GLbyte *coords))a5_gl_target(800);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord2bvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, coords);
 restore_x18(saved);
}
static void a5_glMultiTexCoord2xOES(GLenum texture, GLfixed s, GLfixed t) {
 void (*fn)(GLenum texture, GLfixed s, GLfixed t)=(void (*)(GLenum texture, GLfixed s, GLfixed t))a5_gl_target(801);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord2xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, s, t);
 restore_x18(saved);
}
static void a5_glMultiTexCoord2xvOES(GLenum texture, const GLfixed *coords) {
 void (*fn)(GLenum texture, const GLfixed *coords)=(void (*)(GLenum texture, const GLfixed *coords))a5_gl_target(802);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord2xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, coords);
 restore_x18(saved);
}
static void a5_glMultiTexCoord3bOES(GLenum texture, GLbyte s, GLbyte t, GLbyte r) {
 void (*fn)(GLenum texture, GLbyte s, GLbyte t, GLbyte r)=(void (*)(GLenum texture, GLbyte s, GLbyte t, GLbyte r))a5_gl_target(803);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord3bOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, s, t, r);
 restore_x18(saved);
}
static void a5_glMultiTexCoord3bvOES(GLenum texture, const GLbyte *coords) {
 void (*fn)(GLenum texture, const GLbyte *coords)=(void (*)(GLenum texture, const GLbyte *coords))a5_gl_target(804);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord3bvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, coords);
 restore_x18(saved);
}
static void a5_glMultiTexCoord3xOES(GLenum texture, GLfixed s, GLfixed t, GLfixed r) {
 void (*fn)(GLenum texture, GLfixed s, GLfixed t, GLfixed r)=(void (*)(GLenum texture, GLfixed s, GLfixed t, GLfixed r))a5_gl_target(805);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord3xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, s, t, r);
 restore_x18(saved);
}
static void a5_glMultiTexCoord3xvOES(GLenum texture, const GLfixed *coords) {
 void (*fn)(GLenum texture, const GLfixed *coords)=(void (*)(GLenum texture, const GLfixed *coords))a5_gl_target(806);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord3xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, coords);
 restore_x18(saved);
}
static void a5_glMultiTexCoord4bOES(GLenum texture, GLbyte s, GLbyte t, GLbyte r, GLbyte q) {
 void (*fn)(GLenum texture, GLbyte s, GLbyte t, GLbyte r, GLbyte q)=(void (*)(GLenum texture, GLbyte s, GLbyte t, GLbyte r, GLbyte q))a5_gl_target(807);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord4bOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, s, t, r, q);
 restore_x18(saved);
}
static void a5_glMultiTexCoord4bvOES(GLenum texture, const GLbyte *coords) {
 void (*fn)(GLenum texture, const GLbyte *coords)=(void (*)(GLenum texture, const GLbyte *coords))a5_gl_target(808);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord4bvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, coords);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glMultiTexCoord4f(GLenum target, GLfloat s, GLfloat t, GLfloat r, GLfloat q) {
 void (*fn)(GLenum target, GLfloat s, GLfloat t, GLfloat r, GLfloat q)=(void (*)(GLenum target, GLfloat s, GLfloat t, GLfloat r, GLfloat q))a5_gl_target(809);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord4f"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, s, t, r, q);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glMultiTexCoord4x(GLenum texture, GLfixed s, GLfixed t, GLfixed r, GLfixed q) {
 void (*fn)(GLenum texture, GLfixed s, GLfixed t, GLfixed r, GLfixed q)=(void (*)(GLenum texture, GLfixed s, GLfixed t, GLfixed r, GLfixed q))a5_gl_target(810);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord4x"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, s, t, r, q);
 restore_x18(saved);
}
static void a5_glMultiTexCoord4xOES(GLenum texture, GLfixed s, GLfixed t, GLfixed r, GLfixed q) {
 void (*fn)(GLenum texture, GLfixed s, GLfixed t, GLfixed r, GLfixed q)=(void (*)(GLenum texture, GLfixed s, GLfixed t, GLfixed r, GLfixed q))a5_gl_target(811);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord4xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, s, t, r, q);
 restore_x18(saved);
}
static void a5_glMultiTexCoord4xvOES(GLenum texture, const GLfixed *coords) {
 void (*fn)(GLenum texture, const GLfixed *coords)=(void (*)(GLenum texture, const GLfixed *coords))a5_gl_target(812);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glMultiTexCoord4xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, coords);
 restore_x18(saved);
}
static void a5_glNamedBufferStorageExternalEXT(GLuint buffer, GLintptr offset, GLsizeiptr size, GLeglClientBufferEXT clientBuffer, GLbitfield flags) {
 void (*fn)(GLuint buffer, GLintptr offset, GLsizeiptr size, GLeglClientBufferEXT clientBuffer, GLbitfield flags)=(void (*)(GLuint buffer, GLintptr offset, GLsizeiptr size, GLeglClientBufferEXT clientBuffer, GLbitfield flags))a5_gl_target(813);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glNamedBufferStorageExternalEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(buffer, offset, size, clientBuffer, flags);
 restore_x18(saved);
}
static void a5_glNamedBufferStorageMemEXT(GLuint buffer, GLsizeiptr size, GLuint memory, GLuint64 offset) {
 void (*fn)(GLuint buffer, GLsizeiptr size, GLuint memory, GLuint64 offset)=(void (*)(GLuint buffer, GLsizeiptr size, GLuint memory, GLuint64 offset))a5_gl_target(814);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glNamedBufferStorageMemEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(buffer, size, memory, offset);
 restore_x18(saved);
}
static void a5_glNamedFramebufferSampleLocationsfvNV(GLuint framebuffer, GLuint start, GLsizei count, const GLfloat *v) {
 void (*fn)(GLuint framebuffer, GLuint start, GLsizei count, const GLfloat *v)=(void (*)(GLuint framebuffer, GLuint start, GLsizei count, const GLfloat *v))a5_gl_target(815);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glNamedFramebufferSampleLocationsfvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(framebuffer, start, count, v);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glNormal3f(GLfloat nx, GLfloat ny, GLfloat nz) {
 void (*fn)(GLfloat nx, GLfloat ny, GLfloat nz)=(void (*)(GLfloat nx, GLfloat ny, GLfloat nz))a5_gl_target(816);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glNormal3f"); abort(); }
 uintptr_t saved=read_x18();
 fn(nx, ny, nz);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glNormal3x(GLfixed nx, GLfixed ny, GLfixed nz) {
 void (*fn)(GLfixed nx, GLfixed ny, GLfixed nz)=(void (*)(GLfixed nx, GLfixed ny, GLfixed nz))a5_gl_target(817);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glNormal3x"); abort(); }
 uintptr_t saved=read_x18();
 fn(nx, ny, nz);
 restore_x18(saved);
}
static void a5_glNormal3xOES(GLfixed nx, GLfixed ny, GLfixed nz) {
 void (*fn)(GLfixed nx, GLfixed ny, GLfixed nz)=(void (*)(GLfixed nx, GLfixed ny, GLfixed nz))a5_gl_target(818);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glNormal3xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(nx, ny, nz);
 restore_x18(saved);
}
static void a5_glNormal3xvOES(const GLfixed *coords) {
 void (*fn)(const GLfixed *coords)=(void (*)(const GLfixed *coords))a5_gl_target(819);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glNormal3xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glNormalPointer(GLenum type, GLsizei stride, const void *pointer) {
 void (*fn)(GLenum type, GLsizei stride, const void *pointer)=(void (*)(GLenum type, GLsizei stride, const void *pointer))a5_gl_target(820);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glNormalPointer"); abort(); }
 uintptr_t saved=read_x18();
 fn(type, stride, pointer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glObjectLabel(GLenum identifier, GLuint name, GLsizei length, const GLchar *label) {
 void (*fn)(GLenum identifier, GLuint name, GLsizei length, const GLchar *label)=(void (*)(GLenum identifier, GLuint name, GLsizei length, const GLchar *label))a5_gl_target(821);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glObjectLabel"); abort(); }
 uintptr_t saved=read_x18();
 fn(identifier, name, length, label);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glObjectLabelKHR(GLenum identifier, GLuint name, GLsizei length, const GLchar *label) {
 void (*fn)(GLenum identifier, GLuint name, GLsizei length, const GLchar *label)=(void (*)(GLenum identifier, GLuint name, GLsizei length, const GLchar *label))a5_gl_target(822);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glObjectLabelKHR"); abort(); }
 uintptr_t saved=read_x18();
 fn(identifier, name, length, label);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glObjectPtrLabel(const void *ptr, GLsizei length, const GLchar *label) {
 void (*fn)(const void *ptr, GLsizei length, const GLchar *label)=(void (*)(const void *ptr, GLsizei length, const GLchar *label))a5_gl_target(823);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glObjectPtrLabel"); abort(); }
 uintptr_t saved=read_x18();
 fn(ptr, length, label);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glObjectPtrLabelKHR(const void *ptr, GLsizei length, const GLchar *label) {
 void (*fn)(const void *ptr, GLsizei length, const GLchar *label)=(void (*)(const void *ptr, GLsizei length, const GLchar *label))a5_gl_target(824);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glObjectPtrLabelKHR"); abort(); }
 uintptr_t saved=read_x18();
 fn(ptr, length, label);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glOrthof(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f) {
 void (*fn)(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f)=(void (*)(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f))a5_gl_target(825);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glOrthof"); abort(); }
 uintptr_t saved=read_x18();
 fn(l, r, b, t, n, f);
 restore_x18(saved);
}
static void a5_glOrthofOES(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f) {
 void (*fn)(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f)=(void (*)(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f))a5_gl_target(826);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glOrthofOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(l, r, b, t, n, f);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glOrthox(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f) {
 void (*fn)(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f)=(void (*)(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f))a5_gl_target(827);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glOrthox"); abort(); }
 uintptr_t saved=read_x18();
 fn(l, r, b, t, n, f);
 restore_x18(saved);
}
static void a5_glOrthoxOES(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f) {
 void (*fn)(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f)=(void (*)(GLfixed l, GLfixed r, GLfixed b, GLfixed t, GLfixed n, GLfixed f))a5_gl_target(828);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glOrthoxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(l, r, b, t, n, f);
 restore_x18(saved);
}
static void a5_glPassThroughxOES(GLfixed token) {
 void (*fn)(GLfixed token)=(void (*)(GLfixed token))a5_gl_target(829);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPassThroughxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(token);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPatchParameteri(GLenum pname, GLint value) {
 void (*fn)(GLenum pname, GLint value)=(void (*)(GLenum pname, GLint value))a5_gl_target(830);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPatchParameteri"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPatchParameteriEXT(GLenum pname, GLint value) {
 void (*fn)(GLenum pname, GLint value)=(void (*)(GLenum pname, GLint value))a5_gl_target(831);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPatchParameteriEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, value);
 restore_x18(saved);
}
static void a5_glPatchParameteriOES(GLenum pname, GLint value) {
 void (*fn)(GLenum pname, GLint value)=(void (*)(GLenum pname, GLint value))a5_gl_target(832);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPatchParameteriOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, value);
 restore_x18(saved);
}
static void a5_glPathColorGenNV(GLenum color, GLenum genMode, GLenum colorFormat, const GLfloat *coeffs) {
 void (*fn)(GLenum color, GLenum genMode, GLenum colorFormat, const GLfloat *coeffs)=(void (*)(GLenum color, GLenum genMode, GLenum colorFormat, const GLfloat *coeffs))a5_gl_target(833);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathColorGenNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(color, genMode, colorFormat, coeffs);
 restore_x18(saved);
}
static void a5_glPathCommandsNV(GLuint path, GLsizei numCommands, const GLubyte *commands, GLsizei numCoords, GLenum coordType, const void *coords) {
 void (*fn)(GLuint path, GLsizei numCommands, const GLubyte *commands, GLsizei numCoords, GLenum coordType, const void *coords)=(void (*)(GLuint path, GLsizei numCommands, const GLubyte *commands, GLsizei numCoords, GLenum coordType, const void *coords))a5_gl_target(834);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathCommandsNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, numCommands, commands, numCoords, coordType, coords);
 restore_x18(saved);
}
static void a5_glPathCoordsNV(GLuint path, GLsizei numCoords, GLenum coordType, const void *coords) {
 void (*fn)(GLuint path, GLsizei numCoords, GLenum coordType, const void *coords)=(void (*)(GLuint path, GLsizei numCoords, GLenum coordType, const void *coords))a5_gl_target(835);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathCoordsNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, numCoords, coordType, coords);
 restore_x18(saved);
}
static void a5_glPathCoverDepthFuncNV(GLenum func) {
 void (*fn)(GLenum func)=(void (*)(GLenum func))a5_gl_target(836);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathCoverDepthFuncNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(func);
 restore_x18(saved);
}
static void a5_glPathDashArrayNV(GLuint path, GLsizei dashCount, const GLfloat *dashArray) {
 void (*fn)(GLuint path, GLsizei dashCount, const GLfloat *dashArray)=(void (*)(GLuint path, GLsizei dashCount, const GLfloat *dashArray))a5_gl_target(837);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathDashArrayNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, dashCount, dashArray);
 restore_x18(saved);
}
static void a5_glPathFogGenNV(GLenum genMode) {
 void (*fn)(GLenum genMode)=(void (*)(GLenum genMode))a5_gl_target(838);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathFogGenNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(genMode);
 restore_x18(saved);
}
static GLenum a5_glPathGlyphIndexArrayNV(GLuint firstPathName, GLenum fontTarget, const void *fontName, GLbitfield fontStyle, GLuint firstGlyphIndex, GLsizei numGlyphs, GLuint pathParameterTemplate, GLfloat emScale) {
 GLenum (*fn)(GLuint firstPathName, GLenum fontTarget, const void *fontName, GLbitfield fontStyle, GLuint firstGlyphIndex, GLsizei numGlyphs, GLuint pathParameterTemplate, GLfloat emScale)=(GLenum (*)(GLuint firstPathName, GLenum fontTarget, const void *fontName, GLbitfield fontStyle, GLuint firstGlyphIndex, GLsizei numGlyphs, GLuint pathParameterTemplate, GLfloat emScale))a5_gl_target(839);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathGlyphIndexArrayNV"); abort(); }
 uintptr_t saved=read_x18();
 GLenum result=fn(firstPathName, fontTarget, fontName, fontStyle, firstGlyphIndex, numGlyphs, pathParameterTemplate, emScale);
 restore_x18(saved);
 return result;
}
static GLenum a5_glPathGlyphIndexRangeNV(GLenum fontTarget, const void *fontName, GLbitfield fontStyle, GLuint pathParameterTemplate, GLfloat emScale, GLuint baseAndCount[2]) {
 GLenum (*fn)(GLenum fontTarget, const void *fontName, GLbitfield fontStyle, GLuint pathParameterTemplate, GLfloat emScale, GLuint baseAndCount[2])=(GLenum (*)(GLenum fontTarget, const void *fontName, GLbitfield fontStyle, GLuint pathParameterTemplate, GLfloat emScale, GLuint baseAndCount[2]))a5_gl_target(840);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathGlyphIndexRangeNV"); abort(); }
 uintptr_t saved=read_x18();
 GLenum result=fn(fontTarget, fontName, fontStyle, pathParameterTemplate, emScale, baseAndCount);
 restore_x18(saved);
 return result;
}
static void a5_glPathGlyphRangeNV(GLuint firstPathName, GLenum fontTarget, const void *fontName, GLbitfield fontStyle, GLuint firstGlyph, GLsizei numGlyphs, GLenum handleMissingGlyphs, GLuint pathParameterTemplate, GLfloat emScale) {
 void (*fn)(GLuint firstPathName, GLenum fontTarget, const void *fontName, GLbitfield fontStyle, GLuint firstGlyph, GLsizei numGlyphs, GLenum handleMissingGlyphs, GLuint pathParameterTemplate, GLfloat emScale)=(void (*)(GLuint firstPathName, GLenum fontTarget, const void *fontName, GLbitfield fontStyle, GLuint firstGlyph, GLsizei numGlyphs, GLenum handleMissingGlyphs, GLuint pathParameterTemplate, GLfloat emScale))a5_gl_target(841);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathGlyphRangeNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(firstPathName, fontTarget, fontName, fontStyle, firstGlyph, numGlyphs, handleMissingGlyphs, pathParameterTemplate, emScale);
 restore_x18(saved);
}
static void a5_glPathGlyphsNV(GLuint firstPathName, GLenum fontTarget, const void *fontName, GLbitfield fontStyle, GLsizei numGlyphs, GLenum type, const void *charcodes, GLenum handleMissingGlyphs, GLuint pathParameterTemplate, GLfloat emScale) {
 void (*fn)(GLuint firstPathName, GLenum fontTarget, const void *fontName, GLbitfield fontStyle, GLsizei numGlyphs, GLenum type, const void *charcodes, GLenum handleMissingGlyphs, GLuint pathParameterTemplate, GLfloat emScale)=(void (*)(GLuint firstPathName, GLenum fontTarget, const void *fontName, GLbitfield fontStyle, GLsizei numGlyphs, GLenum type, const void *charcodes, GLenum handleMissingGlyphs, GLuint pathParameterTemplate, GLfloat emScale))a5_gl_target(842);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathGlyphsNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(firstPathName, fontTarget, fontName, fontStyle, numGlyphs, type, charcodes, handleMissingGlyphs, pathParameterTemplate, emScale);
 restore_x18(saved);
}
static GLenum a5_glPathMemoryGlyphIndexArrayNV(GLuint firstPathName, GLenum fontTarget, GLsizeiptr fontSize, const void *fontData, GLsizei faceIndex, GLuint firstGlyphIndex, GLsizei numGlyphs, GLuint pathParameterTemplate, GLfloat emScale) {
 GLenum (*fn)(GLuint firstPathName, GLenum fontTarget, GLsizeiptr fontSize, const void *fontData, GLsizei faceIndex, GLuint firstGlyphIndex, GLsizei numGlyphs, GLuint pathParameterTemplate, GLfloat emScale)=(GLenum (*)(GLuint firstPathName, GLenum fontTarget, GLsizeiptr fontSize, const void *fontData, GLsizei faceIndex, GLuint firstGlyphIndex, GLsizei numGlyphs, GLuint pathParameterTemplate, GLfloat emScale))a5_gl_target(843);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathMemoryGlyphIndexArrayNV"); abort(); }
 uintptr_t saved=read_x18();
 GLenum result=fn(firstPathName, fontTarget, fontSize, fontData, faceIndex, firstGlyphIndex, numGlyphs, pathParameterTemplate, emScale);
 restore_x18(saved);
 return result;
}
static void a5_glPathParameterfNV(GLuint path, GLenum pname, GLfloat value) {
 void (*fn)(GLuint path, GLenum pname, GLfloat value)=(void (*)(GLuint path, GLenum pname, GLfloat value))a5_gl_target(844);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathParameterfNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, pname, value);
 restore_x18(saved);
}
static void a5_glPathParameterfvNV(GLuint path, GLenum pname, const GLfloat *value) {
 void (*fn)(GLuint path, GLenum pname, const GLfloat *value)=(void (*)(GLuint path, GLenum pname, const GLfloat *value))a5_gl_target(845);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathParameterfvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, pname, value);
 restore_x18(saved);
}
static void a5_glPathParameteriNV(GLuint path, GLenum pname, GLint value) {
 void (*fn)(GLuint path, GLenum pname, GLint value)=(void (*)(GLuint path, GLenum pname, GLint value))a5_gl_target(846);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathParameteriNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, pname, value);
 restore_x18(saved);
}
static void a5_glPathParameterivNV(GLuint path, GLenum pname, const GLint *value) {
 void (*fn)(GLuint path, GLenum pname, const GLint *value)=(void (*)(GLuint path, GLenum pname, const GLint *value))a5_gl_target(847);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathParameterivNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, pname, value);
 restore_x18(saved);
}
static void a5_glPathStencilDepthOffsetNV(GLfloat factor, GLfloat units) {
 void (*fn)(GLfloat factor, GLfloat units)=(void (*)(GLfloat factor, GLfloat units))a5_gl_target(848);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathStencilDepthOffsetNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(factor, units);
 restore_x18(saved);
}
static void a5_glPathStencilFuncNV(GLenum func, GLint ref, GLuint mask) {
 void (*fn)(GLenum func, GLint ref, GLuint mask)=(void (*)(GLenum func, GLint ref, GLuint mask))a5_gl_target(849);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathStencilFuncNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(func, ref, mask);
 restore_x18(saved);
}
static void a5_glPathStringNV(GLuint path, GLenum format, GLsizei length, const void *pathString) {
 void (*fn)(GLuint path, GLenum format, GLsizei length, const void *pathString)=(void (*)(GLuint path, GLenum format, GLsizei length, const void *pathString))a5_gl_target(850);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathStringNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, format, length, pathString);
 restore_x18(saved);
}
static void a5_glPathSubCommandsNV(GLuint path, GLsizei commandStart, GLsizei commandsToDelete, GLsizei numCommands, const GLubyte *commands, GLsizei numCoords, GLenum coordType, const void *coords) {
 void (*fn)(GLuint path, GLsizei commandStart, GLsizei commandsToDelete, GLsizei numCommands, const GLubyte *commands, GLsizei numCoords, GLenum coordType, const void *coords)=(void (*)(GLuint path, GLsizei commandStart, GLsizei commandsToDelete, GLsizei numCommands, const GLubyte *commands, GLsizei numCoords, GLenum coordType, const void *coords))a5_gl_target(851);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathSubCommandsNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, commandStart, commandsToDelete, numCommands, commands, numCoords, coordType, coords);
 restore_x18(saved);
}
static void a5_glPathSubCoordsNV(GLuint path, GLsizei coordStart, GLsizei numCoords, GLenum coordType, const void *coords) {
 void (*fn)(GLuint path, GLsizei coordStart, GLsizei numCoords, GLenum coordType, const void *coords)=(void (*)(GLuint path, GLsizei coordStart, GLsizei numCoords, GLenum coordType, const void *coords))a5_gl_target(852);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathSubCoordsNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, coordStart, numCoords, coordType, coords);
 restore_x18(saved);
}
static void a5_glPathTexGenNV(GLenum texCoordSet, GLenum genMode, GLint components, const GLfloat *coeffs) {
 void (*fn)(GLenum texCoordSet, GLenum genMode, GLint components, const GLfloat *coeffs)=(void (*)(GLenum texCoordSet, GLenum genMode, GLint components, const GLfloat *coeffs))a5_gl_target(853);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPathTexGenNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(texCoordSet, genMode, components, coeffs);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPauseTransformFeedback(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(854);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPauseTransformFeedback"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
static void a5_glPixelMapx(GLenum map, GLint size, const GLfixed *values) {
 void (*fn)(GLenum map, GLint size, const GLfixed *values)=(void (*)(GLenum map, GLint size, const GLfixed *values))a5_gl_target(855);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPixelMapx"); abort(); }
 uintptr_t saved=read_x18();
 fn(map, size, values);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPixelStorei(GLenum pname, GLint param) {
 void (*fn)(GLenum pname, GLint param)=(void (*)(GLenum pname, GLint param))a5_gl_target(856);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPixelStorei"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, param);
 restore_x18(saved);
}
static void a5_glPixelStorex(GLenum pname, GLfixed param) {
 void (*fn)(GLenum pname, GLfixed param)=(void (*)(GLenum pname, GLfixed param))a5_gl_target(857);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPixelStorex"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, param);
 restore_x18(saved);
}
static void a5_glPixelTransferxOES(GLenum pname, GLfixed param) {
 void (*fn)(GLenum pname, GLfixed param)=(void (*)(GLenum pname, GLfixed param))a5_gl_target(858);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPixelTransferxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, param);
 restore_x18(saved);
}
static void a5_glPixelZoomxOES(GLfixed xfactor, GLfixed yfactor) {
 void (*fn)(GLfixed xfactor, GLfixed yfactor)=(void (*)(GLfixed xfactor, GLfixed yfactor))a5_gl_target(859);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPixelZoomxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(xfactor, yfactor);
 restore_x18(saved);
}
static GLboolean a5_glPointAlongPathNV(GLuint path, GLsizei startSegment, GLsizei numSegments, GLfloat distance, GLfloat *x, GLfloat *y, GLfloat *tangentX, GLfloat *tangentY) {
 GLboolean (*fn)(GLuint path, GLsizei startSegment, GLsizei numSegments, GLfloat distance, GLfloat *x, GLfloat *y, GLfloat *tangentX, GLfloat *tangentY)=(GLboolean (*)(GLuint path, GLsizei startSegment, GLsizei numSegments, GLfloat distance, GLfloat *x, GLfloat *y, GLfloat *tangentX, GLfloat *tangentY))a5_gl_target(860);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPointAlongPathNV"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(path, startSegment, numSegments, distance, x, y, tangentX, tangentY);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glPointParameterf(GLenum pname, GLfloat param) {
 void (*fn)(GLenum pname, GLfloat param)=(void (*)(GLenum pname, GLfloat param))a5_gl_target(861);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPointParameterf"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPointParameterfv(GLenum pname, const GLfloat *params) {
 void (*fn)(GLenum pname, const GLfloat *params)=(void (*)(GLenum pname, const GLfloat *params))a5_gl_target(862);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPointParameterfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPointParameterx(GLenum pname, GLfixed param) {
 void (*fn)(GLenum pname, GLfixed param)=(void (*)(GLenum pname, GLfixed param))a5_gl_target(863);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPointParameterx"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, param);
 restore_x18(saved);
}
static void a5_glPointParameterxOES(GLenum pname, GLfixed param) {
 void (*fn)(GLenum pname, GLfixed param)=(void (*)(GLenum pname, GLfixed param))a5_gl_target(864);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPointParameterxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPointParameterxv(GLenum pname, const GLfixed *params) {
 void (*fn)(GLenum pname, const GLfixed *params)=(void (*)(GLenum pname, const GLfixed *params))a5_gl_target(865);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPointParameterxv"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, params);
 restore_x18(saved);
}
static void a5_glPointParameterxvOES(GLenum pname, const GLfixed *params) {
 void (*fn)(GLenum pname, const GLfixed *params)=(void (*)(GLenum pname, const GLfixed *params))a5_gl_target(866);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPointParameterxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPointSize(GLfloat size) {
 void (*fn)(GLfloat size)=(void (*)(GLfloat size))a5_gl_target(867);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPointSize"); abort(); }
 uintptr_t saved=read_x18();
 fn(size);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPointSizePointerOES(GLenum type, GLsizei stride, const void *pointer) {
 void (*fn)(GLenum type, GLsizei stride, const void *pointer)=(void (*)(GLenum type, GLsizei stride, const void *pointer))a5_gl_target(868);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPointSizePointerOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(type, stride, pointer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPointSizex(GLfixed size) {
 void (*fn)(GLfixed size)=(void (*)(GLfixed size))a5_gl_target(869);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPointSizex"); abort(); }
 uintptr_t saved=read_x18();
 fn(size);
 restore_x18(saved);
}
static void a5_glPointSizexOES(GLfixed size) {
 void (*fn)(GLfixed size)=(void (*)(GLfixed size))a5_gl_target(870);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPointSizexOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(size);
 restore_x18(saved);
}
static void a5_glPolygonModeNV(GLenum face, GLenum mode) {
 void (*fn)(GLenum face, GLenum mode)=(void (*)(GLenum face, GLenum mode))a5_gl_target(871);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPolygonModeNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(face, mode);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPolygonOffset(GLfloat factor, GLfloat units) {
 void (*fn)(GLfloat factor, GLfloat units)=(void (*)(GLfloat factor, GLfloat units))a5_gl_target(872);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPolygonOffset"); abort(); }
 uintptr_t saved=read_x18();
 fn(factor, units);
 restore_x18(saved);
}
static void a5_glPolygonOffsetClampEXT(GLfloat factor, GLfloat units, GLfloat clamp) {
 void (*fn)(GLfloat factor, GLfloat units, GLfloat clamp)=(void (*)(GLfloat factor, GLfloat units, GLfloat clamp))a5_gl_target(873);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPolygonOffsetClampEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(factor, units, clamp);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPolygonOffsetx(GLfixed factor, GLfixed units) {
 void (*fn)(GLfixed factor, GLfixed units)=(void (*)(GLfixed factor, GLfixed units))a5_gl_target(874);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPolygonOffsetx"); abort(); }
 uintptr_t saved=read_x18();
 fn(factor, units);
 restore_x18(saved);
}
static void a5_glPolygonOffsetxOES(GLfixed factor, GLfixed units) {
 void (*fn)(GLfixed factor, GLfixed units)=(void (*)(GLfixed factor, GLfixed units))a5_gl_target(875);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPolygonOffsetxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(factor, units);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPopDebugGroup(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(876);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPopDebugGroup"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPopDebugGroupKHR(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(877);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPopDebugGroupKHR"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPopGroupMarkerEXT(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(878);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPopGroupMarkerEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPopMatrix(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(879);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPopMatrix"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPrimitiveBoundingBox(GLfloat minX, GLfloat minY, GLfloat minZ, GLfloat minW, GLfloat maxX, GLfloat maxY, GLfloat maxZ, GLfloat maxW) {
 void (*fn)(GLfloat minX, GLfloat minY, GLfloat minZ, GLfloat minW, GLfloat maxX, GLfloat maxY, GLfloat maxZ, GLfloat maxW)=(void (*)(GLfloat minX, GLfloat minY, GLfloat minZ, GLfloat minW, GLfloat maxX, GLfloat maxY, GLfloat maxZ, GLfloat maxW))a5_gl_target(880);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPrimitiveBoundingBox"); abort(); }
 uintptr_t saved=read_x18();
 fn(minX, minY, minZ, minW, maxX, maxY, maxZ, maxW);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPrimitiveBoundingBoxEXT(GLfloat minX, GLfloat minY, GLfloat minZ, GLfloat minW, GLfloat maxX, GLfloat maxY, GLfloat maxZ, GLfloat maxW) {
 void (*fn)(GLfloat minX, GLfloat minY, GLfloat minZ, GLfloat minW, GLfloat maxX, GLfloat maxY, GLfloat maxZ, GLfloat maxW)=(void (*)(GLfloat minX, GLfloat minY, GLfloat minZ, GLfloat minW, GLfloat maxX, GLfloat maxY, GLfloat maxZ, GLfloat maxW))a5_gl_target(881);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPrimitiveBoundingBoxEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(minX, minY, minZ, minW, maxX, maxY, maxZ, maxW);
 restore_x18(saved);
}
static void a5_glPrimitiveBoundingBoxOES(GLfloat minX, GLfloat minY, GLfloat minZ, GLfloat minW, GLfloat maxX, GLfloat maxY, GLfloat maxZ, GLfloat maxW) {
 void (*fn)(GLfloat minX, GLfloat minY, GLfloat minZ, GLfloat minW, GLfloat maxX, GLfloat maxY, GLfloat maxZ, GLfloat maxW)=(void (*)(GLfloat minX, GLfloat minY, GLfloat minZ, GLfloat minW, GLfloat maxX, GLfloat maxY, GLfloat maxZ, GLfloat maxW))a5_gl_target(882);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPrimitiveBoundingBoxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(minX, minY, minZ, minW, maxX, maxY, maxZ, maxW);
 restore_x18(saved);
}
static void a5_glPrioritizeTexturesxOES(GLsizei n, const GLuint *textures, const GLfixed *priorities) {
 void (*fn)(GLsizei n, const GLuint *textures, const GLfixed *priorities)=(void (*)(GLsizei n, const GLuint *textures, const GLfixed *priorities))a5_gl_target(883);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPrioritizeTexturesxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(n, textures, priorities);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramBinary(GLuint program, GLenum binaryFormat, const void *binary, GLsizei length) {
 void (*fn)(GLuint program, GLenum binaryFormat, const void *binary, GLsizei length)=(void (*)(GLuint program, GLenum binaryFormat, const void *binary, GLsizei length))a5_gl_target(884);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramBinary"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, binaryFormat, binary, length);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramBinaryOES(GLuint program, GLenum binaryFormat, const void *binary, GLint length) {
 void (*fn)(GLuint program, GLenum binaryFormat, const void *binary, GLint length)=(void (*)(GLuint program, GLenum binaryFormat, const void *binary, GLint length))a5_gl_target(885);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramBinaryOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, binaryFormat, binary, length);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramParameteri(GLuint program, GLenum pname, GLint value) {
 void (*fn)(GLuint program, GLenum pname, GLint value)=(void (*)(GLuint program, GLenum pname, GLint value))a5_gl_target(886);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramParameteri"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, pname, value);
 restore_x18(saved);
}
static void a5_glProgramParameteriEXT(GLuint program, GLenum pname, GLint value) {
 void (*fn)(GLuint program, GLenum pname, GLint value)=(void (*)(GLuint program, GLenum pname, GLint value))a5_gl_target(887);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramParameteriEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, pname, value);
 restore_x18(saved);
}
static void a5_glProgramPathFragmentInputGenNV(GLuint program, GLint location, GLenum genMode, GLint components, const GLfloat *coeffs) {
 void (*fn)(GLuint program, GLint location, GLenum genMode, GLint components, const GLfloat *coeffs)=(void (*)(GLuint program, GLint location, GLenum genMode, GLint components, const GLfloat *coeffs))a5_gl_target(888);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramPathFragmentInputGenNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, genMode, components, coeffs);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform1f(GLuint program, GLint location, GLfloat v0) {
 void (*fn)(GLuint program, GLint location, GLfloat v0)=(void (*)(GLuint program, GLint location, GLfloat v0))a5_gl_target(889);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform1f"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0);
 restore_x18(saved);
}
static void a5_glProgramUniform1fEXT(GLuint program, GLint location, GLfloat v0) {
 void (*fn)(GLuint program, GLint location, GLfloat v0)=(void (*)(GLuint program, GLint location, GLfloat v0))a5_gl_target(890);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform1fEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform1fv(GLuint program, GLint location, GLsizei count, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLfloat *value))a5_gl_target(891);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform1fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform1fvEXT(GLuint program, GLint location, GLsizei count, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLfloat *value))a5_gl_target(892);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform1fvEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform1i(GLuint program, GLint location, GLint v0) {
 void (*fn)(GLuint program, GLint location, GLint v0)=(void (*)(GLuint program, GLint location, GLint v0))a5_gl_target(893);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform1i"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0);
 restore_x18(saved);
}
static void a5_glProgramUniform1i64NV(GLuint program, GLint location, GLint64EXT x) {
 void (*fn)(GLuint program, GLint location, GLint64EXT x)=(void (*)(GLuint program, GLint location, GLint64EXT x))a5_gl_target(894);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform1i64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, x);
 restore_x18(saved);
}
static void a5_glProgramUniform1i64vNV(GLuint program, GLint location, GLsizei count, const GLint64EXT *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLint64EXT *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLint64EXT *value))a5_gl_target(895);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform1i64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform1iEXT(GLuint program, GLint location, GLint v0) {
 void (*fn)(GLuint program, GLint location, GLint v0)=(void (*)(GLuint program, GLint location, GLint v0))a5_gl_target(896);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform1iEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform1iv(GLuint program, GLint location, GLsizei count, const GLint *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLint *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLint *value))a5_gl_target(897);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform1iv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform1ivEXT(GLuint program, GLint location, GLsizei count, const GLint *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLint *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLint *value))a5_gl_target(898);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform1ivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform1ui(GLuint program, GLint location, GLuint v0) {
 void (*fn)(GLuint program, GLint location, GLuint v0)=(void (*)(GLuint program, GLint location, GLuint v0))a5_gl_target(899);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform1ui"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0);
 restore_x18(saved);
}
static void a5_glProgramUniform1ui64NV(GLuint program, GLint location, GLuint64EXT x) {
 void (*fn)(GLuint program, GLint location, GLuint64EXT x)=(void (*)(GLuint program, GLint location, GLuint64EXT x))a5_gl_target(900);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform1ui64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, x);
 restore_x18(saved);
}
static void a5_glProgramUniform1ui64vNV(GLuint program, GLint location, GLsizei count, const GLuint64EXT *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLuint64EXT *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLuint64EXT *value))a5_gl_target(901);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform1ui64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform1uiEXT(GLuint program, GLint location, GLuint v0) {
 void (*fn)(GLuint program, GLint location, GLuint v0)=(void (*)(GLuint program, GLint location, GLuint v0))a5_gl_target(902);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform1uiEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform1uiv(GLuint program, GLint location, GLsizei count, const GLuint *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLuint *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLuint *value))a5_gl_target(903);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform1uiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform1uivEXT(GLuint program, GLint location, GLsizei count, const GLuint *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLuint *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLuint *value))a5_gl_target(904);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform1uivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform2f(GLuint program, GLint location, GLfloat v0, GLfloat v1) {
 void (*fn)(GLuint program, GLint location, GLfloat v0, GLfloat v1)=(void (*)(GLuint program, GLint location, GLfloat v0, GLfloat v1))a5_gl_target(905);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform2f"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1);
 restore_x18(saved);
}
static void a5_glProgramUniform2fEXT(GLuint program, GLint location, GLfloat v0, GLfloat v1) {
 void (*fn)(GLuint program, GLint location, GLfloat v0, GLfloat v1)=(void (*)(GLuint program, GLint location, GLfloat v0, GLfloat v1))a5_gl_target(906);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform2fEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform2fv(GLuint program, GLint location, GLsizei count, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLfloat *value))a5_gl_target(907);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform2fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform2fvEXT(GLuint program, GLint location, GLsizei count, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLfloat *value))a5_gl_target(908);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform2fvEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform2i(GLuint program, GLint location, GLint v0, GLint v1) {
 void (*fn)(GLuint program, GLint location, GLint v0, GLint v1)=(void (*)(GLuint program, GLint location, GLint v0, GLint v1))a5_gl_target(909);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform2i"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1);
 restore_x18(saved);
}
static void a5_glProgramUniform2i64NV(GLuint program, GLint location, GLint64EXT x, GLint64EXT y) {
 void (*fn)(GLuint program, GLint location, GLint64EXT x, GLint64EXT y)=(void (*)(GLuint program, GLint location, GLint64EXT x, GLint64EXT y))a5_gl_target(910);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform2i64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, x, y);
 restore_x18(saved);
}
static void a5_glProgramUniform2i64vNV(GLuint program, GLint location, GLsizei count, const GLint64EXT *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLint64EXT *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLint64EXT *value))a5_gl_target(911);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform2i64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform2iEXT(GLuint program, GLint location, GLint v0, GLint v1) {
 void (*fn)(GLuint program, GLint location, GLint v0, GLint v1)=(void (*)(GLuint program, GLint location, GLint v0, GLint v1))a5_gl_target(912);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform2iEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform2iv(GLuint program, GLint location, GLsizei count, const GLint *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLint *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLint *value))a5_gl_target(913);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform2iv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform2ivEXT(GLuint program, GLint location, GLsizei count, const GLint *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLint *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLint *value))a5_gl_target(914);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform2ivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform2ui(GLuint program, GLint location, GLuint v0, GLuint v1) {
 void (*fn)(GLuint program, GLint location, GLuint v0, GLuint v1)=(void (*)(GLuint program, GLint location, GLuint v0, GLuint v1))a5_gl_target(915);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform2ui"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1);
 restore_x18(saved);
}
static void a5_glProgramUniform2ui64NV(GLuint program, GLint location, GLuint64EXT x, GLuint64EXT y) {
 void (*fn)(GLuint program, GLint location, GLuint64EXT x, GLuint64EXT y)=(void (*)(GLuint program, GLint location, GLuint64EXT x, GLuint64EXT y))a5_gl_target(916);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform2ui64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, x, y);
 restore_x18(saved);
}
static void a5_glProgramUniform2ui64vNV(GLuint program, GLint location, GLsizei count, const GLuint64EXT *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLuint64EXT *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLuint64EXT *value))a5_gl_target(917);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform2ui64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform2uiEXT(GLuint program, GLint location, GLuint v0, GLuint v1) {
 void (*fn)(GLuint program, GLint location, GLuint v0, GLuint v1)=(void (*)(GLuint program, GLint location, GLuint v0, GLuint v1))a5_gl_target(918);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform2uiEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform2uiv(GLuint program, GLint location, GLsizei count, const GLuint *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLuint *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLuint *value))a5_gl_target(919);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform2uiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform2uivEXT(GLuint program, GLint location, GLsizei count, const GLuint *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLuint *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLuint *value))a5_gl_target(920);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform2uivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform3f(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2) {
 void (*fn)(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2)=(void (*)(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2))a5_gl_target(921);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform3f"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1, v2);
 restore_x18(saved);
}
static void a5_glProgramUniform3fEXT(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2) {
 void (*fn)(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2)=(void (*)(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2))a5_gl_target(922);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform3fEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1, v2);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform3fv(GLuint program, GLint location, GLsizei count, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLfloat *value))a5_gl_target(923);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform3fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform3fvEXT(GLuint program, GLint location, GLsizei count, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLfloat *value))a5_gl_target(924);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform3fvEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform3i(GLuint program, GLint location, GLint v0, GLint v1, GLint v2) {
 void (*fn)(GLuint program, GLint location, GLint v0, GLint v1, GLint v2)=(void (*)(GLuint program, GLint location, GLint v0, GLint v1, GLint v2))a5_gl_target(925);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform3i"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1, v2);
 restore_x18(saved);
}
static void a5_glProgramUniform3i64NV(GLuint program, GLint location, GLint64EXT x, GLint64EXT y, GLint64EXT z) {
 void (*fn)(GLuint program, GLint location, GLint64EXT x, GLint64EXT y, GLint64EXT z)=(void (*)(GLuint program, GLint location, GLint64EXT x, GLint64EXT y, GLint64EXT z))a5_gl_target(926);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform3i64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, x, y, z);
 restore_x18(saved);
}
static void a5_glProgramUniform3i64vNV(GLuint program, GLint location, GLsizei count, const GLint64EXT *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLint64EXT *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLint64EXT *value))a5_gl_target(927);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform3i64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform3iEXT(GLuint program, GLint location, GLint v0, GLint v1, GLint v2) {
 void (*fn)(GLuint program, GLint location, GLint v0, GLint v1, GLint v2)=(void (*)(GLuint program, GLint location, GLint v0, GLint v1, GLint v2))a5_gl_target(928);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform3iEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1, v2);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform3iv(GLuint program, GLint location, GLsizei count, const GLint *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLint *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLint *value))a5_gl_target(929);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform3iv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform3ivEXT(GLuint program, GLint location, GLsizei count, const GLint *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLint *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLint *value))a5_gl_target(930);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform3ivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform3ui(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2) {
 void (*fn)(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2)=(void (*)(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2))a5_gl_target(931);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform3ui"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1, v2);
 restore_x18(saved);
}
static void a5_glProgramUniform3ui64NV(GLuint program, GLint location, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z) {
 void (*fn)(GLuint program, GLint location, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z)=(void (*)(GLuint program, GLint location, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z))a5_gl_target(932);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform3ui64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, x, y, z);
 restore_x18(saved);
}
static void a5_glProgramUniform3ui64vNV(GLuint program, GLint location, GLsizei count, const GLuint64EXT *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLuint64EXT *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLuint64EXT *value))a5_gl_target(933);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform3ui64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform3uiEXT(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2) {
 void (*fn)(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2)=(void (*)(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2))a5_gl_target(934);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform3uiEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1, v2);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform3uiv(GLuint program, GLint location, GLsizei count, const GLuint *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLuint *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLuint *value))a5_gl_target(935);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform3uiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform3uivEXT(GLuint program, GLint location, GLsizei count, const GLuint *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLuint *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLuint *value))a5_gl_target(936);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform3uivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform4f(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3) {
 void (*fn)(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3)=(void (*)(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3))a5_gl_target(937);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform4f"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1, v2, v3);
 restore_x18(saved);
}
static void a5_glProgramUniform4fEXT(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3) {
 void (*fn)(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3)=(void (*)(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3))a5_gl_target(938);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform4fEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1, v2, v3);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform4fv(GLuint program, GLint location, GLsizei count, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLfloat *value))a5_gl_target(939);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform4fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform4fvEXT(GLuint program, GLint location, GLsizei count, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLfloat *value))a5_gl_target(940);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform4fvEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform4i(GLuint program, GLint location, GLint v0, GLint v1, GLint v2, GLint v3) {
 void (*fn)(GLuint program, GLint location, GLint v0, GLint v1, GLint v2, GLint v3)=(void (*)(GLuint program, GLint location, GLint v0, GLint v1, GLint v2, GLint v3))a5_gl_target(941);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform4i"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1, v2, v3);
 restore_x18(saved);
}
static void a5_glProgramUniform4i64NV(GLuint program, GLint location, GLint64EXT x, GLint64EXT y, GLint64EXT z, GLint64EXT w) {
 void (*fn)(GLuint program, GLint location, GLint64EXT x, GLint64EXT y, GLint64EXT z, GLint64EXT w)=(void (*)(GLuint program, GLint location, GLint64EXT x, GLint64EXT y, GLint64EXT z, GLint64EXT w))a5_gl_target(942);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform4i64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, x, y, z, w);
 restore_x18(saved);
}
static void a5_glProgramUniform4i64vNV(GLuint program, GLint location, GLsizei count, const GLint64EXT *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLint64EXT *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLint64EXT *value))a5_gl_target(943);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform4i64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform4iEXT(GLuint program, GLint location, GLint v0, GLint v1, GLint v2, GLint v3) {
 void (*fn)(GLuint program, GLint location, GLint v0, GLint v1, GLint v2, GLint v3)=(void (*)(GLuint program, GLint location, GLint v0, GLint v1, GLint v2, GLint v3))a5_gl_target(944);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform4iEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1, v2, v3);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform4iv(GLuint program, GLint location, GLsizei count, const GLint *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLint *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLint *value))a5_gl_target(945);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform4iv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform4ivEXT(GLuint program, GLint location, GLsizei count, const GLint *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLint *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLint *value))a5_gl_target(946);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform4ivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform4ui(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3) {
 void (*fn)(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3)=(void (*)(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3))a5_gl_target(947);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform4ui"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1, v2, v3);
 restore_x18(saved);
}
static void a5_glProgramUniform4ui64NV(GLuint program, GLint location, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z, GLuint64EXT w) {
 void (*fn)(GLuint program, GLint location, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z, GLuint64EXT w)=(void (*)(GLuint program, GLint location, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z, GLuint64EXT w))a5_gl_target(948);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform4ui64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, x, y, z, w);
 restore_x18(saved);
}
static void a5_glProgramUniform4ui64vNV(GLuint program, GLint location, GLsizei count, const GLuint64EXT *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLuint64EXT *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLuint64EXT *value))a5_gl_target(949);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform4ui64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform4uiEXT(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3) {
 void (*fn)(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3)=(void (*)(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3))a5_gl_target(950);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform4uiEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, v0, v1, v2, v3);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniform4uiv(GLuint program, GLint location, GLsizei count, const GLuint *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLuint *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLuint *value))a5_gl_target(951);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform4uiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniform4uivEXT(GLuint program, GLint location, GLsizei count, const GLuint *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLuint *value)=(void (*)(GLuint program, GLint location, GLsizei count, const GLuint *value))a5_gl_target(952);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniform4uivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, value);
 restore_x18(saved);
}
static void a5_glProgramUniformHandleui64IMG(GLuint program, GLint location, GLuint64 value) {
 void (*fn)(GLuint program, GLint location, GLuint64 value)=(void (*)(GLuint program, GLint location, GLuint64 value))a5_gl_target(953);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformHandleui64IMG"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, value);
 restore_x18(saved);
}
static void a5_glProgramUniformHandleui64NV(GLuint program, GLint location, GLuint64 value) {
 void (*fn)(GLuint program, GLint location, GLuint64 value)=(void (*)(GLuint program, GLint location, GLuint64 value))a5_gl_target(954);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformHandleui64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, value);
 restore_x18(saved);
}
static void a5_glProgramUniformHandleui64vIMG(GLuint program, GLint location, GLsizei count, const GLuint64 *values) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLuint64 *values)=(void (*)(GLuint program, GLint location, GLsizei count, const GLuint64 *values))a5_gl_target(955);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformHandleui64vIMG"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, values);
 restore_x18(saved);
}
static void a5_glProgramUniformHandleui64vNV(GLuint program, GLint location, GLsizei count, const GLuint64 *values) {
 void (*fn)(GLuint program, GLint location, GLsizei count, const GLuint64 *values)=(void (*)(GLuint program, GLint location, GLsizei count, const GLuint64 *values))a5_gl_target(956);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformHandleui64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, values);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniformMatrix2fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(957);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix2fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
static void a5_glProgramUniformMatrix2fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(958);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix2fvEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniformMatrix2x3fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(959);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix2x3fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
static void a5_glProgramUniformMatrix2x3fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(960);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix2x3fvEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniformMatrix2x4fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(961);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix2x4fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
static void a5_glProgramUniformMatrix2x4fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(962);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix2x4fvEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniformMatrix3fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(963);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix3fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
static void a5_glProgramUniformMatrix3fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(964);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix3fvEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniformMatrix3x2fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(965);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix3x2fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
static void a5_glProgramUniformMatrix3x2fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(966);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix3x2fvEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniformMatrix3x4fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(967);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix3x4fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
static void a5_glProgramUniformMatrix3x4fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(968);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix3x4fvEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniformMatrix4fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(969);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix4fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
static void a5_glProgramUniformMatrix4fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(970);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix4fvEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniformMatrix4x2fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(971);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix4x2fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
static void a5_glProgramUniformMatrix4x2fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(972);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix4x2fvEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glProgramUniformMatrix4x3fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(973);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix4x3fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
static void a5_glProgramUniformMatrix4x3fvEXT(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(974);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glProgramUniformMatrix4x3fvEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPushDebugGroup(GLenum source, GLuint id, GLsizei length, const GLchar *message) {
 void (*fn)(GLenum source, GLuint id, GLsizei length, const GLchar *message)=(void (*)(GLenum source, GLuint id, GLsizei length, const GLchar *message))a5_gl_target(975);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPushDebugGroup"); abort(); }
 uintptr_t saved=read_x18();
 fn(source, id, length, message);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPushDebugGroupKHR(GLenum source, GLuint id, GLsizei length, const GLchar *message) {
 void (*fn)(GLenum source, GLuint id, GLsizei length, const GLchar *message)=(void (*)(GLenum source, GLuint id, GLsizei length, const GLchar *message))a5_gl_target(976);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPushDebugGroupKHR"); abort(); }
 uintptr_t saved=read_x18();
 fn(source, id, length, message);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPushGroupMarkerEXT(GLsizei length, const GLchar *marker) {
 void (*fn)(GLsizei length, const GLchar *marker)=(void (*)(GLsizei length, const GLchar *marker))a5_gl_target(977);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPushGroupMarkerEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(length, marker);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glPushMatrix(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(978);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glPushMatrix"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glQueryCounterEXT(GLuint id, GLenum target) {
 void (*fn)(GLuint id, GLenum target)=(void (*)(GLuint id, GLenum target))a5_gl_target(979);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glQueryCounterEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(id, target);
 restore_x18(saved);
}
static GLbitfield a5_glQueryMatrixxOES(GLfixed *mantissa, GLint *exponent) {
 GLbitfield (*fn)(GLfixed *mantissa, GLint *exponent)=(GLbitfield (*)(GLfixed *mantissa, GLint *exponent))a5_gl_target(980);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glQueryMatrixxOES"); abort(); }
 uintptr_t saved=read_x18();
 GLbitfield result=fn(mantissa, exponent);
 restore_x18(saved);
 return result;
}
static void a5_glRasterPos2xOES(GLfixed x, GLfixed y) {
 void (*fn)(GLfixed x, GLfixed y)=(void (*)(GLfixed x, GLfixed y))a5_gl_target(981);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRasterPos2xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y);
 restore_x18(saved);
}
static void a5_glRasterPos2xvOES(const GLfixed *coords) {
 void (*fn)(const GLfixed *coords)=(void (*)(const GLfixed *coords))a5_gl_target(982);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRasterPos2xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
static void a5_glRasterPos3xOES(GLfixed x, GLfixed y, GLfixed z) {
 void (*fn)(GLfixed x, GLfixed y, GLfixed z)=(void (*)(GLfixed x, GLfixed y, GLfixed z))a5_gl_target(983);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRasterPos3xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, z);
 restore_x18(saved);
}
static void a5_glRasterPos3xvOES(const GLfixed *coords) {
 void (*fn)(const GLfixed *coords)=(void (*)(const GLfixed *coords))a5_gl_target(984);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRasterPos3xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
static void a5_glRasterPos4xOES(GLfixed x, GLfixed y, GLfixed z, GLfixed w) {
 void (*fn)(GLfixed x, GLfixed y, GLfixed z, GLfixed w)=(void (*)(GLfixed x, GLfixed y, GLfixed z, GLfixed w))a5_gl_target(985);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRasterPos4xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, z, w);
 restore_x18(saved);
}
static void a5_glRasterPos4xvOES(const GLfixed *coords) {
 void (*fn)(const GLfixed *coords)=(void (*)(const GLfixed *coords))a5_gl_target(986);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRasterPos4xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
static void a5_glRasterSamplesEXT(GLuint samples, GLboolean fixedsamplelocations) {
 void (*fn)(GLuint samples, GLboolean fixedsamplelocations)=(void (*)(GLuint samples, GLboolean fixedsamplelocations))a5_gl_target(987);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRasterSamplesEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(samples, fixedsamplelocations);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glReadBuffer(GLenum src) {
 void (*fn)(GLenum src)=(void (*)(GLenum src))a5_gl_target(988);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glReadBuffer"); abort(); }
 uintptr_t saved=read_x18();
 fn(src);
 restore_x18(saved);
}
static void a5_glReadBufferIndexedEXT(GLenum src, GLint index) {
 void (*fn)(GLenum src, GLint index)=(void (*)(GLenum src, GLint index))a5_gl_target(989);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glReadBufferIndexedEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(src, index);
 restore_x18(saved);
}
static void a5_glReadBufferNV(GLenum mode) {
 void (*fn)(GLenum mode)=(void (*)(GLenum mode))a5_gl_target(990);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glReadBufferNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void *pixels) {
 void (*fn)(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void *pixels)=(void (*)(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void *pixels))a5_gl_target(991);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glReadPixels"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, width, height, format, type, pixels);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glReadnPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLsizei bufSize, void *data) {
 void (*fn)(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLsizei bufSize, void *data)=(void (*)(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLsizei bufSize, void *data))a5_gl_target(992);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glReadnPixels"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, width, height, format, type, bufSize, data);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glReadnPixelsEXT(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLsizei bufSize, void *data) {
 void (*fn)(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLsizei bufSize, void *data)=(void (*)(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLsizei bufSize, void *data))a5_gl_target(993);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glReadnPixelsEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, width, height, format, type, bufSize, data);
 restore_x18(saved);
}
static void a5_glReadnPixelsKHR(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLsizei bufSize, void *data) {
 void (*fn)(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLsizei bufSize, void *data)=(void (*)(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLsizei bufSize, void *data))a5_gl_target(994);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glReadnPixelsKHR"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, width, height, format, type, bufSize, data);
 restore_x18(saved);
}
static void a5_glRectxOES(GLfixed x1, GLfixed y1, GLfixed x2, GLfixed y2) {
 void (*fn)(GLfixed x1, GLfixed y1, GLfixed x2, GLfixed y2)=(void (*)(GLfixed x1, GLfixed y1, GLfixed x2, GLfixed y2))a5_gl_target(995);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRectxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(x1, y1, x2, y2);
 restore_x18(saved);
}
static void a5_glRectxvOES(const GLfixed *v1, const GLfixed *v2) {
 void (*fn)(const GLfixed *v1, const GLfixed *v2)=(void (*)(const GLfixed *v1, const GLfixed *v2))a5_gl_target(996);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRectxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(v1, v2);
 restore_x18(saved);
}
static GLboolean a5_glReleaseKeyedMutexWin32EXT(GLuint memory, GLuint64 key) {
 GLboolean (*fn)(GLuint memory, GLuint64 key)=(GLboolean (*)(GLuint memory, GLuint64 key))a5_gl_target(997);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glReleaseKeyedMutexWin32EXT"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(memory, key);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glReleaseShaderCompiler(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(998);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glReleaseShaderCompiler"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glRenderbufferStorage(GLenum target, GLenum internalformat, GLsizei width, GLsizei height) {
 void (*fn)(GLenum target, GLenum internalformat, GLsizei width, GLsizei height)=(void (*)(GLenum target, GLenum internalformat, GLsizei width, GLsizei height))a5_gl_target(999);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRenderbufferStorage"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, internalformat, width, height);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glRenderbufferStorageMultisample(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height) {
 void (*fn)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height)=(void (*)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height))a5_gl_target(1000);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRenderbufferStorageMultisample"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, samples, internalformat, width, height);
 restore_x18(saved);
}
static void a5_glRenderbufferStorageMultisampleANGLE(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height) {
 void (*fn)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height)=(void (*)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height))a5_gl_target(1001);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRenderbufferStorageMultisampleANGLE"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, samples, internalformat, width, height);
 restore_x18(saved);
}
static void a5_glRenderbufferStorageMultisampleAPPLE(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height) {
 void (*fn)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height)=(void (*)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height))a5_gl_target(1002);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRenderbufferStorageMultisampleAPPLE"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, samples, internalformat, width, height);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glRenderbufferStorageMultisampleEXT(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height) {
 void (*fn)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height)=(void (*)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height))a5_gl_target(1003);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRenderbufferStorageMultisampleEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, samples, internalformat, width, height);
 restore_x18(saved);
}
static void a5_glRenderbufferStorageMultisampleIMG(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height) {
 void (*fn)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height)=(void (*)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height))a5_gl_target(1004);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRenderbufferStorageMultisampleIMG"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, samples, internalformat, width, height);
 restore_x18(saved);
}
static void a5_glRenderbufferStorageMultisampleNV(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height) {
 void (*fn)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height)=(void (*)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height))a5_gl_target(1005);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRenderbufferStorageMultisampleNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, samples, internalformat, width, height);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glRenderbufferStorageOES(GLenum target, GLenum internalformat, GLsizei width, GLsizei height) {
 void (*fn)(GLenum target, GLenum internalformat, GLsizei width, GLsizei height)=(void (*)(GLenum target, GLenum internalformat, GLsizei width, GLsizei height))a5_gl_target(1006);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRenderbufferStorageOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, internalformat, width, height);
 restore_x18(saved);
}
static void a5_glResolveDepthValuesNV(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(1007);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glResolveDepthValuesNV"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
static void a5_glResolveMultisampleFramebufferAPPLE(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(1008);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glResolveMultisampleFramebufferAPPLE"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glResumeTransformFeedback(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(1009);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glResumeTransformFeedback"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glRotatef(GLfloat angle, GLfloat x, GLfloat y, GLfloat z) {
 void (*fn)(GLfloat angle, GLfloat x, GLfloat y, GLfloat z)=(void (*)(GLfloat angle, GLfloat x, GLfloat y, GLfloat z))a5_gl_target(1010);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRotatef"); abort(); }
 uintptr_t saved=read_x18();
 fn(angle, x, y, z);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glRotatex(GLfixed angle, GLfixed x, GLfixed y, GLfixed z) {
 void (*fn)(GLfixed angle, GLfixed x, GLfixed y, GLfixed z)=(void (*)(GLfixed angle, GLfixed x, GLfixed y, GLfixed z))a5_gl_target(1011);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRotatex"); abort(); }
 uintptr_t saved=read_x18();
 fn(angle, x, y, z);
 restore_x18(saved);
}
static void a5_glRotatexOES(GLfixed angle, GLfixed x, GLfixed y, GLfixed z) {
 void (*fn)(GLfixed angle, GLfixed x, GLfixed y, GLfixed z)=(void (*)(GLfixed angle, GLfixed x, GLfixed y, GLfixed z))a5_gl_target(1012);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glRotatexOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(angle, x, y, z);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glSampleCoverage(GLfloat value, GLboolean invert) {
 void (*fn)(GLfloat value, GLboolean invert)=(void (*)(GLfloat value, GLboolean invert))a5_gl_target(1013);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSampleCoverage"); abort(); }
 uintptr_t saved=read_x18();
 fn(value, invert);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glSampleCoveragex(GLclampx value, GLboolean invert) {
 void (*fn)(GLclampx value, GLboolean invert)=(void (*)(GLclampx value, GLboolean invert))a5_gl_target(1014);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSampleCoveragex"); abort(); }
 uintptr_t saved=read_x18();
 fn(value, invert);
 restore_x18(saved);
}
static void a5_glSampleCoveragexOES(GLclampx value, GLboolean invert) {
 void (*fn)(GLclampx value, GLboolean invert)=(void (*)(GLclampx value, GLboolean invert))a5_gl_target(1015);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSampleCoveragexOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(value, invert);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glSampleMaski(GLuint maskNumber, GLbitfield mask) {
 void (*fn)(GLuint maskNumber, GLbitfield mask)=(void (*)(GLuint maskNumber, GLbitfield mask))a5_gl_target(1016);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSampleMaski"); abort(); }
 uintptr_t saved=read_x18();
 fn(maskNumber, mask);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glSamplerParameterIiv(GLuint sampler, GLenum pname, const GLint *param) {
 void (*fn)(GLuint sampler, GLenum pname, const GLint *param)=(void (*)(GLuint sampler, GLenum pname, const GLint *param))a5_gl_target(1017);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSamplerParameterIiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glSamplerParameterIivEXT(GLuint sampler, GLenum pname, const GLint *param) {
 void (*fn)(GLuint sampler, GLenum pname, const GLint *param)=(void (*)(GLuint sampler, GLenum pname, const GLint *param))a5_gl_target(1018);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSamplerParameterIivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, param);
 restore_x18(saved);
}
static void a5_glSamplerParameterIivOES(GLuint sampler, GLenum pname, const GLint *param) {
 void (*fn)(GLuint sampler, GLenum pname, const GLint *param)=(void (*)(GLuint sampler, GLenum pname, const GLint *param))a5_gl_target(1019);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSamplerParameterIivOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glSamplerParameterIuiv(GLuint sampler, GLenum pname, const GLuint *param) {
 void (*fn)(GLuint sampler, GLenum pname, const GLuint *param)=(void (*)(GLuint sampler, GLenum pname, const GLuint *param))a5_gl_target(1020);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSamplerParameterIuiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glSamplerParameterIuivEXT(GLuint sampler, GLenum pname, const GLuint *param) {
 void (*fn)(GLuint sampler, GLenum pname, const GLuint *param)=(void (*)(GLuint sampler, GLenum pname, const GLuint *param))a5_gl_target(1021);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSamplerParameterIuivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, param);
 restore_x18(saved);
}
static void a5_glSamplerParameterIuivOES(GLuint sampler, GLenum pname, const GLuint *param) {
 void (*fn)(GLuint sampler, GLenum pname, const GLuint *param)=(void (*)(GLuint sampler, GLenum pname, const GLuint *param))a5_gl_target(1022);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSamplerParameterIuivOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glSamplerParameterf(GLuint sampler, GLenum pname, GLfloat param) {
 void (*fn)(GLuint sampler, GLenum pname, GLfloat param)=(void (*)(GLuint sampler, GLenum pname, GLfloat param))a5_gl_target(1023);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSamplerParameterf"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glSamplerParameterfv(GLuint sampler, GLenum pname, const GLfloat *param) {
 void (*fn)(GLuint sampler, GLenum pname, const GLfloat *param)=(void (*)(GLuint sampler, GLenum pname, const GLfloat *param))a5_gl_target(1024);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSamplerParameterfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glSamplerParameteri(GLuint sampler, GLenum pname, GLint param) {
 void (*fn)(GLuint sampler, GLenum pname, GLint param)=(void (*)(GLuint sampler, GLenum pname, GLint param))a5_gl_target(1025);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSamplerParameteri"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glSamplerParameteriv(GLuint sampler, GLenum pname, const GLint *param) {
 void (*fn)(GLuint sampler, GLenum pname, const GLint *param)=(void (*)(GLuint sampler, GLenum pname, const GLint *param))a5_gl_target(1026);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSamplerParameteriv"); abort(); }
 uintptr_t saved=read_x18();
 fn(sampler, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glScalef(GLfloat x, GLfloat y, GLfloat z) {
 void (*fn)(GLfloat x, GLfloat y, GLfloat z)=(void (*)(GLfloat x, GLfloat y, GLfloat z))a5_gl_target(1027);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glScalef"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, z);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glScalex(GLfixed x, GLfixed y, GLfixed z) {
 void (*fn)(GLfixed x, GLfixed y, GLfixed z)=(void (*)(GLfixed x, GLfixed y, GLfixed z))a5_gl_target(1028);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glScalex"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, z);
 restore_x18(saved);
}
static void a5_glScalexOES(GLfixed x, GLfixed y, GLfixed z) {
 void (*fn)(GLfixed x, GLfixed y, GLfixed z)=(void (*)(GLfixed x, GLfixed y, GLfixed z))a5_gl_target(1029);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glScalexOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, z);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glScissor(GLint x, GLint y, GLsizei width, GLsizei height) {
 void (*fn)(GLint x, GLint y, GLsizei width, GLsizei height)=(void (*)(GLint x, GLint y, GLsizei width, GLsizei height))a5_gl_target(1030);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glScissor"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, width, height);
 restore_x18(saved);
}
static void a5_glScissorArrayvNV(GLuint first, GLsizei count, const GLint *v) {
 void (*fn)(GLuint first, GLsizei count, const GLint *v)=(void (*)(GLuint first, GLsizei count, const GLint *v))a5_gl_target(1031);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glScissorArrayvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(first, count, v);
 restore_x18(saved);
}
static void a5_glScissorArrayvOES(GLuint first, GLsizei count, const GLint *v) {
 void (*fn)(GLuint first, GLsizei count, const GLint *v)=(void (*)(GLuint first, GLsizei count, const GLint *v))a5_gl_target(1032);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glScissorArrayvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(first, count, v);
 restore_x18(saved);
}
static void a5_glScissorIndexedNV(GLuint index, GLint left, GLint bottom, GLsizei width, GLsizei height) {
 void (*fn)(GLuint index, GLint left, GLint bottom, GLsizei width, GLsizei height)=(void (*)(GLuint index, GLint left, GLint bottom, GLsizei width, GLsizei height))a5_gl_target(1033);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glScissorIndexedNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, left, bottom, width, height);
 restore_x18(saved);
}
static void a5_glScissorIndexedOES(GLuint index, GLint left, GLint bottom, GLsizei width, GLsizei height) {
 void (*fn)(GLuint index, GLint left, GLint bottom, GLsizei width, GLsizei height)=(void (*)(GLuint index, GLint left, GLint bottom, GLsizei width, GLsizei height))a5_gl_target(1034);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glScissorIndexedOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, left, bottom, width, height);
 restore_x18(saved);
}
static void a5_glScissorIndexedvNV(GLuint index, const GLint *v) {
 void (*fn)(GLuint index, const GLint *v)=(void (*)(GLuint index, const GLint *v))a5_gl_target(1035);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glScissorIndexedvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, v);
 restore_x18(saved);
}
static void a5_glScissorIndexedvOES(GLuint index, const GLint *v) {
 void (*fn)(GLuint index, const GLint *v)=(void (*)(GLuint index, const GLint *v))a5_gl_target(1036);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glScissorIndexedvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, v);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glSelectPerfMonitorCountersAMD(GLuint monitor, GLboolean enable, GLuint group, GLint numCounters, GLuint *counterList) {
 void (*fn)(GLuint monitor, GLboolean enable, GLuint group, GLint numCounters, GLuint *counterList)=(void (*)(GLuint monitor, GLboolean enable, GLuint group, GLint numCounters, GLuint *counterList))a5_gl_target(1037);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSelectPerfMonitorCountersAMD"); abort(); }
 uintptr_t saved=read_x18();
 fn(monitor, enable, group, numCounters, counterList);
 restore_x18(saved);
}
static void a5_glSemaphoreParameterui64vEXT(GLuint semaphore, GLenum pname, const GLuint64 *params) {
 void (*fn)(GLuint semaphore, GLenum pname, const GLuint64 *params)=(void (*)(GLuint semaphore, GLenum pname, const GLuint64 *params))a5_gl_target(1038);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSemaphoreParameterui64vEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(semaphore, pname, params);
 restore_x18(saved);
}
static void a5_glSetFenceNV(GLuint fence, GLenum condition) {
 void (*fn)(GLuint fence, GLenum condition)=(void (*)(GLuint fence, GLenum condition))a5_gl_target(1039);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSetFenceNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(fence, condition);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glShadeModel(GLenum mode) {
 void (*fn)(GLenum mode)=(void (*)(GLenum mode))a5_gl_target(1040);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glShadeModel"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glShaderBinary(GLsizei count, const GLuint *shaders, GLenum binaryformat, const void *binary, GLsizei length) {
 void (*fn)(GLsizei count, const GLuint *shaders, GLenum binaryformat, const void *binary, GLsizei length)=(void (*)(GLsizei count, const GLuint *shaders, GLenum binaryformat, const void *binary, GLsizei length))a5_gl_target(1041);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glShaderBinary"); abort(); }
 uintptr_t saved=read_x18();
 fn(count, shaders, binaryformat, binary, length);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glShaderSource(GLuint shader, GLsizei count, const GLchar *const*string, const GLint *length) {
 void (*fn)(GLuint shader, GLsizei count, const GLchar *const*string, const GLint *length)=(void (*)(GLuint shader, GLsizei count, const GLchar *const*string, const GLint *length))a5_gl_target(1042);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glShaderSource"); abort(); }
 uintptr_t saved=read_x18();
 fn(shader, count, string, length);
 restore_x18(saved);
}
static void a5_glSignalSemaphoreEXT(GLuint semaphore, GLuint numBufferBarriers, const GLuint *buffers, GLuint numTextureBarriers, const GLuint *textures, const GLenum *dstLayouts) {
 void (*fn)(GLuint semaphore, GLuint numBufferBarriers, const GLuint *buffers, GLuint numTextureBarriers, const GLuint *textures, const GLenum *dstLayouts)=(void (*)(GLuint semaphore, GLuint numBufferBarriers, const GLuint *buffers, GLuint numTextureBarriers, const GLuint *textures, const GLenum *dstLayouts))a5_gl_target(1043);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSignalSemaphoreEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(semaphore, numBufferBarriers, buffers, numTextureBarriers, textures, dstLayouts);
 restore_x18(saved);
}
static void a5_glSignalVkFenceNV(GLuint64 vkFence) {
 void (*fn)(GLuint64 vkFence)=(void (*)(GLuint64 vkFence))a5_gl_target(1044);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSignalVkFenceNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(vkFence);
 restore_x18(saved);
}
static void a5_glSignalVkSemaphoreNV(GLuint64 vkSemaphore) {
 void (*fn)(GLuint64 vkSemaphore)=(void (*)(GLuint64 vkSemaphore))a5_gl_target(1045);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSignalVkSemaphoreNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(vkSemaphore);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glStartTilingQCOM(GLuint x, GLuint y, GLuint width, GLuint height, GLbitfield preserveMask) {
 void (*fn)(GLuint x, GLuint y, GLuint width, GLuint height, GLbitfield preserveMask)=(void (*)(GLuint x, GLuint y, GLuint width, GLuint height, GLbitfield preserveMask))a5_gl_target(1046);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glStartTilingQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, width, height, preserveMask);
 restore_x18(saved);
}
static void a5_glStencilFillPathInstancedNV(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLenum fillMode, GLuint mask, GLenum transformType, const GLfloat *transformValues) {
 void (*fn)(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLenum fillMode, GLuint mask, GLenum transformType, const GLfloat *transformValues)=(void (*)(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLenum fillMode, GLuint mask, GLenum transformType, const GLfloat *transformValues))a5_gl_target(1047);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glStencilFillPathInstancedNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(numPaths, pathNameType, paths, pathBase, fillMode, mask, transformType, transformValues);
 restore_x18(saved);
}
static void a5_glStencilFillPathNV(GLuint path, GLenum fillMode, GLuint mask) {
 void (*fn)(GLuint path, GLenum fillMode, GLuint mask)=(void (*)(GLuint path, GLenum fillMode, GLuint mask))a5_gl_target(1048);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glStencilFillPathNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, fillMode, mask);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glStencilFunc(GLenum func, GLint ref, GLuint mask) {
 void (*fn)(GLenum func, GLint ref, GLuint mask)=(void (*)(GLenum func, GLint ref, GLuint mask))a5_gl_target(1049);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glStencilFunc"); abort(); }
 uintptr_t saved=read_x18();
 fn(func, ref, mask);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glStencilFuncSeparate(GLenum face, GLenum func, GLint ref, GLuint mask) {
 void (*fn)(GLenum face, GLenum func, GLint ref, GLuint mask)=(void (*)(GLenum face, GLenum func, GLint ref, GLuint mask))a5_gl_target(1050);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glStencilFuncSeparate"); abort(); }
 uintptr_t saved=read_x18();
 fn(face, func, ref, mask);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glStencilMask(GLuint mask) {
 void (*fn)(GLuint mask)=(void (*)(GLuint mask))a5_gl_target(1051);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glStencilMask"); abort(); }
 uintptr_t saved=read_x18();
 fn(mask);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glStencilMaskSeparate(GLenum face, GLuint mask) {
 void (*fn)(GLenum face, GLuint mask)=(void (*)(GLenum face, GLuint mask))a5_gl_target(1052);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glStencilMaskSeparate"); abort(); }
 uintptr_t saved=read_x18();
 fn(face, mask);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glStencilOp(GLenum fail, GLenum zfail, GLenum zpass) {
 void (*fn)(GLenum fail, GLenum zfail, GLenum zpass)=(void (*)(GLenum fail, GLenum zfail, GLenum zpass))a5_gl_target(1053);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glStencilOp"); abort(); }
 uintptr_t saved=read_x18();
 fn(fail, zfail, zpass);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glStencilOpSeparate(GLenum face, GLenum sfail, GLenum dpfail, GLenum dppass) {
 void (*fn)(GLenum face, GLenum sfail, GLenum dpfail, GLenum dppass)=(void (*)(GLenum face, GLenum sfail, GLenum dpfail, GLenum dppass))a5_gl_target(1054);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glStencilOpSeparate"); abort(); }
 uintptr_t saved=read_x18();
 fn(face, sfail, dpfail, dppass);
 restore_x18(saved);
}
static void a5_glStencilStrokePathInstancedNV(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLint reference, GLuint mask, GLenum transformType, const GLfloat *transformValues) {
 void (*fn)(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLint reference, GLuint mask, GLenum transformType, const GLfloat *transformValues)=(void (*)(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLint reference, GLuint mask, GLenum transformType, const GLfloat *transformValues))a5_gl_target(1055);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glStencilStrokePathInstancedNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(numPaths, pathNameType, paths, pathBase, reference, mask, transformType, transformValues);
 restore_x18(saved);
}
static void a5_glStencilStrokePathNV(GLuint path, GLint reference, GLuint mask) {
 void (*fn)(GLuint path, GLint reference, GLuint mask)=(void (*)(GLuint path, GLint reference, GLuint mask))a5_gl_target(1056);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glStencilStrokePathNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, reference, mask);
 restore_x18(saved);
}
static void a5_glStencilThenCoverFillPathInstancedNV(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLenum fillMode, GLuint mask, GLenum coverMode, GLenum transformType, const GLfloat *transformValues) {
 void (*fn)(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLenum fillMode, GLuint mask, GLenum coverMode, GLenum transformType, const GLfloat *transformValues)=(void (*)(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLenum fillMode, GLuint mask, GLenum coverMode, GLenum transformType, const GLfloat *transformValues))a5_gl_target(1057);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glStencilThenCoverFillPathInstancedNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(numPaths, pathNameType, paths, pathBase, fillMode, mask, coverMode, transformType, transformValues);
 restore_x18(saved);
}
static void a5_glStencilThenCoverFillPathNV(GLuint path, GLenum fillMode, GLuint mask, GLenum coverMode) {
 void (*fn)(GLuint path, GLenum fillMode, GLuint mask, GLenum coverMode)=(void (*)(GLuint path, GLenum fillMode, GLuint mask, GLenum coverMode))a5_gl_target(1058);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glStencilThenCoverFillPathNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, fillMode, mask, coverMode);
 restore_x18(saved);
}
static void a5_glStencilThenCoverStrokePathInstancedNV(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLint reference, GLuint mask, GLenum coverMode, GLenum transformType, const GLfloat *transformValues) {
 void (*fn)(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLint reference, GLuint mask, GLenum coverMode, GLenum transformType, const GLfloat *transformValues)=(void (*)(GLsizei numPaths, GLenum pathNameType, const void *paths, GLuint pathBase, GLint reference, GLuint mask, GLenum coverMode, GLenum transformType, const GLfloat *transformValues))a5_gl_target(1059);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glStencilThenCoverStrokePathInstancedNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(numPaths, pathNameType, paths, pathBase, reference, mask, coverMode, transformType, transformValues);
 restore_x18(saved);
}
static void a5_glStencilThenCoverStrokePathNV(GLuint path, GLint reference, GLuint mask, GLenum coverMode) {
 void (*fn)(GLuint path, GLint reference, GLuint mask, GLenum coverMode)=(void (*)(GLuint path, GLint reference, GLuint mask, GLenum coverMode))a5_gl_target(1060);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glStencilThenCoverStrokePathNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(path, reference, mask, coverMode);
 restore_x18(saved);
}
static void a5_glSubpixelPrecisionBiasNV(GLuint xbits, GLuint ybits) {
 void (*fn)(GLuint xbits, GLuint ybits)=(void (*)(GLuint xbits, GLuint ybits))a5_gl_target(1061);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glSubpixelPrecisionBiasNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(xbits, ybits);
 restore_x18(saved);
}
static GLboolean a5_glTestFenceNV(GLuint fence) {
 GLboolean (*fn)(GLuint fence)=(GLboolean (*)(GLuint fence))a5_gl_target(1062);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTestFenceNV"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(fence);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glTexBuffer(GLenum target, GLenum internalformat, GLuint buffer) {
 void (*fn)(GLenum target, GLenum internalformat, GLuint buffer)=(void (*)(GLenum target, GLenum internalformat, GLuint buffer))a5_gl_target(1063);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexBuffer"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, internalformat, buffer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexBufferEXT(GLenum target, GLenum internalformat, GLuint buffer) {
 void (*fn)(GLenum target, GLenum internalformat, GLuint buffer)=(void (*)(GLenum target, GLenum internalformat, GLuint buffer))a5_gl_target(1064);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexBufferEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, internalformat, buffer);
 restore_x18(saved);
}
static void a5_glTexBufferOES(GLenum target, GLenum internalformat, GLuint buffer) {
 void (*fn)(GLenum target, GLenum internalformat, GLuint buffer)=(void (*)(GLenum target, GLenum internalformat, GLuint buffer))a5_gl_target(1065);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexBufferOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, internalformat, buffer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexBufferRange(GLenum target, GLenum internalformat, GLuint buffer, GLintptr offset, GLsizeiptr size) {
 void (*fn)(GLenum target, GLenum internalformat, GLuint buffer, GLintptr offset, GLsizeiptr size)=(void (*)(GLenum target, GLenum internalformat, GLuint buffer, GLintptr offset, GLsizeiptr size))a5_gl_target(1066);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexBufferRange"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, internalformat, buffer, offset, size);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexBufferRangeEXT(GLenum target, GLenum internalformat, GLuint buffer, GLintptr offset, GLsizeiptr size) {
 void (*fn)(GLenum target, GLenum internalformat, GLuint buffer, GLintptr offset, GLsizeiptr size)=(void (*)(GLenum target, GLenum internalformat, GLuint buffer, GLintptr offset, GLsizeiptr size))a5_gl_target(1067);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexBufferRangeEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, internalformat, buffer, offset, size);
 restore_x18(saved);
}
static void a5_glTexBufferRangeOES(GLenum target, GLenum internalformat, GLuint buffer, GLintptr offset, GLsizeiptr size) {
 void (*fn)(GLenum target, GLenum internalformat, GLuint buffer, GLintptr offset, GLsizeiptr size)=(void (*)(GLenum target, GLenum internalformat, GLuint buffer, GLintptr offset, GLsizeiptr size))a5_gl_target(1068);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexBufferRangeOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, internalformat, buffer, offset, size);
 restore_x18(saved);
}
static void a5_glTexCoord1bOES(GLbyte s) {
 void (*fn)(GLbyte s)=(void (*)(GLbyte s))a5_gl_target(1069);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexCoord1bOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(s);
 restore_x18(saved);
}
static void a5_glTexCoord1bvOES(const GLbyte *coords) {
 void (*fn)(const GLbyte *coords)=(void (*)(const GLbyte *coords))a5_gl_target(1070);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexCoord1bvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
static void a5_glTexCoord1xOES(GLfixed s) {
 void (*fn)(GLfixed s)=(void (*)(GLfixed s))a5_gl_target(1071);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexCoord1xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(s);
 restore_x18(saved);
}
static void a5_glTexCoord1xvOES(const GLfixed *coords) {
 void (*fn)(const GLfixed *coords)=(void (*)(const GLfixed *coords))a5_gl_target(1072);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexCoord1xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
static void a5_glTexCoord2bOES(GLbyte s, GLbyte t) {
 void (*fn)(GLbyte s, GLbyte t)=(void (*)(GLbyte s, GLbyte t))a5_gl_target(1073);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexCoord2bOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(s, t);
 restore_x18(saved);
}
static void a5_glTexCoord2bvOES(const GLbyte *coords) {
 void (*fn)(const GLbyte *coords)=(void (*)(const GLbyte *coords))a5_gl_target(1074);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexCoord2bvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
static void a5_glTexCoord2xOES(GLfixed s, GLfixed t) {
 void (*fn)(GLfixed s, GLfixed t)=(void (*)(GLfixed s, GLfixed t))a5_gl_target(1075);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexCoord2xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(s, t);
 restore_x18(saved);
}
static void a5_glTexCoord2xvOES(const GLfixed *coords) {
 void (*fn)(const GLfixed *coords)=(void (*)(const GLfixed *coords))a5_gl_target(1076);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexCoord2xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
static void a5_glTexCoord3bOES(GLbyte s, GLbyte t, GLbyte r) {
 void (*fn)(GLbyte s, GLbyte t, GLbyte r)=(void (*)(GLbyte s, GLbyte t, GLbyte r))a5_gl_target(1077);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexCoord3bOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(s, t, r);
 restore_x18(saved);
}
static void a5_glTexCoord3bvOES(const GLbyte *coords) {
 void (*fn)(const GLbyte *coords)=(void (*)(const GLbyte *coords))a5_gl_target(1078);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexCoord3bvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
static void a5_glTexCoord3xOES(GLfixed s, GLfixed t, GLfixed r) {
 void (*fn)(GLfixed s, GLfixed t, GLfixed r)=(void (*)(GLfixed s, GLfixed t, GLfixed r))a5_gl_target(1079);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexCoord3xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(s, t, r);
 restore_x18(saved);
}
static void a5_glTexCoord3xvOES(const GLfixed *coords) {
 void (*fn)(const GLfixed *coords)=(void (*)(const GLfixed *coords))a5_gl_target(1080);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexCoord3xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
static void a5_glTexCoord4bOES(GLbyte s, GLbyte t, GLbyte r, GLbyte q) {
 void (*fn)(GLbyte s, GLbyte t, GLbyte r, GLbyte q)=(void (*)(GLbyte s, GLbyte t, GLbyte r, GLbyte q))a5_gl_target(1081);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexCoord4bOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(s, t, r, q);
 restore_x18(saved);
}
static void a5_glTexCoord4bvOES(const GLbyte *coords) {
 void (*fn)(const GLbyte *coords)=(void (*)(const GLbyte *coords))a5_gl_target(1082);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexCoord4bvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
static void a5_glTexCoord4xOES(GLfixed s, GLfixed t, GLfixed r, GLfixed q) {
 void (*fn)(GLfixed s, GLfixed t, GLfixed r, GLfixed q)=(void (*)(GLfixed s, GLfixed t, GLfixed r, GLfixed q))a5_gl_target(1083);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexCoord4xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(s, t, r, q);
 restore_x18(saved);
}
static void a5_glTexCoord4xvOES(const GLfixed *coords) {
 void (*fn)(const GLfixed *coords)=(void (*)(const GLfixed *coords))a5_gl_target(1084);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexCoord4xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexCoordPointer(GLint size, GLenum type, GLsizei stride, const void *pointer) {
 void (*fn)(GLint size, GLenum type, GLsizei stride, const void *pointer)=(void (*)(GLint size, GLenum type, GLsizei stride, const void *pointer))a5_gl_target(1085);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexCoordPointer"); abort(); }
 uintptr_t saved=read_x18();
 fn(size, type, stride, pointer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexEnvf(GLenum target, GLenum pname, GLfloat param) {
 void (*fn)(GLenum target, GLenum pname, GLfloat param)=(void (*)(GLenum target, GLenum pname, GLfloat param))a5_gl_target(1086);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexEnvf"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexEnvfv(GLenum target, GLenum pname, const GLfloat *params) {
 void (*fn)(GLenum target, GLenum pname, const GLfloat *params)=(void (*)(GLenum target, GLenum pname, const GLfloat *params))a5_gl_target(1087);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexEnvfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexEnvi(GLenum target, GLenum pname, GLint param) {
 void (*fn)(GLenum target, GLenum pname, GLint param)=(void (*)(GLenum target, GLenum pname, GLint param))a5_gl_target(1088);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexEnvi"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexEnviv(GLenum target, GLenum pname, const GLint *params) {
 void (*fn)(GLenum target, GLenum pname, const GLint *params)=(void (*)(GLenum target, GLenum pname, const GLint *params))a5_gl_target(1089);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexEnviv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexEnvx(GLenum target, GLenum pname, GLfixed param) {
 void (*fn)(GLenum target, GLenum pname, GLfixed param)=(void (*)(GLenum target, GLenum pname, GLfixed param))a5_gl_target(1090);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexEnvx"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, param);
 restore_x18(saved);
}
static void a5_glTexEnvxOES(GLenum target, GLenum pname, GLfixed param) {
 void (*fn)(GLenum target, GLenum pname, GLfixed param)=(void (*)(GLenum target, GLenum pname, GLfixed param))a5_gl_target(1091);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexEnvxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexEnvxv(GLenum target, GLenum pname, const GLfixed *params) {
 void (*fn)(GLenum target, GLenum pname, const GLfixed *params)=(void (*)(GLenum target, GLenum pname, const GLfixed *params))a5_gl_target(1092);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexEnvxv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
static void a5_glTexEnvxvOES(GLenum target, GLenum pname, const GLfixed *params) {
 void (*fn)(GLenum target, GLenum pname, const GLfixed *params)=(void (*)(GLenum target, GLenum pname, const GLfixed *params))a5_gl_target(1093);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexEnvxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexGenfOES(GLenum coord, GLenum pname, GLfloat param) {
 void (*fn)(GLenum coord, GLenum pname, GLfloat param)=(void (*)(GLenum coord, GLenum pname, GLfloat param))a5_gl_target(1094);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexGenfOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coord, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexGenfvOES(GLenum coord, GLenum pname, const GLfloat *params) {
 void (*fn)(GLenum coord, GLenum pname, const GLfloat *params)=(void (*)(GLenum coord, GLenum pname, const GLfloat *params))a5_gl_target(1095);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexGenfvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coord, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexGeniOES(GLenum coord, GLenum pname, GLint param) {
 void (*fn)(GLenum coord, GLenum pname, GLint param)=(void (*)(GLenum coord, GLenum pname, GLint param))a5_gl_target(1096);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexGeniOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coord, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexGenivOES(GLenum coord, GLenum pname, const GLint *params) {
 void (*fn)(GLenum coord, GLenum pname, const GLint *params)=(void (*)(GLenum coord, GLenum pname, const GLint *params))a5_gl_target(1097);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexGenivOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coord, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexGenxOES(GLenum coord, GLenum pname, GLfixed param) {
 void (*fn)(GLenum coord, GLenum pname, GLfixed param)=(void (*)(GLenum coord, GLenum pname, GLfixed param))a5_gl_target(1098);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexGenxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coord, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexGenxvOES(GLenum coord, GLenum pname, const GLfixed *params) {
 void (*fn)(GLenum coord, GLenum pname, const GLfixed *params)=(void (*)(GLenum coord, GLenum pname, const GLfixed *params))a5_gl_target(1099);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexGenxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coord, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexImage2D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void *pixels) {
 void (*fn)(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void *pixels)=(void (*)(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void *pixels))a5_gl_target(1100);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexImage2D"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, internalformat, width, height, border, format, type, pixels);
 restore_x18(saved);
 a5_gl_record("TexImage2D",internalformat,width,height,format,type,(long)pixels);
}
__attribute__((visibility("default"))) void glTexImage3D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const void *pixels) {
 void (*fn)(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const void *pixels)=(void (*)(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const void *pixels))a5_gl_target(1101);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexImage3D"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, internalformat, width, height, depth, border, format, type, pixels);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexImage3DOES(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const void *pixels) {
 void (*fn)(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const void *pixels)=(void (*)(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const void *pixels))a5_gl_target(1102);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexImage3DOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, internalformat, width, height, depth, border, format, type, pixels);
 restore_x18(saved);
}
static void a5_glTexPageCommitmentEXT(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLboolean commit) {
 void (*fn)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLboolean commit)=(void (*)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLboolean commit))a5_gl_target(1103);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexPageCommitmentEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, xoffset, yoffset, zoffset, width, height, depth, commit);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexParameterIiv(GLenum target, GLenum pname, const GLint *params) {
 void (*fn)(GLenum target, GLenum pname, const GLint *params)=(void (*)(GLenum target, GLenum pname, const GLint *params))a5_gl_target(1104);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexParameterIiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexParameterIivEXT(GLenum target, GLenum pname, const GLint *params) {
 void (*fn)(GLenum target, GLenum pname, const GLint *params)=(void (*)(GLenum target, GLenum pname, const GLint *params))a5_gl_target(1105);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexParameterIivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
static void a5_glTexParameterIivOES(GLenum target, GLenum pname, const GLint *params) {
 void (*fn)(GLenum target, GLenum pname, const GLint *params)=(void (*)(GLenum target, GLenum pname, const GLint *params))a5_gl_target(1106);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexParameterIivOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexParameterIuiv(GLenum target, GLenum pname, const GLuint *params) {
 void (*fn)(GLenum target, GLenum pname, const GLuint *params)=(void (*)(GLenum target, GLenum pname, const GLuint *params))a5_gl_target(1107);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexParameterIuiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexParameterIuivEXT(GLenum target, GLenum pname, const GLuint *params) {
 void (*fn)(GLenum target, GLenum pname, const GLuint *params)=(void (*)(GLenum target, GLenum pname, const GLuint *params))a5_gl_target(1108);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexParameterIuivEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
static void a5_glTexParameterIuivOES(GLenum target, GLenum pname, const GLuint *params) {
 void (*fn)(GLenum target, GLenum pname, const GLuint *params)=(void (*)(GLenum target, GLenum pname, const GLuint *params))a5_gl_target(1109);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexParameterIuivOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexParameterf(GLenum target, GLenum pname, GLfloat param) {
 void (*fn)(GLenum target, GLenum pname, GLfloat param)=(void (*)(GLenum target, GLenum pname, GLfloat param))a5_gl_target(1110);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexParameterf"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexParameterfv(GLenum target, GLenum pname, const GLfloat *params) {
 void (*fn)(GLenum target, GLenum pname, const GLfloat *params)=(void (*)(GLenum target, GLenum pname, const GLfloat *params))a5_gl_target(1111);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexParameterfv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexParameteri(GLenum target, GLenum pname, GLint param) {
 void (*fn)(GLenum target, GLenum pname, GLint param)=(void (*)(GLenum target, GLenum pname, GLint param))a5_gl_target(1112);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexParameteri"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, param);
 restore_x18(saved);
 a5_gl_record("TexParameteri",target,pname,param,0,0,0);
}
__attribute__((visibility("default"))) void glTexParameteriv(GLenum target, GLenum pname, const GLint *params) {
 void (*fn)(GLenum target, GLenum pname, const GLint *params)=(void (*)(GLenum target, GLenum pname, const GLint *params))a5_gl_target(1113);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexParameteriv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexParameterx(GLenum target, GLenum pname, GLfixed param) {
 void (*fn)(GLenum target, GLenum pname, GLfixed param)=(void (*)(GLenum target, GLenum pname, GLfixed param))a5_gl_target(1114);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexParameterx"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, param);
 restore_x18(saved);
}
static void a5_glTexParameterxOES(GLenum target, GLenum pname, GLfixed param) {
 void (*fn)(GLenum target, GLenum pname, GLfixed param)=(void (*)(GLenum target, GLenum pname, GLfixed param))a5_gl_target(1115);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexParameterxOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, param);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexParameterxv(GLenum target, GLenum pname, const GLfixed *params) {
 void (*fn)(GLenum target, GLenum pname, const GLfixed *params)=(void (*)(GLenum target, GLenum pname, const GLfixed *params))a5_gl_target(1116);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexParameterxv"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
static void a5_glTexParameterxvOES(GLenum target, GLenum pname, const GLfixed *params) {
 void (*fn)(GLenum target, GLenum pname, const GLfixed *params)=(void (*)(GLenum target, GLenum pname, const GLfixed *params))a5_gl_target(1117);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexParameterxvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, pname, params);
 restore_x18(saved);
}
static void a5_glTexStorage1DEXT(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width) {
 void (*fn)(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width)=(void (*)(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width))a5_gl_target(1118);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexStorage1DEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, levels, internalformat, width);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexStorage2D(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height) {
 void (*fn)(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height)=(void (*)(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height))a5_gl_target(1119);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexStorage2D"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, levels, internalformat, width, height);
 restore_x18(saved);
}
static void a5_glTexStorage2DEXT(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height) {
 void (*fn)(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height)=(void (*)(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height))a5_gl_target(1120);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexStorage2DEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, levels, internalformat, width, height);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexStorage2DMultisample(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLboolean fixedsamplelocations) {
 void (*fn)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLboolean fixedsamplelocations)=(void (*)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLboolean fixedsamplelocations))a5_gl_target(1121);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexStorage2DMultisample"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, samples, internalformat, width, height, fixedsamplelocations);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexStorage3D(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth) {
 void (*fn)(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth)=(void (*)(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth))a5_gl_target(1122);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexStorage3D"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, levels, internalformat, width, height, depth);
 restore_x18(saved);
}
static void a5_glTexStorage3DEXT(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth) {
 void (*fn)(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth)=(void (*)(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth))a5_gl_target(1123);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexStorage3DEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, levels, internalformat, width, height, depth);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexStorage3DMultisample(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedsamplelocations) {
 void (*fn)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedsamplelocations)=(void (*)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedsamplelocations))a5_gl_target(1124);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexStorage3DMultisample"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, samples, internalformat, width, height, depth, fixedsamplelocations);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexStorage3DMultisampleOES(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedsamplelocations) {
 void (*fn)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedsamplelocations)=(void (*)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedsamplelocations))a5_gl_target(1125);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexStorage3DMultisampleOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, samples, internalformat, width, height, depth, fixedsamplelocations);
 restore_x18(saved);
}
static void a5_glTexStorageMem1DEXT(GLenum target, GLsizei levels, GLenum internalFormat, GLsizei width, GLuint memory, GLuint64 offset) {
 void (*fn)(GLenum target, GLsizei levels, GLenum internalFormat, GLsizei width, GLuint memory, GLuint64 offset)=(void (*)(GLenum target, GLsizei levels, GLenum internalFormat, GLsizei width, GLuint memory, GLuint64 offset))a5_gl_target(1126);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexStorageMem1DEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, levels, internalFormat, width, memory, offset);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexStorageMem2DEXT(GLenum target, GLsizei levels, GLenum internalFormat, GLsizei width, GLsizei height, GLuint memory, GLuint64 offset) {
 void (*fn)(GLenum target, GLsizei levels, GLenum internalFormat, GLsizei width, GLsizei height, GLuint memory, GLuint64 offset)=(void (*)(GLenum target, GLsizei levels, GLenum internalFormat, GLsizei width, GLsizei height, GLuint memory, GLuint64 offset))a5_gl_target(1127);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexStorageMem2DEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, levels, internalFormat, width, height, memory, offset);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexStorageMem2DMultisampleEXT(GLenum target, GLsizei samples, GLenum internalFormat, GLsizei width, GLsizei height, GLboolean fixedSampleLocations, GLuint memory, GLuint64 offset) {
 void (*fn)(GLenum target, GLsizei samples, GLenum internalFormat, GLsizei width, GLsizei height, GLboolean fixedSampleLocations, GLuint memory, GLuint64 offset)=(void (*)(GLenum target, GLsizei samples, GLenum internalFormat, GLsizei width, GLsizei height, GLboolean fixedSampleLocations, GLuint memory, GLuint64 offset))a5_gl_target(1128);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexStorageMem2DMultisampleEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, samples, internalFormat, width, height, fixedSampleLocations, memory, offset);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexStorageMem3DEXT(GLenum target, GLsizei levels, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLuint memory, GLuint64 offset) {
 void (*fn)(GLenum target, GLsizei levels, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLuint memory, GLuint64 offset)=(void (*)(GLenum target, GLsizei levels, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLuint memory, GLuint64 offset))a5_gl_target(1129);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexStorageMem3DEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, levels, internalFormat, width, height, depth, memory, offset);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexStorageMem3DMultisampleEXT(GLenum target, GLsizei samples, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedSampleLocations, GLuint memory, GLuint64 offset) {
 void (*fn)(GLenum target, GLsizei samples, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedSampleLocations, GLuint memory, GLuint64 offset)=(void (*)(GLenum target, GLsizei samples, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedSampleLocations, GLuint memory, GLuint64 offset))a5_gl_target(1130);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexStorageMem3DMultisampleEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, samples, internalFormat, width, height, depth, fixedSampleLocations, memory, offset);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void *pixels) {
 void (*fn)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void *pixels)=(void (*)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void *pixels))a5_gl_target(1131);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexSubImage2D"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, xoffset, yoffset, width, height, format, type, pixels);
 restore_x18(saved);
 a5_gl_record("TexSubImage2D",target,width,height,format,type,(long)pixels);
}
__attribute__((visibility("default"))) void glTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const void *pixels) {
 void (*fn)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const void *pixels)=(void (*)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const void *pixels))a5_gl_target(1132);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexSubImage3D"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, xoffset, yoffset, zoffset, width, height, depth, format, type, pixels);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTexSubImage3DOES(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const void *pixels) {
 void (*fn)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const void *pixels)=(void (*)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const void *pixels))a5_gl_target(1133);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTexSubImage3DOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(target, level, xoffset, yoffset, zoffset, width, height, depth, format, type, pixels);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTextureBarrier(void) {
 void (*fn)(void)=(void (*)(void))a5_gl_target(1134);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTextureBarrier"); abort(); }
 uintptr_t saved=read_x18();
 fn();
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTextureFoveationParametersQCOM(GLuint texture, GLuint layer, GLuint focalPoint, GLfloat focalX, GLfloat focalY, GLfloat gainX, GLfloat gainY, GLfloat foveaArea) {
 void (*fn)(GLuint texture, GLuint layer, GLuint focalPoint, GLfloat focalX, GLfloat focalY, GLfloat gainX, GLfloat gainY, GLfloat foveaArea)=(void (*)(GLuint texture, GLuint layer, GLuint focalPoint, GLfloat focalX, GLfloat focalY, GLfloat gainX, GLfloat gainY, GLfloat foveaArea))a5_gl_target(1135);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTextureFoveationParametersQCOM"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, layer, focalPoint, focalX, focalY, gainX, gainY, foveaArea);
 restore_x18(saved);
}
static void a5_glTextureStorage1DEXT(GLuint texture, GLenum target, GLsizei levels, GLenum internalformat, GLsizei width) {
 void (*fn)(GLuint texture, GLenum target, GLsizei levels, GLenum internalformat, GLsizei width)=(void (*)(GLuint texture, GLenum target, GLsizei levels, GLenum internalformat, GLsizei width))a5_gl_target(1136);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTextureStorage1DEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, target, levels, internalformat, width);
 restore_x18(saved);
}
static void a5_glTextureStorage2DEXT(GLuint texture, GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height) {
 void (*fn)(GLuint texture, GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height)=(void (*)(GLuint texture, GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height))a5_gl_target(1137);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTextureStorage2DEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, target, levels, internalformat, width, height);
 restore_x18(saved);
}
static void a5_glTextureStorage3DEXT(GLuint texture, GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth) {
 void (*fn)(GLuint texture, GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth)=(void (*)(GLuint texture, GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth))a5_gl_target(1138);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTextureStorage3DEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, target, levels, internalformat, width, height, depth);
 restore_x18(saved);
}
static void a5_glTextureStorageMem1DEXT(GLuint texture, GLsizei levels, GLenum internalFormat, GLsizei width, GLuint memory, GLuint64 offset) {
 void (*fn)(GLuint texture, GLsizei levels, GLenum internalFormat, GLsizei width, GLuint memory, GLuint64 offset)=(void (*)(GLuint texture, GLsizei levels, GLenum internalFormat, GLsizei width, GLuint memory, GLuint64 offset))a5_gl_target(1139);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTextureStorageMem1DEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, levels, internalFormat, width, memory, offset);
 restore_x18(saved);
}
static void a5_glTextureStorageMem2DEXT(GLuint texture, GLsizei levels, GLenum internalFormat, GLsizei width, GLsizei height, GLuint memory, GLuint64 offset) {
 void (*fn)(GLuint texture, GLsizei levels, GLenum internalFormat, GLsizei width, GLsizei height, GLuint memory, GLuint64 offset)=(void (*)(GLuint texture, GLsizei levels, GLenum internalFormat, GLsizei width, GLsizei height, GLuint memory, GLuint64 offset))a5_gl_target(1140);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTextureStorageMem2DEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, levels, internalFormat, width, height, memory, offset);
 restore_x18(saved);
}
static void a5_glTextureStorageMem2DMultisampleEXT(GLuint texture, GLsizei samples, GLenum internalFormat, GLsizei width, GLsizei height, GLboolean fixedSampleLocations, GLuint memory, GLuint64 offset) {
 void (*fn)(GLuint texture, GLsizei samples, GLenum internalFormat, GLsizei width, GLsizei height, GLboolean fixedSampleLocations, GLuint memory, GLuint64 offset)=(void (*)(GLuint texture, GLsizei samples, GLenum internalFormat, GLsizei width, GLsizei height, GLboolean fixedSampleLocations, GLuint memory, GLuint64 offset))a5_gl_target(1141);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTextureStorageMem2DMultisampleEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, samples, internalFormat, width, height, fixedSampleLocations, memory, offset);
 restore_x18(saved);
}
static void a5_glTextureStorageMem3DEXT(GLuint texture, GLsizei levels, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLuint memory, GLuint64 offset) {
 void (*fn)(GLuint texture, GLsizei levels, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLuint memory, GLuint64 offset)=(void (*)(GLuint texture, GLsizei levels, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLuint memory, GLuint64 offset))a5_gl_target(1142);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTextureStorageMem3DEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, levels, internalFormat, width, height, depth, memory, offset);
 restore_x18(saved);
}
static void a5_glTextureStorageMem3DMultisampleEXT(GLuint texture, GLsizei samples, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedSampleLocations, GLuint memory, GLuint64 offset) {
 void (*fn)(GLuint texture, GLsizei samples, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedSampleLocations, GLuint memory, GLuint64 offset)=(void (*)(GLuint texture, GLsizei samples, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedSampleLocations, GLuint memory, GLuint64 offset))a5_gl_target(1143);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTextureStorageMem3DMultisampleEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, samples, internalFormat, width, height, depth, fixedSampleLocations, memory, offset);
 restore_x18(saved);
}
static void a5_glTextureViewEXT(GLuint texture, GLenum target, GLuint origtexture, GLenum internalformat, GLuint minlevel, GLuint numlevels, GLuint minlayer, GLuint numlayers) {
 void (*fn)(GLuint texture, GLenum target, GLuint origtexture, GLenum internalformat, GLuint minlevel, GLuint numlevels, GLuint minlayer, GLuint numlayers)=(void (*)(GLuint texture, GLenum target, GLuint origtexture, GLenum internalformat, GLuint minlevel, GLuint numlevels, GLuint minlayer, GLuint numlayers))a5_gl_target(1144);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTextureViewEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, target, origtexture, internalformat, minlevel, numlevels, minlayer, numlayers);
 restore_x18(saved);
}
static void a5_glTextureViewOES(GLuint texture, GLenum target, GLuint origtexture, GLenum internalformat, GLuint minlevel, GLuint numlevels, GLuint minlayer, GLuint numlayers) {
 void (*fn)(GLuint texture, GLenum target, GLuint origtexture, GLenum internalformat, GLuint minlevel, GLuint numlevels, GLuint minlayer, GLuint numlayers)=(void (*)(GLuint texture, GLenum target, GLuint origtexture, GLenum internalformat, GLuint minlevel, GLuint numlevels, GLuint minlayer, GLuint numlayers))a5_gl_target(1145);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTextureViewOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(texture, target, origtexture, internalformat, minlevel, numlevels, minlayer, numlayers);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTransformFeedbackVaryings(GLuint program, GLsizei count, const GLchar *const*varyings, GLenum bufferMode) {
 void (*fn)(GLuint program, GLsizei count, const GLchar *const*varyings, GLenum bufferMode)=(void (*)(GLuint program, GLsizei count, const GLchar *const*varyings, GLenum bufferMode))a5_gl_target(1146);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTransformFeedbackVaryings"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, count, varyings, bufferMode);
 restore_x18(saved);
}
static void a5_glTransformPathNV(GLuint resultPath, GLuint srcPath, GLenum transformType, const GLfloat *transformValues) {
 void (*fn)(GLuint resultPath, GLuint srcPath, GLenum transformType, const GLfloat *transformValues)=(void (*)(GLuint resultPath, GLuint srcPath, GLenum transformType, const GLfloat *transformValues))a5_gl_target(1147);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTransformPathNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(resultPath, srcPath, transformType, transformValues);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTranslatef(GLfloat x, GLfloat y, GLfloat z) {
 void (*fn)(GLfloat x, GLfloat y, GLfloat z)=(void (*)(GLfloat x, GLfloat y, GLfloat z))a5_gl_target(1148);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTranslatef"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, z);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glTranslatex(GLfixed x, GLfixed y, GLfixed z) {
 void (*fn)(GLfixed x, GLfixed y, GLfixed z)=(void (*)(GLfixed x, GLfixed y, GLfixed z))a5_gl_target(1149);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTranslatex"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, z);
 restore_x18(saved);
}
static void a5_glTranslatexOES(GLfixed x, GLfixed y, GLfixed z) {
 void (*fn)(GLfixed x, GLfixed y, GLfixed z)=(void (*)(GLfixed x, GLfixed y, GLfixed z))a5_gl_target(1150);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glTranslatexOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, z);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform1f(GLint location, GLfloat v0) {
 void (*fn)(GLint location, GLfloat v0)=(void (*)(GLint location, GLfloat v0))a5_gl_target(1151);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform1f"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, v0);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform1fv(GLint location, GLsizei count, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, const GLfloat *value)=(void (*)(GLint location, GLsizei count, const GLfloat *value))a5_gl_target(1152);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform1fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform1i(GLint location, GLint v0) {
 void (*fn)(GLint location, GLint v0)=(void (*)(GLint location, GLint v0))a5_gl_target(1153);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform1i"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, v0);
 restore_x18(saved);
}
static void a5_glUniform1i64NV(GLint location, GLint64EXT x) {
 void (*fn)(GLint location, GLint64EXT x)=(void (*)(GLint location, GLint64EXT x))a5_gl_target(1154);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform1i64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, x);
 restore_x18(saved);
}
static void a5_glUniform1i64vNV(GLint location, GLsizei count, const GLint64EXT *value) {
 void (*fn)(GLint location, GLsizei count, const GLint64EXT *value)=(void (*)(GLint location, GLsizei count, const GLint64EXT *value))a5_gl_target(1155);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform1i64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform1iv(GLint location, GLsizei count, const GLint *value) {
 void (*fn)(GLint location, GLsizei count, const GLint *value)=(void (*)(GLint location, GLsizei count, const GLint *value))a5_gl_target(1156);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform1iv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform1ui(GLint location, GLuint v0) {
 void (*fn)(GLint location, GLuint v0)=(void (*)(GLint location, GLuint v0))a5_gl_target(1157);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform1ui"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, v0);
 restore_x18(saved);
}
static void a5_glUniform1ui64NV(GLint location, GLuint64EXT x) {
 void (*fn)(GLint location, GLuint64EXT x)=(void (*)(GLint location, GLuint64EXT x))a5_gl_target(1158);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform1ui64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, x);
 restore_x18(saved);
}
static void a5_glUniform1ui64vNV(GLint location, GLsizei count, const GLuint64EXT *value) {
 void (*fn)(GLint location, GLsizei count, const GLuint64EXT *value)=(void (*)(GLint location, GLsizei count, const GLuint64EXT *value))a5_gl_target(1159);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform1ui64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform1uiv(GLint location, GLsizei count, const GLuint *value) {
 void (*fn)(GLint location, GLsizei count, const GLuint *value)=(void (*)(GLint location, GLsizei count, const GLuint *value))a5_gl_target(1160);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform1uiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform2f(GLint location, GLfloat v0, GLfloat v1) {
 void (*fn)(GLint location, GLfloat v0, GLfloat v1)=(void (*)(GLint location, GLfloat v0, GLfloat v1))a5_gl_target(1161);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform2f"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, v0, v1);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform2fv(GLint location, GLsizei count, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, const GLfloat *value)=(void (*)(GLint location, GLsizei count, const GLfloat *value))a5_gl_target(1162);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform2fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform2i(GLint location, GLint v0, GLint v1) {
 void (*fn)(GLint location, GLint v0, GLint v1)=(void (*)(GLint location, GLint v0, GLint v1))a5_gl_target(1163);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform2i"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, v0, v1);
 restore_x18(saved);
}
static void a5_glUniform2i64NV(GLint location, GLint64EXT x, GLint64EXT y) {
 void (*fn)(GLint location, GLint64EXT x, GLint64EXT y)=(void (*)(GLint location, GLint64EXT x, GLint64EXT y))a5_gl_target(1164);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform2i64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, x, y);
 restore_x18(saved);
}
static void a5_glUniform2i64vNV(GLint location, GLsizei count, const GLint64EXT *value) {
 void (*fn)(GLint location, GLsizei count, const GLint64EXT *value)=(void (*)(GLint location, GLsizei count, const GLint64EXT *value))a5_gl_target(1165);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform2i64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform2iv(GLint location, GLsizei count, const GLint *value) {
 void (*fn)(GLint location, GLsizei count, const GLint *value)=(void (*)(GLint location, GLsizei count, const GLint *value))a5_gl_target(1166);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform2iv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform2ui(GLint location, GLuint v0, GLuint v1) {
 void (*fn)(GLint location, GLuint v0, GLuint v1)=(void (*)(GLint location, GLuint v0, GLuint v1))a5_gl_target(1167);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform2ui"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, v0, v1);
 restore_x18(saved);
}
static void a5_glUniform2ui64NV(GLint location, GLuint64EXT x, GLuint64EXT y) {
 void (*fn)(GLint location, GLuint64EXT x, GLuint64EXT y)=(void (*)(GLint location, GLuint64EXT x, GLuint64EXT y))a5_gl_target(1168);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform2ui64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, x, y);
 restore_x18(saved);
}
static void a5_glUniform2ui64vNV(GLint location, GLsizei count, const GLuint64EXT *value) {
 void (*fn)(GLint location, GLsizei count, const GLuint64EXT *value)=(void (*)(GLint location, GLsizei count, const GLuint64EXT *value))a5_gl_target(1169);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform2ui64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform2uiv(GLint location, GLsizei count, const GLuint *value) {
 void (*fn)(GLint location, GLsizei count, const GLuint *value)=(void (*)(GLint location, GLsizei count, const GLuint *value))a5_gl_target(1170);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform2uiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform3f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2) {
 void (*fn)(GLint location, GLfloat v0, GLfloat v1, GLfloat v2)=(void (*)(GLint location, GLfloat v0, GLfloat v1, GLfloat v2))a5_gl_target(1171);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform3f"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, v0, v1, v2);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform3fv(GLint location, GLsizei count, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, const GLfloat *value)=(void (*)(GLint location, GLsizei count, const GLfloat *value))a5_gl_target(1172);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform3fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform3i(GLint location, GLint v0, GLint v1, GLint v2) {
 void (*fn)(GLint location, GLint v0, GLint v1, GLint v2)=(void (*)(GLint location, GLint v0, GLint v1, GLint v2))a5_gl_target(1173);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform3i"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, v0, v1, v2);
 restore_x18(saved);
}
static void a5_glUniform3i64NV(GLint location, GLint64EXT x, GLint64EXT y, GLint64EXT z) {
 void (*fn)(GLint location, GLint64EXT x, GLint64EXT y, GLint64EXT z)=(void (*)(GLint location, GLint64EXT x, GLint64EXT y, GLint64EXT z))a5_gl_target(1174);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform3i64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, x, y, z);
 restore_x18(saved);
}
static void a5_glUniform3i64vNV(GLint location, GLsizei count, const GLint64EXT *value) {
 void (*fn)(GLint location, GLsizei count, const GLint64EXT *value)=(void (*)(GLint location, GLsizei count, const GLint64EXT *value))a5_gl_target(1175);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform3i64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform3iv(GLint location, GLsizei count, const GLint *value) {
 void (*fn)(GLint location, GLsizei count, const GLint *value)=(void (*)(GLint location, GLsizei count, const GLint *value))a5_gl_target(1176);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform3iv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform3ui(GLint location, GLuint v0, GLuint v1, GLuint v2) {
 void (*fn)(GLint location, GLuint v0, GLuint v1, GLuint v2)=(void (*)(GLint location, GLuint v0, GLuint v1, GLuint v2))a5_gl_target(1177);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform3ui"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, v0, v1, v2);
 restore_x18(saved);
}
static void a5_glUniform3ui64NV(GLint location, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z) {
 void (*fn)(GLint location, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z)=(void (*)(GLint location, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z))a5_gl_target(1178);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform3ui64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, x, y, z);
 restore_x18(saved);
}
static void a5_glUniform3ui64vNV(GLint location, GLsizei count, const GLuint64EXT *value) {
 void (*fn)(GLint location, GLsizei count, const GLuint64EXT *value)=(void (*)(GLint location, GLsizei count, const GLuint64EXT *value))a5_gl_target(1179);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform3ui64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform3uiv(GLint location, GLsizei count, const GLuint *value) {
 void (*fn)(GLint location, GLsizei count, const GLuint *value)=(void (*)(GLint location, GLsizei count, const GLuint *value))a5_gl_target(1180);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform3uiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform4f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3) {
 void (*fn)(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3)=(void (*)(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3))a5_gl_target(1181);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform4f"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, v0, v1, v2, v3);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform4fv(GLint location, GLsizei count, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, const GLfloat *value)=(void (*)(GLint location, GLsizei count, const GLfloat *value))a5_gl_target(1182);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform4fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform4i(GLint location, GLint v0, GLint v1, GLint v2, GLint v3) {
 void (*fn)(GLint location, GLint v0, GLint v1, GLint v2, GLint v3)=(void (*)(GLint location, GLint v0, GLint v1, GLint v2, GLint v3))a5_gl_target(1183);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform4i"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, v0, v1, v2, v3);
 restore_x18(saved);
}
static void a5_glUniform4i64NV(GLint location, GLint64EXT x, GLint64EXT y, GLint64EXT z, GLint64EXT w) {
 void (*fn)(GLint location, GLint64EXT x, GLint64EXT y, GLint64EXT z, GLint64EXT w)=(void (*)(GLint location, GLint64EXT x, GLint64EXT y, GLint64EXT z, GLint64EXT w))a5_gl_target(1184);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform4i64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, x, y, z, w);
 restore_x18(saved);
}
static void a5_glUniform4i64vNV(GLint location, GLsizei count, const GLint64EXT *value) {
 void (*fn)(GLint location, GLsizei count, const GLint64EXT *value)=(void (*)(GLint location, GLsizei count, const GLint64EXT *value))a5_gl_target(1185);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform4i64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform4iv(GLint location, GLsizei count, const GLint *value) {
 void (*fn)(GLint location, GLsizei count, const GLint *value)=(void (*)(GLint location, GLsizei count, const GLint *value))a5_gl_target(1186);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform4iv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform4ui(GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3) {
 void (*fn)(GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3)=(void (*)(GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3))a5_gl_target(1187);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform4ui"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, v0, v1, v2, v3);
 restore_x18(saved);
}
static void a5_glUniform4ui64NV(GLint location, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z, GLuint64EXT w) {
 void (*fn)(GLint location, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z, GLuint64EXT w)=(void (*)(GLint location, GLuint64EXT x, GLuint64EXT y, GLuint64EXT z, GLuint64EXT w))a5_gl_target(1188);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform4ui64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, x, y, z, w);
 restore_x18(saved);
}
static void a5_glUniform4ui64vNV(GLint location, GLsizei count, const GLuint64EXT *value) {
 void (*fn)(GLint location, GLsizei count, const GLuint64EXT *value)=(void (*)(GLint location, GLsizei count, const GLuint64EXT *value))a5_gl_target(1189);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform4ui64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniform4uiv(GLint location, GLsizei count, const GLuint *value) {
 void (*fn)(GLint location, GLsizei count, const GLuint *value)=(void (*)(GLint location, GLsizei count, const GLuint *value))a5_gl_target(1190);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniform4uiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniformBlockBinding(GLuint program, GLuint uniformBlockIndex, GLuint uniformBlockBinding) {
 void (*fn)(GLuint program, GLuint uniformBlockIndex, GLuint uniformBlockBinding)=(void (*)(GLuint program, GLuint uniformBlockIndex, GLuint uniformBlockBinding))a5_gl_target(1191);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformBlockBinding"); abort(); }
 uintptr_t saved=read_x18();
 fn(program, uniformBlockIndex, uniformBlockBinding);
 restore_x18(saved);
}
static void a5_glUniformHandleui64IMG(GLint location, GLuint64 value) {
 void (*fn)(GLint location, GLuint64 value)=(void (*)(GLint location, GLuint64 value))a5_gl_target(1192);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformHandleui64IMG"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, value);
 restore_x18(saved);
}
static void a5_glUniformHandleui64NV(GLint location, GLuint64 value) {
 void (*fn)(GLint location, GLuint64 value)=(void (*)(GLint location, GLuint64 value))a5_gl_target(1193);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformHandleui64NV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, value);
 restore_x18(saved);
}
static void a5_glUniformHandleui64vIMG(GLint location, GLsizei count, const GLuint64 *value) {
 void (*fn)(GLint location, GLsizei count, const GLuint64 *value)=(void (*)(GLint location, GLsizei count, const GLuint64 *value))a5_gl_target(1194);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformHandleui64vIMG"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
static void a5_glUniformHandleui64vNV(GLint location, GLsizei count, const GLuint64 *value) {
 void (*fn)(GLint location, GLsizei count, const GLuint64 *value)=(void (*)(GLint location, GLsizei count, const GLuint64 *value))a5_gl_target(1195);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformHandleui64vNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniformMatrix2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(1196);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformMatrix2fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniformMatrix2x3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(1197);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformMatrix2x3fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, transpose, value);
 restore_x18(saved);
}
static void a5_glUniformMatrix2x3fvNV(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(1198);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformMatrix2x3fvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniformMatrix2x4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(1199);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformMatrix2x4fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, transpose, value);
 restore_x18(saved);
}
static void a5_glUniformMatrix2x4fvNV(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(1200);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformMatrix2x4fvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniformMatrix3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(1201);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformMatrix3fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniformMatrix3x2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(1202);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformMatrix3x2fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, transpose, value);
 restore_x18(saved);
}
static void a5_glUniformMatrix3x2fvNV(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(1203);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformMatrix3x2fvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniformMatrix3x4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(1204);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformMatrix3x4fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, transpose, value);
 restore_x18(saved);
}
static void a5_glUniformMatrix3x4fvNV(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(1205);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformMatrix3x4fvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniformMatrix4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(1206);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformMatrix4fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniformMatrix4x2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(1207);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformMatrix4x2fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, transpose, value);
 restore_x18(saved);
}
static void a5_glUniformMatrix4x2fvNV(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(1208);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformMatrix4x2fvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glUniformMatrix4x3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(1209);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformMatrix4x3fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, transpose, value);
 restore_x18(saved);
}
static void a5_glUniformMatrix4x3fvNV(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
 void (*fn)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)=(void (*)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))a5_gl_target(1210);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUniformMatrix4x3fvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(location, count, transpose, value);
 restore_x18(saved);
}
__attribute__((visibility("default"))) GLboolean glUnmapBuffer(GLenum target) {
 GLboolean (*fn)(GLenum target)=(GLboolean (*)(GLenum target))a5_gl_target(1211);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUnmapBuffer"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(target);
 restore_x18(saved);
 return result;
}
static GLboolean a5_glUnmapBufferOES(GLenum target) {
 GLboolean (*fn)(GLenum target)=(GLboolean (*)(GLenum target))a5_gl_target(1212);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUnmapBufferOES"); abort(); }
 uintptr_t saved=read_x18();
 GLboolean result=fn(target);
 restore_x18(saved);
 return result;
}
__attribute__((visibility("default"))) void glUseProgram(GLuint program) {
 void (*fn)(GLuint program)=(void (*)(GLuint program))a5_gl_target(1213);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUseProgram"); abort(); }
 uintptr_t saved=read_x18();
 fn(program);
 restore_x18(saved);
 a5_gl_record("UseProgram",program,0,0,0,0,0);
}
__attribute__((visibility("default"))) void glUseProgramStages(GLuint pipeline, GLbitfield stages, GLuint program) {
 void (*fn)(GLuint pipeline, GLbitfield stages, GLuint program)=(void (*)(GLuint pipeline, GLbitfield stages, GLuint program))a5_gl_target(1214);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUseProgramStages"); abort(); }
 uintptr_t saved=read_x18();
 fn(pipeline, stages, program);
 restore_x18(saved);
}
static void a5_glUseProgramStagesEXT(GLuint pipeline, GLbitfield stages, GLuint program) {
 void (*fn)(GLuint pipeline, GLbitfield stages, GLuint program)=(void (*)(GLuint pipeline, GLbitfield stages, GLuint program))a5_gl_target(1215);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUseProgramStagesEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(pipeline, stages, program);
 restore_x18(saved);
}
static void a5_glUseShaderProgramEXT(GLenum type, GLuint program) {
 void (*fn)(GLenum type, GLuint program)=(void (*)(GLenum type, GLuint program))a5_gl_target(1216);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glUseShaderProgramEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(type, program);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glValidateProgram(GLuint program) {
 void (*fn)(GLuint program)=(void (*)(GLuint program))a5_gl_target(1217);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glValidateProgram"); abort(); }
 uintptr_t saved=read_x18();
 fn(program);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glValidateProgramPipeline(GLuint pipeline) {
 void (*fn)(GLuint pipeline)=(void (*)(GLuint pipeline))a5_gl_target(1218);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glValidateProgramPipeline"); abort(); }
 uintptr_t saved=read_x18();
 fn(pipeline);
 restore_x18(saved);
}
static void a5_glValidateProgramPipelineEXT(GLuint pipeline) {
 void (*fn)(GLuint pipeline)=(void (*)(GLuint pipeline))a5_gl_target(1219);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glValidateProgramPipelineEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(pipeline);
 restore_x18(saved);
}
static void a5_glVertex2bOES(GLbyte x, GLbyte y) {
 void (*fn)(GLbyte x, GLbyte y)=(void (*)(GLbyte x, GLbyte y))a5_gl_target(1220);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertex2bOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y);
 restore_x18(saved);
}
static void a5_glVertex2bvOES(const GLbyte *coords) {
 void (*fn)(const GLbyte *coords)=(void (*)(const GLbyte *coords))a5_gl_target(1221);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertex2bvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
static void a5_glVertex2xOES(GLfixed x) {
 void (*fn)(GLfixed x)=(void (*)(GLfixed x))a5_gl_target(1222);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertex2xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(x);
 restore_x18(saved);
}
static void a5_glVertex2xvOES(const GLfixed *coords) {
 void (*fn)(const GLfixed *coords)=(void (*)(const GLfixed *coords))a5_gl_target(1223);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertex2xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
static void a5_glVertex3bOES(GLbyte x, GLbyte y, GLbyte z) {
 void (*fn)(GLbyte x, GLbyte y, GLbyte z)=(void (*)(GLbyte x, GLbyte y, GLbyte z))a5_gl_target(1224);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertex3bOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, z);
 restore_x18(saved);
}
static void a5_glVertex3bvOES(const GLbyte *coords) {
 void (*fn)(const GLbyte *coords)=(void (*)(const GLbyte *coords))a5_gl_target(1225);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertex3bvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
static void a5_glVertex3xOES(GLfixed x, GLfixed y) {
 void (*fn)(GLfixed x, GLfixed y)=(void (*)(GLfixed x, GLfixed y))a5_gl_target(1226);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertex3xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y);
 restore_x18(saved);
}
static void a5_glVertex3xvOES(const GLfixed *coords) {
 void (*fn)(const GLfixed *coords)=(void (*)(const GLfixed *coords))a5_gl_target(1227);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertex3xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
static void a5_glVertex4bOES(GLbyte x, GLbyte y, GLbyte z, GLbyte w) {
 void (*fn)(GLbyte x, GLbyte y, GLbyte z, GLbyte w)=(void (*)(GLbyte x, GLbyte y, GLbyte z, GLbyte w))a5_gl_target(1228);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertex4bOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, z, w);
 restore_x18(saved);
}
static void a5_glVertex4bvOES(const GLbyte *coords) {
 void (*fn)(const GLbyte *coords)=(void (*)(const GLbyte *coords))a5_gl_target(1229);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertex4bvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
static void a5_glVertex4xOES(GLfixed x, GLfixed y, GLfixed z) {
 void (*fn)(GLfixed x, GLfixed y, GLfixed z)=(void (*)(GLfixed x, GLfixed y, GLfixed z))a5_gl_target(1230);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertex4xOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, z);
 restore_x18(saved);
}
static void a5_glVertex4xvOES(const GLfixed *coords) {
 void (*fn)(const GLfixed *coords)=(void (*)(const GLfixed *coords))a5_gl_target(1231);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertex4xvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(coords);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttrib1f(GLuint index, GLfloat x) {
 void (*fn)(GLuint index, GLfloat x)=(void (*)(GLuint index, GLfloat x))a5_gl_target(1232);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttrib1f"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, x);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttrib1fv(GLuint index, const GLfloat *v) {
 void (*fn)(GLuint index, const GLfloat *v)=(void (*)(GLuint index, const GLfloat *v))a5_gl_target(1233);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttrib1fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, v);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttrib2f(GLuint index, GLfloat x, GLfloat y) {
 void (*fn)(GLuint index, GLfloat x, GLfloat y)=(void (*)(GLuint index, GLfloat x, GLfloat y))a5_gl_target(1234);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttrib2f"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, x, y);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttrib2fv(GLuint index, const GLfloat *v) {
 void (*fn)(GLuint index, const GLfloat *v)=(void (*)(GLuint index, const GLfloat *v))a5_gl_target(1235);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttrib2fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, v);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttrib3f(GLuint index, GLfloat x, GLfloat y, GLfloat z) {
 void (*fn)(GLuint index, GLfloat x, GLfloat y, GLfloat z)=(void (*)(GLuint index, GLfloat x, GLfloat y, GLfloat z))a5_gl_target(1236);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttrib3f"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, x, y, z);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttrib3fv(GLuint index, const GLfloat *v) {
 void (*fn)(GLuint index, const GLfloat *v)=(void (*)(GLuint index, const GLfloat *v))a5_gl_target(1237);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttrib3fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, v);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttrib4f(GLuint index, GLfloat x, GLfloat y, GLfloat z, GLfloat w) {
 void (*fn)(GLuint index, GLfloat x, GLfloat y, GLfloat z, GLfloat w)=(void (*)(GLuint index, GLfloat x, GLfloat y, GLfloat z, GLfloat w))a5_gl_target(1238);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttrib4f"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, x, y, z, w);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttrib4fv(GLuint index, const GLfloat *v) {
 void (*fn)(GLuint index, const GLfloat *v)=(void (*)(GLuint index, const GLfloat *v))a5_gl_target(1239);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttrib4fv"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, v);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttribBinding(GLuint attribindex, GLuint bindingindex) {
 void (*fn)(GLuint attribindex, GLuint bindingindex)=(void (*)(GLuint attribindex, GLuint bindingindex))a5_gl_target(1240);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttribBinding"); abort(); }
 uintptr_t saved=read_x18();
 fn(attribindex, bindingindex);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttribDivisor(GLuint index, GLuint divisor) {
 void (*fn)(GLuint index, GLuint divisor)=(void (*)(GLuint index, GLuint divisor))a5_gl_target(1241);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttribDivisor"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, divisor);
 restore_x18(saved);
}
static void a5_glVertexAttribDivisorANGLE(GLuint index, GLuint divisor) {
 void (*fn)(GLuint index, GLuint divisor)=(void (*)(GLuint index, GLuint divisor))a5_gl_target(1242);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttribDivisorANGLE"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, divisor);
 restore_x18(saved);
}
static void a5_glVertexAttribDivisorEXT(GLuint index, GLuint divisor) {
 void (*fn)(GLuint index, GLuint divisor)=(void (*)(GLuint index, GLuint divisor))a5_gl_target(1243);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttribDivisorEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, divisor);
 restore_x18(saved);
}
static void a5_glVertexAttribDivisorNV(GLuint index, GLuint divisor) {
 void (*fn)(GLuint index, GLuint divisor)=(void (*)(GLuint index, GLuint divisor))a5_gl_target(1244);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttribDivisorNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, divisor);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttribFormat(GLuint attribindex, GLint size, GLenum type, GLboolean normalized, GLuint relativeoffset) {
 void (*fn)(GLuint attribindex, GLint size, GLenum type, GLboolean normalized, GLuint relativeoffset)=(void (*)(GLuint attribindex, GLint size, GLenum type, GLboolean normalized, GLuint relativeoffset))a5_gl_target(1245);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttribFormat"); abort(); }
 uintptr_t saved=read_x18();
 fn(attribindex, size, type, normalized, relativeoffset);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttribI4i(GLuint index, GLint x, GLint y, GLint z, GLint w) {
 void (*fn)(GLuint index, GLint x, GLint y, GLint z, GLint w)=(void (*)(GLuint index, GLint x, GLint y, GLint z, GLint w))a5_gl_target(1246);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttribI4i"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, x, y, z, w);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttribI4iv(GLuint index, const GLint *v) {
 void (*fn)(GLuint index, const GLint *v)=(void (*)(GLuint index, const GLint *v))a5_gl_target(1247);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttribI4iv"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, v);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttribI4ui(GLuint index, GLuint x, GLuint y, GLuint z, GLuint w) {
 void (*fn)(GLuint index, GLuint x, GLuint y, GLuint z, GLuint w)=(void (*)(GLuint index, GLuint x, GLuint y, GLuint z, GLuint w))a5_gl_target(1248);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttribI4ui"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, x, y, z, w);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttribI4uiv(GLuint index, const GLuint *v) {
 void (*fn)(GLuint index, const GLuint *v)=(void (*)(GLuint index, const GLuint *v))a5_gl_target(1249);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttribI4uiv"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, v);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttribIFormat(GLuint attribindex, GLint size, GLenum type, GLuint relativeoffset) {
 void (*fn)(GLuint attribindex, GLint size, GLenum type, GLuint relativeoffset)=(void (*)(GLuint attribindex, GLint size, GLenum type, GLuint relativeoffset))a5_gl_target(1250);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttribIFormat"); abort(); }
 uintptr_t saved=read_x18();
 fn(attribindex, size, type, relativeoffset);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttribIPointer(GLuint index, GLint size, GLenum type, GLsizei stride, const void *pointer) {
 void (*fn)(GLuint index, GLint size, GLenum type, GLsizei stride, const void *pointer)=(void (*)(GLuint index, GLint size, GLenum type, GLsizei stride, const void *pointer))a5_gl_target(1251);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttribIPointer"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, size, type, stride, pointer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexAttribPointer(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void *pointer) {
 void (*fn)(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void *pointer)=(void (*)(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void *pointer))a5_gl_target(1252);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexAttribPointer"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, size, type, normalized, stride, pointer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexBindingDivisor(GLuint bindingindex, GLuint divisor) {
 void (*fn)(GLuint bindingindex, GLuint divisor)=(void (*)(GLuint bindingindex, GLuint divisor))a5_gl_target(1253);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexBindingDivisor"); abort(); }
 uintptr_t saved=read_x18();
 fn(bindingindex, divisor);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glVertexPointer(GLint size, GLenum type, GLsizei stride, const void *pointer) {
 void (*fn)(GLint size, GLenum type, GLsizei stride, const void *pointer)=(void (*)(GLint size, GLenum type, GLsizei stride, const void *pointer))a5_gl_target(1254);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glVertexPointer"); abort(); }
 uintptr_t saved=read_x18();
 fn(size, type, stride, pointer);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glViewport(GLint x, GLint y, GLsizei width, GLsizei height) {
 void (*fn)(GLint x, GLint y, GLsizei width, GLsizei height)=(void (*)(GLint x, GLint y, GLsizei width, GLsizei height))a5_gl_target(1255);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glViewport"); abort(); }
 uintptr_t saved=read_x18();
 fn(x, y, width, height);
 restore_x18(saved);
}
static void a5_glViewportArrayvNV(GLuint first, GLsizei count, const GLfloat *v) {
 void (*fn)(GLuint first, GLsizei count, const GLfloat *v)=(void (*)(GLuint first, GLsizei count, const GLfloat *v))a5_gl_target(1256);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glViewportArrayvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(first, count, v);
 restore_x18(saved);
}
static void a5_glViewportArrayvOES(GLuint first, GLsizei count, const GLfloat *v) {
 void (*fn)(GLuint first, GLsizei count, const GLfloat *v)=(void (*)(GLuint first, GLsizei count, const GLfloat *v))a5_gl_target(1257);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glViewportArrayvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(first, count, v);
 restore_x18(saved);
}
static void a5_glViewportIndexedfNV(GLuint index, GLfloat x, GLfloat y, GLfloat w, GLfloat h) {
 void (*fn)(GLuint index, GLfloat x, GLfloat y, GLfloat w, GLfloat h)=(void (*)(GLuint index, GLfloat x, GLfloat y, GLfloat w, GLfloat h))a5_gl_target(1258);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glViewportIndexedfNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, x, y, w, h);
 restore_x18(saved);
}
static void a5_glViewportIndexedfOES(GLuint index, GLfloat x, GLfloat y, GLfloat w, GLfloat h) {
 void (*fn)(GLuint index, GLfloat x, GLfloat y, GLfloat w, GLfloat h)=(void (*)(GLuint index, GLfloat x, GLfloat y, GLfloat w, GLfloat h))a5_gl_target(1259);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glViewportIndexedfOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, x, y, w, h);
 restore_x18(saved);
}
static void a5_glViewportIndexedfvNV(GLuint index, const GLfloat *v) {
 void (*fn)(GLuint index, const GLfloat *v)=(void (*)(GLuint index, const GLfloat *v))a5_gl_target(1260);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glViewportIndexedfvNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, v);
 restore_x18(saved);
}
static void a5_glViewportIndexedfvOES(GLuint index, const GLfloat *v) {
 void (*fn)(GLuint index, const GLfloat *v)=(void (*)(GLuint index, const GLfloat *v))a5_gl_target(1261);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glViewportIndexedfvOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, v);
 restore_x18(saved);
}
static void a5_glViewportPositionWScaleNV(GLuint index, GLfloat xcoeff, GLfloat ycoeff) {
 void (*fn)(GLuint index, GLfloat xcoeff, GLfloat ycoeff)=(void (*)(GLuint index, GLfloat xcoeff, GLfloat ycoeff))a5_gl_target(1262);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glViewportPositionWScaleNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, xcoeff, ycoeff);
 restore_x18(saved);
}
static void a5_glViewportSwizzleNV(GLuint index, GLenum swizzlex, GLenum swizzley, GLenum swizzlez, GLenum swizzlew) {
 void (*fn)(GLuint index, GLenum swizzlex, GLenum swizzley, GLenum swizzlez, GLenum swizzlew)=(void (*)(GLuint index, GLenum swizzlex, GLenum swizzley, GLenum swizzlez, GLenum swizzlew))a5_gl_target(1263);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glViewportSwizzleNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(index, swizzlex, swizzley, swizzlez, swizzlew);
 restore_x18(saved);
}
static void a5_glWaitSemaphoreEXT(GLuint semaphore, GLuint numBufferBarriers, const GLuint *buffers, GLuint numTextureBarriers, const GLuint *textures, const GLenum *srcLayouts) {
 void (*fn)(GLuint semaphore, GLuint numBufferBarriers, const GLuint *buffers, GLuint numTextureBarriers, const GLuint *textures, const GLenum *srcLayouts)=(void (*)(GLuint semaphore, GLuint numBufferBarriers, const GLuint *buffers, GLuint numTextureBarriers, const GLuint *textures, const GLenum *srcLayouts))a5_gl_target(1264);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glWaitSemaphoreEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(semaphore, numBufferBarriers, buffers, numTextureBarriers, textures, srcLayouts);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glWaitSync(GLsync sync, GLbitfield flags, GLuint64 timeout) {
 void (*fn)(GLsync sync, GLbitfield flags, GLuint64 timeout)=(void (*)(GLsync sync, GLbitfield flags, GLuint64 timeout))a5_gl_target(1265);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glWaitSync"); abort(); }
 uintptr_t saved=read_x18();
 fn(sync, flags, timeout);
 restore_x18(saved);
}
static void a5_glWaitSyncAPPLE(GLsync sync, GLbitfield flags, GLuint64 timeout) {
 void (*fn)(GLsync sync, GLbitfield flags, GLuint64 timeout)=(void (*)(GLsync sync, GLbitfield flags, GLuint64 timeout))a5_gl_target(1266);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glWaitSyncAPPLE"); abort(); }
 uintptr_t saved=read_x18();
 fn(sync, flags, timeout);
 restore_x18(saved);
}
static void a5_glWaitVkSemaphoreNV(GLuint64 vkSemaphore) {
 void (*fn)(GLuint64 vkSemaphore)=(void (*)(GLuint64 vkSemaphore))a5_gl_target(1267);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glWaitVkSemaphoreNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(vkSemaphore);
 restore_x18(saved);
}
static void a5_glWeightPathsNV(GLuint resultPath, GLsizei numPaths, const GLuint *paths, const GLfloat *weights) {
 void (*fn)(GLuint resultPath, GLsizei numPaths, const GLuint *paths, const GLfloat *weights)=(void (*)(GLuint resultPath, GLsizei numPaths, const GLuint *paths, const GLfloat *weights))a5_gl_target(1268);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glWeightPathsNV"); abort(); }
 uintptr_t saved=read_x18();
 fn(resultPath, numPaths, paths, weights);
 restore_x18(saved);
}
__attribute__((visibility("default"))) void glWeightPointerOES(GLint size, GLenum type, GLsizei stride, const void *pointer) {
 void (*fn)(GLint size, GLenum type, GLsizei stride, const void *pointer)=(void (*)(GLint size, GLenum type, GLsizei stride, const void *pointer))a5_gl_target(1269);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glWeightPointerOES"); abort(); }
 uintptr_t saved=read_x18();
 fn(size, type, stride, pointer);
 restore_x18(saved);
}
static void a5_glWindowRectanglesEXT(GLenum mode, GLsizei count, const GLint *box) {
 void (*fn)(GLenum mode, GLsizei count, const GLint *box)=(void (*)(GLenum mode, GLsizei count, const GLint *box))a5_gl_target(1270);
 if (!fn) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Missing backend: glWindowRectanglesEXT"); abort(); }
 uintptr_t saved=read_x18();
 fn(mode, count, box);
 restore_x18(saved);
}
struct Api { const char* name; void* wrapper; };
static const struct Api apis[]={ {"eglBindAPI",(void*)eglBindAPI},
 {"eglBindTexImage",(void*)eglBindTexImage},
 {"eglChooseConfig",(void*)eglChooseConfig},
 {"eglClientSignalSyncEXT",(void*)a5_eglClientSignalSyncEXT},
 {"eglClientWaitSync",(void*)a5_eglClientWaitSync},
 {"eglClientWaitSyncKHR",(void*)eglClientWaitSyncKHR},
 {"eglClientWaitSyncNV",(void*)a5_eglClientWaitSyncNV},
 {"eglCompositorBindTexWindowEXT",(void*)a5_eglCompositorBindTexWindowEXT},
 {"eglCompositorSetContextAttributesEXT",(void*)a5_eglCompositorSetContextAttributesEXT},
 {"eglCompositorSetContextListEXT",(void*)a5_eglCompositorSetContextListEXT},
 {"eglCompositorSetSizeEXT",(void*)a5_eglCompositorSetSizeEXT},
 {"eglCompositorSetWindowAttributesEXT",(void*)a5_eglCompositorSetWindowAttributesEXT},
 {"eglCompositorSetWindowListEXT",(void*)a5_eglCompositorSetWindowListEXT},
 {"eglCompositorSwapPolicyEXT",(void*)a5_eglCompositorSwapPolicyEXT},
 {"eglCopyBuffers",(void*)eglCopyBuffers},
 {"eglCreateContext",(void*)eglCreateContext},
 {"eglCreateDRMImageMESA",(void*)a5_eglCreateDRMImageMESA},
 {"eglCreateFenceSyncNV",(void*)a5_eglCreateFenceSyncNV},
 {"eglCreateImage",(void*)a5_eglCreateImage},
 {"eglCreateImageKHR",(void*)eglCreateImageKHR},
 {"eglCreateNativeClientBufferANDROID",(void*)a5_eglCreateNativeClientBufferANDROID},
 {"eglCreatePbufferFromClientBuffer",(void*)eglCreatePbufferFromClientBuffer},
 {"eglCreatePbufferSurface",(void*)eglCreatePbufferSurface},
 {"eglCreatePixmapSurface",(void*)eglCreatePixmapSurface},
 {"eglCreatePixmapSurfaceHI",(void*)a5_eglCreatePixmapSurfaceHI},
 {"eglCreatePlatformPixmapSurface",(void*)a5_eglCreatePlatformPixmapSurface},
 {"eglCreatePlatformPixmapSurfaceEXT",(void*)a5_eglCreatePlatformPixmapSurfaceEXT},
 {"eglCreatePlatformWindowSurface",(void*)a5_eglCreatePlatformWindowSurface},
 {"eglCreatePlatformWindowSurfaceEXT",(void*)a5_eglCreatePlatformWindowSurfaceEXT},
 {"eglCreateStreamAttribKHR",(void*)a5_eglCreateStreamAttribKHR},
 {"eglCreateStreamFromFileDescriptorKHR",(void*)a5_eglCreateStreamFromFileDescriptorKHR},
 {"eglCreateStreamKHR",(void*)a5_eglCreateStreamKHR},
 {"eglCreateStreamProducerSurfaceKHR",(void*)a5_eglCreateStreamProducerSurfaceKHR},
 {"eglCreateStreamSyncNV",(void*)a5_eglCreateStreamSyncNV},
 {"eglCreateSync",(void*)a5_eglCreateSync},
 {"eglCreateSync64KHR",(void*)eglCreateSync64KHR},
 {"eglCreateSyncKHR",(void*)eglCreateSyncKHR},
 {"eglCreateWindowSurface",(void*)eglCreateWindowSurface},
 {"eglDebugMessageControlKHR",(void*)a5_eglDebugMessageControlKHR},
 {"eglDestroyContext",(void*)eglDestroyContext},
 {"eglDestroyImage",(void*)a5_eglDestroyImage},
 {"eglDestroyImageKHR",(void*)eglDestroyImageKHR},
 {"eglDestroyStreamKHR",(void*)a5_eglDestroyStreamKHR},
 {"eglDestroySurface",(void*)eglDestroySurface},
 {"eglDestroySync",(void*)a5_eglDestroySync},
 {"eglDestroySyncKHR",(void*)eglDestroySyncKHR},
 {"eglDestroySyncNV",(void*)a5_eglDestroySyncNV},
 {"eglDupNativeFenceFDANDROID",(void*)eglDupNativeFenceFDANDROID},
 {"eglExportDMABUFImageMESA",(void*)a5_eglExportDMABUFImageMESA},
 {"eglExportDMABUFImageQueryMESA",(void*)a5_eglExportDMABUFImageQueryMESA},
 {"eglExportDRMImageMESA",(void*)a5_eglExportDRMImageMESA},
 {"eglFenceNV",(void*)a5_eglFenceNV},
 {"eglGetCompositorTimingANDROID",(void*)a5_eglGetCompositorTimingANDROID},
 {"eglGetCompositorTimingSupportedANDROID",(void*)a5_eglGetCompositorTimingSupportedANDROID},
 {"eglGetConfigAttrib",(void*)eglGetConfigAttrib},
 {"eglGetConfigs",(void*)eglGetConfigs},
 {"eglGetCurrentContext",(void*)eglGetCurrentContext},
 {"eglGetCurrentDisplay",(void*)eglGetCurrentDisplay},
 {"eglGetCurrentSurface",(void*)eglGetCurrentSurface},
 {"eglGetDisplay",(void*)eglGetDisplay},
 {"eglGetError",(void*)eglGetError},
 {"eglGetFrameTimestampSupportedANDROID",(void*)a5_eglGetFrameTimestampSupportedANDROID},
 {"eglGetFrameTimestampsANDROID",(void*)a5_eglGetFrameTimestampsANDROID},
 {"eglGetNativeClientBufferANDROID",(void*)a5_eglGetNativeClientBufferANDROID},
 {"eglGetNextFrameIdANDROID",(void*)a5_eglGetNextFrameIdANDROID},
 {"eglGetOutputLayersEXT",(void*)a5_eglGetOutputLayersEXT},
 {"eglGetOutputPortsEXT",(void*)a5_eglGetOutputPortsEXT},
 {"eglGetPlatformDisplay",(void*)a5_eglGetPlatformDisplay},
 {"eglGetPlatformDisplayEXT",(void*)a5_eglGetPlatformDisplayEXT},
 {"eglGetProcAddress",(void*)eglGetProcAddress},
 {"eglGetStreamFileDescriptorKHR",(void*)a5_eglGetStreamFileDescriptorKHR},
 {"eglGetSyncAttrib",(void*)a5_eglGetSyncAttrib},
 {"eglGetSyncAttribKHR",(void*)eglGetSyncAttribKHR},
 {"eglGetSyncAttribNV",(void*)a5_eglGetSyncAttribNV},
 {"eglGetSystemTimeFrequencyNV",(void*)a5_eglGetSystemTimeFrequencyNV},
 {"eglGetSystemTimeNV",(void*)a5_eglGetSystemTimeNV},
 {"eglInitialize",(void*)eglInitialize},
 {"eglLabelObjectKHR",(void*)a5_eglLabelObjectKHR},
 {"eglLockSurfaceKHR",(void*)eglLockSurfaceKHR},
 {"eglMakeCurrent",(void*)eglMakeCurrent},
 {"eglOutputLayerAttribEXT",(void*)a5_eglOutputLayerAttribEXT},
 {"eglOutputPortAttribEXT",(void*)a5_eglOutputPortAttribEXT},
 {"eglPostSubBufferNV",(void*)a5_eglPostSubBufferNV},
 {"eglPresentationTimeANDROID",(void*)a5_eglPresentationTimeANDROID},
 {"eglQueryAPI",(void*)eglQueryAPI},
 {"eglQueryContext",(void*)eglQueryContext},
 {"eglQueryDebugKHR",(void*)a5_eglQueryDebugKHR},
 {"eglQueryDeviceAttribEXT",(void*)a5_eglQueryDeviceAttribEXT},
 {"eglQueryDeviceStringEXT",(void*)a5_eglQueryDeviceStringEXT},
 {"eglQueryDevicesEXT",(void*)a5_eglQueryDevicesEXT},
 {"eglQueryDisplayAttribEXT",(void*)a5_eglQueryDisplayAttribEXT},
 {"eglQueryDisplayAttribKHR",(void*)a5_eglQueryDisplayAttribKHR},
 {"eglQueryDisplayAttribNV",(void*)a5_eglQueryDisplayAttribNV},
 {"eglQueryDmaBufFormatsEXT",(void*)a5_eglQueryDmaBufFormatsEXT},
 {"eglQueryDmaBufModifiersEXT",(void*)a5_eglQueryDmaBufModifiersEXT},
 {"eglQueryNativeDisplayNV",(void*)a5_eglQueryNativeDisplayNV},
 {"eglQueryNativePixmapNV",(void*)a5_eglQueryNativePixmapNV},
 {"eglQueryNativeWindowNV",(void*)a5_eglQueryNativeWindowNV},
 {"eglQueryOutputLayerAttribEXT",(void*)a5_eglQueryOutputLayerAttribEXT},
 {"eglQueryOutputLayerStringEXT",(void*)a5_eglQueryOutputLayerStringEXT},
 {"eglQueryOutputPortAttribEXT",(void*)a5_eglQueryOutputPortAttribEXT},
 {"eglQueryOutputPortStringEXT",(void*)a5_eglQueryOutputPortStringEXT},
 {"eglQueryStreamAttribKHR",(void*)a5_eglQueryStreamAttribKHR},
 {"eglQueryStreamKHR",(void*)a5_eglQueryStreamKHR},
 {"eglQueryStreamMetadataNV",(void*)a5_eglQueryStreamMetadataNV},
 {"eglQueryStreamTimeKHR",(void*)a5_eglQueryStreamTimeKHR},
 {"eglQueryStreamu64KHR",(void*)a5_eglQueryStreamu64KHR},
 {"eglQueryString",(void*)eglQueryString},
 {"eglQuerySurface",(void*)eglQuerySurface},
 {"eglQuerySurface64KHR",(void*)eglQuerySurface64KHR},
 {"eglQuerySurfacePointerANGLE",(void*)a5_eglQuerySurfacePointerANGLE},
 {"eglReleaseTexImage",(void*)eglReleaseTexImage},
 {"eglReleaseThread",(void*)eglReleaseThread},
 {"eglResetStreamNV",(void*)a5_eglResetStreamNV},
 {"eglSetBlobCacheFuncsANDROID",(void*)eglSetBlobCacheFuncsANDROID},
 {"eglSetDamageRegionKHR",(void*)eglSetDamageRegionKHR},
 {"eglSetStreamAttribKHR",(void*)a5_eglSetStreamAttribKHR},
 {"eglSetStreamMetadataNV",(void*)a5_eglSetStreamMetadataNV},
 {"eglSignalSyncKHR",(void*)eglSignalSyncKHR},
 {"eglSignalSyncNV",(void*)a5_eglSignalSyncNV},
 {"eglStreamAttribKHR",(void*)a5_eglStreamAttribKHR},
 {"eglStreamConsumerAcquireAttribKHR",(void*)a5_eglStreamConsumerAcquireAttribKHR},
 {"eglStreamConsumerAcquireKHR",(void*)a5_eglStreamConsumerAcquireKHR},
 {"eglStreamConsumerGLTextureExternalAttribsNV",(void*)a5_eglStreamConsumerGLTextureExternalAttribsNV},
 {"eglStreamConsumerGLTextureExternalKHR",(void*)a5_eglStreamConsumerGLTextureExternalKHR},
 {"eglStreamConsumerOutputEXT",(void*)a5_eglStreamConsumerOutputEXT},
 {"eglStreamConsumerReleaseAttribKHR",(void*)a5_eglStreamConsumerReleaseAttribKHR},
 {"eglStreamConsumerReleaseKHR",(void*)a5_eglStreamConsumerReleaseKHR},
 {"eglStreamFlushNV",(void*)a5_eglStreamFlushNV},
 {"eglSurfaceAttrib",(void*)eglSurfaceAttrib},
 {"eglSwapBuffers",(void*)eglSwapBuffers},
 {"eglSwapBuffersRegion2NOK",(void*)a5_eglSwapBuffersRegion2NOK},
 {"eglSwapBuffersRegionNOK",(void*)a5_eglSwapBuffersRegionNOK},
 {"eglSwapBuffersWithDamageEXT",(void*)a5_eglSwapBuffersWithDamageEXT},
 {"eglSwapBuffersWithDamageKHR",(void*)a5_eglSwapBuffersWithDamageKHR},
 {"eglSwapInterval",(void*)eglSwapInterval},
 {"eglTerminate",(void*)eglTerminate},
 {"eglUnlockSurfaceKHR",(void*)eglUnlockSurfaceKHR},
 {"eglUnsignalSyncEXT",(void*)a5_eglUnsignalSyncEXT},
 {"eglWaitClient",(void*)eglWaitClient},
 {"eglWaitGL",(void*)eglWaitGL},
 {"eglWaitNative",(void*)eglWaitNative},
 {"eglWaitSync",(void*)a5_eglWaitSync},
 {"eglWaitSyncKHR",(void*)eglWaitSyncKHR},
 {"glAccumxOES",(void*)a5_glAccumxOES},
 {"glAcquireKeyedMutexWin32EXT",(void*)a5_glAcquireKeyedMutexWin32EXT},
 {"glActiveProgramEXT",(void*)a5_glActiveProgramEXT},
 {"glActiveShaderProgram",(void*)glActiveShaderProgram},
 {"glActiveShaderProgramEXT",(void*)a5_glActiveShaderProgramEXT},
 {"glActiveTexture",(void*)glActiveTexture},
 {"glAlphaFunc",(void*)glAlphaFunc},
 {"glAlphaFuncQCOM",(void*)glAlphaFuncQCOM},
 {"glAlphaFuncx",(void*)glAlphaFuncx},
 {"glAlphaFuncxOES",(void*)a5_glAlphaFuncxOES},
 {"glApplyFramebufferAttachmentCMAAINTEL",(void*)a5_glApplyFramebufferAttachmentCMAAINTEL},
 {"glAttachShader",(void*)glAttachShader},
 {"glBeginConditionalRenderNV",(void*)a5_glBeginConditionalRenderNV},
 {"glBeginPerfMonitorAMD",(void*)glBeginPerfMonitorAMD},
 {"glBeginPerfQueryINTEL",(void*)a5_glBeginPerfQueryINTEL},
 {"glBeginQuery",(void*)glBeginQuery},
 {"glBeginQueryEXT",(void*)glBeginQueryEXT},
 {"glBeginTransformFeedback",(void*)glBeginTransformFeedback},
 {"glBindAttribLocation",(void*)glBindAttribLocation},
 {"glBindBuffer",(void*)glBindBuffer},
 {"glBindBufferBase",(void*)glBindBufferBase},
 {"glBindBufferRange",(void*)glBindBufferRange},
 {"glBindFragDataLocationEXT",(void*)a5_glBindFragDataLocationEXT},
 {"glBindFragDataLocationIndexedEXT",(void*)a5_glBindFragDataLocationIndexedEXT},
 {"glBindFramebuffer",(void*)glBindFramebuffer},
 {"glBindFramebufferOES",(void*)glBindFramebufferOES},
 {"glBindImageTexture",(void*)glBindImageTexture},
 {"glBindProgramPipeline",(void*)glBindProgramPipeline},
 {"glBindProgramPipelineEXT",(void*)a5_glBindProgramPipelineEXT},
 {"glBindRenderbuffer",(void*)glBindRenderbuffer},
 {"glBindRenderbufferOES",(void*)glBindRenderbufferOES},
 {"glBindSampler",(void*)glBindSampler},
 {"glBindTexture",(void*)glBindTexture},
 {"glBindTransformFeedback",(void*)glBindTransformFeedback},
 {"glBindVertexArray",(void*)glBindVertexArray},
 {"glBindVertexArrayOES",(void*)glBindVertexArrayOES},
 {"glBindVertexBuffer",(void*)glBindVertexBuffer},
 {"glBitmapxOES",(void*)a5_glBitmapxOES},
 {"glBlendBarrier",(void*)glBlendBarrier},
 {"glBlendBarrierKHR",(void*)glBlendBarrierKHR},
 {"glBlendBarrierNV",(void*)a5_glBlendBarrierNV},
 {"glBlendColor",(void*)glBlendColor},
 {"glBlendColorxOES",(void*)a5_glBlendColorxOES},
 {"glBlendEquation",(void*)glBlendEquation},
 {"glBlendEquationEXT",(void*)a5_glBlendEquationEXT},
 {"glBlendEquationOES",(void*)glBlendEquationOES},
 {"glBlendEquationSeparate",(void*)glBlendEquationSeparate},
 {"glBlendEquationSeparateOES",(void*)glBlendEquationSeparateOES},
 {"glBlendEquationSeparatei",(void*)glBlendEquationSeparatei},
 {"glBlendEquationSeparateiEXT",(void*)glBlendEquationSeparateiEXT},
 {"glBlendEquationSeparateiOES",(void*)a5_glBlendEquationSeparateiOES},
 {"glBlendEquationi",(void*)glBlendEquationi},
 {"glBlendEquationiEXT",(void*)glBlendEquationiEXT},
 {"glBlendEquationiOES",(void*)a5_glBlendEquationiOES},
 {"glBlendFunc",(void*)glBlendFunc},
 {"glBlendFuncSeparate",(void*)glBlendFuncSeparate},
 {"glBlendFuncSeparateOES",(void*)glBlendFuncSeparateOES},
 {"glBlendFuncSeparatei",(void*)glBlendFuncSeparatei},
 {"glBlendFuncSeparateiEXT",(void*)glBlendFuncSeparateiEXT},
 {"glBlendFuncSeparateiOES",(void*)a5_glBlendFuncSeparateiOES},
 {"glBlendFunci",(void*)glBlendFunci},
 {"glBlendFunciEXT",(void*)glBlendFunciEXT},
 {"glBlendFunciOES",(void*)a5_glBlendFunciOES},
 {"glBlendParameteriNV",(void*)a5_glBlendParameteriNV},
 {"glBlitFramebuffer",(void*)glBlitFramebuffer},
 {"glBlitFramebufferANGLE",(void*)a5_glBlitFramebufferANGLE},
 {"glBlitFramebufferNV",(void*)a5_glBlitFramebufferNV},
 {"glBufferData",(void*)glBufferData},
 {"glBufferStorageEXT",(void*)glBufferStorageEXT},
 {"glBufferStorageExternalEXT",(void*)glBufferStorageExternalEXT},
 {"glBufferStorageMemEXT",(void*)glBufferStorageMemEXT},
 {"glBufferSubData",(void*)glBufferSubData},
 {"glCheckFramebufferStatus",(void*)glCheckFramebufferStatus},
 {"glCheckFramebufferStatusOES",(void*)glCheckFramebufferStatusOES},
 {"glClear",(void*)glClear},
 {"glClearAccumxOES",(void*)a5_glClearAccumxOES},
 {"glClearBufferfi",(void*)glClearBufferfi},
 {"glClearBufferfv",(void*)glClearBufferfv},
 {"glClearBufferiv",(void*)glClearBufferiv},
 {"glClearBufferuiv",(void*)glClearBufferuiv},
 {"glClearColor",(void*)glClearColor},
 {"glClearColorx",(void*)glClearColorx},
 {"glClearColorxOES",(void*)a5_glClearColorxOES},
 {"glClearDepthf",(void*)glClearDepthf},
 {"glClearDepthfOES",(void*)a5_glClearDepthfOES},
 {"glClearDepthx",(void*)glClearDepthx},
 {"glClearDepthxOES",(void*)a5_glClearDepthxOES},
 {"glClearPixelLocalStorageuiEXT",(void*)a5_glClearPixelLocalStorageuiEXT},
 {"glClearStencil",(void*)glClearStencil},
 {"glClearTexImageEXT",(void*)a5_glClearTexImageEXT},
 {"glClearTexSubImageEXT",(void*)a5_glClearTexSubImageEXT},
 {"glClientActiveTexture",(void*)glClientActiveTexture},
 {"glClientWaitSync",(void*)glClientWaitSync},
 {"glClientWaitSyncAPPLE",(void*)a5_glClientWaitSyncAPPLE},
 {"glClipControlEXT",(void*)a5_glClipControlEXT},
 {"glClipPlanef",(void*)glClipPlanef},
 {"glClipPlanefIMG",(void*)a5_glClipPlanefIMG},
 {"glClipPlanefOES",(void*)a5_glClipPlanefOES},
 {"glClipPlanex",(void*)glClipPlanex},
 {"glClipPlanexIMG",(void*)a5_glClipPlanexIMG},
 {"glClipPlanexOES",(void*)a5_glClipPlanexOES},
 {"glColor3xOES",(void*)a5_glColor3xOES},
 {"glColor3xvOES",(void*)a5_glColor3xvOES},
 {"glColor4f",(void*)glColor4f},
 {"glColor4ub",(void*)glColor4ub},
 {"glColor4x",(void*)glColor4x},
 {"glColor4xOES",(void*)a5_glColor4xOES},
 {"glColor4xvOES",(void*)a5_glColor4xvOES},
 {"glColorMask",(void*)glColorMask},
 {"glColorMaski",(void*)glColorMaski},
 {"glColorMaskiEXT",(void*)glColorMaskiEXT},
 {"glColorMaskiOES",(void*)a5_glColorMaskiOES},
 {"glColorPointer",(void*)glColorPointer},
 {"glCompileShader",(void*)glCompileShader},
 {"glCompressedTexImage2D",(void*)glCompressedTexImage2D},
 {"glCompressedTexImage3D",(void*)glCompressedTexImage3D},
 {"glCompressedTexImage3DOES",(void*)glCompressedTexImage3DOES},
 {"glCompressedTexSubImage2D",(void*)glCompressedTexSubImage2D},
 {"glCompressedTexSubImage3D",(void*)glCompressedTexSubImage3D},
 {"glCompressedTexSubImage3DOES",(void*)glCompressedTexSubImage3DOES},
 {"glConservativeRasterParameteriNV",(void*)a5_glConservativeRasterParameteriNV},
 {"glConvolutionParameterxOES",(void*)a5_glConvolutionParameterxOES},
 {"glConvolutionParameterxvOES",(void*)a5_glConvolutionParameterxvOES},
 {"glCopyBufferSubData",(void*)glCopyBufferSubData},
 {"glCopyBufferSubDataNV",(void*)a5_glCopyBufferSubDataNV},
 {"glCopyImageSubData",(void*)glCopyImageSubData},
 {"glCopyImageSubDataEXT",(void*)glCopyImageSubDataEXT},
 {"glCopyImageSubDataOES",(void*)a5_glCopyImageSubDataOES},
 {"glCopyPathNV",(void*)a5_glCopyPathNV},
 {"glCopyTexImage2D",(void*)glCopyTexImage2D},
 {"glCopyTexSubImage2D",(void*)glCopyTexSubImage2D},
 {"glCopyTexSubImage3D",(void*)glCopyTexSubImage3D},
 {"glCopyTexSubImage3DOES",(void*)glCopyTexSubImage3DOES},
 {"glCopyTextureLevelsAPPLE",(void*)a5_glCopyTextureLevelsAPPLE},
 {"glCoverFillPathInstancedNV",(void*)a5_glCoverFillPathInstancedNV},
 {"glCoverFillPathNV",(void*)a5_glCoverFillPathNV},
 {"glCoverStrokePathInstancedNV",(void*)a5_glCoverStrokePathInstancedNV},
 {"glCoverStrokePathNV",(void*)a5_glCoverStrokePathNV},
 {"glCoverageMaskNV",(void*)a5_glCoverageMaskNV},
 {"glCoverageModulationNV",(void*)a5_glCoverageModulationNV},
 {"glCoverageModulationTableNV",(void*)a5_glCoverageModulationTableNV},
 {"glCoverageOperationNV",(void*)a5_glCoverageOperationNV},
 {"glCreateMemoryObjectsEXT",(void*)glCreateMemoryObjectsEXT},
 {"glCreatePerfQueryINTEL",(void*)a5_glCreatePerfQueryINTEL},
 {"glCreateProgram",(void*)glCreateProgram},
 {"glCreateShader",(void*)glCreateShader},
 {"glCreateShaderProgramEXT",(void*)a5_glCreateShaderProgramEXT},
 {"glCreateShaderProgramv",(void*)glCreateShaderProgramv},
 {"glCreateShaderProgramvEXT",(void*)a5_glCreateShaderProgramvEXT},
 {"glCullFace",(void*)glCullFace},
 {"glCurrentPaletteMatrixOES",(void*)glCurrentPaletteMatrixOES},
 {"glDebugMessageCallback",(void*)glDebugMessageCallback},
 {"glDebugMessageCallbackKHR",(void*)glDebugMessageCallbackKHR},
 {"glDebugMessageControl",(void*)glDebugMessageControl},
 {"glDebugMessageControlKHR",(void*)glDebugMessageControlKHR},
 {"glDebugMessageInsert",(void*)glDebugMessageInsert},
 {"glDebugMessageInsertKHR",(void*)glDebugMessageInsertKHR},
 {"glDeleteBuffers",(void*)glDeleteBuffers},
 {"glDeleteFencesNV",(void*)a5_glDeleteFencesNV},
 {"glDeleteFramebuffers",(void*)glDeleteFramebuffers},
 {"glDeleteFramebuffersOES",(void*)glDeleteFramebuffersOES},
 {"glDeleteMemoryObjectsEXT",(void*)glDeleteMemoryObjectsEXT},
 {"glDeletePathsNV",(void*)a5_glDeletePathsNV},
 {"glDeletePerfMonitorsAMD",(void*)glDeletePerfMonitorsAMD},
 {"glDeletePerfQueryINTEL",(void*)a5_glDeletePerfQueryINTEL},
 {"glDeleteProgram",(void*)glDeleteProgram},
 {"glDeleteProgramPipelines",(void*)glDeleteProgramPipelines},
 {"glDeleteProgramPipelinesEXT",(void*)a5_glDeleteProgramPipelinesEXT},
 {"glDeleteQueries",(void*)glDeleteQueries},
 {"glDeleteQueriesEXT",(void*)glDeleteQueriesEXT},
 {"glDeleteRenderbuffers",(void*)glDeleteRenderbuffers},
 {"glDeleteRenderbuffersOES",(void*)glDeleteRenderbuffersOES},
 {"glDeleteSamplers",(void*)glDeleteSamplers},
 {"glDeleteSemaphoresEXT",(void*)a5_glDeleteSemaphoresEXT},
 {"glDeleteShader",(void*)glDeleteShader},
 {"glDeleteSync",(void*)glDeleteSync},
 {"glDeleteSyncAPPLE",(void*)a5_glDeleteSyncAPPLE},
 {"glDeleteTextures",(void*)glDeleteTextures},
 {"glDeleteTransformFeedbacks",(void*)glDeleteTransformFeedbacks},
 {"glDeleteVertexArrays",(void*)glDeleteVertexArrays},
 {"glDeleteVertexArraysOES",(void*)glDeleteVertexArraysOES},
 {"glDepthFunc",(void*)glDepthFunc},
 {"glDepthMask",(void*)glDepthMask},
 {"glDepthRangeArrayfvNV",(void*)a5_glDepthRangeArrayfvNV},
 {"glDepthRangeArrayfvOES",(void*)a5_glDepthRangeArrayfvOES},
 {"glDepthRangeIndexedfNV",(void*)a5_glDepthRangeIndexedfNV},
 {"glDepthRangeIndexedfOES",(void*)a5_glDepthRangeIndexedfOES},
 {"glDepthRangef",(void*)glDepthRangef},
 {"glDepthRangefOES",(void*)a5_glDepthRangefOES},
 {"glDepthRangex",(void*)glDepthRangex},
 {"glDepthRangexOES",(void*)a5_glDepthRangexOES},
 {"glDetachShader",(void*)glDetachShader},
 {"glDisable",(void*)glDisable},
 {"glDisableClientState",(void*)glDisableClientState},
 {"glDisableDriverControlQCOM",(void*)glDisableDriverControlQCOM},
 {"glDisableVertexAttribArray",(void*)glDisableVertexAttribArray},
 {"glDisablei",(void*)glDisablei},
 {"glDisableiEXT",(void*)glDisableiEXT},
 {"glDisableiNV",(void*)a5_glDisableiNV},
 {"glDisableiOES",(void*)a5_glDisableiOES},
 {"glDiscardFramebufferEXT",(void*)glDiscardFramebufferEXT},
 {"glDispatchCompute",(void*)glDispatchCompute},
 {"glDispatchComputeIndirect",(void*)glDispatchComputeIndirect},
 {"glDrawArrays",(void*)glDrawArrays},
 {"glDrawArraysIndirect",(void*)glDrawArraysIndirect},
 {"glDrawArraysInstanced",(void*)glDrawArraysInstanced},
 {"glDrawArraysInstancedANGLE",(void*)a5_glDrawArraysInstancedANGLE},
 {"glDrawArraysInstancedBaseInstanceEXT",(void*)a5_glDrawArraysInstancedBaseInstanceEXT},
 {"glDrawArraysInstancedEXT",(void*)a5_glDrawArraysInstancedEXT},
 {"glDrawArraysInstancedNV",(void*)a5_glDrawArraysInstancedNV},
 {"glDrawBuffers",(void*)glDrawBuffers},
 {"glDrawBuffersEXT",(void*)a5_glDrawBuffersEXT},
 {"glDrawBuffersIndexedEXT",(void*)a5_glDrawBuffersIndexedEXT},
 {"glDrawBuffersNV",(void*)a5_glDrawBuffersNV},
 {"glDrawElements",(void*)glDrawElements},
 {"glDrawElementsBaseVertex",(void*)glDrawElementsBaseVertex},
 {"glDrawElementsBaseVertexEXT",(void*)a5_glDrawElementsBaseVertexEXT},
 {"glDrawElementsBaseVertexOES",(void*)a5_glDrawElementsBaseVertexOES},
 {"glDrawElementsIndirect",(void*)glDrawElementsIndirect},
 {"glDrawElementsInstanced",(void*)glDrawElementsInstanced},
 {"glDrawElementsInstancedANGLE",(void*)a5_glDrawElementsInstancedANGLE},
 {"glDrawElementsInstancedBaseInstanceEXT",(void*)a5_glDrawElementsInstancedBaseInstanceEXT},
 {"glDrawElementsInstancedBaseVertex",(void*)glDrawElementsInstancedBaseVertex},
 {"glDrawElementsInstancedBaseVertexBaseInstanceEXT",(void*)a5_glDrawElementsInstancedBaseVertexBaseInstanceEXT},
 {"glDrawElementsInstancedBaseVertexEXT",(void*)a5_glDrawElementsInstancedBaseVertexEXT},
 {"glDrawElementsInstancedBaseVertexOES",(void*)a5_glDrawElementsInstancedBaseVertexOES},
 {"glDrawElementsInstancedEXT",(void*)a5_glDrawElementsInstancedEXT},
 {"glDrawElementsInstancedNV",(void*)a5_glDrawElementsInstancedNV},
 {"glDrawRangeElements",(void*)glDrawRangeElements},
 {"glDrawRangeElementsBaseVertex",(void*)glDrawRangeElementsBaseVertex},
 {"glDrawRangeElementsBaseVertexEXT",(void*)a5_glDrawRangeElementsBaseVertexEXT},
 {"glDrawRangeElementsBaseVertexOES",(void*)a5_glDrawRangeElementsBaseVertexOES},
 {"glDrawTexfOES",(void*)glDrawTexfOES},
 {"glDrawTexfvOES",(void*)glDrawTexfvOES},
 {"glDrawTexiOES",(void*)glDrawTexiOES},
 {"glDrawTexivOES",(void*)glDrawTexivOES},
 {"glDrawTexsOES",(void*)glDrawTexsOES},
 {"glDrawTexsvOES",(void*)glDrawTexsvOES},
 {"glDrawTexxOES",(void*)glDrawTexxOES},
 {"glDrawTexxvOES",(void*)glDrawTexxvOES},
 {"glDrawTransformFeedbackEXT",(void*)a5_glDrawTransformFeedbackEXT},
 {"glDrawTransformFeedbackInstancedEXT",(void*)a5_glDrawTransformFeedbackInstancedEXT},
 {"glDrawVkImageNV",(void*)a5_glDrawVkImageNV},
 {"glEGLImageTargetRenderbufferStorageOES",(void*)glEGLImageTargetRenderbufferStorageOES},
 {"glEGLImageTargetTexStorageEXT",(void*)a5_glEGLImageTargetTexStorageEXT},
 {"glEGLImageTargetTexture2DOES",(void*)glEGLImageTargetTexture2DOES},
 {"glEGLImageTargetTextureStorageEXT",(void*)a5_glEGLImageTargetTextureStorageEXT},
 {"glEnable",(void*)glEnable},
 {"glEnableClientState",(void*)glEnableClientState},
 {"glEnableDriverControlQCOM",(void*)glEnableDriverControlQCOM},
 {"glEnableVertexAttribArray",(void*)glEnableVertexAttribArray},
 {"glEnablei",(void*)glEnablei},
 {"glEnableiEXT",(void*)glEnableiEXT},
 {"glEnableiNV",(void*)a5_glEnableiNV},
 {"glEnableiOES",(void*)a5_glEnableiOES},
 {"glEndConditionalRenderNV",(void*)a5_glEndConditionalRenderNV},
 {"glEndPerfMonitorAMD",(void*)glEndPerfMonitorAMD},
 {"glEndPerfQueryINTEL",(void*)a5_glEndPerfQueryINTEL},
 {"glEndQuery",(void*)glEndQuery},
 {"glEndQueryEXT",(void*)glEndQueryEXT},
 {"glEndTilingQCOM",(void*)glEndTilingQCOM},
 {"glEndTransformFeedback",(void*)glEndTransformFeedback},
 {"glEvalCoord1xOES",(void*)a5_glEvalCoord1xOES},
 {"glEvalCoord1xvOES",(void*)a5_glEvalCoord1xvOES},
 {"glEvalCoord2xOES",(void*)a5_glEvalCoord2xOES},
 {"glEvalCoord2xvOES",(void*)a5_glEvalCoord2xvOES},
 {"glExtGetBufferPointervQCOM",(void*)glExtGetBufferPointervQCOM},
 {"glExtGetBuffersQCOM",(void*)glExtGetBuffersQCOM},
 {"glExtGetFramebuffersQCOM",(void*)glExtGetFramebuffersQCOM},
 {"glExtGetProgramBinarySourceQCOM",(void*)a5_glExtGetProgramBinarySourceQCOM},
 {"glExtGetProgramsQCOM",(void*)glExtGetProgramsQCOM},
 {"glExtGetRenderbuffersQCOM",(void*)glExtGetRenderbuffersQCOM},
 {"glExtGetShadersQCOM",(void*)glExtGetShadersQCOM},
 {"glExtGetTexLevelParameterivQCOM",(void*)glExtGetTexLevelParameterivQCOM},
 {"glExtGetTexSubImageQCOM",(void*)glExtGetTexSubImageQCOM},
 {"glExtGetTexturesQCOM",(void*)glExtGetTexturesQCOM},
 {"glExtIsProgramBinaryQCOM",(void*)glExtIsProgramBinaryQCOM},
 {"glExtTexObjectStateOverrideiQCOM",(void*)glExtTexObjectStateOverrideiQCOM},
 {"glFeedbackBufferxOES",(void*)a5_glFeedbackBufferxOES},
 {"glFenceSync",(void*)glFenceSync},
 {"glFenceSyncAPPLE",(void*)a5_glFenceSyncAPPLE},
 {"glFinish",(void*)glFinish},
 {"glFinishFenceNV",(void*)a5_glFinishFenceNV},
 {"glFlush",(void*)glFlush},
 {"glFlushMappedBufferRange",(void*)glFlushMappedBufferRange},
 {"glFlushMappedBufferRangeEXT",(void*)a5_glFlushMappedBufferRangeEXT},
 {"glFogCoordf",(void*)glFogCoordf},
 {"glFogf",(void*)glFogf},
 {"glFogfv",(void*)glFogfv},
 {"glFogx",(void*)glFogx},
 {"glFogxOES",(void*)a5_glFogxOES},
 {"glFogxv",(void*)glFogxv},
 {"glFogxvOES",(void*)a5_glFogxvOES},
 {"glFragmentCoverageColorNV",(void*)a5_glFragmentCoverageColorNV},
 {"glFramebufferFetchBarrierEXT",(void*)a5_glFramebufferFetchBarrierEXT},
 {"glFramebufferFetchBarrierQCOM",(void*)glFramebufferFetchBarrierQCOM},
 {"glFramebufferFoveationConfigQCOM",(void*)a5_glFramebufferFoveationConfigQCOM},
 {"glFramebufferFoveationParametersQCOM",(void*)a5_glFramebufferFoveationParametersQCOM},
 {"glFramebufferParameteri",(void*)glFramebufferParameteri},
 {"glFramebufferPixelLocalStorageSizeEXT",(void*)a5_glFramebufferPixelLocalStorageSizeEXT},
 {"glFramebufferRenderbuffer",(void*)glFramebufferRenderbuffer},
 {"glFramebufferRenderbufferOES",(void*)glFramebufferRenderbufferOES},
 {"glFramebufferSampleLocationsfvNV",(void*)a5_glFramebufferSampleLocationsfvNV},
 {"glFramebufferTexture",(void*)glFramebufferTexture},
 {"glFramebufferTexture2D",(void*)glFramebufferTexture2D},
 {"glFramebufferTexture2DDownsampleIMG",(void*)a5_glFramebufferTexture2DDownsampleIMG},
 {"glFramebufferTexture2DMultisampleEXT",(void*)glFramebufferTexture2DMultisampleEXT},
 {"glFramebufferTexture2DMultisampleIMG",(void*)a5_glFramebufferTexture2DMultisampleIMG},
 {"glFramebufferTexture2DOES",(void*)glFramebufferTexture2DOES},
 {"glFramebufferTexture3DOES",(void*)glFramebufferTexture3DOES},
 {"glFramebufferTextureEXT",(void*)glFramebufferTextureEXT},
 {"glFramebufferTextureLayer",(void*)glFramebufferTextureLayer},
 {"glFramebufferTextureLayerDownsampleIMG",(void*)a5_glFramebufferTextureLayerDownsampleIMG},
 {"glFramebufferTextureMultisampleMultiviewOVR",(void*)glFramebufferTextureMultisampleMultiviewOVR},
 {"glFramebufferTextureMultiviewOVR",(void*)glFramebufferTextureMultiviewOVR},
 {"glFramebufferTextureOES",(void*)a5_glFramebufferTextureOES},
 {"glFrontFace",(void*)glFrontFace},
 {"glFrustumf",(void*)glFrustumf},
 {"glFrustumfOES",(void*)a5_glFrustumfOES},
 {"glFrustumx",(void*)glFrustumx},
 {"glFrustumxOES",(void*)a5_glFrustumxOES},
 {"glGenBuffers",(void*)glGenBuffers},
 {"glGenFencesNV",(void*)a5_glGenFencesNV},
 {"glGenFramebuffers",(void*)glGenFramebuffers},
 {"glGenFramebuffersOES",(void*)glGenFramebuffersOES},
 {"glGenPathsNV",(void*)a5_glGenPathsNV},
 {"glGenPerfMonitorsAMD",(void*)glGenPerfMonitorsAMD},
 {"glGenProgramPipelines",(void*)glGenProgramPipelines},
 {"glGenProgramPipelinesEXT",(void*)a5_glGenProgramPipelinesEXT},
 {"glGenQueries",(void*)glGenQueries},
 {"glGenQueriesEXT",(void*)glGenQueriesEXT},
 {"glGenRenderbuffers",(void*)glGenRenderbuffers},
 {"glGenRenderbuffersOES",(void*)glGenRenderbuffersOES},
 {"glGenSamplers",(void*)glGenSamplers},
 {"glGenSemaphoresEXT",(void*)a5_glGenSemaphoresEXT},
 {"glGenTextures",(void*)glGenTextures},
 {"glGenTransformFeedbacks",(void*)glGenTransformFeedbacks},
 {"glGenVertexArrays",(void*)glGenVertexArrays},
 {"glGenVertexArraysOES",(void*)glGenVertexArraysOES},
 {"glGenerateMipmap",(void*)glGenerateMipmap},
 {"glGenerateMipmapOES",(void*)glGenerateMipmapOES},
 {"glGetActiveAttrib",(void*)glGetActiveAttrib},
 {"glGetActiveUniform",(void*)glGetActiveUniform},
 {"glGetActiveUniformBlockName",(void*)glGetActiveUniformBlockName},
 {"glGetActiveUniformBlockiv",(void*)glGetActiveUniformBlockiv},
 {"glGetActiveUniformsiv",(void*)glGetActiveUniformsiv},
 {"glGetAttachedShaders",(void*)glGetAttachedShaders},
 {"glGetAttribLocation",(void*)glGetAttribLocation},
 {"glGetBooleani_v",(void*)glGetBooleani_v},
 {"glGetBooleanv",(void*)glGetBooleanv},
 {"glGetBufferParameteri64v",(void*)glGetBufferParameteri64v},
 {"glGetBufferParameteriv",(void*)glGetBufferParameteriv},
 {"glGetBufferPointerv",(void*)glGetBufferPointerv},
 {"glGetBufferPointervOES",(void*)a5_glGetBufferPointervOES},
 {"glGetClipPlanef",(void*)glGetClipPlanef},
 {"glGetClipPlanefOES",(void*)a5_glGetClipPlanefOES},
 {"glGetClipPlanex",(void*)glGetClipPlanex},
 {"glGetClipPlanexOES",(void*)a5_glGetClipPlanexOES},
 {"glGetConvolutionParameterxvOES",(void*)a5_glGetConvolutionParameterxvOES},
 {"glGetCoverageModulationTableNV",(void*)a5_glGetCoverageModulationTableNV},
 {"glGetDebugMessageLog",(void*)glGetDebugMessageLog},
 {"glGetDebugMessageLogKHR",(void*)glGetDebugMessageLogKHR},
 {"glGetDriverControlStringQCOM",(void*)glGetDriverControlStringQCOM},
 {"glGetDriverControlsQCOM",(void*)glGetDriverControlsQCOM},
 {"glGetError",(void*)glGetError},
 {"glGetFenceivNV",(void*)a5_glGetFenceivNV},
 {"glGetFirstPerfQueryIdINTEL",(void*)a5_glGetFirstPerfQueryIdINTEL},
 {"glGetFixedv",(void*)glGetFixedv},
 {"glGetFixedvOES",(void*)a5_glGetFixedvOES},
 {"glGetFloati_vNV",(void*)a5_glGetFloati_vNV},
 {"glGetFloati_vOES",(void*)a5_glGetFloati_vOES},
 {"glGetFloatv",(void*)glGetFloatv},
 {"glGetFragDataIndexEXT",(void*)a5_glGetFragDataIndexEXT},
 {"glGetFragDataLocation",(void*)glGetFragDataLocation},
 {"glGetFramebufferAttachmentParameteriv",(void*)glGetFramebufferAttachmentParameteriv},
 {"glGetFramebufferAttachmentParameterivOES",(void*)glGetFramebufferAttachmentParameterivOES},
 {"glGetFramebufferParameteriv",(void*)glGetFramebufferParameteriv},
 {"glGetFramebufferPixelLocalStorageSizeEXT",(void*)a5_glGetFramebufferPixelLocalStorageSizeEXT},
 {"glGetGraphicsResetStatus",(void*)glGetGraphicsResetStatus},
 {"glGetGraphicsResetStatusEXT",(void*)glGetGraphicsResetStatusEXT},
 {"glGetGraphicsResetStatusKHR",(void*)a5_glGetGraphicsResetStatusKHR},
 {"glGetHistogramParameterxvOES",(void*)a5_glGetHistogramParameterxvOES},
 {"glGetImageHandleNV",(void*)a5_glGetImageHandleNV},
 {"glGetInteger64i_v",(void*)glGetInteger64i_v},
 {"glGetInteger64v",(void*)glGetInteger64v},
 {"glGetInteger64vAPPLE",(void*)a5_glGetInteger64vAPPLE},
 {"glGetIntegeri_v",(void*)glGetIntegeri_v},
 {"glGetIntegeri_vEXT",(void*)a5_glGetIntegeri_vEXT},
 {"glGetIntegerv",(void*)glGetIntegerv},
 {"glGetInternalformatSampleivNV",(void*)a5_glGetInternalformatSampleivNV},
 {"glGetInternalformativ",(void*)glGetInternalformativ},
 {"glGetLightfv",(void*)glGetLightfv},
 {"glGetLightxOES",(void*)a5_glGetLightxOES},
 {"glGetLightxv",(void*)glGetLightxv},
 {"glGetLightxvOES",(void*)a5_glGetLightxvOES},
 {"glGetMapxvOES",(void*)a5_glGetMapxvOES},
 {"glGetMaterialfv",(void*)glGetMaterialfv},
 {"glGetMaterialxOES",(void*)a5_glGetMaterialxOES},
 {"glGetMaterialxv",(void*)glGetMaterialxv},
 {"glGetMaterialxvOES",(void*)a5_glGetMaterialxvOES},
 {"glGetMemoryObjectParameterivEXT",(void*)glGetMemoryObjectParameterivEXT},
 {"glGetMultisamplefv",(void*)glGetMultisamplefv},
 {"glGetNextPerfQueryIdINTEL",(void*)a5_glGetNextPerfQueryIdINTEL},
 {"glGetObjectLabel",(void*)glGetObjectLabel},
 {"glGetObjectLabelEXT",(void*)glGetObjectLabelEXT},
 {"glGetObjectLabelKHR",(void*)glGetObjectLabelKHR},
 {"glGetObjectPtrLabel",(void*)glGetObjectPtrLabel},
 {"glGetObjectPtrLabelKHR",(void*)glGetObjectPtrLabelKHR},
 {"glGetPathColorGenfvNV",(void*)a5_glGetPathColorGenfvNV},
 {"glGetPathColorGenivNV",(void*)a5_glGetPathColorGenivNV},
 {"glGetPathCommandsNV",(void*)a5_glGetPathCommandsNV},
 {"glGetPathCoordsNV",(void*)a5_glGetPathCoordsNV},
 {"glGetPathDashArrayNV",(void*)a5_glGetPathDashArrayNV},
 {"glGetPathLengthNV",(void*)a5_glGetPathLengthNV},
 {"glGetPathMetricRangeNV",(void*)a5_glGetPathMetricRangeNV},
 {"glGetPathMetricsNV",(void*)a5_glGetPathMetricsNV},
 {"glGetPathParameterfvNV",(void*)a5_glGetPathParameterfvNV},
 {"glGetPathParameterivNV",(void*)a5_glGetPathParameterivNV},
 {"glGetPathSpacingNV",(void*)a5_glGetPathSpacingNV},
 {"glGetPathTexGenfvNV",(void*)a5_glGetPathTexGenfvNV},
 {"glGetPathTexGenivNV",(void*)a5_glGetPathTexGenivNV},
 {"glGetPerfCounterInfoINTEL",(void*)a5_glGetPerfCounterInfoINTEL},
 {"glGetPerfMonitorCounterDataAMD",(void*)glGetPerfMonitorCounterDataAMD},
 {"glGetPerfMonitorCounterInfoAMD",(void*)glGetPerfMonitorCounterInfoAMD},
 {"glGetPerfMonitorCounterStringAMD",(void*)glGetPerfMonitorCounterStringAMD},
 {"glGetPerfMonitorCountersAMD",(void*)glGetPerfMonitorCountersAMD},
 {"glGetPerfMonitorGroupStringAMD",(void*)glGetPerfMonitorGroupStringAMD},
 {"glGetPerfMonitorGroupsAMD",(void*)glGetPerfMonitorGroupsAMD},
 {"glGetPerfQueryDataINTEL",(void*)a5_glGetPerfQueryDataINTEL},
 {"glGetPerfQueryIdByNameINTEL",(void*)a5_glGetPerfQueryIdByNameINTEL},
 {"glGetPerfQueryInfoINTEL",(void*)a5_glGetPerfQueryInfoINTEL},
 {"glGetPixelMapxv",(void*)a5_glGetPixelMapxv},
 {"glGetPointerv",(void*)glGetPointerv},
 {"glGetPointervKHR",(void*)glGetPointervKHR},
 {"glGetProgramBinary",(void*)glGetProgramBinary},
 {"glGetProgramBinaryOES",(void*)glGetProgramBinaryOES},
 {"glGetProgramInfoLog",(void*)glGetProgramInfoLog},
 {"glGetProgramInterfaceiv",(void*)glGetProgramInterfaceiv},
 {"glGetProgramPipelineInfoLog",(void*)glGetProgramPipelineInfoLog},
 {"glGetProgramPipelineInfoLogEXT",(void*)a5_glGetProgramPipelineInfoLogEXT},
 {"glGetProgramPipelineiv",(void*)glGetProgramPipelineiv},
 {"glGetProgramPipelineivEXT",(void*)a5_glGetProgramPipelineivEXT},
 {"glGetProgramResourceIndex",(void*)glGetProgramResourceIndex},
 {"glGetProgramResourceLocation",(void*)glGetProgramResourceLocation},
 {"glGetProgramResourceLocationIndexEXT",(void*)a5_glGetProgramResourceLocationIndexEXT},
 {"glGetProgramResourceName",(void*)glGetProgramResourceName},
 {"glGetProgramResourcefvNV",(void*)a5_glGetProgramResourcefvNV},
 {"glGetProgramResourceiv",(void*)glGetProgramResourceiv},
 {"glGetProgramiv",(void*)glGetProgramiv},
 {"glGetQueryObjecti64vEXT",(void*)glGetQueryObjecti64vEXT},
 {"glGetQueryObjectivEXT",(void*)glGetQueryObjectivEXT},
 {"glGetQueryObjectui64vEXT",(void*)glGetQueryObjectui64vEXT},
 {"glGetQueryObjectuiv",(void*)glGetQueryObjectuiv},
 {"glGetQueryObjectuivEXT",(void*)glGetQueryObjectuivEXT},
 {"glGetQueryiv",(void*)glGetQueryiv},
 {"glGetQueryivEXT",(void*)glGetQueryivEXT},
 {"glGetRenderbufferParameteriv",(void*)glGetRenderbufferParameteriv},
 {"glGetRenderbufferParameterivOES",(void*)glGetRenderbufferParameterivOES},
 {"glGetSamplerParameterIiv",(void*)glGetSamplerParameterIiv},
 {"glGetSamplerParameterIivEXT",(void*)glGetSamplerParameterIivEXT},
 {"glGetSamplerParameterIivOES",(void*)a5_glGetSamplerParameterIivOES},
 {"glGetSamplerParameterIuiv",(void*)glGetSamplerParameterIuiv},
 {"glGetSamplerParameterIuivEXT",(void*)glGetSamplerParameterIuivEXT},
 {"glGetSamplerParameterIuivOES",(void*)a5_glGetSamplerParameterIuivOES},
 {"glGetSamplerParameterfv",(void*)glGetSamplerParameterfv},
 {"glGetSamplerParameteriv",(void*)glGetSamplerParameteriv},
 {"glGetSemaphoreParameterui64vEXT",(void*)a5_glGetSemaphoreParameterui64vEXT},
 {"glGetShaderInfoLog",(void*)glGetShaderInfoLog},
 {"glGetShaderPrecisionFormat",(void*)glGetShaderPrecisionFormat},
 {"glGetShaderSource",(void*)glGetShaderSource},
 {"glGetShaderiv",(void*)glGetShaderiv},
 {"glGetString",(void*)glGetString},
 {"glGetStringi",(void*)glGetStringi},
 {"glGetSynciv",(void*)glGetSynciv},
 {"glGetSyncivAPPLE",(void*)a5_glGetSyncivAPPLE},
 {"glGetTexEnvfv",(void*)glGetTexEnvfv},
 {"glGetTexEnviv",(void*)glGetTexEnviv},
 {"glGetTexEnvxv",(void*)glGetTexEnvxv},
 {"glGetTexEnvxvOES",(void*)a5_glGetTexEnvxvOES},
 {"glGetTexGenfvOES",(void*)glGetTexGenfvOES},
 {"glGetTexGenivOES",(void*)glGetTexGenivOES},
 {"glGetTexGenxvOES",(void*)glGetTexGenxvOES},
 {"glGetTexLevelParameterfv",(void*)glGetTexLevelParameterfv},
 {"glGetTexLevelParameteriv",(void*)glGetTexLevelParameteriv},
 {"glGetTexLevelParameterxvOES",(void*)a5_glGetTexLevelParameterxvOES},
 {"glGetTexParameterIiv",(void*)glGetTexParameterIiv},
 {"glGetTexParameterIivEXT",(void*)glGetTexParameterIivEXT},
 {"glGetTexParameterIivOES",(void*)a5_glGetTexParameterIivOES},
 {"glGetTexParameterIuiv",(void*)glGetTexParameterIuiv},
 {"glGetTexParameterIuivEXT",(void*)glGetTexParameterIuivEXT},
 {"glGetTexParameterIuivOES",(void*)a5_glGetTexParameterIuivOES},
 {"glGetTexParameterfv",(void*)glGetTexParameterfv},
 {"glGetTexParameteriv",(void*)glGetTexParameteriv},
 {"glGetTexParameterxv",(void*)glGetTexParameterxv},
 {"glGetTexParameterxvOES",(void*)a5_glGetTexParameterxvOES},
 {"glGetTextureHandleIMG",(void*)a5_glGetTextureHandleIMG},
 {"glGetTextureHandleNV",(void*)a5_glGetTextureHandleNV},
 {"glGetTextureSamplerHandleIMG",(void*)a5_glGetTextureSamplerHandleIMG},
 {"glGetTextureSamplerHandleNV",(void*)a5_glGetTextureSamplerHandleNV},
 {"glGetTransformFeedbackVarying",(void*)glGetTransformFeedbackVarying},
 {"glGetTranslatedShaderSourceANGLE",(void*)a5_glGetTranslatedShaderSourceANGLE},
 {"glGetUniformBlockIndex",(void*)glGetUniformBlockIndex},
 {"glGetUniformIndices",(void*)glGetUniformIndices},
 {"glGetUniformLocation",(void*)glGetUniformLocation},
 {"glGetUniformfv",(void*)glGetUniformfv},
 {"glGetUniformi64vNV",(void*)a5_glGetUniformi64vNV},
 {"glGetUniformiv",(void*)glGetUniformiv},
 {"glGetUniformuiv",(void*)glGetUniformuiv},
 {"glGetUnsignedBytei_vEXT",(void*)glGetUnsignedBytei_vEXT},
 {"glGetUnsignedBytevEXT",(void*)glGetUnsignedBytevEXT},
 {"glGetVertexAttribIiv",(void*)glGetVertexAttribIiv},
 {"glGetVertexAttribIuiv",(void*)glGetVertexAttribIuiv},
 {"glGetVertexAttribPointerv",(void*)glGetVertexAttribPointerv},
 {"glGetVertexAttribfv",(void*)glGetVertexAttribfv},
 {"glGetVertexAttribiv",(void*)glGetVertexAttribiv},
 {"glGetVkProcAddrNV",(void*)a5_glGetVkProcAddrNV},
 {"glGetnUniformfv",(void*)glGetnUniformfv},
 {"glGetnUniformfvEXT",(void*)glGetnUniformfvEXT},
 {"glGetnUniformfvKHR",(void*)a5_glGetnUniformfvKHR},
 {"glGetnUniformiv",(void*)glGetnUniformiv},
 {"glGetnUniformivEXT",(void*)glGetnUniformivEXT},
 {"glGetnUniformivKHR",(void*)a5_glGetnUniformivKHR},
 {"glGetnUniformuiv",(void*)glGetnUniformuiv},
 {"glGetnUniformuivKHR",(void*)a5_glGetnUniformuivKHR},
 {"glHint",(void*)glHint},
 {"glImportMemoryFdEXT",(void*)glImportMemoryFdEXT},
 {"glImportMemoryWin32HandleEXT",(void*)a5_glImportMemoryWin32HandleEXT},
 {"glImportMemoryWin32NameEXT",(void*)a5_glImportMemoryWin32NameEXT},
 {"glImportSemaphoreFdEXT",(void*)glImportSemaphoreFdEXT},
 {"glImportSemaphoreWin32HandleEXT",(void*)a5_glImportSemaphoreWin32HandleEXT},
 {"glImportSemaphoreWin32NameEXT",(void*)a5_glImportSemaphoreWin32NameEXT},
 {"glIndexxOES",(void*)a5_glIndexxOES},
 {"glIndexxvOES",(void*)a5_glIndexxvOES},
 {"glInsertEventMarkerEXT",(void*)glInsertEventMarkerEXT},
 {"glInterpolatePathsNV",(void*)a5_glInterpolatePathsNV},
 {"glInvalidateFramebuffer",(void*)glInvalidateFramebuffer},
 {"glInvalidateSubFramebuffer",(void*)glInvalidateSubFramebuffer},
 {"glIsBuffer",(void*)glIsBuffer},
 {"glIsEnabled",(void*)glIsEnabled},
 {"glIsEnabledi",(void*)glIsEnabledi},
 {"glIsEnablediEXT",(void*)glIsEnablediEXT},
 {"glIsEnablediNV",(void*)a5_glIsEnablediNV},
 {"glIsEnablediOES",(void*)a5_glIsEnablediOES},
 {"glIsFenceNV",(void*)a5_glIsFenceNV},
 {"glIsFramebuffer",(void*)glIsFramebuffer},
 {"glIsFramebufferOES",(void*)glIsFramebufferOES},
 {"glIsImageHandleResidentNV",(void*)a5_glIsImageHandleResidentNV},
 {"glIsMemoryObjectEXT",(void*)glIsMemoryObjectEXT},
 {"glIsPathNV",(void*)a5_glIsPathNV},
 {"glIsPointInFillPathNV",(void*)a5_glIsPointInFillPathNV},
 {"glIsPointInStrokePathNV",(void*)a5_glIsPointInStrokePathNV},
 {"glIsProgram",(void*)glIsProgram},
 {"glIsProgramPipeline",(void*)glIsProgramPipeline},
 {"glIsProgramPipelineEXT",(void*)a5_glIsProgramPipelineEXT},
 {"glIsQuery",(void*)glIsQuery},
 {"glIsQueryEXT",(void*)glIsQueryEXT},
 {"glIsRenderbuffer",(void*)glIsRenderbuffer},
 {"glIsRenderbufferOES",(void*)glIsRenderbufferOES},
 {"glIsSampler",(void*)glIsSampler},
 {"glIsSemaphoreEXT",(void*)a5_glIsSemaphoreEXT},
 {"glIsShader",(void*)glIsShader},
 {"glIsSync",(void*)glIsSync},
 {"glIsSyncAPPLE",(void*)a5_glIsSyncAPPLE},
 {"glIsTexture",(void*)glIsTexture},
 {"glIsTextureHandleResidentNV",(void*)a5_glIsTextureHandleResidentNV},
 {"glIsTransformFeedback",(void*)glIsTransformFeedback},
 {"glIsVertexArray",(void*)glIsVertexArray},
 {"glIsVertexArrayOES",(void*)glIsVertexArrayOES},
 {"glLabelObjectEXT",(void*)glLabelObjectEXT},
 {"glLightModelf",(void*)glLightModelf},
 {"glLightModelfv",(void*)glLightModelfv},
 {"glLightModelx",(void*)glLightModelx},
 {"glLightModelxOES",(void*)a5_glLightModelxOES},
 {"glLightModelxv",(void*)glLightModelxv},
 {"glLightModelxvOES",(void*)a5_glLightModelxvOES},
 {"glLightf",(void*)glLightf},
 {"glLightfv",(void*)glLightfv},
 {"glLightx",(void*)glLightx},
 {"glLightxOES",(void*)a5_glLightxOES},
 {"glLightxv",(void*)glLightxv},
 {"glLightxvOES",(void*)a5_glLightxvOES},
 {"glLineWidth",(void*)glLineWidth},
 {"glLineWidthx",(void*)glLineWidthx},
 {"glLineWidthxOES",(void*)a5_glLineWidthxOES},
 {"glLinkProgram",(void*)glLinkProgram},
 {"glLoadIdentity",(void*)glLoadIdentity},
 {"glLoadMatrixf",(void*)glLoadMatrixf},
 {"glLoadMatrixx",(void*)glLoadMatrixx},
 {"glLoadMatrixxOES",(void*)a5_glLoadMatrixxOES},
 {"glLoadPaletteFromModelViewMatrixOES",(void*)glLoadPaletteFromModelViewMatrixOES},
 {"glLoadTransposeMatrixxOES",(void*)a5_glLoadTransposeMatrixxOES},
 {"glLogicOp",(void*)glLogicOp},
 {"glMakeImageHandleNonResidentNV",(void*)a5_glMakeImageHandleNonResidentNV},
 {"glMakeImageHandleResidentNV",(void*)a5_glMakeImageHandleResidentNV},
 {"glMakeTextureHandleNonResidentNV",(void*)a5_glMakeTextureHandleNonResidentNV},
 {"glMakeTextureHandleResidentNV",(void*)a5_glMakeTextureHandleResidentNV},
 {"glMap1xOES",(void*)a5_glMap1xOES},
 {"glMap2xOES",(void*)a5_glMap2xOES},
 {"glMapBufferOES",(void*)a5_glMapBufferOES},
 {"glMapBufferRange",(void*)glMapBufferRange},
 {"glMapBufferRangeEXT",(void*)a5_glMapBufferRangeEXT},
 {"glMapGrid1xOES",(void*)a5_glMapGrid1xOES},
 {"glMapGrid2xOES",(void*)a5_glMapGrid2xOES},
 {"glMaterialf",(void*)glMaterialf},
 {"glMaterialfv",(void*)glMaterialfv},
 {"glMaterialx",(void*)glMaterialx},
 {"glMaterialxOES",(void*)a5_glMaterialxOES},
 {"glMaterialxv",(void*)glMaterialxv},
 {"glMaterialxvOES",(void*)a5_glMaterialxvOES},
 {"glMatrixFrustumEXT",(void*)a5_glMatrixFrustumEXT},
 {"glMatrixIndexPointerOES",(void*)glMatrixIndexPointerOES},
 {"glMatrixLoad3x2fNV",(void*)a5_glMatrixLoad3x2fNV},
 {"glMatrixLoad3x3fNV",(void*)a5_glMatrixLoad3x3fNV},
 {"glMatrixLoadIdentityEXT",(void*)a5_glMatrixLoadIdentityEXT},
 {"glMatrixLoadTranspose3x3fNV",(void*)a5_glMatrixLoadTranspose3x3fNV},
 {"glMatrixLoadTransposedEXT",(void*)a5_glMatrixLoadTransposedEXT},
 {"glMatrixLoadTransposefEXT",(void*)a5_glMatrixLoadTransposefEXT},
 {"glMatrixLoaddEXT",(void*)a5_glMatrixLoaddEXT},
 {"glMatrixLoadfEXT",(void*)a5_glMatrixLoadfEXT},
 {"glMatrixMode",(void*)glMatrixMode},
 {"glMatrixMult3x2fNV",(void*)a5_glMatrixMult3x2fNV},
 {"glMatrixMult3x3fNV",(void*)a5_glMatrixMult3x3fNV},
 {"glMatrixMultTranspose3x3fNV",(void*)a5_glMatrixMultTranspose3x3fNV},
 {"glMatrixMultTransposedEXT",(void*)a5_glMatrixMultTransposedEXT},
 {"glMatrixMultTransposefEXT",(void*)a5_glMatrixMultTransposefEXT},
 {"glMatrixMultdEXT",(void*)a5_glMatrixMultdEXT},
 {"glMatrixMultfEXT",(void*)a5_glMatrixMultfEXT},
 {"glMatrixOrthoEXT",(void*)a5_glMatrixOrthoEXT},
 {"glMatrixPopEXT",(void*)a5_glMatrixPopEXT},
 {"glMatrixPushEXT",(void*)a5_glMatrixPushEXT},
 {"glMatrixRotatedEXT",(void*)a5_glMatrixRotatedEXT},
 {"glMatrixRotatefEXT",(void*)a5_glMatrixRotatefEXT},
 {"glMatrixScaledEXT",(void*)a5_glMatrixScaledEXT},
 {"glMatrixScalefEXT",(void*)a5_glMatrixScalefEXT},
 {"glMatrixTranslatedEXT",(void*)a5_glMatrixTranslatedEXT},
 {"glMatrixTranslatefEXT",(void*)a5_glMatrixTranslatefEXT},
 {"glMaxShaderCompilerThreadsKHR",(void*)a5_glMaxShaderCompilerThreadsKHR},
 {"glMemoryBarrier",(void*)glMemoryBarrier},
 {"glMemoryBarrierByRegion",(void*)glMemoryBarrierByRegion},
 {"glMemoryObjectParameterivEXT",(void*)glMemoryObjectParameterivEXT},
 {"glMinSampleShading",(void*)glMinSampleShading},
 {"glMinSampleShadingOES",(void*)glMinSampleShadingOES},
 {"glMultMatrixf",(void*)glMultMatrixf},
 {"glMultMatrixx",(void*)glMultMatrixx},
 {"glMultMatrixxOES",(void*)a5_glMultMatrixxOES},
 {"glMultTransposeMatrixxOES",(void*)a5_glMultTransposeMatrixxOES},
 {"glMultiDrawArraysEXT",(void*)a5_glMultiDrawArraysEXT},
 {"glMultiDrawArraysIndirectEXT",(void*)a5_glMultiDrawArraysIndirectEXT},
 {"glMultiDrawElementsBaseVertexEXT",(void*)a5_glMultiDrawElementsBaseVertexEXT},
 {"glMultiDrawElementsEXT",(void*)a5_glMultiDrawElementsEXT},
 {"glMultiDrawElementsIndirectEXT",(void*)a5_glMultiDrawElementsIndirectEXT},
 {"glMultiTexCoord1bOES",(void*)a5_glMultiTexCoord1bOES},
 {"glMultiTexCoord1bvOES",(void*)a5_glMultiTexCoord1bvOES},
 {"glMultiTexCoord1xOES",(void*)a5_glMultiTexCoord1xOES},
 {"glMultiTexCoord1xvOES",(void*)a5_glMultiTexCoord1xvOES},
 {"glMultiTexCoord2bOES",(void*)a5_glMultiTexCoord2bOES},
 {"glMultiTexCoord2bvOES",(void*)a5_glMultiTexCoord2bvOES},
 {"glMultiTexCoord2xOES",(void*)a5_glMultiTexCoord2xOES},
 {"glMultiTexCoord2xvOES",(void*)a5_glMultiTexCoord2xvOES},
 {"glMultiTexCoord3bOES",(void*)a5_glMultiTexCoord3bOES},
 {"glMultiTexCoord3bvOES",(void*)a5_glMultiTexCoord3bvOES},
 {"glMultiTexCoord3xOES",(void*)a5_glMultiTexCoord3xOES},
 {"glMultiTexCoord3xvOES",(void*)a5_glMultiTexCoord3xvOES},
 {"glMultiTexCoord4bOES",(void*)a5_glMultiTexCoord4bOES},
 {"glMultiTexCoord4bvOES",(void*)a5_glMultiTexCoord4bvOES},
 {"glMultiTexCoord4f",(void*)glMultiTexCoord4f},
 {"glMultiTexCoord4x",(void*)glMultiTexCoord4x},
 {"glMultiTexCoord4xOES",(void*)a5_glMultiTexCoord4xOES},
 {"glMultiTexCoord4xvOES",(void*)a5_glMultiTexCoord4xvOES},
 {"glNamedBufferStorageExternalEXT",(void*)a5_glNamedBufferStorageExternalEXT},
 {"glNamedBufferStorageMemEXT",(void*)a5_glNamedBufferStorageMemEXT},
 {"glNamedFramebufferSampleLocationsfvNV",(void*)a5_glNamedFramebufferSampleLocationsfvNV},
 {"glNormal3f",(void*)glNormal3f},
 {"glNormal3x",(void*)glNormal3x},
 {"glNormal3xOES",(void*)a5_glNormal3xOES},
 {"glNormal3xvOES",(void*)a5_glNormal3xvOES},
 {"glNormalPointer",(void*)glNormalPointer},
 {"glObjectLabel",(void*)glObjectLabel},
 {"glObjectLabelKHR",(void*)glObjectLabelKHR},
 {"glObjectPtrLabel",(void*)glObjectPtrLabel},
 {"glObjectPtrLabelKHR",(void*)glObjectPtrLabelKHR},
 {"glOrthof",(void*)glOrthof},
 {"glOrthofOES",(void*)a5_glOrthofOES},
 {"glOrthox",(void*)glOrthox},
 {"glOrthoxOES",(void*)a5_glOrthoxOES},
 {"glPassThroughxOES",(void*)a5_glPassThroughxOES},
 {"glPatchParameteri",(void*)glPatchParameteri},
 {"glPatchParameteriEXT",(void*)glPatchParameteriEXT},
 {"glPatchParameteriOES",(void*)a5_glPatchParameteriOES},
 {"glPathColorGenNV",(void*)a5_glPathColorGenNV},
 {"glPathCommandsNV",(void*)a5_glPathCommandsNV},
 {"glPathCoordsNV",(void*)a5_glPathCoordsNV},
 {"glPathCoverDepthFuncNV",(void*)a5_glPathCoverDepthFuncNV},
 {"glPathDashArrayNV",(void*)a5_glPathDashArrayNV},
 {"glPathFogGenNV",(void*)a5_glPathFogGenNV},
 {"glPathGlyphIndexArrayNV",(void*)a5_glPathGlyphIndexArrayNV},
 {"glPathGlyphIndexRangeNV",(void*)a5_glPathGlyphIndexRangeNV},
 {"glPathGlyphRangeNV",(void*)a5_glPathGlyphRangeNV},
 {"glPathGlyphsNV",(void*)a5_glPathGlyphsNV},
 {"glPathMemoryGlyphIndexArrayNV",(void*)a5_glPathMemoryGlyphIndexArrayNV},
 {"glPathParameterfNV",(void*)a5_glPathParameterfNV},
 {"glPathParameterfvNV",(void*)a5_glPathParameterfvNV},
 {"glPathParameteriNV",(void*)a5_glPathParameteriNV},
 {"glPathParameterivNV",(void*)a5_glPathParameterivNV},
 {"glPathStencilDepthOffsetNV",(void*)a5_glPathStencilDepthOffsetNV},
 {"glPathStencilFuncNV",(void*)a5_glPathStencilFuncNV},
 {"glPathStringNV",(void*)a5_glPathStringNV},
 {"glPathSubCommandsNV",(void*)a5_glPathSubCommandsNV},
 {"glPathSubCoordsNV",(void*)a5_glPathSubCoordsNV},
 {"glPathTexGenNV",(void*)a5_glPathTexGenNV},
 {"glPauseTransformFeedback",(void*)glPauseTransformFeedback},
 {"glPixelMapx",(void*)a5_glPixelMapx},
 {"glPixelStorei",(void*)glPixelStorei},
 {"glPixelStorex",(void*)a5_glPixelStorex},
 {"glPixelTransferxOES",(void*)a5_glPixelTransferxOES},
 {"glPixelZoomxOES",(void*)a5_glPixelZoomxOES},
 {"glPointAlongPathNV",(void*)a5_glPointAlongPathNV},
 {"glPointParameterf",(void*)glPointParameterf},
 {"glPointParameterfv",(void*)glPointParameterfv},
 {"glPointParameterx",(void*)glPointParameterx},
 {"glPointParameterxOES",(void*)a5_glPointParameterxOES},
 {"glPointParameterxv",(void*)glPointParameterxv},
 {"glPointParameterxvOES",(void*)a5_glPointParameterxvOES},
 {"glPointSize",(void*)glPointSize},
 {"glPointSizePointerOES",(void*)glPointSizePointerOES},
 {"glPointSizex",(void*)glPointSizex},
 {"glPointSizexOES",(void*)a5_glPointSizexOES},
 {"glPolygonModeNV",(void*)a5_glPolygonModeNV},
 {"glPolygonOffset",(void*)glPolygonOffset},
 {"glPolygonOffsetClampEXT",(void*)a5_glPolygonOffsetClampEXT},
 {"glPolygonOffsetx",(void*)glPolygonOffsetx},
 {"glPolygonOffsetxOES",(void*)a5_glPolygonOffsetxOES},
 {"glPopDebugGroup",(void*)glPopDebugGroup},
 {"glPopDebugGroupKHR",(void*)glPopDebugGroupKHR},
 {"glPopGroupMarkerEXT",(void*)glPopGroupMarkerEXT},
 {"glPopMatrix",(void*)glPopMatrix},
 {"glPrimitiveBoundingBox",(void*)glPrimitiveBoundingBox},
 {"glPrimitiveBoundingBoxEXT",(void*)glPrimitiveBoundingBoxEXT},
 {"glPrimitiveBoundingBoxOES",(void*)a5_glPrimitiveBoundingBoxOES},
 {"glPrioritizeTexturesxOES",(void*)a5_glPrioritizeTexturesxOES},
 {"glProgramBinary",(void*)glProgramBinary},
 {"glProgramBinaryOES",(void*)glProgramBinaryOES},
 {"glProgramParameteri",(void*)glProgramParameteri},
 {"glProgramParameteriEXT",(void*)a5_glProgramParameteriEXT},
 {"glProgramPathFragmentInputGenNV",(void*)a5_glProgramPathFragmentInputGenNV},
 {"glProgramUniform1f",(void*)glProgramUniform1f},
 {"glProgramUniform1fEXT",(void*)a5_glProgramUniform1fEXT},
 {"glProgramUniform1fv",(void*)glProgramUniform1fv},
 {"glProgramUniform1fvEXT",(void*)a5_glProgramUniform1fvEXT},
 {"glProgramUniform1i",(void*)glProgramUniform1i},
 {"glProgramUniform1i64NV",(void*)a5_glProgramUniform1i64NV},
 {"glProgramUniform1i64vNV",(void*)a5_glProgramUniform1i64vNV},
 {"glProgramUniform1iEXT",(void*)a5_glProgramUniform1iEXT},
 {"glProgramUniform1iv",(void*)glProgramUniform1iv},
 {"glProgramUniform1ivEXT",(void*)a5_glProgramUniform1ivEXT},
 {"glProgramUniform1ui",(void*)glProgramUniform1ui},
 {"glProgramUniform1ui64NV",(void*)a5_glProgramUniform1ui64NV},
 {"glProgramUniform1ui64vNV",(void*)a5_glProgramUniform1ui64vNV},
 {"glProgramUniform1uiEXT",(void*)a5_glProgramUniform1uiEXT},
 {"glProgramUniform1uiv",(void*)glProgramUniform1uiv},
 {"glProgramUniform1uivEXT",(void*)a5_glProgramUniform1uivEXT},
 {"glProgramUniform2f",(void*)glProgramUniform2f},
 {"glProgramUniform2fEXT",(void*)a5_glProgramUniform2fEXT},
 {"glProgramUniform2fv",(void*)glProgramUniform2fv},
 {"glProgramUniform2fvEXT",(void*)a5_glProgramUniform2fvEXT},
 {"glProgramUniform2i",(void*)glProgramUniform2i},
 {"glProgramUniform2i64NV",(void*)a5_glProgramUniform2i64NV},
 {"glProgramUniform2i64vNV",(void*)a5_glProgramUniform2i64vNV},
 {"glProgramUniform2iEXT",(void*)a5_glProgramUniform2iEXT},
 {"glProgramUniform2iv",(void*)glProgramUniform2iv},
 {"glProgramUniform2ivEXT",(void*)a5_glProgramUniform2ivEXT},
 {"glProgramUniform2ui",(void*)glProgramUniform2ui},
 {"glProgramUniform2ui64NV",(void*)a5_glProgramUniform2ui64NV},
 {"glProgramUniform2ui64vNV",(void*)a5_glProgramUniform2ui64vNV},
 {"glProgramUniform2uiEXT",(void*)a5_glProgramUniform2uiEXT},
 {"glProgramUniform2uiv",(void*)glProgramUniform2uiv},
 {"glProgramUniform2uivEXT",(void*)a5_glProgramUniform2uivEXT},
 {"glProgramUniform3f",(void*)glProgramUniform3f},
 {"glProgramUniform3fEXT",(void*)a5_glProgramUniform3fEXT},
 {"glProgramUniform3fv",(void*)glProgramUniform3fv},
 {"glProgramUniform3fvEXT",(void*)a5_glProgramUniform3fvEXT},
 {"glProgramUniform3i",(void*)glProgramUniform3i},
 {"glProgramUniform3i64NV",(void*)a5_glProgramUniform3i64NV},
 {"glProgramUniform3i64vNV",(void*)a5_glProgramUniform3i64vNV},
 {"glProgramUniform3iEXT",(void*)a5_glProgramUniform3iEXT},
 {"glProgramUniform3iv",(void*)glProgramUniform3iv},
 {"glProgramUniform3ivEXT",(void*)a5_glProgramUniform3ivEXT},
 {"glProgramUniform3ui",(void*)glProgramUniform3ui},
 {"glProgramUniform3ui64NV",(void*)a5_glProgramUniform3ui64NV},
 {"glProgramUniform3ui64vNV",(void*)a5_glProgramUniform3ui64vNV},
 {"glProgramUniform3uiEXT",(void*)a5_glProgramUniform3uiEXT},
 {"glProgramUniform3uiv",(void*)glProgramUniform3uiv},
 {"glProgramUniform3uivEXT",(void*)a5_glProgramUniform3uivEXT},
 {"glProgramUniform4f",(void*)glProgramUniform4f},
 {"glProgramUniform4fEXT",(void*)a5_glProgramUniform4fEXT},
 {"glProgramUniform4fv",(void*)glProgramUniform4fv},
 {"glProgramUniform4fvEXT",(void*)a5_glProgramUniform4fvEXT},
 {"glProgramUniform4i",(void*)glProgramUniform4i},
 {"glProgramUniform4i64NV",(void*)a5_glProgramUniform4i64NV},
 {"glProgramUniform4i64vNV",(void*)a5_glProgramUniform4i64vNV},
 {"glProgramUniform4iEXT",(void*)a5_glProgramUniform4iEXT},
 {"glProgramUniform4iv",(void*)glProgramUniform4iv},
 {"glProgramUniform4ivEXT",(void*)a5_glProgramUniform4ivEXT},
 {"glProgramUniform4ui",(void*)glProgramUniform4ui},
 {"glProgramUniform4ui64NV",(void*)a5_glProgramUniform4ui64NV},
 {"glProgramUniform4ui64vNV",(void*)a5_glProgramUniform4ui64vNV},
 {"glProgramUniform4uiEXT",(void*)a5_glProgramUniform4uiEXT},
 {"glProgramUniform4uiv",(void*)glProgramUniform4uiv},
 {"glProgramUniform4uivEXT",(void*)a5_glProgramUniform4uivEXT},
 {"glProgramUniformHandleui64IMG",(void*)a5_glProgramUniformHandleui64IMG},
 {"glProgramUniformHandleui64NV",(void*)a5_glProgramUniformHandleui64NV},
 {"glProgramUniformHandleui64vIMG",(void*)a5_glProgramUniformHandleui64vIMG},
 {"glProgramUniformHandleui64vNV",(void*)a5_glProgramUniformHandleui64vNV},
 {"glProgramUniformMatrix2fv",(void*)glProgramUniformMatrix2fv},
 {"glProgramUniformMatrix2fvEXT",(void*)a5_glProgramUniformMatrix2fvEXT},
 {"glProgramUniformMatrix2x3fv",(void*)glProgramUniformMatrix2x3fv},
 {"glProgramUniformMatrix2x3fvEXT",(void*)a5_glProgramUniformMatrix2x3fvEXT},
 {"glProgramUniformMatrix2x4fv",(void*)glProgramUniformMatrix2x4fv},
 {"glProgramUniformMatrix2x4fvEXT",(void*)a5_glProgramUniformMatrix2x4fvEXT},
 {"glProgramUniformMatrix3fv",(void*)glProgramUniformMatrix3fv},
 {"glProgramUniformMatrix3fvEXT",(void*)a5_glProgramUniformMatrix3fvEXT},
 {"glProgramUniformMatrix3x2fv",(void*)glProgramUniformMatrix3x2fv},
 {"glProgramUniformMatrix3x2fvEXT",(void*)a5_glProgramUniformMatrix3x2fvEXT},
 {"glProgramUniformMatrix3x4fv",(void*)glProgramUniformMatrix3x4fv},
 {"glProgramUniformMatrix3x4fvEXT",(void*)a5_glProgramUniformMatrix3x4fvEXT},
 {"glProgramUniformMatrix4fv",(void*)glProgramUniformMatrix4fv},
 {"glProgramUniformMatrix4fvEXT",(void*)a5_glProgramUniformMatrix4fvEXT},
 {"glProgramUniformMatrix4x2fv",(void*)glProgramUniformMatrix4x2fv},
 {"glProgramUniformMatrix4x2fvEXT",(void*)a5_glProgramUniformMatrix4x2fvEXT},
 {"glProgramUniformMatrix4x3fv",(void*)glProgramUniformMatrix4x3fv},
 {"glProgramUniformMatrix4x3fvEXT",(void*)a5_glProgramUniformMatrix4x3fvEXT},
 {"glPushDebugGroup",(void*)glPushDebugGroup},
 {"glPushDebugGroupKHR",(void*)glPushDebugGroupKHR},
 {"glPushGroupMarkerEXT",(void*)glPushGroupMarkerEXT},
 {"glPushMatrix",(void*)glPushMatrix},
 {"glQueryCounterEXT",(void*)glQueryCounterEXT},
 {"glQueryMatrixxOES",(void*)a5_glQueryMatrixxOES},
 {"glRasterPos2xOES",(void*)a5_glRasterPos2xOES},
 {"glRasterPos2xvOES",(void*)a5_glRasterPos2xvOES},
 {"glRasterPos3xOES",(void*)a5_glRasterPos3xOES},
 {"glRasterPos3xvOES",(void*)a5_glRasterPos3xvOES},
 {"glRasterPos4xOES",(void*)a5_glRasterPos4xOES},
 {"glRasterPos4xvOES",(void*)a5_glRasterPos4xvOES},
 {"glRasterSamplesEXT",(void*)a5_glRasterSamplesEXT},
 {"glReadBuffer",(void*)glReadBuffer},
 {"glReadBufferIndexedEXT",(void*)a5_glReadBufferIndexedEXT},
 {"glReadBufferNV",(void*)a5_glReadBufferNV},
 {"glReadPixels",(void*)glReadPixels},
 {"glReadnPixels",(void*)glReadnPixels},
 {"glReadnPixelsEXT",(void*)glReadnPixelsEXT},
 {"glReadnPixelsKHR",(void*)a5_glReadnPixelsKHR},
 {"glRectxOES",(void*)a5_glRectxOES},
 {"glRectxvOES",(void*)a5_glRectxvOES},
 {"glReleaseKeyedMutexWin32EXT",(void*)a5_glReleaseKeyedMutexWin32EXT},
 {"glReleaseShaderCompiler",(void*)glReleaseShaderCompiler},
 {"glRenderbufferStorage",(void*)glRenderbufferStorage},
 {"glRenderbufferStorageMultisample",(void*)glRenderbufferStorageMultisample},
 {"glRenderbufferStorageMultisampleANGLE",(void*)a5_glRenderbufferStorageMultisampleANGLE},
 {"glRenderbufferStorageMultisampleAPPLE",(void*)a5_glRenderbufferStorageMultisampleAPPLE},
 {"glRenderbufferStorageMultisampleEXT",(void*)glRenderbufferStorageMultisampleEXT},
 {"glRenderbufferStorageMultisampleIMG",(void*)a5_glRenderbufferStorageMultisampleIMG},
 {"glRenderbufferStorageMultisampleNV",(void*)a5_glRenderbufferStorageMultisampleNV},
 {"glRenderbufferStorageOES",(void*)glRenderbufferStorageOES},
 {"glResolveDepthValuesNV",(void*)a5_glResolveDepthValuesNV},
 {"glResolveMultisampleFramebufferAPPLE",(void*)a5_glResolveMultisampleFramebufferAPPLE},
 {"glResumeTransformFeedback",(void*)glResumeTransformFeedback},
 {"glRotatef",(void*)glRotatef},
 {"glRotatex",(void*)glRotatex},
 {"glRotatexOES",(void*)a5_glRotatexOES},
 {"glSampleCoverage",(void*)glSampleCoverage},
 {"glSampleCoveragex",(void*)glSampleCoveragex},
 {"glSampleCoveragexOES",(void*)a5_glSampleCoveragexOES},
 {"glSampleMaski",(void*)glSampleMaski},
 {"glSamplerParameterIiv",(void*)glSamplerParameterIiv},
 {"glSamplerParameterIivEXT",(void*)glSamplerParameterIivEXT},
 {"glSamplerParameterIivOES",(void*)a5_glSamplerParameterIivOES},
 {"glSamplerParameterIuiv",(void*)glSamplerParameterIuiv},
 {"glSamplerParameterIuivEXT",(void*)glSamplerParameterIuivEXT},
 {"glSamplerParameterIuivOES",(void*)a5_glSamplerParameterIuivOES},
 {"glSamplerParameterf",(void*)glSamplerParameterf},
 {"glSamplerParameterfv",(void*)glSamplerParameterfv},
 {"glSamplerParameteri",(void*)glSamplerParameteri},
 {"glSamplerParameteriv",(void*)glSamplerParameteriv},
 {"glScalef",(void*)glScalef},
 {"glScalex",(void*)glScalex},
 {"glScalexOES",(void*)a5_glScalexOES},
 {"glScissor",(void*)glScissor},
 {"glScissorArrayvNV",(void*)a5_glScissorArrayvNV},
 {"glScissorArrayvOES",(void*)a5_glScissorArrayvOES},
 {"glScissorIndexedNV",(void*)a5_glScissorIndexedNV},
 {"glScissorIndexedOES",(void*)a5_glScissorIndexedOES},
 {"glScissorIndexedvNV",(void*)a5_glScissorIndexedvNV},
 {"glScissorIndexedvOES",(void*)a5_glScissorIndexedvOES},
 {"glSelectPerfMonitorCountersAMD",(void*)glSelectPerfMonitorCountersAMD},
 {"glSemaphoreParameterui64vEXT",(void*)a5_glSemaphoreParameterui64vEXT},
 {"glSetFenceNV",(void*)a5_glSetFenceNV},
 {"glShadeModel",(void*)glShadeModel},
 {"glShaderBinary",(void*)glShaderBinary},
 {"glShaderSource",(void*)glShaderSource},
 {"glSignalSemaphoreEXT",(void*)a5_glSignalSemaphoreEXT},
 {"glSignalVkFenceNV",(void*)a5_glSignalVkFenceNV},
 {"glSignalVkSemaphoreNV",(void*)a5_glSignalVkSemaphoreNV},
 {"glStartTilingQCOM",(void*)glStartTilingQCOM},
 {"glStencilFillPathInstancedNV",(void*)a5_glStencilFillPathInstancedNV},
 {"glStencilFillPathNV",(void*)a5_glStencilFillPathNV},
 {"glStencilFunc",(void*)glStencilFunc},
 {"glStencilFuncSeparate",(void*)glStencilFuncSeparate},
 {"glStencilMask",(void*)glStencilMask},
 {"glStencilMaskSeparate",(void*)glStencilMaskSeparate},
 {"glStencilOp",(void*)glStencilOp},
 {"glStencilOpSeparate",(void*)glStencilOpSeparate},
 {"glStencilStrokePathInstancedNV",(void*)a5_glStencilStrokePathInstancedNV},
 {"glStencilStrokePathNV",(void*)a5_glStencilStrokePathNV},
 {"glStencilThenCoverFillPathInstancedNV",(void*)a5_glStencilThenCoverFillPathInstancedNV},
 {"glStencilThenCoverFillPathNV",(void*)a5_glStencilThenCoverFillPathNV},
 {"glStencilThenCoverStrokePathInstancedNV",(void*)a5_glStencilThenCoverStrokePathInstancedNV},
 {"glStencilThenCoverStrokePathNV",(void*)a5_glStencilThenCoverStrokePathNV},
 {"glSubpixelPrecisionBiasNV",(void*)a5_glSubpixelPrecisionBiasNV},
 {"glTestFenceNV",(void*)a5_glTestFenceNV},
 {"glTexBuffer",(void*)glTexBuffer},
 {"glTexBufferEXT",(void*)glTexBufferEXT},
 {"glTexBufferOES",(void*)a5_glTexBufferOES},
 {"glTexBufferRange",(void*)glTexBufferRange},
 {"glTexBufferRangeEXT",(void*)glTexBufferRangeEXT},
 {"glTexBufferRangeOES",(void*)a5_glTexBufferRangeOES},
 {"glTexCoord1bOES",(void*)a5_glTexCoord1bOES},
 {"glTexCoord1bvOES",(void*)a5_glTexCoord1bvOES},
 {"glTexCoord1xOES",(void*)a5_glTexCoord1xOES},
 {"glTexCoord1xvOES",(void*)a5_glTexCoord1xvOES},
 {"glTexCoord2bOES",(void*)a5_glTexCoord2bOES},
 {"glTexCoord2bvOES",(void*)a5_glTexCoord2bvOES},
 {"glTexCoord2xOES",(void*)a5_glTexCoord2xOES},
 {"glTexCoord2xvOES",(void*)a5_glTexCoord2xvOES},
 {"glTexCoord3bOES",(void*)a5_glTexCoord3bOES},
 {"glTexCoord3bvOES",(void*)a5_glTexCoord3bvOES},
 {"glTexCoord3xOES",(void*)a5_glTexCoord3xOES},
 {"glTexCoord3xvOES",(void*)a5_glTexCoord3xvOES},
 {"glTexCoord4bOES",(void*)a5_glTexCoord4bOES},
 {"glTexCoord4bvOES",(void*)a5_glTexCoord4bvOES},
 {"glTexCoord4xOES",(void*)a5_glTexCoord4xOES},
 {"glTexCoord4xvOES",(void*)a5_glTexCoord4xvOES},
 {"glTexCoordPointer",(void*)glTexCoordPointer},
 {"glTexEnvf",(void*)glTexEnvf},
 {"glTexEnvfv",(void*)glTexEnvfv},
 {"glTexEnvi",(void*)glTexEnvi},
 {"glTexEnviv",(void*)glTexEnviv},
 {"glTexEnvx",(void*)glTexEnvx},
 {"glTexEnvxOES",(void*)a5_glTexEnvxOES},
 {"glTexEnvxv",(void*)glTexEnvxv},
 {"glTexEnvxvOES",(void*)a5_glTexEnvxvOES},
 {"glTexGenfOES",(void*)glTexGenfOES},
 {"glTexGenfvOES",(void*)glTexGenfvOES},
 {"glTexGeniOES",(void*)glTexGeniOES},
 {"glTexGenivOES",(void*)glTexGenivOES},
 {"glTexGenxOES",(void*)glTexGenxOES},
 {"glTexGenxvOES",(void*)glTexGenxvOES},
 {"glTexImage2D",(void*)glTexImage2D},
 {"glTexImage3D",(void*)glTexImage3D},
 {"glTexImage3DOES",(void*)glTexImage3DOES},
 {"glTexPageCommitmentEXT",(void*)a5_glTexPageCommitmentEXT},
 {"glTexParameterIiv",(void*)glTexParameterIiv},
 {"glTexParameterIivEXT",(void*)glTexParameterIivEXT},
 {"glTexParameterIivOES",(void*)a5_glTexParameterIivOES},
 {"glTexParameterIuiv",(void*)glTexParameterIuiv},
 {"glTexParameterIuivEXT",(void*)glTexParameterIuivEXT},
 {"glTexParameterIuivOES",(void*)a5_glTexParameterIuivOES},
 {"glTexParameterf",(void*)glTexParameterf},
 {"glTexParameterfv",(void*)glTexParameterfv},
 {"glTexParameteri",(void*)glTexParameteri},
 {"glTexParameteriv",(void*)glTexParameteriv},
 {"glTexParameterx",(void*)glTexParameterx},
 {"glTexParameterxOES",(void*)a5_glTexParameterxOES},
 {"glTexParameterxv",(void*)glTexParameterxv},
 {"glTexParameterxvOES",(void*)a5_glTexParameterxvOES},
 {"glTexStorage1DEXT",(void*)a5_glTexStorage1DEXT},
 {"glTexStorage2D",(void*)glTexStorage2D},
 {"glTexStorage2DEXT",(void*)a5_glTexStorage2DEXT},
 {"glTexStorage2DMultisample",(void*)glTexStorage2DMultisample},
 {"glTexStorage3D",(void*)glTexStorage3D},
 {"glTexStorage3DEXT",(void*)a5_glTexStorage3DEXT},
 {"glTexStorage3DMultisample",(void*)glTexStorage3DMultisample},
 {"glTexStorage3DMultisampleOES",(void*)glTexStorage3DMultisampleOES},
 {"glTexStorageMem1DEXT",(void*)a5_glTexStorageMem1DEXT},
 {"glTexStorageMem2DEXT",(void*)glTexStorageMem2DEXT},
 {"glTexStorageMem2DMultisampleEXT",(void*)glTexStorageMem2DMultisampleEXT},
 {"glTexStorageMem3DEXT",(void*)glTexStorageMem3DEXT},
 {"glTexStorageMem3DMultisampleEXT",(void*)glTexStorageMem3DMultisampleEXT},
 {"glTexSubImage2D",(void*)glTexSubImage2D},
 {"glTexSubImage3D",(void*)glTexSubImage3D},
 {"glTexSubImage3DOES",(void*)glTexSubImage3DOES},
 {"glTextureBarrier",(void*)glTextureBarrier},
 {"glTextureFoveationParametersQCOM",(void*)glTextureFoveationParametersQCOM},
 {"glTextureStorage1DEXT",(void*)a5_glTextureStorage1DEXT},
 {"glTextureStorage2DEXT",(void*)a5_glTextureStorage2DEXT},
 {"glTextureStorage3DEXT",(void*)a5_glTextureStorage3DEXT},
 {"glTextureStorageMem1DEXT",(void*)a5_glTextureStorageMem1DEXT},
 {"glTextureStorageMem2DEXT",(void*)a5_glTextureStorageMem2DEXT},
 {"glTextureStorageMem2DMultisampleEXT",(void*)a5_glTextureStorageMem2DMultisampleEXT},
 {"glTextureStorageMem3DEXT",(void*)a5_glTextureStorageMem3DEXT},
 {"glTextureStorageMem3DMultisampleEXT",(void*)a5_glTextureStorageMem3DMultisampleEXT},
 {"glTextureViewEXT",(void*)a5_glTextureViewEXT},
 {"glTextureViewOES",(void*)a5_glTextureViewOES},
 {"glTransformFeedbackVaryings",(void*)glTransformFeedbackVaryings},
 {"glTransformPathNV",(void*)a5_glTransformPathNV},
 {"glTranslatef",(void*)glTranslatef},
 {"glTranslatex",(void*)glTranslatex},
 {"glTranslatexOES",(void*)a5_glTranslatexOES},
 {"glUniform1f",(void*)glUniform1f},
 {"glUniform1fv",(void*)glUniform1fv},
 {"glUniform1i",(void*)glUniform1i},
 {"glUniform1i64NV",(void*)a5_glUniform1i64NV},
 {"glUniform1i64vNV",(void*)a5_glUniform1i64vNV},
 {"glUniform1iv",(void*)glUniform1iv},
 {"glUniform1ui",(void*)glUniform1ui},
 {"glUniform1ui64NV",(void*)a5_glUniform1ui64NV},
 {"glUniform1ui64vNV",(void*)a5_glUniform1ui64vNV},
 {"glUniform1uiv",(void*)glUniform1uiv},
 {"glUniform2f",(void*)glUniform2f},
 {"glUniform2fv",(void*)glUniform2fv},
 {"glUniform2i",(void*)glUniform2i},
 {"glUniform2i64NV",(void*)a5_glUniform2i64NV},
 {"glUniform2i64vNV",(void*)a5_glUniform2i64vNV},
 {"glUniform2iv",(void*)glUniform2iv},
 {"glUniform2ui",(void*)glUniform2ui},
 {"glUniform2ui64NV",(void*)a5_glUniform2ui64NV},
 {"glUniform2ui64vNV",(void*)a5_glUniform2ui64vNV},
 {"glUniform2uiv",(void*)glUniform2uiv},
 {"glUniform3f",(void*)glUniform3f},
 {"glUniform3fv",(void*)glUniform3fv},
 {"glUniform3i",(void*)glUniform3i},
 {"glUniform3i64NV",(void*)a5_glUniform3i64NV},
 {"glUniform3i64vNV",(void*)a5_glUniform3i64vNV},
 {"glUniform3iv",(void*)glUniform3iv},
 {"glUniform3ui",(void*)glUniform3ui},
 {"glUniform3ui64NV",(void*)a5_glUniform3ui64NV},
 {"glUniform3ui64vNV",(void*)a5_glUniform3ui64vNV},
 {"glUniform3uiv",(void*)glUniform3uiv},
 {"glUniform4f",(void*)glUniform4f},
 {"glUniform4fv",(void*)glUniform4fv},
 {"glUniform4i",(void*)glUniform4i},
 {"glUniform4i64NV",(void*)a5_glUniform4i64NV},
 {"glUniform4i64vNV",(void*)a5_glUniform4i64vNV},
 {"glUniform4iv",(void*)glUniform4iv},
 {"glUniform4ui",(void*)glUniform4ui},
 {"glUniform4ui64NV",(void*)a5_glUniform4ui64NV},
 {"glUniform4ui64vNV",(void*)a5_glUniform4ui64vNV},
 {"glUniform4uiv",(void*)glUniform4uiv},
 {"glUniformBlockBinding",(void*)glUniformBlockBinding},
 {"glUniformHandleui64IMG",(void*)a5_glUniformHandleui64IMG},
 {"glUniformHandleui64NV",(void*)a5_glUniformHandleui64NV},
 {"glUniformHandleui64vIMG",(void*)a5_glUniformHandleui64vIMG},
 {"glUniformHandleui64vNV",(void*)a5_glUniformHandleui64vNV},
 {"glUniformMatrix2fv",(void*)glUniformMatrix2fv},
 {"glUniformMatrix2x3fv",(void*)glUniformMatrix2x3fv},
 {"glUniformMatrix2x3fvNV",(void*)a5_glUniformMatrix2x3fvNV},
 {"glUniformMatrix2x4fv",(void*)glUniformMatrix2x4fv},
 {"glUniformMatrix2x4fvNV",(void*)a5_glUniformMatrix2x4fvNV},
 {"glUniformMatrix3fv",(void*)glUniformMatrix3fv},
 {"glUniformMatrix3x2fv",(void*)glUniformMatrix3x2fv},
 {"glUniformMatrix3x2fvNV",(void*)a5_glUniformMatrix3x2fvNV},
 {"glUniformMatrix3x4fv",(void*)glUniformMatrix3x4fv},
 {"glUniformMatrix3x4fvNV",(void*)a5_glUniformMatrix3x4fvNV},
 {"glUniformMatrix4fv",(void*)glUniformMatrix4fv},
 {"glUniformMatrix4x2fv",(void*)glUniformMatrix4x2fv},
 {"glUniformMatrix4x2fvNV",(void*)a5_glUniformMatrix4x2fvNV},
 {"glUniformMatrix4x3fv",(void*)glUniformMatrix4x3fv},
 {"glUniformMatrix4x3fvNV",(void*)a5_glUniformMatrix4x3fvNV},
 {"glUnmapBuffer",(void*)glUnmapBuffer},
 {"glUnmapBufferOES",(void*)a5_glUnmapBufferOES},
 {"glUseProgram",(void*)glUseProgram},
 {"glUseProgramStages",(void*)glUseProgramStages},
 {"glUseProgramStagesEXT",(void*)a5_glUseProgramStagesEXT},
 {"glUseShaderProgramEXT",(void*)a5_glUseShaderProgramEXT},
 {"glValidateProgram",(void*)glValidateProgram},
 {"glValidateProgramPipeline",(void*)glValidateProgramPipeline},
 {"glValidateProgramPipelineEXT",(void*)a5_glValidateProgramPipelineEXT},
 {"glVertex2bOES",(void*)a5_glVertex2bOES},
 {"glVertex2bvOES",(void*)a5_glVertex2bvOES},
 {"glVertex2xOES",(void*)a5_glVertex2xOES},
 {"glVertex2xvOES",(void*)a5_glVertex2xvOES},
 {"glVertex3bOES",(void*)a5_glVertex3bOES},
 {"glVertex3bvOES",(void*)a5_glVertex3bvOES},
 {"glVertex3xOES",(void*)a5_glVertex3xOES},
 {"glVertex3xvOES",(void*)a5_glVertex3xvOES},
 {"glVertex4bOES",(void*)a5_glVertex4bOES},
 {"glVertex4bvOES",(void*)a5_glVertex4bvOES},
 {"glVertex4xOES",(void*)a5_glVertex4xOES},
 {"glVertex4xvOES",(void*)a5_glVertex4xvOES},
 {"glVertexAttrib1f",(void*)glVertexAttrib1f},
 {"glVertexAttrib1fv",(void*)glVertexAttrib1fv},
 {"glVertexAttrib2f",(void*)glVertexAttrib2f},
 {"glVertexAttrib2fv",(void*)glVertexAttrib2fv},
 {"glVertexAttrib3f",(void*)glVertexAttrib3f},
 {"glVertexAttrib3fv",(void*)glVertexAttrib3fv},
 {"glVertexAttrib4f",(void*)glVertexAttrib4f},
 {"glVertexAttrib4fv",(void*)glVertexAttrib4fv},
 {"glVertexAttribBinding",(void*)glVertexAttribBinding},
 {"glVertexAttribDivisor",(void*)glVertexAttribDivisor},
 {"glVertexAttribDivisorANGLE",(void*)a5_glVertexAttribDivisorANGLE},
 {"glVertexAttribDivisorEXT",(void*)a5_glVertexAttribDivisorEXT},
 {"glVertexAttribDivisorNV",(void*)a5_glVertexAttribDivisorNV},
 {"glVertexAttribFormat",(void*)glVertexAttribFormat},
 {"glVertexAttribI4i",(void*)glVertexAttribI4i},
 {"glVertexAttribI4iv",(void*)glVertexAttribI4iv},
 {"glVertexAttribI4ui",(void*)glVertexAttribI4ui},
 {"glVertexAttribI4uiv",(void*)glVertexAttribI4uiv},
 {"glVertexAttribIFormat",(void*)glVertexAttribIFormat},
 {"glVertexAttribIPointer",(void*)glVertexAttribIPointer},
 {"glVertexAttribPointer",(void*)glVertexAttribPointer},
 {"glVertexBindingDivisor",(void*)glVertexBindingDivisor},
 {"glVertexPointer",(void*)glVertexPointer},
 {"glViewport",(void*)glViewport},
 {"glViewportArrayvNV",(void*)a5_glViewportArrayvNV},
 {"glViewportArrayvOES",(void*)a5_glViewportArrayvOES},
 {"glViewportIndexedfNV",(void*)a5_glViewportIndexedfNV},
 {"glViewportIndexedfOES",(void*)a5_glViewportIndexedfOES},
 {"glViewportIndexedfvNV",(void*)a5_glViewportIndexedfvNV},
 {"glViewportIndexedfvOES",(void*)a5_glViewportIndexedfvOES},
 {"glViewportPositionWScaleNV",(void*)a5_glViewportPositionWScaleNV},
 {"glViewportSwizzleNV",(void*)a5_glViewportSwizzleNV},
 {"glWaitSemaphoreEXT",(void*)a5_glWaitSemaphoreEXT},
 {"glWaitSync",(void*)glWaitSync},
 {"glWaitSyncAPPLE",(void*)a5_glWaitSyncAPPLE},
 {"glWaitVkSemaphoreNV",(void*)a5_glWaitVkSemaphoreNV},
 {"glWeightPathsNV",(void*)a5_glWeightPathsNV},
 {"glWeightPointerOES",(void*)glWeightPointerOES},
 {"glWindowRectanglesEXT",(void*)a5_glWindowRectanglesEXT},};
static void* originals[3];
static void* backend_get_proc;
static void* lookup_backend(const char* name) {
 void* ptr=NULL;
 if (name[0]=='e') ptr=(void*)guarded2((void*)dlsym,(uintptr_t)originals[0],(uintptr_t)name);
 else {
  ptr=(void*)guarded2((void*)dlsym,(uintptr_t)originals[1],(uintptr_t)name);
  if(!ptr)ptr=(void*)guarded2((void*)dlsym,(uintptr_t)originals[2],(uintptr_t)name);
 }
 if(!ptr && backend_get_proc)ptr=(void*)guarded2(backend_get_proc,(uintptr_t)name,0);
 return ptr;
}
__attribute__((constructor)) static void initialize(void) {
 const char* files[]={"/vendor/lib64/egl/libEGL_adreno.so","/vendor/lib64/egl/libGLESv2_adreno.so","/vendor/lib64/egl/libGLESv1_CM_adreno.so"};
 for(unsigned i=0;i<3;i++) { originals[i]=(void*)guarded2((void*)dlopen,(uintptr_t)files[i],RTLD_NOW|RTLD_LOCAL); if(!originals[i]) { __android_log_print(ANDROID_LOG_FATAL,"A5EglAbi","Cannot load %s: %s",files[i],dlerror());abort(); } }
 backend_get_proc=(void*)guarded2((void*)dlsym,(uintptr_t)originals[0],(uintptr_t)"eglGetProcAddress");
 if(!backend_get_proc)abort();
 for(unsigned i=0;i<sizeof(apis)/sizeof(apis[0]);i++) {
  void* target=lookup_backend(apis[i].name);
  atomic_store_explicit(&targets[i],(uintptr_t)target,memory_order_release);
  void* v1=apis[i].name[0]=='g' ? (void*)guarded2((void*)dlsym,(uintptr_t)originals[2],(uintptr_t)apis[i].name) : NULL;
  atomic_store_explicit(&gles1_targets[i],(uintptr_t)(v1?v1:target),memory_order_release);
 }
 __android_log_print(ANDROID_LOG_INFO,"A5EglAbi","A.35 hardware driver loaded with typed x18-preserving boundaries");
}
static void* a5_get_proc(const char* name) {
 if(!name)return NULL;
 void* backend=lookup_backend(name);if(!backend)return NULL;
 size_t lo=0,hi=sizeof(apis)/sizeof(apis[0]);
 while(lo<hi) { size_t mid=lo+(hi-lo)/2;int cmp=strcmp(name,apis[mid].name);if(cmp==0) { atomic_store_explicit(&targets[mid],(uintptr_t)backend,memory_order_release);return apis[mid].wrapper; } if(cmp<0)hi=mid;else lo=mid+1; }
 __android_log_print(ANDROID_LOG_WARN,"A5EglAbi","Unregistered vendor extension: %s",name);
 return backend;
}

