// A5 diagnostic: sample actual mapper buffers through 2D/OES textures across EGL contexts.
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
  G(glTexParameteri,void,(unsigned,unsigned,int));G(glTexImage2D,void,(unsigned,int,int,int,int,int,unsigned,unsigned,const void*));
  G(glCreateShader,unsigned,(unsigned));G(glShaderSource,void,(unsigned,int,const char*const*,const int*));
  G(glCompileShader,void,(unsigned));G(glGetShaderiv,void,(unsigned,unsigned,int*));G(glGetShaderInfoLog,void,(unsigned,int,int*,char*));
  G(glCreateProgram,unsigned,());G(glAttachShader,void,(unsigned,unsigned));G(glBindAttribLocation,void,(unsigned,unsigned,const char*));
  G(glLinkProgram,void,(unsigned));G(glGetProgramiv,void,(unsigned,unsigned,int*));G(glUseProgram,void,(unsigned));
  G(glDeleteProgram,void,(unsigned));G(glDeleteShader,void,(unsigned));G(glViewport,void,(int,int,int,int));
  G(glVertexAttribPointer,void,(unsigned,int,unsigned,unsigned,int,const void*));G(glEnableVertexAttribArray,void,(unsigned));
  G(glDrawArrays,void,(unsigned,int,int));G(glActiveTexture,void,(unsigned));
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
  current(1);
  auto shader=[&](unsigned type,const char *text){
    unsigned s=glCreateShader(type);glShaderSource(s,1,&text,nullptr);glCompileShader(s);
    int ok=0;glGetShaderiv(s,0x8b81,&ok);if(!ok){char log[1024]={};glGetShaderInfoLog(s,1024,nullptr,log);printf("SHADER_FAIL %s\n",log);++failures;}
    return s;
  };
  const char *vs="attribute vec2 p; varying vec2 uv; void main(){uv=(p+1.0)*0.5;gl_Position=vec4(p,0.,1.);}";
  const char *fs2d="precision mediump float; varying vec2 uv; uniform sampler2D tex;void main(){gl_FragColor=texture2D(tex,uv);}";
  const char *fsoes="#extension GL_OES_EGL_image_external : require\nprecision mediump float; varying vec2 uv; uniform samplerExternalOES tex;void main(){gl_FragColor=texture2D(tex,uv);}";
  unsigned programs[2]={};
  for(int i=0;i<2;i++){
    unsigned v=shader(0x8b31,vs),f=shader(0x8b30,i?fsoes:fs2d);
    programs[i]=glCreateProgram();glAttachShader(programs[i],v);glAttachShader(programs[i],f);
    glBindAttribLocation(programs[i],0,"p");glLinkProgram(programs[i]);
    int ok=0;glGetProgramiv(programs[i],0x8b82,&ok);if(!ok){printf("LINK_FAIL mode=%d\n",i);++failures;}
    glDeleteShader(v);glDeleteShader(f);
  }
  if(failures)return 6;
  const uint64_t usages[]={0x300,0xb00,0x10000900,0x1b00,0x10000922};
  const int heights[]={1520,170};
  for(int height:heights)for(uint64_t usage:usages) {
    printf("SCENE width=720 height=%d usage=%llx\n",height,(unsigned long long)usage);
    Desc desc={720,(uint32_t)height,1,1,usage,0,0,0};Buffer *buffer=nullptr;
    int allocated=AHardwareBuffer_allocate(&desc,&buffer);
    printf("allocate usage=%llx ret=%d buffer=%p\n",(unsigned long long)usage,allocated,buffer);
    if(allocated||!buffer){++failures;continue;}
    AHardwareBuffer_describe(buffer,&desc);
    const Handle *h=AHardwareBuffer_getNativeHandle(buffer);
    printf("buffer stride=%u v/f/i=%d/%d/%d flags=%x\n",desc.stride,h->version,h->fds,h->ints,((const unsigned*)h)[6]);
    void *images[2]={};unsigned textures[2]={},fbs[2]={},output=0,external=0;
    const int ia[]={0x30d2,1,0x3038};
    bool imported=true;
    for(int i=0;i<2;i++){
      current(i);images[i]=eglCreateImageKHR(d,nullptr,0x3140,eglGetNativeClientBufferANDROID(buffer),ia);
      if(!images[i]){printf("image fail=%x\n",eglGetError());++failures;imported=false;break;}
      glGenTextures(1,&textures[i]);glBindTexture(0xde1,textures[i]);glEGLImageTargetTexture2DOES(0xde1,images[i]);
      glTexParameteri(0xde1,0x2801,0x2600);glTexParameteri(0xde1,0x2800,0x2600);
      glTexParameteri(0xde1,0x2802,0x812f);glTexParameteri(0xde1,0x2803,0x812f);
      if(i==1){
        glGenTextures(1,&external);glBindTexture(0x8d65,external);glEGLImageTargetTexture2DOES(0x8d65,images[i]);
        glTexParameteri(0x8d65,0x2801,0x2600);glTexParameteri(0x8d65,0x2800,0x2600);
        glTexParameteri(0x8d65,0x2802,0x812f);glTexParameteri(0x8d65,0x2803,0x812f);
        glGenTextures(1,&output);glBindTexture(0xde1,output);
        glTexImage2D(0xde1,0,0x1908,720,height,0,0x1908,0x1401,nullptr);
        glTexParameteri(0xde1,0x2801,0x2600);glTexParameteri(0xde1,0x2800,0x2600);
      }
      glGenFramebuffers(1,&fbs[i]);glBindFramebuffer(0x8d40,fbs[i]);glFramebufferTexture2D(0x8d40,0x8ce0,0xde1,i?output:textures[i],0);
      unsigned status=glCheckFramebufferStatus(0x8d40);
      if(status!=0x8cd5){printf("FBO incomplete=%x\n",status);++failures;imported=false;break;}
    }
    if(imported)for(int frame=0;frame<12;frame++) {
      current(0);glBindFramebuffer(0x8d40,fbs[0]);glDisable(0x0bd0);glDisable(0x0c11);
      const bool alternate=frame&1;
      glClearColor(alternate?0.f:1.f,0.f,alternate?1.f:0.f,1.f);glClear(0x4000);
      glEnable(0x0c11);glScissor(0,0,360,height/2);glClearColor(0.f,1.f,0.f,1.f);glClear(0x4000);glDisable(0x0c11);
      const int no_attrs[]={0x3038};void *sync=eglCreateSyncKHR(d,0x3144,no_attrs);
      int fd=sync?eglDupNativeFenceFDANDROID(d,sync):-1;
      glFlush();if(sync)eglDestroySyncKHR(d,sync);
      if(fd<0){printf("native fence export failed frame=%d egl=%x\n",frame,eglGetError());++failures;break;}
      current(1);const int attrs[]={0x3145,fd,0x3038};void *wait=eglCreateSyncKHR(d,0x3144,attrs);
      if(!wait){close(fd);printf("native fence import failed egl=%x\n",eglGetError());++failures;break;}
      if(!eglWaitSyncKHR(d,wait,0)){printf("server wait failed egl=%x\n",eglGetError());++failures;}
      eglDestroySyncKHR(d,wait);glBindFramebuffer(0x8d40,fbs[1]);
      const float quad[]={-1.f,-1.f,1.f,-1.f,-1.f,1.f,1.f,1.f};
      glViewport(0,0,720,height);glDisable(0x0be2);glDisable(0x0bd0);
      glVertexAttribPointer(0,2,0x1406,0,0,quad);glEnableVertexAttribArray(0);
      for(int mode=0;mode<2;mode++){
        glClearColor(1.f,0.f,1.f,1.f);glClear(0x4000);
        glUseProgram(programs[mode]);glActiveTexture(0x84c0);
        glBindTexture(mode?0x8d65:0xde1,mode?external:textures[1]);
        glDrawArrays(5,0,4);
        unsigned char a[4]={},b[4]={};
        glReadPixels(3,3,1,1,0x1908,0x1401,a);glReadPixels(716,height-4,1,1,0x1908,0x1401,b);
        pixel(a,0,255,0,mode?"OES-green":"2D-green",frame);
        pixel(b,alternate?0:255,0,alternate?255:0,mode?"OES-alternating":"2D-alternating",frame);
      }
      unsigned error=glGetError();if(error){printf("GL error=%x\n",error);++failures;}
    }
    for(int i=0;i<2;i++){
      current(i);glFinish();glBindFramebuffer(0x8d40,0);
      if(i==1){if(output)glDeleteTextures(1,&output);if(external)glDeleteTextures(1,&external);}
      if(fbs[i])glDeleteFramebuffers(1,&fbs[i]);if(textures[i])glDeleteTextures(1,&textures[i]);if(images[i])eglDestroyImageKHR(d,images[i]);
    }
    printf("after imports usage=%llx handle v/f/i=%d/%d/%d cumulative_checks=%d failures=%d\n",(unsigned long long)usage,h->version,h->fds,h->ints,checks,failures);
    AHardwareBuffer_release(buffer);
  }
  current(1);for(unsigned program:programs)glDeleteProgram(program);
  eglMakeCurrent(d,nullptr,nullptr,nullptr);
  for(int i=0;i<2;i++){eglDestroySurface(d,surfaces[i]);eglDestroyContext(d,contexts[i]);}eglTerminate(d);
  printf("TEXTURE_SAMPLING_PIXEL_CHECKS=%d FAILURES=%d\n",checks,failures);
  return failures?10:0;
}
