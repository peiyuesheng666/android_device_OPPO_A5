#include <dlfcn.h>
#include <stdio.h>
#include <unistd.h>
static void show(void){char b[100]={0};FILE*f=fopen("/sys/devices/system/cpu/cpufreq/policy0/scaling_min_freq","r");if(f){fgets(b,sizeof(b),f);fclose(f);}printf("min=%s",b);fflush(stdout);}
int main(void){void*h=dlopen("/vendor/lib64/libqti-perfd-client.so",RTLD_NOW);if(!h){puts(dlerror());return 1;}int(*acq)(int,int,int*,int)=dlsym(h,"perf_lock_acq");int(*rel)(int)=dlsym(h,"perf_lock_rel");if(!acq||!rel)return 2;printf("release-known-trial-5=%d\n",rel(5));sleep(1);show();int r[]={0x40800100,1401};int id=acq(0,500,r,2);printf("acquire=%d\n",id);for(int i=0;i<8;i++){usleep(500000);show();}if(id>0)printf("release=%d\n",rel(id));sleep(1);show();return 0;}
