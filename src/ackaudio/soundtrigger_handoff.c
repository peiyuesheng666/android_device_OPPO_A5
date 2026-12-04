// SPDX-License-Identifier: Apache-2.0
/* ACK handoff to the genuine A5 HAL. Absent ALSA hardware is an explicit
 * ENODEV; do not spend the entire boot deadline in the legacy card retry.
 * This is not a sound-trigger implementation; no models or events are simulated.
 */
#define LOG_TAG "PBAM00SoundTriggerHandoff"
#include <dlfcn.h>
#include <errno.h>
#include <hardware/hardware.h>
#include <log/log.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

static pthread_mutex_t handoff_lock = PTHREAD_MUTEX_INITIALIZER;
static void *legacy_handle;
static const hw_module_t *legacy_module;

static int card_present(void)
{
    for (int card = 0; card < 32; ++card) {
        char path[48];
        struct stat st;
        snprintf(path, sizeof(path), "/dev/snd/controlC%d", card);
        if (stat(path, &st) == 0) {
            if (S_ISCHR(st.st_mode))
                return 1;
        } else if (errno != ENOENT && errno != ENOTDIR) {
            return -errno;
        }
    }
    return 0;
}

static int handoff_open(const hw_module_t *module, const char *id,
                        hw_device_t **device)
{
    (void)module;
    if (!device)
        return -EINVAL;
    *device = NULL;
    if (!id || strcmp(id, "sound_trigger_hw_if") != 0)
        return -EINVAL;
    int card = card_present();
    if (card < 0) {
        ALOGE("Cannot inspect ALSA control device: %s", strerror(-card));
        return card;
    }
    if (!card) {
        ALOGE("No ALSA control device; sound trigger unavailable (ENODEV)");
        return -ENODEV;
    }
    pthread_mutex_lock(&handoff_lock);
    if (!legacy_handle) {
#ifdef __LP64__
        const char *path = "/vendor/lib64/hw/sound_trigger.primary.msm8953.so";
#else
        const char *path = "/vendor/lib/hw/sound_trigger.primary.msm8953.so";
#endif
        legacy_handle = dlopen(path, RTLD_NOW | RTLD_LOCAL);
        if (!legacy_handle) {
            ALOGE("Cannot load genuine A5 sound-trigger HAL: %s", dlerror());
            pthread_mutex_unlock(&handoff_lock);
            return -ELIBACC;
        }
        legacy_module = dlsym(legacy_handle, HAL_MODULE_INFO_SYM_AS_STR);
        if (!legacy_module || !legacy_module->id ||
                strcmp(legacy_module->id, "sound_trigger") != 0 ||
                !legacy_module->methods || !legacy_module->methods->open) {
            ALOGE("Invalid genuine A5 sound-trigger HAL module");
            dlclose(legacy_handle);
            legacy_handle = NULL;
            legacy_module = NULL;
            pthread_mutex_unlock(&handoff_lock);
            return -EINVAL;
        }
    }
    const hw_module_t *real = legacy_module;
    pthread_mutex_unlock(&handoff_lock);
    ALOGI("ALSA card exists; opening genuine msm8953 sound trigger HAL");
    return real->methods->open(real, id, device);
}

static hw_module_methods_t handoff_methods = { .open = handoff_open };
__attribute__((visibility("default"))) hw_module_t HAL_MODULE_INFO_SYM = {
    .tag = HARDWARE_MODULE_TAG,
    .module_api_version = HARDWARE_MODULE_API_VERSION(1, 0),
    .hal_api_version = HARDWARE_HAL_API_VERSION,
    .id = "sound_trigger",
    .name = "PBAM00 ACK sound trigger hardware handoff",
    .author = "PBAM00 device maintainers",
    .methods = &handoff_methods,
};
