// SPDX-License-Identifier: Apache-2.0
#include <dlfcn.h>
#include <stdio.h>
#include <unistd.h>
#include <hardware/power.h>
static void show(const char*tag) {const char*p="/sys/devices/system/cpu/cpufreq/policy0/scaling_min_freq";char b[128]={0};FILE*f=fopen(p,"r");if(f){fgets(b,sizeof(b),f);fclose(f);}printf("%s min=%s",tag,b);fflush(stdout);}
int main(void){void*ph=dlopen("/vendor/lib64/hw/power.qcom.so",RTLD_NOW);if(!ph){puts(dlerror());return 3;}power_module_t*m=dlsym(ph,"HMI");if(!m||!m->init||!m->powerHint)return 4;m->init(m);show("legacy-before");int ms=1200;m->powerHint(m,POWER_HINT_INTERACTION,&ms);usleep(300000);show("legacy-during");void*h=dlopen("/vendor/lib64/libqti-perfd-client.so",RTLD_NOW);if(!h){puts(dlerror());return 1;}int(*acq)(int,int,int*,int)=dlsym(h,"perf_lock_acq");int(*rel)(int)=dlsym(h,"perf_lock_rel");int(*hint)(int,const char*,int,int)=dlsym(h,"perf_hint");if(!acq||!rel||!hint)return 2;show("before");int args[]={0x40800000,1401,0x40800100,1401};int id=acq(0,1200,args,4);printf("acquire=%d\n",id);usleep(300000);show("during");if(id>0)printf("release=%d\n",rel(id));usleep(300000);show("released");id=hint(0x1080,0,1200,1);printf("hint=%d\n",id);usleep(300000);show("hint-during");if(id>0)rel(id);dlclose(h);return 0;}
