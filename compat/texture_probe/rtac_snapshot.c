/* A5 read-only RTAC diagnostics. ABI from the authoritative A5 audio headers.
 * Default: ADM table only. --get-v5: GET gain/mute for the live speaker path.
 * Requires runtime evidence that instance IDs are unsupported (resume108).
 * No SET ioctl is defined or sent. Pair GET results with APR callback traces:
 * the ADM kernel wrapper can return stale shared data after an APR failure.
 */
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>

#define AUDIO_GET_RTAC_ADM_INFO _IOR('a', 207, void *)
#define AUDIO_GET_RTAC_ADM_CAL _IOWR('a', 209, void *)
#define AUDIO_GET_RTAC_ASM_CAL _IOWR('a', 211, void *)
struct rtac_popp_data { uint32_t popp, popp_topology, app_type; };
struct rtac_adm_data {
    uint32_t topology_id, afe_topology, afe_port, copp, num_of_popp;
    uint32_t app_type, acdb_dev_id;
    struct rtac_popp_data popp[8];
};
struct rtac_adm { uint32_t num_of_dev; struct rtac_adm_data device[6]; };
_Static_assert(sizeof(void *) == 8, "64-bit ioctl ABI required");
_Static_assert(sizeof(struct rtac_adm_data) == 124, "ADM device ABI");
_Static_assert(sizeof(struct rtac_adm) == 748, "ADM table ABI");

static void get_param(int fd, int asm_query, uint32_t endpoint,
                      uint32_t param, int comma)
{
    uint32_t buf[1024];
    memset(buf, 0xa5, sizeof(buf));
    buf[0] = sizeof(buf);
    buf[1] = 24; /* mem_mapping_hdr(12) + param_hdr_v1(12) */
    buf[2] = endpoint;
    buf[3] = buf[4] = buf[5] = 0; /* kernel fills out-of-band mapping */
    buf[6] = 0x00010bfe; /* ASM/AUDPROC_MODULE_ID_VOL_CTRL */
    buf[7] = param;
    /* GET capacity includes header + value, unlike a SET value length.
     * Match adm_get_source_tracking(): max header union(16) + value(4).
     * The returned parameter header must still report the actual 4 bytes.
     */
    buf[8] = 20; /* u16 max size; u16 reserved=0 */
    struct timespec before, after;
    clock_gettime(CLOCK_BOOTTIME, &before);
    errno = 0;
    int rc = ioctl(fd, asm_query ? AUDIO_GET_RTAC_ASM_CAL : AUDIO_GET_RTAC_ADM_CAL, buf);
    int saved_errno = errno;
    clock_gettime(CLOCK_BOOTTIME, &after);
    int header_valid = rc == 16 && buf[0] == 0x00010bfe
        && buf[1] == param && buf[2] == 4;
    printf("%s{\"service\":\"%s\",\"endpoint\":%u,\"param\":%u,"
           "\"start\":%lld.%09ld,\"end\":%lld.%09ld,\"rc\":%d,"
           "\"errno\":%d,\"response_words\":[%u,%u,%u,%u],"
           "\"header_valid\":%s,\"requires_apr_confirmation\":true}",
           comma ? "," : "", asm_query ? "ASM" : "ADM", endpoint, param,
           (long long)before.tv_sec, before.tv_nsec,
           (long long)after.tv_sec, after.tv_nsec, rc, saved_errno,
           buf[0], buf[1], buf[2], buf[3], header_valid ? "true" : "false");
}

int main(int argc, char **argv)
{
    int get = argc == 2 && !strcmp(argv[1], "--get-v5");
    if (argc != 1 && !get) return 3;
    int fd = open("/dev/msm_rtac", O_RDONLY | O_CLOEXEC);
    if (fd < 0) { perror("msm_rtac"); return 1; }
    struct rtac_adm info;
    memset(&info, 0, sizeof(info));
    errno = 0;
    int rc = ioctl(fd, AUDIO_GET_RTAC_ADM_INFO, &info);
    int saved_errno = errno;
    struct timespec now;
    clock_gettime(CLOCK_BOOTTIME, &now);
    printf("{\"boottime\":%lld.%09ld,\"ioctl\":%lu,\"rc\":%d,\"errno\":%d,"
           "\"size\":%zu,\"num_of_dev\":%u,\"devices\":[",
           (long long)now.tv_sec, now.tv_nsec,
           (unsigned long)AUDIO_GET_RTAC_ADM_INFO, rc, saved_errno,
           sizeof(info), info.num_of_dev);
    int valid = rc == sizeof(info) && info.num_of_dev <= 6;
    if (valid) for (uint32_t i = 0; i < info.num_of_dev; i++) {
        const struct rtac_adm_data *d = &info.device[i];
        if (i) putchar(',');
        printf("{\"topology_id\":%u,\"afe_topology\":%u,\"afe_port\":%u,"
               "\"copp\":%u,\"app_type\":%u,\"acdb_dev_id\":%u,"
               "\"num_of_popp\":%u,\"popp\":[",
               d->topology_id, d->afe_topology, d->afe_port, d->copp,
               d->app_type, d->acdb_dev_id, d->num_of_popp);
        if (d->num_of_popp > 8) valid = 0;
        for (uint32_t j = 0; j < d->num_of_popp && j < 8; j++) {
            const struct rtac_popp_data *p = &d->popp[j];
            printf("%s{\"popp\":%u,\"popp_topology\":%u,\"app_type\":%u}",
                   j ? "," : "", p->popp, p->popp_topology, p->app_type);
        }
        printf("]}");
    }
    printf("],\"valid\":%s,\"queries\":[", valid ? "true" : "false");
    if (valid && get) {
        int comma = 0;
        for (uint32_t i = 0; i < info.num_of_dev; i++) {
            const struct rtac_adm_data *d = &info.device[i];
            if (d->afe_port != 0x1000 || d->num_of_popp > 8) continue;
            get_param(fd, 0, d->copp, 0x00010bff, comma++);
            get_param(fd, 0, d->copp, 0x00010c01, comma++);
            for (uint32_t j = 0; j < d->num_of_popp; j++) {
                get_param(fd, 1, d->popp[j].popp, 0x00010bff, comma++);
                get_param(fd, 1, d->popp[j].popp, 0x00010c01, comma++);
            }
        }
    }
    printf("]}\n");
    close(fd);
    return valid ? 0 : 2;
}
