// SPDX-License-Identifier: Apache-2.0
/* PBAM00's ACK uses built-in mac80211/wcn36xx, not the 4.19 prima module.
 * Only adapt driver lifetime. The original HAL still performs real operations.
 */
#include <android/log.h>
#include <ctype.h>
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <net/if.h>
#include <net/if_arp.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/system_properties.h>
#include <sys/utsname.h>
#include <unistd.h>

#define TAG "PBAM00Wcn36xxLoader"
#define MAC_CACHE_PATH "/data/vendor/wifi/wlan_mac.bin"

static const char *const kMacSources[] = {
    "/mnt/vendor/persist/wlan_mac.bin",
    "/mnt/vendor/persist/WCNSS_qcom_cfg.ini",
    MAC_CACHE_PATH,
};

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

static bool is_valid_unicast_mac(const unsigned char mac[6]) {
    unsigned char any = 0;
    for (int i = 0; i < 6; ++i) any |= mac[i];
    return any != 0 && !(mac[0] & 1);
}

static bool is_usable_config_mac(const unsigned char mac[6]) {
    if (!is_valid_unicast_mac(mac)) return false;
    /* Reject stock Qualcomm sample placeholder (00:0a:f5:*). */
    if (mac[0] == 0x00 && mac[1] == 0x0a && mac[2] == 0xf5) return false;
    return true;
}

static int read_current_mac(unsigned char mac[6]) {
    FILE *file = fopen("/sys/class/net/wlan0/address", "re");
    if (!file) return -1;
    unsigned int tmp[6];
    int fields = fscanf(file, "%2x:%2x:%2x:%2x:%2x:%2x",
                        &tmp[0], &tmp[1], &tmp[2], &tmp[3], &tmp[4], &tmp[5]);
    fclose(file);
    if (fields != 6) {
        errno = EADDRNOTAVAIL;
        return -1;
    }
    for (int i = 0; i < 6; ++i) mac[i] = (unsigned char)tmp[i];
    return 0;
}

static int valid_interface(void) {
    if (bound_driver()) return -1;
    unsigned char mac[6];
    if (read_current_mac(mac)) return -1;
    if (!is_valid_unicast_mac(mac)) {
        errno = EADDRNOTAVAIL;
        return -1;
    }
    return 0;
}

static int hex_nibble(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static bool parse_mac_hex(const char *s, unsigned char out[6]) {
    unsigned char mac[6];
    int n = 0;
    while (*s && n < 6) {
        if (*s == ':' || *s == '-') { ++s; continue; }
        int hi = hex_nibble(s[0]);
        int lo = (s[0] != '\0') ? hex_nibble(s[1]) : -1;
        if (hi < 0 || lo < 0) return false;
        mac[n++] = (unsigned char)((hi << 4) | lo);
        s += 2;
    }
    while (*s && isspace((unsigned char)*s)) ++s;
    if (n != 6 || *s != '\0' || !is_usable_config_mac(mac)) return false;
    memcpy(out, mac, 6);
    return true;
}

static bool read_mac_from_file(const char *path, unsigned char out[6]) {
    FILE *file = fopen(path, "re");
    if (!file) return false;
    char line[256];
    bool found = false;
    static const char kKey[] = "Intf0MacAddress=";
    const size_t key_len = sizeof(kKey) - 1;
    while (fgets(line, sizeof(line), file)) {
        char *p = line;
        while (*p && isspace((unsigned char)*p)) ++p;
        if (*p == '#' || *p == '\0') continue;
        if (!strncmp(p, kKey, key_len) && parse_mac_hex(p + key_len, out)) {
            found = true;
            break;
        }
    }
    fclose(file);
    return found;
}

static bool generate_cached_mac(unsigned char out[6]) {
    int fd = open("/dev/urandom", O_RDONLY | O_CLOEXEC);
    if (fd < 0) return false;
    ssize_t got = read(fd, out, 6);
    close(fd);
    if (got != 6) return false;
    /* Locally administered, unicast address. */
    out[0] = (unsigned char)((out[0] & 0xfe) | 0x02);
    if (!is_valid_unicast_mac(out)) return false;

    int out_fd = open(MAC_CACHE_PATH,
                      O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC,
                      S_IRUSR | S_IWUSR);
    if (out_fd >= 0) {
        char buf[64];
        int len = snprintf(buf, sizeof(buf),
                           "Intf0MacAddress=%02X%02X%02X%02X%02X%02X\n",
                           out[0], out[1], out[2], out[3], out[4], out[5]);
        if (len > 0 && write(out_fd, buf, (size_t)len) != len)
            __android_log_print(ANDROID_LOG_WARN, TAG,
                                "short write caching MAC at %s", MAC_CACHE_PATH);
        close(out_fd);
    } else {
        __android_log_print(ANDROID_LOG_WARN, TAG,
                            "cannot cache generated MAC at %s: %s",
                            MAC_CACHE_PATH, strerror(errno));
    }
    return true;
}

static int apply_wlan_mac(const unsigned char mac[6]) {
    int sock = socket(AF_INET, SOCK_DGRAM | SOCK_CLOEXEC, 0);
    if (sock < 0) return -1;
    struct ifreq ifr;
    memset(&ifr, 0, sizeof(ifr));
    strncpy(ifr.ifr_name, "wlan0", IFNAMSIZ - 1);
    ifr.ifr_hwaddr.sa_family = ARPHRD_ETHER;
    memcpy(ifr.ifr_hwaddr.sa_data, mac, 6);
    int ret = ioctl(sock, SIOCSIFHWADDR, &ifr);
    int saved = errno;
    close(sock);
    errno = saved;
    return ret;
}

static int ensure_wlan_mac(void) {
    if (valid_interface() == 0) return 0;
    if (errno != EADDRNOTAVAIL) return -1;

    unsigned char mac[6];
    const char *source = NULL;
    for (size_t i = 0; i < sizeof(kMacSources) / sizeof(kMacSources[0]); ++i) {
        if (read_mac_from_file(kMacSources[i], mac)) {
            source = kMacSources[i];
            break;
        }
    }
    if (!source) {
        if (!generate_cached_mac(mac)) {
            errno = EADDRNOTAVAIL;
            return -1;
        }
        source = "locally-administered fallback";
    }
    if (apply_wlan_mac(mac)) {
        __android_log_print(ANDROID_LOG_ERROR, TAG,
                            "failed to set wlan0 MAC from %s: %s",
                            source, strerror(errno));
        return -1;
    }
    __android_log_print(ANDROID_LOG_INFO, TAG,
                        "provisioned wlan0 MAC from %s", source);
    return valid_interface();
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
    if (ensure_wlan_mac()) {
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
