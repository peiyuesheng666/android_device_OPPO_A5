/* SPDX-License-Identifier: Apache-2.0 */
/* A5 camera's original Binder objects must keep the A.35 Parcel ABI.
 * Translate only IServiceManager's wire protocol; real algorithm Binder
 * transactions continue unmodified between the original client and daemon.
 */
#include <dlfcn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <android/log.h>
#include <dirent.h>
#include <unistd.h>
#include <pthread.h>

#ifndef PBAM00_CAMERA_BINDER_LIBRARY
#define PBAM00_CAMERA_BINDER_LIBRARY "libbinder.so"
#endif
#ifndef PBAM00_CAMERA_BINDER_TRANSLATE_DEFAULT
#define PBAM00_CAMERA_BINDER_TRANSLATE_DEFAULT 0
#endif

typedef int32_t (*transact_fn)(void *, uint32_t, const void *, void *, uint32_t);
typedef const uint8_t *(*data_fn)(const void *);
typedef size_t (*size_fn)(const void *);
typedef void (*lifetime_fn)(void *);
typedef int32_t (*write32_fn)(void *, int32_t);
typedef int32_t (*append_fn)(void *, const void *, size_t, size_t);
typedef void (*position_fn)(const void *, size_t);

static void *binder_handle;
static pthread_once_t binder_once = PTHREAD_ONCE_INIT;
static unsigned trace_count;

static void open_binder(void) {
    binder_handle = dlopen(PBAM00_CAMERA_BINDER_LIBRARY, RTLD_NOW | RTLD_LOCAL);
    if (!binder_handle) abort();
}
static void *required(const char *name) {
    pthread_once(&binder_once, open_binder);
    void *symbol = dlsym(binder_handle, name);
    if (!symbol) {
        __android_log_print(ANDROID_LOG_FATAL, "A5CamBinder", "missing %s: %s", name, dlerror());
        abort();
    }
    return symbol;
}

static int is_service_manager(const uint8_t *bytes, size_t size) {
    static const char descriptor[] = "android.os.IServiceManager";
    const size_t length = sizeof(descriptor) - 1;
    if (size < 8 + (length + 1) * 2) return 0;
    uint32_t count;
    memcpy(&count, bytes + 4, sizeof(count));
    if (count != length) return 0;
    for (size_t i = 0; i < length; ++i) {
        if (bytes[8 + i * 2] != descriptor[i] || bytes[9 + i * 2]) return 0;
    }
    return 1;
}

int32_t a5_camera_transact(void *, uint32_t, const void *, void *, uint32_t)
    __asm__("_ZN7android8BpBinder8transactEjRKNS_6ParcelEPS1_j");

int32_t a5_camera_transact(void *self, uint32_t code, const void *input,
                           void *reply, uint32_t flags) {
    transact_fn real = (transact_fn)required("_ZN7android8BpBinder8transactEjRKNS_6ParcelEPS1_j");
    data_fn data = (data_fn)required("_ZNK7android6Parcel4dataEv");
    size_fn size = (size_fn)required("_ZNK7android6Parcel8dataSizeEv");
    const uint8_t *bytes = data(input);
    size_t length = size(input);
    int manager = bytes && is_service_manager(bytes, length);
    int translated = 0;
    const char *mode = getenv("A5_CAM_BINDER_TRANSLATE");
    int32_t result;
    if (manager && (PBAM00_CAMERA_BINDER_TRANSLATE_DEFAULT || (mode && !strcmp(mode, "1"))) && (code == 1 || code == 2 || code == 3)) {
        /* A.35 Parcel occupies52 bytes; avoid modern Parcel constructors. */
        uint64_t parcel[8] = {0};
        lifetime_fn construct = (lifetime_fn)required("_ZN7android6ParcelC1Ev");
        lifetime_fn destruct = (lifetime_fn)required("_ZN7android6ParcelD1Ev");
        write32_fn write32 = (write32_fn)required("_ZN7android6Parcel10writeInt32Ei");
        append_fn append = (append_fn)required("_ZN7android6Parcel10appendFromEPKS0_jj");
        position_fn position = (position_fn)required("_ZNK7android6Parcel15setDataPositionEj");
        int32_t strict;
        memcpy(&strict, bytes, sizeof(strict));
        construct(parcel);
        result = write32(parcel, strict);
        if (!result) result = write32(parcel, -1); /* unset work-source UID */
        if (!result) result = write32(parcel, 0x564e4452); /* vendor Binder header */
        if (!result && code == 3) {
            /* Registration puts a real flat Binder object before allowIsolated.
             * Modern libbinder adds the vendor-local stability word after it.
             * appendFrom retains the object's offset table and references. */
            result = append(parcel, input, 4, length - 8);
            if (!result) result = write32(parcel, 3); /* vendor-local Binder */
            if (!result) result = append(parcel, input, length - 4, 4);
            if (!result) result = write32(parcel, 8); /* default dump priority */
        } else if (!result) {
            result = append(parcel, input, 4, length - 4);
        }
        if (!result) {
            uint32_t current_code = code == 3 ? 5 : code == 2 ? 3 : 1;
            result = real(self, current_code, parcel, reply, flags);
            translated = 1;
            /* AIDL adds Status before the returned Binder. Legacy get/check
             * expects the Binder directly at the reply's current position. */
            if (!result && reply && code != 3 && size(reply) >= 4) {
                int32_t exception;
                memcpy(&exception, data(reply), sizeof(exception));
                if (!exception) position(reply, 4);
            }
        }
        destruct(parcel);
    } else {
        result = real(self, code, input, reply, flags);
    }
    if (__atomic_fetch_add(&trace_count, 1, __ATOMIC_RELAXED) < 24) {
        char hex[513] = {0};
        for (size_t i = 0; i < length && i < 256; ++i) snprintf(hex + i * 2, 3, "%02x", bytes[i]);
        __android_log_print(ANDROID_LOG_INFO, "A5CamBinder",
            "code=%u manager=%d translated=%d rc=%d size=%zu reply=%zu bytes=%s",
            code, manager, translated, result, length, reply ? size(reply) : 0, hex);
        DIR *fds = opendir("/proc/self/fd");
        struct dirent *entry;
        while (fds && (entry = readdir(fds))) {
            char path[300], target[300];
            snprintf(path, sizeof(path), "/proc/self/fd/%s", entry->d_name);
            ssize_t count = readlink(path, target, sizeof(target) - 1);
            if (count < 0) continue;
            target[count] = 0;
            if (strstr(target, "binder")) __android_log_print(ANDROID_LOG_INFO, "A5CamBinder", "fd %s -> %s", entry->d_name, target);
        }
        if (fds) closedir(fds);
    }
    return result;
}
