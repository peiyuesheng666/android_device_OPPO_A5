// SPDX-License-Identifier: Apache-2.0
// A5 Adreno 506: exercise Android EGLImage texture sampling and framebuffer writes.
#define EGL_EGLEXT_PROTOTYPES 1
#define GL_GLEXT_PROTOTYPES 1
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>
#include <GLES2/gl2ext.h>
#include <android/hardware_buffer.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void check(int ok, const char *stage) {
    if (!ok) { fprintf(stderr,"FAIL %s EGL=0x%x GL=0x%x\n",stage,eglGetError(),glGetError()); exit(1); }
}
static GLuint shader(GLenum type, const char *src) {
    GLuint s=glCreateShader(type); glShaderSource(s,1,&src,NULL); glCompileShader(s);
    GLint ok=0; glGetShaderiv(s,GL_COMPILE_STATUS,&ok);
    if(!ok) {char log[2048];glGetShaderInfoLog(s,sizeof(log),NULL,log);fprintf(stderr,"%s\n",log);}
    check(ok,"shader compile");return s;
}
int main(int argc,char **argv) {
    setbuf(stdout,NULL);
    check(argc==1||argc==3,"usage: freedreno-import-probe [width height]");
    int w=720,h=1520;
    if(argc==3) {
        char *ew,*eh;long lw=strtol(argv[1],&ew,10),lh=strtol(argv[2],&eh,10);
        check(*argv[1]&&*argv[2]&&!*ew&&!*eh&&lw>=1&&lw<=2048&&lh>=1&&lh<=2048,"dimensions 1..2048");
        w=lw;h=lh;
    }
    EGLDisplay d=eglGetDisplay(EGL_DEFAULT_DISPLAY);EGLint major,minor,count;
    check(eglInitialize(d,&major,&minor),"EGL init");
    const EGLint attrs[]={EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RENDERABLE_TYPE,EGL_OPENGL_ES3_BIT,
        EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_ALPHA_SIZE,8,EGL_NONE};
    EGLConfig cfg;check(eglChooseConfig(d,attrs,&cfg,1,&count)&&count==1,"config");
    const EGLint ca[]={EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE},pa[]={EGL_WIDTH,16,EGL_HEIGHT,16,EGL_NONE};
    EGLContext ctx=eglCreateContext(d,cfg,EGL_NO_CONTEXT,ca);
    EGLSurface surf=eglCreatePbufferSurface(d,cfg,pa);
    check(ctx!=EGL_NO_CONTEXT&&surf!=EGL_NO_SURFACE&&eglMakeCurrent(d,surf,surf,ctx),"context");
    const char *renderer=(const char*)glGetString(GL_RENDERER);
    printf("renderer=%s size=%dx%d\n",renderer,w,h);
    check(renderer&&strstr(renderer,"506"),"Adreno506");
    PFNEGLGETNATIVECLIENTBUFFERANDROIDPROC native=(void*)eglGetProcAddress("eglGetNativeClientBufferANDROID");
    PFNEGLCREATEIMAGEKHRPROC image=(void*)eglGetProcAddress("eglCreateImageKHR");
    PFNEGLDESTROYIMAGEKHRPROC destroy=(void*)eglGetProcAddress("eglDestroyImageKHR");
    PFNGLEGLIMAGETARGETTEXTURE2DOESPROC target=(void*)eglGetProcAddress("glEGLImageTargetTexture2DOES");
    check(native&&image&&destroy&&target,"EGL image functions");
    GLuint vs=shader(GL_VERTEX_SHADER,"#version 300 es\nlayout(location=0) in vec2 pos; out vec2 uv; void main(){uv=(pos+1.0)*0.5;gl_Position=vec4(pos,0,1);}");
    const char *frags[]={
      "#version 300 es\nprecision highp float; in vec2 uv; uniform sampler2D tex; out vec4 c; void main(){c=texture(tex,uv);}",
      "#version 300 es\n#extension GL_OES_EGL_image_external_essl3 : require\nprecision highp float; in vec2 uv; uniform samplerExternalOES tex; out vec4 c; void main(){c=texture(tex,uv);}"};
    unsigned char *pixels=malloc((size_t)w*h*4);check(pixels!=NULL,"pixels");
    const GLfloat vertices[]={-1,-1,1,-1,-1,1,1,1};
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,0,vertices);glEnableVertexAttribArray(0);
    glViewport(0,0,w,h);glDisable(GL_DITHER);
    for(int mode=0;mode<2;mode++) {
      GLuint fs=shader(GL_FRAGMENT_SHADER,frags[mode]),program=glCreateProgram();
      glAttachShader(program,vs);glAttachShader(program,fs);glLinkProgram(program);
      GLint linked;glGetProgramiv(program,GL_LINK_STATUS,&linked);check(linked,"link");glUseProgram(program);
      for(int frame=0;frame<24;frame++) {
        AHardwareBuffer_Desc desc={.width=w,.height=h,.layers=1,.format=AHARDWAREBUFFER_FORMAT_R8G8B8A8_UNORM,
          .usage=AHARDWAREBUFFER_USAGE_GPU_SAMPLED_IMAGE|AHARDWAREBUFFER_USAGE_GPU_COLOR_OUTPUT|AHARDWAREBUFFER_USAGE_CPU_WRITE_OFTEN|AHARDWAREBUFFER_USAGE_CPU_READ_OFTEN};
        AHardwareBuffer *buffers[2]={};EGLImageKHR images[2]={};GLuint textures[2]={},fb;
        glGenTextures(2,textures);glGenFramebuffers(1,&fb);
        for(int i=0;i<2;i++) {
          check(AHardwareBuffer_allocate(&desc,&buffers[i])==0,"allocate");
          if(!i) {
            AHardwareBuffer_Desc actual;AHardwareBuffer_describe(buffers[i],&actual);
            void *cpu=NULL;check(AHardwareBuffer_lock(buffers[i],AHARDWAREBUFFER_USAGE_CPU_WRITE_OFTEN,-1,NULL,&cpu)==0,"source lock");
            for(int y=0;y<h;y++) for(int x=0;x<w;x++) {
              unsigned char *p=(unsigned char*)cpu+4*((size_t)y*actual.stride+x);
              p[0]=(x+frame)%256;p[1]=(y+3*frame)%256;p[2]=(x+y+frame)%256;p[3]=255;
            }
            check(AHardwareBuffer_unlock(buffers[i],NULL)==0,"source unlock");
          }
          const EGLint ia[]={EGL_IMAGE_PRESERVED_KHR,EGL_TRUE,EGL_NONE};
          images[i]=image(d,EGL_NO_CONTEXT,EGL_NATIVE_BUFFER_ANDROID,native(buffers[i]),ia);
          check(images[i]!=EGL_NO_IMAGE_KHR,"image import");
          GLenum t=(!i&&mode)?GL_TEXTURE_EXTERNAL_OES:GL_TEXTURE_2D;
          glBindTexture(t,textures[i]);target(t,images[i]);
          glTexParameteri(t,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(t,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
          glTexParameteri(t,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(t,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
        }
        glBindFramebuffer(GL_FRAMEBUFFER,fb);
        glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,textures[1],0);
        check(glCheckFramebufferStatus(GL_FRAMEBUFFER)==GL_FRAMEBUFFER_COMPLETE,"destination framebuffer");
        glBindTexture(mode?GL_TEXTURE_EXTERNAL_OES:GL_TEXTURE_2D,textures[0]);
        glDrawArrays(GL_TRIANGLE_STRIP,0,4);glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
        check(glGetError()==GL_NO_ERROR,"sample and readback");
        size_t bad=0;
        for(int y=0;y<h;y++) for(int x=0;x<w;x++) {
          unsigned char *p=pixels+4*((size_t)y*w+x);
          if(p[0]!=(x+frame)%256||p[1]!=(y+3*frame)%256||p[2]!=(x+y+frame)%256||p[3]!=255) {
            if(bad<3) printf("mismatch x=%d y=%d rgba=%u,%u,%u,%u\n",x,y,p[0],p[1],p[2],p[3]);bad++;
          }
        }
        printf("mode=%s frame=%d pixels=%zu bad=%zu\n",mode?"external":"2d",frame,(size_t)w*h,bad);
        check(!bad,"shared buffer pixels");
        glBindFramebuffer(GL_FRAMEBUFFER,0);glDeleteFramebuffers(1,&fb);glDeleteTextures(2,textures);
        for(int i=0;i<2;i++){destroy(d,images[i]);AHardwareBuffer_release(buffers[i]);}
      }
      glDeleteProgram(program);glDeleteShader(fs);
    }
    free(pixels);glDeleteShader(vs);eglMakeCurrent(d,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
    eglDestroySurface(d,surf);eglDestroyContext(d,ctx);eglTerminate(d);
    puts("PASS Android shared-buffer sampling; physical display untested");return 0;
}
