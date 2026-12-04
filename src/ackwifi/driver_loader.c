// SPDX-License-Identifier: Apache-2.0
/* PBAM00's ACK uses built-in mac80211/wcn36xx, not the 4.19 prima module.
 * Only adapt driver lifetime. The original HAL still performs real operations.
 */
#include <android/log.h>
#include <dlfcn.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <sys/system_properties.h>
#include <sys/utsname.h>
#include <unistd.h>

#define TAG "PBAM00Wcn36xxLoader"

static bool uses_ack(void) {
    char device[PROP_VALUE_MAX] = {0};
    struct utsname version;
    return __system_property_get("ro.product.device", device) > 0 &&
           !strcmp(device, "PBAM00") && !uname(&version) &&
           !strncmp(version.release, "7.3.", 4);
}

static int bound_driver(void) {
    char driver[256];
    ssize_t len = readlink("/sys/class/ieee80211/phy0/device/driver",
                           driver, sizeof(driver) - 1);
    if (len < 0) return -1;
    driver[len] = 0;
    const char *name = strrchr(driver, '/');
    if (!name || strcmp(name + 1, "wcn36xx")) {
        errno = ENODEV;
        return -1;
    }
    return 0;
}

static int valid_interface(void) {
    if (bound_driver()) return -1;
    FILE *file = fopen("/sys/class/net/wlan0/address", "re");
    if (!file) return -1;
    unsigned int mac[6];
    int fields = fscanf(file, "%2x:%2x:%2x:%2x:%2x:%2x",
                        &mac[0], &mac[1], &mac[2], &mac[3], &mac[4], &mac[5]);
    fclose(file);
    unsigned int any = 0;
    if (fields == 6) for (int i = 0; i < 6; ++i) any |= mac[i];
    if (fields != 6 || (mac[0] & 1) || !any) {
        errno = EADDRNOTAVAIL;
        return -1;
    }
    return 0;
}

static void *original(const char *name) {
    void *symbol = dlsym(RTLD_NEXT, name);
    if (!symbol) {
        __android_log_print(ANDROID_LOG_ERROR, TAG, "missing original %s", name);
        errno = ENOSYS;
    }
    return symbol;
}

int wifi_load_driver(void) {
    if (!uses_ack()) {
        int (*fn)(void) = original("wifi_load_driver");
        return fn ? fn() : -1;
    }
    if (valid_interface()) {
        __android_log_print(ANDROID_LOG_ERROR, TAG,
                            "wcn36xx/wlan0 unavailable or address invalid: %s",
                            strerror(errno));
        return -1;
    }
    __android_log_print(ANDROID_LOG_INFO, TAG,
                        "using bound built-in wcn36xx; no prima module load");
    return 0;
}

int is_wifi_driver_loaded(void) {
    if (uses_ack()) return valid_interface() == 0;
    int (*fn)(void) = original("is_wifi_driver_loaded");
    return fn ? fn() : 0;
}

int wifi_unload_driver(void) {
    if (uses_ack()) {
        /* mac80211 manages interface power; a built-in driver cannot rmmod. */
        return bound_driver();
    }
    int (*fn)(void) = original("wifi_unload_driver");
    return fn ? fn() : -1;
}

const char *wifi_get_fw_path(int mode) {
    if (uses_ack()) return NULL; /* All roles use the same WCN firmware. */
    const char *(*fn)(int) = original("wifi_get_fw_path");
    return fn ? fn(mode) : NULL;
}

int wifi_change_fw_path(const char *path) {
    if (uses_ack()) {
        if (path) { errno = EOPNOTSUPP; return -1; }
        return bound_driver();
    }
    int (*fn)(const char *) = original("wifi_change_fw_path");
    return fn ? fn(path) : -1;
}
