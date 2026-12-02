// A5 diagnostic: exercise the actual GLES1 fixed-function boot-animation path.
#include <dlfcn.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
int main() {
 setbuf(stdout,nullptr);
 void* e=dlopen("libEGL.so",RTLD_NOW);void* g=dlopen("libGLESv1_CM.so",RTLD_NOW);
 if(!e||!g){printf("LOAD_ERROR %s\n",dlerror());return 1;}
#define EGL(name,ret,args) auto name=(ret(*)args)dlsym(e,#name)
#define GL(name,ret,args) auto name=(ret(*)args)dlsym(g,#name)
 EGL(eglGetDisplay,void*,(void*)); EGL(eglInitialize,unsigned,(void*,int*,int*));
 EGL(eglChooseConfig,unsigned,(void*,const int*,void**,int,int*));
 EGL(eglCreateContext,void*,(void*,void*,void*,const int*));
 EGL(eglCreatePbufferSurface,void*,(void*,void*,const int*));
 EGL(eglMakeCurrent,unsigned,(void*,void*,void*,void*));
 EGL(eglGetError,int,()); EGL(eglGetProcAddress,void*,(const char*));
 GL(glGetError,unsigned,()); GL(glGetString,const char*,(unsigned));
 GL(glGenTextures,void,(int,unsigned*)); GL(glBindTexture,void,(unsigned,unsigned));
 GL(glTexParameteri,void,(unsigned,unsigned,int)); GL(glTexParameteriv,void,(unsigned,unsigned,const int*));
 GL(glTexImage2D,void,(unsigned,int,int,int,int,int,unsigned,unsigned,const void*));
 GL(glEnable,void,(unsigned));GL(glDisable,void,(unsigned));
 GL(glClearColor,void,(float,float,float,float));GL(glClear,void,(unsigned));
 GL(glReadPixels,void,(int,int,int,int,unsigned,unsigned,void*));GL(glFinish,void,());
 auto draw=(void(*)(int,int,int,int,int))eglGetProcAddress("glDrawTexiOES");
 void* d=eglGetDisplay(nullptr);int major,minor;unsigned ok=eglInitialize(d,&major,&minor);
 printf("EGL init=%u error=%x\n",ok,eglGetError());
 const int ca[]={0x3024,8,0x3023,8,0x3022,8,0x3021,8,0x3033,1,0x3040,1,0x3038};
 void* config=nullptr;int count=0;ok=eglChooseConfig(d,ca,&config,1,&count);
 const int ctx[]={0x3098,1,0x3038},sa[]={0x3057,32,0x3056,32,0x3038};
 void* c=eglCreateContext(d,config,nullptr,ctx);void* s=eglCreatePbufferSurface(d,config,sa);
 ok=eglMakeCurrent(d,s,s,c);
 printf("CONTEXT config=%p count=%d context=%p surface=%p current=%u error=%x\n",config,count,c,s,ok,eglGetError());
 if(!ok)return 2;
 printf("GL_VERSION=%s renderer=%s\n",glGetString(0x1f02),glGetString(0x1f01));
 unsigned texture;glGenTextures(1,&texture);glBindTexture(0xde1,texture);
 glTexParameteri(0xde1,0x2801,0x2600);glTexParameteri(0xde1,0x2800,0x2600);
 glTexParameteri(0xde1,0x2802,0x812f);glTexParameteri(0xde1,0x2803,0x812f);
 uint8_t data[4*4*4];for(unsigned i=0;i<sizeof(data);i+=4){data[i]=17;data[i+1]=83;data[i+2]=149;data[i+3]=255;}
 glTexImage2D(0xde1,0,0x1908,4,4,0,0x1908,0x1401,data);
 printf("TEXTURE_UPLOAD_ERROR=%x\n",glGetError());
 const int crop[]={0,0,4,4};glTexParameteriv(0xde1,0x8b9d,crop);
 printf("GLES1_CROP_ERROR=%x\n",glGetError());
 glEnable(0xde1);printf("GLES1_TEXTURE_ENABLE_ERROR=%x\n",glGetError());
 glClearColor(0,0,0,1);glClear(0x4000);if(!draw)return 3;
 draw(0,0,0,32,32);glFinish();printf("GLES1_DRAW_ERROR=%x\n",glGetError());
 uint8_t pixel[4]={};glReadPixels(16,16,1,1,0x1908,0x1401,pixel);
 printf("GLES1_PIXEL=%u,%u,%u,%u expected=17,83,149,255 read_error=%x\n",pixel[0],pixel[1],pixel[2],pixel[3],glGetError());
 int pass=pixel[0]==17&&pixel[1]==83&&pixel[2]==149&&pixel[3]==255;
 printf("GLES1_TEXTURE_PASS=%d\n",pass);return pass?0:4;
}
