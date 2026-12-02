// SPDX-License-Identifier: Apache-2.0
#include <dlfcn.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
typedef uintptr_t U;
extern U a5_probe_call(void*, const U*, U*);
static U call(const char* name, void* fn, U a, U b, U c, U d, U e, U f) {
 U args[6]={a,b,c,d,e,f}, capture[2]={0};
 if (!fn) { printf("%s missing: %s\n",name,dlerror()); return 0; }
 U ret=a5_probe_call(fn,args,capture);
 printf("%s return=%#" PRIxPTR " x18_before=%#" PRIxPTR " x18_after=%#" PRIxPTR " preserved=%d\n",name,ret,capture[0],capture[1],capture[0]==capture[1]);fflush(stdout);return ret;
}
#define C(n,a,b,c,d,e,f) call(n,dlsym((void*)lib,n),(U)(a),(U)(b),(U)(c),(U)(d),(U)(e),(U)(f))
int main(void) {
 U lib=call("dlopen-EGL",(void*)dlopen,(U)"libEGL.so",RTLD_NOW,0,0,0,0);if(!lib)return 1;
 U display=C("eglGetDisplay",0,0,0,0,0,0);int major=0,minor=0;
 if(!C("eglInitialize",display,&major,&minor,0,0,0))return 2;
 printf("EGL version %d.%d\n",major,minor);
 C("eglBindAPI",0x30a0,0,0,0,0,0);
 int attrs[]={0x3024,8,0x3023,8,0x3022,8,0x3033,1,0x3040,4,0x3038},count=0;U config=0;
 if(!C("eglChooseConfig",display,attrs,&config,1,&count,0)||!count)return 3;
 int ctxattrs[]={0x3098,2,0x3038};U ctx=C("eglCreateContext",display,config,0,ctxattrs,0,0);if(!ctx)return 4;
 int pbattrs[]={0x3057,16,0x3056,16,0x3038};U surf=C("eglCreatePbufferSurface",display,config,pbattrs,0,0,0);if(!surf)return 5;
 if(!C("eglMakeCurrent",display,surf,surf,ctx,0,0))return 6;
 U proc=C("eglGetProcAddress","glGetString",0,0,0,0,0);
 U renderer=call("glGetString",(void*)proc,0x1f01,0,0,0,0,0);if(renderer)printf("Renderer: %s\n",(char*)renderer);
 C("eglMakeCurrent",display,0,0,0,0,0);C("eglDestroySurface",display,surf,0,0,0,0);C("eglDestroyContext",display,ctx,0,0,0,0);C("eglTerminate",display,0,0,0,0,0);return 0;
}
