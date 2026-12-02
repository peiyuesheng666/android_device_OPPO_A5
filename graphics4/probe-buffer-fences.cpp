// A5-specific diagnostic: real mapper allocation, full-size pixels and native-fence handoff.
// No visible surface, renderer replacement, production properties or persistent writes.
#include <dlfcn.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

struct Desc { uint32_t w,h,layers,format; uint64_t usage; uint32_t stride,rfu0; uint64_t rfu1; };
struct Handle { int version,fds,ints; int data[27]; };
using Buffer=void;
static int failures=0,checks=0;
static bool pixel(const unsigned char *p,int red,int green,int blue,const char *stage,int frame) {
  ++checks;
  if(p[0]==red && p[1]==green && p[2]==blue && p[3]==255) return true;
  printf("PIXEL_FAIL stage=%s frame=%d actual=%u,%u,%u,%u expected=%d,%d,%d,255\n",stage,frame,p[0],p[1],p[2],p[3],red,green,blue);
  ++failures;return false;
}
int main() {
  setbuf(stdout,nullptr);
  void *n=dlopen("libnativewindow.so",RTLD_NOW),*e=dlopen("libEGL.so",RTLD_NOW),*g=dlopen("libGLESv2.so",RTLD_NOW);
  if(!n||!e||!g){puts(dlerror());return 1;}
#define N(name,ret,args) auto name=(ret(*)args)dlsym(n,#name); if(!name)return 2
#define E(name,ret,args) auto name=(ret(*)args)dlsym(e,#name); if(!name)return 2
#define G(name,ret,args) auto name=(ret(*)args)dlsym(g,#name); if(!name)return 2
  N(AHardwareBuffer_allocate,int,(const Desc*,Buffer**));N(AHardwareBuffer_release,void,(Buffer*));
  N(AHardwareBuffer_describe,void,(Buffer*,Desc*));N(AHardwareBuffer_getNativeHandle,const Handle*,(Buffer*));
  N(AHardwareBuffer_lock,int,(Buffer*,uint64_t,int,const void*,void**));N(AHardwareBuffer_unlock,int,(Buffer*,int*));
  E(eglGetProcAddress,void*,(const char*));E(eglGetDisplay,void*,(void*));E(eglInitialize,unsigned,(void*,int*,int*));
  E(eglChooseConfig,unsigned,(void*,const int*,void**,int,int*));E(eglCreateContext,void*,(void*,void*,void*,const int*));
  E(eglCreatePbufferSurface,void*,(void*,void*,const int*));E(eglMakeCurrent,unsigned,(void*,void*,void*,void*));
  E(eglGetError,int,());E(eglDestroySurface,unsigned,(void*,void*));E(eglDestroyContext,unsigned,(void*,void*));E(eglTerminate,unsigned,(void*));
#define P(name,ret,args) auto name=(ret(*)args)eglGetProcAddress(#name); if(!name)return 2
  P(eglGetNativeClientBufferANDROID,void*,(Buffer*));P(eglCreateImageKHR,void*,(void*,void*,unsigned,void*,const int*));
  P(eglDestroyImageKHR,unsigned,(void*,void*));P(eglCreateSyncKHR,void*,(void*,unsigned,const int*));
  P(eglDestroySyncKHR,unsigned,(void*,void*));P(eglDupNativeFenceFDANDROID,int,(void*,void*));
  P(eglWaitSyncKHR,int,(void*,void*,int));P(glEGLImageTargetTexture2DOES,void,(unsigned,void*));
  G(glGenTextures,void,(int,unsigned*));G(glBindTexture,void,(unsigned,unsigned));G(glDeleteTextures,void,(int,const unsigned*));
  G(glGenFramebuffers,void,(int,unsigned*));G(glBindFramebuffer,void,(unsigned,unsigned));
  G(glFramebufferTexture2D,void,(unsigned,unsigned,unsigned,unsigned,int));G(glCheckFramebufferStatus,unsigned,(unsigned));
  G(glDeleteFramebuffers,void,(int,const unsigned*));G(glClearColor,void,(float,float,float,float));G(glClear,void,(unsigned));
  G(glScissor,void,(int,int,int,int));G(glEnable,void,(unsigned));G(glDisable,void,(unsigned));
  G(glFlush,void,());G(glFinish,void,());G(glGetError,unsigned,());G(glReadPixels,void,(int,int,int,int,unsigned,unsigned,void*));
  G(glGetString,const char*,(unsigned));
  void *d=eglGetDisplay(nullptr);int major=0,minor=0;
  if(!eglInitialize(d,&major,&minor)){printf("init error=%x\n",eglGetError());return 3;}
  const int ca[]={0x3024,8,0x3023,8,0x3022,8,0x3033,1,0x3040,4,0x3038};
  void *config=nullptr;int count=0;if(!eglChooseConfig(d,ca,&config,1,&count)||!count)return 4;
  const int cx[]={0x3098,2,0x3038},sa[]={0x3057,16,0x3056,16,0x3038};
  void *contexts[2]={eglCreateContext(d,config,nullptr,cx),eglCreateContext(d,config,nullptr,cx)};
  void *surfaces[2]={eglCreatePbufferSurface(d,config,sa),eglCreatePbufferSurface(d,config,sa)};
  for(int i=0;i<2;i++)if(!contexts[i]||!surfaces[i])return 5;
  auto current=[&](int i){if(!eglMakeCurrent(d,surfaces[i],surfaces[i],contexts[i])){printf("current error=%x\n",eglGetError());return false;}return true;};
  current(0);printf("renderer=%s version=%s\n",glGetString(0x1f01),glGetString(0x1f02));
  // Include the exact UniRender and framebuffer usages observed in this C17.
  const uint64_t usages[]={0x300,0xb00,0x333,0x10000b00,0x1b00};
  for(uint64_t usage:usages) {
    Desc desc={720,1520,1,1,usage,0,0,0};Buffer *buffer=nullptr;
    int allocated=AHardwareBuffer_allocate(&desc,&buffer);
    printf("allocate usage=%llx ret=%d buffer=%p\n",(unsigned long long)usage,allocated,buffer);
    if(allocated||!buffer){++failures;continue;}
    AHardwareBuffer_describe(buffer,&desc);
    const Handle *h=AHardwareBuffer_getNativeHandle(buffer);
    printf("buffer stride=%u v/f/i=%d/%d/%d flags=%x\n",desc.stride,h->version,h->fds,h->ints,((const unsigned*)h)[6]);
    void *images[2]={};unsigned textures[2]={},fbs[2]={};
    const int ia[]={0x30d2,1,0x3038};
    bool imported=true;
    for(int i=0;i<2;i++){
      current(i);images[i]=eglCreateImageKHR(d,nullptr,0x3140,eglGetNativeClientBufferANDROID(buffer),ia);
      if(!images[i]){printf("image fail=%x\n",eglGetError());++failures;imported=false;break;}
      glGenTextures(1,&textures[i]);glBindTexture(0xde1,textures[i]);glEGLImageTargetTexture2DOES(0xde1,images[i]);
      glGenFramebuffers(1,&fbs[i]);glBindFramebuffer(0x8d40,fbs[i]);glFramebufferTexture2D(0x8d40,0x8ce0,0xde1,textures[i],0);
      unsigned status=glCheckFramebufferStatus(0x8d40);
      if(status!=0x8cd5){printf("FBO incomplete=%x\n",status);++failures;imported=false;break;}
    }
    if(imported)for(int frame=0;frame<12;frame++) {
      current(0);glBindFramebuffer(0x8d40,fbs[0]);glDisable(0x0bd0);glDisable(0x0c11);
      const bool alternate=frame&1;
      glClearColor(alternate?0.f:1.f,0.f,alternate?1.f:0.f,1.f);glClear(0x4000);
      glEnable(0x0c11);glScissor(0,0,360,760);glClearColor(0.f,1.f,0.f,1.f);glClear(0x4000);glDisable(0x0c11);
      const int no_attrs[]={0x3038};void *sync=eglCreateSyncKHR(d,0x3144,no_attrs);
      int fd=sync?eglDupNativeFenceFDANDROID(d,sync):-1;
      glFlush();if(sync)eglDestroySyncKHR(d,sync);
      if(fd<0){printf("native fence export failed frame=%d egl=%x\n",frame,eglGetError());++failures;break;}
      current(1);const int attrs[]={0x3145,fd,0x3038};void *wait=eglCreateSyncKHR(d,0x3144,attrs);
      if(!wait){close(fd);printf("native fence import failed egl=%x\n",eglGetError());++failures;break;}
      if(!eglWaitSyncKHR(d,wait,0)){printf("server wait failed egl=%x\n",eglGetError());++failures;}
      eglDestroySyncKHR(d,wait);glBindFramebuffer(0x8d40,fbs[1]);
      unsigned char a[4]={},b[4]={};glReadPixels(3,3,1,1,0x1908,0x1401,a);glReadPixels(716,1516,1,1,0x1908,0x1401,b);
      pixel(a,0,255,0,"other-context-green",frame);pixel(b,alternate?0:255,0,alternate?255:0,"other-context-alternating",frame);
      if(usage==0x333){
        void *data=nullptr;int ret=AHardwareBuffer_lock(buffer,3,-1,nullptr,&data);
        if(!ret&&data){
          pixel((unsigned char*)data+4*(3*desc.stride+3),0,255,0,"cpu-green",frame);
          pixel((unsigned char*)data+4*(1516*desc.stride+716),alternate?0:255,0,alternate?255:0,"cpu-alternating",frame);
          if(AHardwareBuffer_unlock(buffer,nullptr))++failures;
        }else {printf("CPU lock failed=%d\n",ret);++failures;}
      }
      unsigned error=glGetError();if(error){printf("GL error=%x\n",error);++failures;}
    }
    for(int i=0;i<2;i++){
      current(i);glFinish();glBindFramebuffer(0x8d40,0);
      if(fbs[i])glDeleteFramebuffers(1,&fbs[i]);if(textures[i])glDeleteTextures(1,&textures[i]);if(images[i])eglDestroyImageKHR(d,images[i]);
    }
    printf("after imports usage=%llx handle v/f/i=%d/%d/%d cumulative_checks=%d failures=%d\n",(unsigned long long)usage,h->version,h->fds,h->ints,checks,failures);
    AHardwareBuffer_release(buffer);
  }
  eglMakeCurrent(d,nullptr,nullptr,nullptr);
  for(int i=0;i<2;i++){eglDestroySurface(d,surfaces[i]);eglDestroyContext(d,contexts[i]);}eglTerminate(d);
  printf("FULLSIZE_FENCE_PIXEL_CHECKS=%d FAILURES=%d\n",checks,failures);
  return failures?10:0;
}
