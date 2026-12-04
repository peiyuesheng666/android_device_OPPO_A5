// SPDX-License-Identifier: Apache-2.0
// Standalone offscreen GPU execution check; does not replace system graphics.
#define EGL_EGLEXT_PROTOTYPES 1
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void require(int condition, const char *step) {
    if (!condition) {
        fprintf(stderr, "FAIL %s egl=0x%x gl=0x%x\n", step, eglGetError(), glGetError());
        exit(1);
    }
}
static GLuint shader(GLenum type, const char *source) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &source, NULL);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[4096]; glGetShaderInfoLog(s, sizeof(log), NULL, log);
        fprintf(stderr, "%s\n", log);
    }
    require(ok, "compile shader"); return s;
}
int main(int argc, char **argv) {
    setbuf(stdout, NULL);
    int android = argc > 1 && !strcmp(argv[1], "android");
    int first = android ? 2 : 1;
    require(argc == first || argc == first + 2,
            "usage: freedreno-gmem-probe [android] [width height]");
    int width = 128, height = 128;
    if (argc == first + 2) {
        char *endw, *endh;
        long w = strtol(argv[first], &endw, 10);
        long h = strtol(argv[first + 1], &endh, 10);
        require(*argv[first] && *argv[first + 1] && !*endw && !*endh &&
                w >= 1 && w <= 2048 && h >= 1 && h <= 2048, "dimensions 1..2048");
        width = (int)w; height = (int)h;
    }
    size_t pixel_count = (size_t)width * (size_t)height;
    void *pixels = malloc(pixel_count * 4 * sizeof(float));
    require(pixels != NULL, "readback allocation");
    printf("width=%d height=%d pixels=%zu\n", width, height, pixel_count);
    printf("stage=display platform=%s\n", android ? "android" : "surfaceless");
    EGLDisplay d = android ? eglGetDisplay(EGL_DEFAULT_DISPLAY) :
        eglGetPlatformDisplay(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, NULL);
    require(d != EGL_NO_DISPLAY, "display");
    EGLint major, minor;
    require(eglInitialize(d, &major, &minor), "initialize");
    printf("EGL=%d.%d vendor=%s\n", major, minor, eglQueryString(d, EGL_VENDOR));
    EGLint attrs[] = {EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RENDERABLE_TYPE,EGL_OPENGL_ES2_BIT,
        EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_ALPHA_SIZE,8,EGL_NONE};
    EGLConfig config; EGLint count;
    require(eglChooseConfig(d, attrs, &config, 1, &count) && count == 1, "config");
    EGLint ca[] = {EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE};
    EGLContext c = eglCreateContext(d, config, EGL_NO_CONTEXT, ca);
    require(c != EGL_NO_CONTEXT, "context");
    EGLint pa[] = {EGL_WIDTH,width,EGL_HEIGHT,height,EGL_NONE};
    EGLSurface s = eglCreatePbufferSurface(d, config, pa);
    require(s != EGL_NO_SURFACE, "pbuffer");
    require(eglMakeCurrent(d,s,s,c), "make current");
    const char *renderer = (const char *)glGetString(GL_RENDERER);
    printf("GL_VENDOR=%s\nGL_RENDERER=%s\nGL_VERSION=%s\n", glGetString(GL_VENDOR),renderer,glGetString(GL_VERSION));
    require(renderer && strstr(renderer,"506") &&
            (strstr(renderer,"Adreno") || strstr(renderer,"FD506")), "real Adreno 506 renderer");
    GLuint vs = shader(GL_VERTEX_SHADER, "attribute vec2 pos; void main(){gl_Position=vec4(pos,0.0,1.0);}");
    GLuint fs = shader(GL_FRAGMENT_SHADER, "precision highp float; uniform float halfwidth; void main(){gl_FragColor=gl_FragCoord.x<halfwidth?vec4(1,0,0,1):vec4(0,1,0,1);}");
    GLuint program=glCreateProgram();
    glAttachShader(program,vs); glAttachShader(program,fs);
    glBindAttribLocation(program,0,"pos"); glLinkProgram(program);
    GLint ok=0; glGetProgramiv(program,GL_LINK_STATUS,&ok); require(ok,"link");
    glUseProgram(program);
    glUniform1f(glGetUniformLocation(program,"halfwidth"),width/2.0f);
    const GLfloat v[]={-1,-1,1,-1,-1,1,1,1};
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,0,v); glEnableVertexAttribArray(0);
    glViewport(0,0,width,height); glDisable(GL_DITHER);
    puts("stage=gmem-clear");
    glClearColor(0,0,1,1); glClear(GL_COLOR_BUFFER_BIT); glFinish();
    puts("stage=gmem-clear-complete");
    GLuint fb, rb, depth, resolved_fb, resolved_rb;
    glGenFramebuffers(1,&fb); glGenRenderbuffers(1,&rb); glGenRenderbuffers(1,&depth);
    glGenFramebuffers(1,&resolved_fb); glGenRenderbuffers(1,&resolved_rb);
    const GLenum formats[] = {GL_RGBA8, GL_RGBA16F, GL_RGBA32F};
    for (unsigned f=0;f<sizeof(formats)/sizeof(formats[0]);f++) {
      GLint maxsamples=0;
      glGetInternalformativ(GL_RENDERBUFFER,formats[f],GL_SAMPLES,1,&maxsamples);
      printf("format=0x%x maxsamples=%d\n",formats[f],maxsamples);
      for (int samples=1;samples<=4;samples*=2) {
        if(samples>maxsamples) continue;
        glBindFramebuffer(GL_FRAMEBUFFER,fb);
        glBindRenderbuffer(GL_RENDERBUFFER,rb);
        glRenderbufferStorageMultisample(GL_RENDERBUFFER,samples,formats[f],width,height);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_RENDERBUFFER,rb);
        glBindRenderbuffer(GL_RENDERBUFFER,depth);
        glRenderbufferStorageMultisample(GL_RENDERBUFFER,samples,GL_DEPTH24_STENCIL8,width,height);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_DEPTH_STENCIL_ATTACHMENT,GL_RENDERBUFFER,depth);
        GLenum status=glCheckFramebufferStatus(GL_FRAMEBUFFER);
        printf("stage=msaa format=0x%x samples=%d status=0x%x\n",formats[f],samples,status);
        require(status==GL_FRAMEBUFFER_COMPLETE,"MSAA framebuffer");
        glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_STENCIL_BUFFER_BIT);
        glDrawArrays(GL_TRIANGLE_STRIP,0,4); glFinish();
        printf("stage=msaa-draw-complete format=0x%x samples=%d\n",formats[f],samples);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER,resolved_fb);
        glBindRenderbuffer(GL_RENDERBUFFER,resolved_rb);
        glRenderbufferStorage(GL_RENDERBUFFER,formats[f],width,height);
        glFramebufferRenderbuffer(GL_DRAW_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_RENDERBUFFER,resolved_rb);
        require(glCheckFramebufferStatus(GL_DRAW_FRAMEBUFFER)==GL_FRAMEBUFFER_COMPLETE,"resolve framebuffer");
        glBindFramebuffer(GL_READ_FRAMEBUFFER,fb);
        glBlitFramebuffer(0,0,width,height,0,0,width,height,GL_COLOR_BUFFER_BIT,GL_NEAREST); glFinish();
        require(glGetError()==GL_NO_ERROR,"MSAA resolve");
        printf("stage=msaa-resolve-complete format=0x%x samples=%d\n",formats[f],samples);
        glBindFramebuffer(GL_FRAMEBUFFER,resolved_fb);
        int bad=0;
        if (formats[f]==GL_RGBA8) {
          unsigned char *byte_pixels = pixels;
          glReadPixels(0,0,width,height,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
          require(glGetError()==GL_NO_ERROR,"MSAA byte readback");
          for(int y=0;y<height;y++) for(int x=0;x<width;x++) {
            const unsigned char *v=byte_pixels+4*(y*width+x);
            if(v[0]!=(2*x+1<width?255:0)||v[1]!=(2*x+1<width?0:255)||v[2]!=0||v[3]!=255) bad++;
          }
        } else {
          float *float_pixels = pixels;
          glReadPixels(0,0,width,height,GL_RGBA,GL_FLOAT,pixels);
          require(glGetError()==GL_NO_ERROR,"MSAA float readback");
          for(int y=0;y<height;y++) for(int x=0;x<width;x++) {
            const float *v=float_pixels+4*(y*width+x);
            if(v[0]!=(2*x+1<width?1.0f:0.0f)||v[1]!=(2*x+1<width?0.0f:1.0f)||v[2]!=0.0f||v[3]!=1.0f) bad++;
          }
        }
        printf("stage=msaa-readback format=0x%x samples=%d pixels=%zu bad_pixels=%d\n",formats[f],samples,pixel_count,bad);
        require(!bad,"MSAA pixels");
      }
    }
    glBindFramebuffer(GL_FRAMEBUFFER,0);
    glDeleteRenderbuffers(1,&depth); glDeleteRenderbuffers(1,&rb); glDeleteFramebuffers(1,&fb);
    glDeleteRenderbuffers(1,&resolved_rb); glDeleteFramebuffers(1,&resolved_fb);
    puts("stage=submit");
    struct timespec begin,end; clock_gettime(CLOCK_MONOTONIC,&begin);
    for(int i=0;i<60;i++) { glDrawArrays(GL_TRIANGLE_STRIP,0,4); glFinish(); }
    clock_gettime(CLOCK_MONOTONIC,&end);
    unsigned char *byte_pixels = pixels;
    glReadPixels(0,0,width,height,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
    require(glGetError()==GL_NO_ERROR,"draw/readback");
    int bad=0;
    for(int y=0;y<height;y++) for(int x=0;x<width;x++) {
        const unsigned char *p=byte_pixels+4*(y*width+x);
        if (p[0]!=(2*x+1<width?255:0) || p[1]!=(2*x+1<width?0:255) || p[2]!=0 || p[3]!=255) bad++;
    }
    printf("frames=60 pixels=%zu bad_pixels=%d elapsed_ms=%.3f\n",pixel_count,bad,
        (end.tv_sec-begin.tv_sec)*1000.0+(end.tv_nsec-begin.tv_nsec)/1e6);
    require(!bad,"pixels");
    glDeleteProgram(program); glDeleteShader(vs); glDeleteShader(fs);
    eglMakeCurrent(d,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
    eglDestroySurface(d,s); eglDestroyContext(d,c); eglTerminate(d);
    puts("PASS offscreen Adreno 506 shader execution; physical display untested");
    free(pixels);
    return 0;
}
