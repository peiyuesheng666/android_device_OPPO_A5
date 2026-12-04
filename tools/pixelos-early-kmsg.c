// SPDX-License-Identifier: GPL-2.0-only
// Diagnostic ramdisk entry for the PBAM00 PixelOS probe. The Android init
// executable remains PID 1. Scope the temporary cache mount to the log child.
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/klog.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <unistd.h>

static char ring[512 * 1024];
static int text(const char *path, char *buf, size_t size)
{
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return -1;
    ssize_t n = read(fd, buf, size - 1);
    close(fd);
    if (n < 0) return -1;
    buf[n] = 0;
    return 0;
}
static void write_snapshot(int dir, unsigned int seq)
{
    int n = klogctl(3, ring, sizeof(ring));
    if (n <= 0) return;
    char name[32];
    snprintf(name, sizeof(name), "kmsg-%02u.txt", seq);
    int fd = openat(dir, name, O_WRONLY | O_NOFOLLOW | O_CREAT | O_EXCL, 0600);
    if (fd < 0) return;
    for (int pos = 0; pos < n;) {
        ssize_t done = write(fd, ring + pos, n - pos);
        if (done <= 0) break;
        pos += done;
    }
    fsync(fd);
    close(fd);
    fsync(dir);
}
static void capture(void)
{
    if (unshare(CLONE_NEWNS) || mount(NULL, "/", NULL, MS_REC | MS_PRIVATE, NULL) ||
        mount("tmpfs", "/mnt", "tmpfs", MS_NOSUID, "size=1m,mode=0700") || chdir("/mnt")) return;
    if (mkdir("p",0700) || mkdir("s",0700) || mkdir("cache",0700) ||
        mount("proc", "p", "proc", MS_NOSUID|MS_NODEV|MS_NOEXEC, NULL) || mount("sysfs", "s", "sysfs", MS_NOSUID|MS_NODEV|MS_NOEXEC, NULL)) return;
    char buf[4096], id[64], dirname[96];
    if (text("p/cmdline",buf,sizeof(buf)) || !strstr(buf,"androidboot.serialno=b658f72c") ||
        !strstr(buf,"rdinit=/a5diag") || !strstr(buf,"a5bootguard=")) return;
    if (text("p/sys/kernel/random/boot_id",id,sizeof(id))) return;
    id[strcspn(id,"\n")] = 0;
    if (strlen(id)!=36 || strspn(id,"0123456789abcdef-")!=36) return;
    for (int i=0; i<100 && access("s/class/block/mmcblk0p33/dev",R_OK); ++i) usleep(100000);
    if (text("s/class/block/mmcblk0p33/uevent",buf,sizeof(buf)) || !strstr(buf,"\nPARTNAME=cache\n") ||
        text("s/class/block/mmcblk0p33/start",buf,sizeof(buf)) || strcmp(buf,"1021952\n") ||
        text("s/class/block/mmcblk0p33/size",buf,sizeof(buf)) || strcmp(buf,"524288\n")) return;
    unsigned int ma, mi;
    if (text("s/class/block/mmcblk0p33/dev",buf,sizeof(buf)) || sscanf(buf,"%u:%u",&ma,&mi)!=2 ||
        mknod("cache-block",S_IFBLK|0600,makedev(ma,mi))) return;
    if (mount("cache-block","cache","ext4",MS_NOSUID|MS_NODEV|MS_NOEXEC|MS_NOATIME,NULL)) return;
    snprintf(dirname,sizeof(dirname),"cache/a5-pixelos-%s",id);
    if (mkdir(dirname,0700)) return;
    int dir=open(dirname,O_RDONLY|O_DIRECTORY|O_NOFOLLOW);
    if (dir<0) return;
    for (unsigned int i=0;i<36;++i) { write_snapshot(dir,i); sleep(i<10 ? 2 : 10); }
    close(dir);
    umount("cache");
}
int main(int argc, char **argv)
{
    if (getpid() != 1 || argc < 1) return 1;
    if (fork() == 0) { capture(); _exit(0); }
    argv[0] = "/init";
    execv(argv[0], argv);
    return 127;
}
