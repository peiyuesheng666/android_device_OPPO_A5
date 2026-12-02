#include <sys/mount.h>
#include <stdio.h>
int main(void) {
    const char *src="/dev/a5-power-v49";
    const char *dst="/vendor/bin/hw/android.hardware.power-service.pbam00";
    if (mount(src,dst,0,MS_BIND,0)) { perror("bind power"); return 1; }
    if (mount(0,dst,0,MS_REMOUNT|MS_BIND|MS_RDONLY,0)) {
        perror("remount power"); umount(dst); return 2;
    }
    return 0;
}
