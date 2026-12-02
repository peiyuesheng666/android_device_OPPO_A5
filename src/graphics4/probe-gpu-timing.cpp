// Bounded offscreen hardware GPU timing; no display or persistent settings changes.
#include <dlfcn.h>
#include <stdio.h>
#include <time.h>
static double now() { timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec*1000.0+t.tv_nsec/1e6; }
int main() {
  setbuf(stdout, nullptr);
  void *e=dlopen("libEGL.so",RTLD_NOW), *g=dlopen("libGLESv2.so",RTLD_NOW);
  if(!e||!g) { puts(dlerror()); return 1; }
#define E(name,ret,args) auto name=(ret(*)args)dlsym(e,#name)
#define G(name,ret,args) auto name=(ret(*)args)dlsym(g,#name)
  E(eglGetDisplay,void*,(void*)); E(eglInitialize,unsigned,(void*,int*,int*));
  E(eglChooseConfig,unsigned,(void*,const int*,void**,int,int*));
  E(eglCreateContext,void*,(void*,void*,void*,const int*));
  E(eglCreatePbufferSurface,void*,(void*,void*,const int*));
  E(eglMakeCurrent,unsigned,(void*,void*,void*,void*));
  E(eglDestroySurface,unsigned,(void*,void*)); E(eglDestroyContext,unsigned,(void*,void*));
  E(eglTerminate,unsigned,(void*)); E(eglGetError,int,());
  G(glClearColor,void,(float,float,float,float)); G(glClear,void,(unsigned));
  G(glFinish,void,()); G(glGetError,unsigned,()); G(glGetString,const char*,(unsigned));
  void *d=eglGetDisplay(nullptr); int major=0,minor=0;
  if(!eglInitialize(d,&major,&minor)) return 2;
  const int ca[]={0x3024,8,0x3023,8,0x3022,8,0x3033,1,0x3040,4,0x3038};
  void *config=nullptr; int count=0;
  if(!eglChooseConfig(d,ca,&config,1,&count)||!count)return 3;
  const int ctx[]={0x3098,2,0x3038}; void *c=eglCreateContext(d,config,nullptr,ctx);
  if(!c)return 4;
  int failures=0;
  for(int mode=0;mode<2;mode++) {
    int w=mode?720:32,h=mode?1520:32; const int sa[]={0x3057,w,0x3056,h,0x3038};
    void *s=eglCreatePbufferSurface(d,config,sa);
    if(!s||!eglMakeCurrent(d,s,s,c))return 5;
    printf("MODE %dx%d renderer=%s version=%s\n",w,h,glGetString(0x1f01),glGetString(0x1f02));
    for(int i=0;i<16;i++) {
      double a=now(); glClearColor((i&1)?0.25f:0.75f,0.5f,0.25f,1.f);glClear(0x4000);
      double b=now();glFinish();double end=now();unsigned err=glGetError();
      printf("frame=%d submit_ms=%.3f finish_ms=%.3f total_ms=%.3f error=%x\n",i,b-a,end-b,end-a,err);
      failures+=err!=0;
    }
    eglMakeCurrent(d,nullptr,nullptr,nullptr);eglDestroySurface(d,s);
  }
  eglDestroyContext(d,c);eglTerminate(d);printf("failures=%d\n",failures);return failures?6:0;
}
