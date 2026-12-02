/* Read-only A5 ALSA control diagnostics. No mixer writes or PCM reads. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <sound/asound.h>

int main(void)
{
    int fd = open("/dev/snd/controlC0", O_RDONLY | O_CLOEXEC);
    struct snd_ctl_elem_list list = {0};
    if (fd < 0) { perror("controlC0"); return 1; }
    if (ioctl(fd, SNDRV_CTL_IOCTL_ELEM_LIST, &list)) { perror("list"); return 1; }
    list.space = list.count;
    list.pids = calloc(list.count, sizeof(*list.pids));
    if (!list.pids || ioctl(fd, SNDRV_CTL_IOCTL_ELEM_LIST, &list)) {
        perror("list ids"); return 1;
    }
    unsigned int failures = 0;
    for (unsigned int n = 0; n < list.used; n++) {
        struct snd_ctl_elem_info info = { .id = list.pids[n] };
        struct snd_ctl_elem_value value = { .id = list.pids[n] };
        if (ioctl(fd, SNDRV_CTL_IOCTL_ELEM_INFO, &info)) { failures++; continue; }
        printf("%u %s type=%u count=%u", info.id.numid, info.id.name, info.type, info.count);
        if (!(info.access & SNDRV_CTL_ELEM_ACCESS_READ)) { puts(" unreadable"); continue; }
        if (ioctl(fd, SNDRV_CTL_IOCTL_ELEM_READ, &value)) {
            printf(" read_error=%s\n", strerror(errno)); failures++; continue;
        }
        unsigned int count = info.count < 32 ? info.count : 32;
        for (unsigned int j = 0; j < count; j++) {
            if (info.type == SNDRV_CTL_ELEM_TYPE_BOOLEAN || info.type == SNDRV_CTL_ELEM_TYPE_INTEGER)
                printf(" %ld", value.value.integer.value[j]);
            else if (info.type == SNDRV_CTL_ELEM_TYPE_ENUMERATED) {
                info.value.enumerated.item = value.value.enumerated.item[j];
                if (!ioctl(fd, SNDRV_CTL_IOCTL_ELEM_INFO, &info))
                    printf(" %u:%s", value.value.enumerated.item[j], info.value.enumerated.name);
                else printf(" %u", value.value.enumerated.item[j]);
            }
        }
        puts("");
    }
    fprintf(stderr, "controls=%u read_failures=%u\n", list.used, failures);
    free(list.pids); close(fd); return failures ? 2 : 0;
}
