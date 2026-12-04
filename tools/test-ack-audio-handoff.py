#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Host control-flow checks; build-ack-audio.py checks the actual target ABI."""
from pathlib import Path
import subprocess
import sys
import tempfile
soundtrigger = '--soundtrigger' in sys.argv
source = Path(__file__).resolve().parents[1]/('src/ackaudio/soundtrigger_handoff.c' if soundtrigger else 'src/ackaudio/primary_handoff.c')
with tempfile.TemporaryDirectory(prefix='pbam00-audio-test-') as temporary:
    work = Path(temporary)
    (work/'hardware').mkdir()
    (work/'log').mkdir()
    (work/'hardware/hardware.h').write_text('''
#include <stdint.h>
#define HARDWARE_MODULE_TAG 0xfacade
#define HARDWARE_MODULE_API_VERSION(a,b) (((a)<<8)|(b))
#define HARDWARE_HAL_API_VERSION 0
#define HAL_MODULE_INFO_SYM HMI
#define HAL_MODULE_INFO_SYM_AS_STR "HMI"
typedef struct hw_device_t { int unused; } hw_device_t;
struct hw_module_t;
typedef struct hw_module_methods_t { int (*open)(const struct hw_module_t *,const char *,hw_device_t **); } hw_module_methods_t;
typedef struct hw_module_t { uint32_t tag; unsigned short module_api_version,hal_api_version; const char *id,*name,*author; hw_module_methods_t *methods; } hw_module_t;
''')
    (work/'log/log.h').write_text('#define ALOGE(...) ((void)0)\n#define ALOGI(...) ((void)0)\n')
    (work/'test.c').write_text(r'''
#include <assert.h>
#include <errno.h>
#include <sys/stat.h>
#define stat(...) mock_stat(__VA_ARGS__)
#define dlopen mock_dlopen
#define dlsym mock_dlsym
#define dlclose mock_dlclose
#define dlerror mock_dlerror
int mock_stat(const char *, struct stat *);
#include "SOURCE"
static int mode, loads, forwards, closes, valid=1;
static hw_device_t hardware_device;
static int genuine_open(const hw_module_t *m,const char *id,hw_device_t **d) {
    assert(m->id && !strcmp(m->id,"audio") && !strcmp(id,"audio_hw_if"));
    ++forwards; *d=&hardware_device; return 123;
}
static hw_module_methods_t genuine_methods={.open=genuine_open};
static hw_module_t genuine={.id="audio",.methods=&genuine_methods};
int mock_stat(const char *p,struct stat *s) {
    assert(strstr(p,"/dev/snd/controlC")==p);
    if(mode==0){errno=ENOENT;return -1;}
    if(mode==1){errno=EACCES;return -1;}
    s->st_mode= mode==2 ? S_IFREG : S_IFCHR; return 0;
}
void *mock_dlopen(const char *p,int flags) { (void)flags;assert(strstr(p,"audio.primary.msm8953.so"));++loads;return mode==4?NULL:(void*)1; }
void *mock_dlsym(void *h,const char *name){assert(h && !strcmp(name,"HMI"));return valid?&genuine:NULL;}
int mock_dlclose(void *h){assert(h);++closes;return 0;}
char *mock_dlerror(void){return "test failure";}
int main(void){
    hw_device_t *d=(void*)1;
    assert(handoff_open(&HMI,"bad",&d)==-EINVAL && !d);
    assert(handoff_open(&HMI,"audio_hw_if",NULL)==-EINVAL);
    assert(handoff_open(&HMI,"audio_hw_if",&d)==-ENODEV && !d && !loads);
    mode=1; assert(handoff_open(&HMI,"audio_hw_if",&d)==-EACCES && !loads);
    mode=2; assert(handoff_open(&HMI,"audio_hw_if",&d)==-ENODEV && !loads);
    mode=4; assert(handoff_open(&HMI,"audio_hw_if",&d)==-ELIBACC && !d && loads==1);
    mode=3;valid=0;assert(handoff_open(&HMI,"audio_hw_if",&d)==-EINVAL && closes==1);
    valid=1;assert(handoff_open(&HMI,"audio_hw_if",&d)==123 && d==&hardware_device && forwards==1);
    int prior_loads=loads;
    assert(handoff_open(&HMI,"audio_hw_if",&d)==123 && loads==prior_loads && forwards==2);
    mode=0; assert(handoff_open(&HMI,"audio_hw_if",&d)==-ENODEV && !d && forwards==2);
}
'''.replace('SOURCE',str(source)).replace('audio_hw_if', 'sound_trigger_hw_if' if soundtrigger else 'audio_hw_if').replace('audio.primary.msm8953.so', 'sound_trigger.primary.msm8953.so' if soundtrigger else 'audio.primary.msm8953.so').replace('\"audio\"', '\"sound_trigger\"' if soundtrigger else '\"audio\"'))
    subprocess.run(['cc','-Wall','-Wextra','-Werror','-I'+str(work),str(work/'test.c'),'-pthread','-o',str(work/'test')],check=True)
    subprocess.run([work/'test'],check=True)
print('ALSA absence, permissions, non-device, loader errors, genuine forwarding and retry checks passed')
