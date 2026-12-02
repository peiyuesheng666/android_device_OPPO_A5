// SPDX-License-Identifier: Apache-2.0
// Bounded native CPU sampling. Reads perf kernel ring only; no app files.
#include <errno.h>
#include <linux/perf_event.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>
#include <string.h>
static double now(void) {struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
int main(int argc,char**argv) {
 if(argc!=2) return 2;
 struct perf_event_attr a={0};a.type=PERF_TYPE_SOFTWARE;a.size=sizeof(a);a.config=PERF_COUNT_SW_CPU_CLOCK;a.freq=1;a.sample_freq=400;a.sample_type=PERF_SAMPLE_IP;a.disabled=1;a.exclude_kernel=1;a.exclude_hv=1;a.wakeup_events=1;
 int fd=syscall(__NR_perf_event_open,&a,atoi(argv[1]),-1,-1,0);if(fd<0){perror("perf_event_open");return 3;}
 size_t page=sysconf(_SC_PAGESIZE),len=page*9;
 struct perf_event_mmap_page*m=mmap(NULL,len,PROT_READ|PROT_WRITE,MAP_SHARED,fd,0);if(m==MAP_FAILED){perror("mmap");return 4;}
 unsigned char *ring=(unsigned char*)m+page;size_t size=page*8;uint64_t tail=0,lost=0;int bad=0;
 ioctl(fd,PERF_EVENT_IOC_RESET,0);if(ioctl(fd,PERF_EVENT_IOC_ENABLE,0)){perror("enable");return 5;}
 double end=now()+12;
 do {
 uint64_t head=__atomic_load_n(&m->data_head,__ATOMIC_ACQUIRE);
 while(tail<head){
 struct perf_event_header h;size_t pos=tail&(size-1);
 for(size_t i=0;i<sizeof(h);i++)((unsigned char*)&h)[i]=ring[(pos+i)&(size-1)];
 if(h.size<sizeof(h)||h.size>size||tail+h.size>head){bad=1;break;}
 if(h.type==PERF_RECORD_SAMPLE&&h.size>=16){uint64_t ip;for(size_t i=0;i<8;i++)((unsigned char*)&ip)[i]=ring[(pos+8+i)&(size-1)];printf("%llx\n",(unsigned long long)ip);}
 if(h.type==PERF_RECORD_LOST)lost++;
 tail+=h.size;
 }
 __atomic_store_n(&m->data_tail,tail,__ATOMIC_RELEASE);if(bad)break;
 usleep(10000);
 }while(now()<end);
 ioctl(fd,PERF_EVENT_IOC_DISABLE,0);munmap(m,len);close(fd);fprintf(stderr,"lost_records=%llu bad_record=%d\n",(unsigned long long)lost,bad);return bad?6:0;
}
