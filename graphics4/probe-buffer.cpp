// Small runtime probe of the A5 allocation -> native buffer -> EGL import ABI.
#include <dlfcn.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
struct Desc { uint32_t w,h,layers,format; uint64_t usage; uint32_t stride,rfu0; uint64_t rfu1; };
struct Handle { int version, fds, ints; int data[27]; };
using Buffer = void;
int main() {
  setbuf(stdout, nullptr);
  void *nw=dlopen("libnativewindow.so",RTLD_NOW);
  void *egl=dlopen("libEGL.so",RTLD_NOW);
  if (!nw || !egl) { printf("dlopen: %s\n", dlerror()); return 1; }
  auto allocate=(int(*)(const Desc*,Buffer**))dlsym(nw,"AHardwareBuffer_allocate");
  auto getHandle=(const Handle*(*)(Buffer*))dlsym(nw,"AHardwareBuffer_getNativeHandle");
  auto release=(void(*)(Buffer*))dlsym(nw,"AHardwareBuffer_release");
  auto describe=(void(*)(Buffer*,Desc*))dlsym(nw,"AHardwareBuffer_describe");
  auto lock=(int(*)(Buffer*,uint64_t,int,const void*,void**))dlsym(nw,"AHardwareBuffer_lock");
  auto unlock=(int(*)(Buffer*,int*))dlsym(nw,"AHardwareBuffer_unlock");
  auto proc=(void*(*)(const char*))dlsym(egl,"eglGetProcAddress");
  auto getDisplay=(void*(*)(void*))dlsym(egl,"eglGetDisplay");
  auto init=(unsigned(*)(void*,int*,int*))dlsym(egl,"eglInitialize");
  auto error=(int(*)())dlsym(egl,"eglGetError");
  if (!allocate || !getHandle || !release || !describe || !lock || !unlock ||
      !proc || !getDisplay || !init || !error) return 1;
  auto native=(void*(*)(Buffer*))proc("eglGetNativeClientBufferANDROID");
  auto directNative=(void*(*)(Buffer*))dlsym(egl,"eglGetNativeClientBufferANDROID");
  printf("native funcs proc=%p direct=%p\n",(void*)native,(void*)directNative);
  auto image=(void*(*)(void*,void*,unsigned,void*,const int*))proc("eglCreateImageKHR");
  auto destroy=(unsigned(*)(void*,void*))proc("eglDestroyImageKHR");
  auto choose=(unsigned(*)(void*,const int*,void**,int,int*))dlsym(egl,"eglChooseConfig");
  auto createContext=(void*(*)(void*,void*,void*,const int*))dlsym(egl,"eglCreateContext");
  auto pbuffer=(void*(*)(void*,void*,const int*))dlsym(egl,"eglCreatePbufferSurface");
  auto current=(unsigned(*)(void*,void*,void*,void*))dlsym(egl,"eglMakeCurrent");
  if (!native || !image || !destroy || !choose || !createContext || !pbuffer || !current) return 1;
  void *display=getDisplay(nullptr); int major=0,minor=0;
  const unsigned initialized=init(display,&major,&minor);
  printf("EGL initialized=%u error=%x\n",initialized,error());
  if (!initialized) return 1;
  const int configAttrs[]={0x3024,8,0x3023,8,0x3022,8,0x3033,1,0x3040,4,0x3038};
  void *config=nullptr; int count=0;
  if (!choose(display,configAttrs,&config,1,&count) || count < 1 || !config) return 1;
  const int ctxAttrs[]={0x3098,2,0x3038}, surfaceAttrs[]={0x3057,32,0x3056,32,0x3038};
  void *context=createContext(display,config,nullptr,ctxAttrs);
  void *surface=pbuffer(display,config,surfaceAttrs);
  const unsigned madeCurrent=context && surface && current(display,surface,surface,context);
  printf("GL context=%p surface=%p current=%u error=%x\n",context,surface,madeCurrent,error());
  if (!madeCurrent) return 1;
  void *gles=dlopen("libGLESv2.so",RTLD_NOW);
  auto gen=(void(*)(int,unsigned*))dlsym(gles,"glGenTextures");
  auto bind=(void(*)(unsigned,unsigned))dlsym(gles,"glBindTexture");
  auto target=(void(*)(unsigned,void*))proc("glEGLImageTargetTexture2DOES");
  auto glerror=(unsigned(*)())dlsym(gles,"glGetError");
  auto del=(void(*)(int,const unsigned*))dlsym(gles,"glDeleteTextures");
  auto genfb=(void(*)(int,unsigned*))dlsym(gles,"glGenFramebuffers");
  auto bindfb=(void(*)(unsigned,unsigned))dlsym(gles,"glBindFramebuffer");
  auto attach=(void(*)(unsigned,unsigned,unsigned,unsigned,int))dlsym(gles,"glFramebufferTexture2D");
  auto status=(unsigned(*)(unsigned))dlsym(gles,"glCheckFramebufferStatus");
  auto read=(void(*)(int,int,int,int,unsigned,unsigned,void*))dlsym(gles,"glReadPixels");
  auto clearcolor=(void(*)(float,float,float,float))dlsym(gles,"glClearColor");
  auto clear=(void(*)(unsigned))dlsym(gles,"glClear");
  auto finish=(void(*)())dlsym(gles,"glFinish");
  auto delfb=(void(*)(int,const unsigned*))dlsym(gles,"glDeleteFramebuffers");
  if (!gen || !bind || !target || !glerror || !del || !genfb || !bindfb || !attach ||
      !status || !read || !clearcolor || !clear || !finish || !delfb) return 1;
  int failures=0, allocations=0;
  uint64_t usages[]={256,0x333};
  for (uint64_t usage : usages) {
    Desc desc={32,32,1,1,usage,0,0,0}; Buffer *buffer=nullptr;
    int ret=allocate(&desc,&buffer);
    printf("allocate usage=%llx ret=%d buffer=%p\n",(unsigned long long)usage,ret,buffer);
    if (ret || !buffer) { ++failures; continue; }
    ++allocations;
    describe(buffer,&desc);
    if (usage==0x333) {
      void *pixels=nullptr;
      int locked=lock(buffer,0x30,-1,nullptr,&pixels);
      printf("CPU write lock=%d pixels=%p stride=%u\n",locked,pixels,desc.stride);
      if (!locked && pixels) {
        for (unsigned y=0;y<desc.h;y++) for(unsigned x=0;x<desc.w;x++) {
          unsigned char *p=(unsigned char*)pixels+4*(y*desc.stride+x);
          p[0]=17;p[1]=83;p[2]=149;p[3]=255;
        }
        const int unlocked=unlock(buffer,nullptr);
        printf("CPU write unlock=%d\n",unlocked);
        if (unlocked) ++failures;
      } else failures++;
    }
    const Handle *h=getHandle(buffer);
    if (!h) { ++failures; release(buffer); continue; }
    printf("handle=%p v/f/i=%d/%d/%d\n",h,h->version,h->fds,h->ints);
    for(int i=0;i<30;i++) printf(" %02x=%08x%s",i*4,((const unsigned*)h)[i], i%4==3?"\n":"");
    void *client=native(buffer); printf("native client=%p\n",client);
    if (!client) { ++failures; release(buffer); continue; }
    printf("native direct client=%p\n",directNative ? directNative(buffer) : nullptr);
    for(int i=0;i<16;i++) printf(" %02x=%016llx%s",i*8,(unsigned long long)((uint64_t*)client)[i],i%2?"\n":"");
    const int attrs[]={0x30d2,1,0x3038};
    void *img=image(display,nullptr,0x3140,client,attrs);
    printf("image=%p error=%x handle=%p v/f/i=%d/%d/%d\n",img,error(),h,h->version,h->fds,h->ints);
    if(img) {
      unsigned texture=0; gen(1,&texture); bind(0xde1,texture); target(0xde1,img);
      const unsigned importError=glerror();
      printf("GL import texture=%u error=%x\n",texture,importError);
      if (importError) ++failures;
      if (usage==0x333) {
        unsigned fb=0;genfb(1,&fb);bindfb(0x8d40,fb);
        attach(0x8d40,0x8ce0,0xde1,texture,0);
        unsigned fbstatus=status(0x8d40);
        unsigned char pixel[4]={};
        if (fbstatus==0x8cd5) {
          read(0,0,1,1,0x1908,0x1401,pixel);
          printf("CPU-to-GL pixel=%u,%u,%u,%u expected=17,83,149,255 error=%x\n",pixel[0],pixel[1],pixel[2],pixel[3],glerror());
          if(pixel[0]!=17||pixel[1]!=83||pixel[2]!=149||pixel[3]!=255) failures++;
          clearcolor(0.25f,0.5f,0.75f,1.f);clear(0x4000);finish();
          void *pixels=nullptr;int locked=lock(buffer,3,-1,nullptr,&pixels);
          printf("GPU-to-CPU lock=%d pixels=%p\n",locked,pixels);
          if(!locked&&pixels) {
            auto *p=(unsigned char*)pixels;
            printf("GPU-to-CPU pixel=%u,%u,%u,%u expected~=64,128,191,255\n",p[0],p[1],p[2],p[3]);
            if(p[0]<63||p[0]>65||p[1]<127||p[1]>129||p[2]<190||p[2]>192||p[3]!=255) failures++;
            if (unlock(buffer,nullptr)) ++failures;
          } else failures++;
        } else { printf("Framebuffer incomplete=%x error=%x\n",fbstatus,glerror());failures++; }
        bindfb(0x8d40,0);delfb(1,&fb);
      }
      del(1,&texture); destroy(display,img);
      printf("after image destroy handle=%p v/f/i=%d/%d/%d magic=%x\n",h,h->version,h->fds,h->ints,((const unsigned*)h)[5]);
      img=image(display,nullptr,0x3140,client,attrs);
      printf("second image=%p error=%x handle v/f/i=%d/%d/%d\n",img,error(),h->version,h->fds,h->ints);
      if(img) destroy(display,img); else ++failures;
    } else ++failures;
    release(buffer);
  }
  printf("ALLOCATIONS=%d PIXEL_ROUNDTRIP_FAILURES=%d\n",allocations,failures);
  return failures || allocations != 2 ? 2 : 0;
}
