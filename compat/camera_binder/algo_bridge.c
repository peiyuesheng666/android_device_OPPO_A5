/* SPDX-License-Identifier: Apache-2.0 */
#include <android/dlext.h>
#include <android/log.h>
#include <dlfcn.h>
#include <pthread.h>
#include <stdlib.h>

static pthread_once_t once = PTHREAD_ONCE_INIT;
static void *entry[6];
static void *process_reference;

static void *required(void *handle, const char *name) {
    void *result = dlsym(handle, name);
    if (!result) {
        __android_log_print(ANDROID_LOG_FATAL, "A5CamAlgo", "missing %s: %s", name, dlerror());
        abort();
    }
    return result;
}
static void initialize(void) {
    void *linker = dlopen("libdl_android.so", RTLD_NOW | RTLD_LOCAL);
    if (!linker) goto fail;
    struct android_namespace_t *(*create_namespace)(const char *, const char *, const char *, uint64_t, const char *, struct android_namespace_t *) = required(linker, "android_create_namespace");
    android_dlextinfo ext = {.flags = ANDROID_DLEXT_USE_NAMESPACE,
        .library_namespace = create_namespace("pbam00_camera", "/vendor/lib/pbam00-camera", "/vendor/lib", 3, "/vendor", NULL)};
    if (!ext.library_namespace) goto fail;
    if (!android_dlopen_ext("libpbam00_camera_binder_global.so", RTLD_NOW | RTLD_GLOBAL, &ext)) goto fail;
    void *binder = android_dlopen_ext("libpbam00_camera_legacy_binder.so", RTLD_NOW | RTLD_LOCAL, &ext);
    if (!binder) goto fail;
    ((void (*)(void **, const char *))required(binder, "_ZN7android12ProcessState14initWithDriverEPKc"))(&process_reference, "/dev/vndbinder");
    if (!process_reference) goto fail;
    ((void (*)(void *))required(binder, "_ZN7android12ProcessState15startThreadPoolEv"))(process_reference);
    void *algo = android_dlopen_ext("libpbam00_camera_legacy_oppocamalgo_daemon.so", RTLD_NOW | RTLD_LOCAL, &ext);
    if (!algo) goto fail;
    static const char *names[] = {"camAlgoConnect", "camAlgoDisconnect", "camAlgoInit", "camAlgoSetParam", "camAlgoProcess", "camAlgoDeinit"};
    for (unsigned i = 0; i < 6; ++i) entry[i] = required(algo, names[i]);
    __android_log_print(ANDROID_LOG_INFO, "A5CamAlgo", "Original algorithm C ABI connected to private A.35 Binder runtime");
    return;
fail:
    __android_log_print(ANDROID_LOG_FATAL, "A5CamAlgo", "private camera runtime unavailable: %s", dlerror());
    abort();
}
__attribute__((visibility("hidden"))) void *pbam00_camera_algo_entry(unsigned index) {
    pthread_once(&once, initialize);
    if (index >= 6) abort();
    return entry[index];
}
