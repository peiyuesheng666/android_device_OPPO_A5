// SPDX-License-Identifier: Apache-2.0
// Standalone offscreen GPU execution check; does not replace system graphics.
#define EGL_EGLEXT_PROTOTYPES 1
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES2/gl2.h>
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
    int android = argc == 2 && !strcmp(argv[1], "android");
    require(argc == 1 || android, "usage: freedreno-gles-probe [android]");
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
    EGLint ca[] = {EGL_CONTEXT_CLIENT_VERSION,2,EGL_NONE};
    EGLContext c = eglCreateContext(d, config, EGL_NO_CONTEXT, ca);
    require(c != EGL_NO_CONTEXT, "context");
    EGLint pa[] = {EGL_WIDTH,128,EGL_HEIGHT,128,EGL_NONE};
    EGLSurface s = eglCreatePbufferSurface(d, config, pa);
    require(s != EGL_NO_SURFACE, "pbuffer");
    require(eglMakeCurrent(d,s,s,c), "make current");
    const char *renderer = (const char *)glGetString(GL_RENDERER);
    printf("GL_VENDOR=%s\nGL_RENDERER=%s\nGL_VERSION=%s\n", glGetString(GL_VENDOR),renderer,glGetString(GL_VERSION));
    require(renderer && strstr(renderer,"506") &&
            (strstr(renderer,"Adreno") || strstr(renderer,"FD506")), "real Adreno 506 renderer");
    GLuint vs = shader(GL_VERTEX_SHADER, "attribute vec2 pos; void main(){gl_Position=vec4(pos,0.0,1.0);}");
    GLuint fs = shader(GL_FRAGMENT_SHADER, "precision mediump float; void main(){gl_FragColor=gl_FragCoord.x<64.0?vec4(1,0,0,1):vec4(0,1,0,1);}");
    GLuint program=glCreateProgram();
    glAttachShader(program,vs); glAttachShader(program,fs);
    glBindAttribLocation(program,0,"pos"); glLinkProgram(program);
    GLint ok=0; glGetProgramiv(program,GL_LINK_STATUS,&ok); require(ok,"link");
    glUseProgram(program);
    const GLfloat v[]={-1,-1,1,-1,-1,1,1,1};
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,0,v); glEnableVertexAttribArray(0);
    glViewport(0,0,128,128); glDisable(GL_DITHER);
    puts("stage=submit");
    struct timespec begin,end; clock_gettime(CLOCK_MONOTONIC,&begin);
    for(int i=0;i<60;i++) { glDrawArrays(GL_TRIANGLE_STRIP,0,4); glFinish(); }
    clock_gettime(CLOCK_MONOTONIC,&end);
    unsigned char pixels[128*128*4];
    glReadPixels(0,0,128,128,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
    require(glGetError()==GL_NO_ERROR,"draw/readback");
    int bad=0;
    for(int y=0;y<128;y++) for(int x=0;x<128;x++) {
        const unsigned char *p=pixels+4*(y*128+x);
        if (p[0]!=(x<64?255:0) || p[1]!=(x<64?0:255) || p[2]!=0 || p[3]!=255) bad++;
    }
    printf("frames=60 pixels=16384 bad_pixels=%d elapsed_ms=%.3f\n",bad,
        (end.tv_sec-begin.tv_sec)*1000.0+(end.tv_nsec-begin.tv_nsec)/1e6);
    require(!bad,"pixels");
    glDeleteProgram(program); glDeleteShader(vs); glDeleteShader(fs);
    eglMakeCurrent(d,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
    eglDestroySurface(d,s); eglDestroyContext(d,c); eglTerminate(d);
    puts("PASS offscreen Adreno 506 shader execution; physical display untested");
    return 0;
}
