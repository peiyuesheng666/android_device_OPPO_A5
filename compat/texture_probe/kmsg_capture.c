// SPDX-License-Identifier: Apache-2.0
// Bounded A5 diagnostic. Read kmsg; persist before tests without rebooting.
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

static volatile sig_atomic_t stop;
static void halt(int sig) { (void)sig; stop=1; }
static int64_t now_ms(void) {
    struct timespec t;
    if (clock_gettime(CLOCK_BOOTTIME,&t)) return -1;
    return (int64_t)t.tv_sec*1000+t.tv_nsec/1000000;
}
static int write_all(int fd,const void *buf,size_t count) {
    const char *p=buf;
    while (count) {
        ssize_t n=write(fd,p,count);
        if (n<0 && errno==EINTR) continue;
        if (n<=0) return -1;
        p+=n; count-=(size_t)n;
    }
    return 0;
}
static int checkpoint(int dir,int log,uint64_t bytes,uint64_t records,
                      uint64_t last,uint64_t gaps,int finished) {
    char text[320];
    int n=snprintf(text,sizeof(text),
        "boot_ms=%lld bytes=%llu records=%llu last_sequence=%llu reader_overruns=%llu finished=%d\n",
        (long long)now_ms(),(unsigned long long)bytes,(unsigned long long)records,
        (unsigned long long)last,(unsigned long long)gaps,finished);
    if (n<=0 || n>=(int)sizeof(text) || fdatasync(log)) return -1;
    int fd=openat(dir,"status.next",O_WRONLY|O_CREAT|O_TRUNC|O_NOFOLLOW|O_CLOEXEC,0600);
    if (fd<0) return -1;
    int rc=write_all(fd,text,(size_t)n);
    if (!rc) rc=fsync(fd);
    if (close(fd) && !rc) rc=-1;
    if (!rc) rc=renameat(dir,"status.next",dir,"status");
    if (!rc) rc=fsync(dir);
    return rc;
}
int main(int argc,char **argv) {
    if (argc!=3) return 64;
    char *end; long seconds=strtol(argv[2],&end,10);
    if (*end || seconds<5 || seconds>900 || getuid()!=0 ||
        strncmp(argv[1],"/data/local/tmp/a5-kmsg-",24)!=0) return 64;
    int dir=open(argv[1],O_RDONLY|O_DIRECTORY|O_NOFOLLOW|O_CLOEXEC);
    if (dir<0) { perror("directory"); return 65; }
    int log=openat(dir,"kernel.raw",O_WRONLY|O_CREAT|O_EXCL|O_NOFOLLOW|O_CLOEXEC,0600);
    if (log<0) { perror("output"); close(dir); return 65; }
    int input=open("/dev/kmsg",O_RDONLY|O_NONBLOCK|O_CLOEXEC);
    if (input<0) { perror("kmsg"); close(log);close(dir); return 65; }
    struct sigaction sa={.sa_handler=halt};
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGTERM,&sa,0) || sigaction(SIGINT,&sa,0) ||
        sigaction(SIGHUP,&sa,0)) return 65;
    int64_t started=now_ms(), synced=started;
    if (started<0) return 65;
    uint64_t bytes=0,records=0,last=0,gaps=0;
    int ready=0,rc=0;
    char buffer[16385];
    while (!stop && now_ms()-started<seconds*1000) {
        ssize_t n=read(input,buffer,sizeof(buffer)-1);
        if (n>0) {
            buffer[n]=0;
            if (bytes+(uint64_t)n>32*1024*1024) { rc=66; break; }
            if (write_all(log,buffer,(size_t)n)) { rc=67; break; }
            unsigned long long seq;
            if (sscanf(buffer,"%*u,%llu,",&seq)==1) last=(uint64_t)seq;
            bytes+=(uint64_t)n; records++;
        } else if (n<0 && errno==EPIPE) { gaps++; }
        else if (n<0 && errno!=EAGAIN && errno!=EINTR) { perror("read");rc=68;break; }
        if (!ready && (n==0 || (n<0 && errno==EAGAIN))) {
            if (!records || checkpoint(dir,log,bytes,records,last,gaps,0)) { rc=69;break; }
            printf("A5_KMSG_READY pid=%d bytes=%llu records=%llu last=%llu\n",getpid(),
                (unsigned long long)bytes,(unsigned long long)records,(unsigned long long)last);
            fflush(stdout); ready=1; synced=now_ms();
        }
        if (now_ms()-synced>=1000) {
            if (checkpoint(dir,log,bytes,records,last,gaps,0)) { rc=69;break; }
            synced=now_ms();
        }
        if (n<=0) {
            struct pollfd p={.fd=input,.events=POLLIN};
            if (poll(&p,1,100)<0 && errno!=EINTR) { rc=68;break; }
        }
    }
    if (checkpoint(dir,log,bytes,records,last,gaps,rc? -rc:1) && !rc) rc=69;
    printf("A5_KMSG_EXIT status=%d bytes=%llu records=%llu overruns=%llu\n",rc,
        (unsigned long long)bytes,(unsigned long long)records,(unsigned long long)gaps);
    close(input);close(log);close(dir);
    return rc;
}
