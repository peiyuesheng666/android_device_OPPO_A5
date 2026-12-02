// SPDX-License-Identifier: Apache-2.0
// Synthetic-only upload/readback diagnostic for the actual A5 GL driver.
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EGL_LOAD(n) __typeof__(&n) p_##n = (__typeof__(&n))dlsym(egl, #n); if (!p_##n) return 10
#define GL_LOAD(n) __typeof__(&n) p_##n = (__typeof__(&n))p_eglGetProcAddress(#n); if (!p_##n) return 11
int main(void) {
    void *egl = dlopen("libEGL.so", RTLD_NOW);
    if (!egl) { puts(dlerror()); return 1; }
    EGL_LOAD(eglGetDisplay); EGL_LOAD(eglInitialize); EGL_LOAD(eglChooseConfig);
    EGL_LOAD(eglCreateContext); EGL_LOAD(eglCreatePbufferSurface);
    EGL_LOAD(eglMakeCurrent); EGL_LOAD(eglGetProcAddress);
    EGL_LOAD(eglDestroySurface); EGL_LOAD(eglDestroyContext); EGL_LOAD(eglTerminate);
    EGLDisplay display = p_eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (!p_eglInitialize(display, NULL, NULL)) return 2;
    EGLint attrs[] = {EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, 0x40,
                     EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8,
                     EGL_ALPHA_SIZE, 8, EGL_NONE}, count = 0;
    EGLConfig config;
    if (!p_eglChooseConfig(display, attrs, &config, 1, &count) || !count) return 3;
    EGLint contextAttrs[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
    EGLint surfaceAttrs[] = {EGL_WIDTH, 128, EGL_HEIGHT, 128, EGL_NONE};
    EGLContext context = p_eglCreateContext(display, config, EGL_NO_CONTEXT, contextAttrs);
    EGLSurface surface = p_eglCreatePbufferSurface(display, config, surfaceAttrs);
    if (!context || !surface || !p_eglMakeCurrent(display, surface, surface, context)) return 4;
    GL_LOAD(glGetString); GL_LOAD(glGetError); GL_LOAD(glGenTextures);
    GL_LOAD(glBindTexture); GL_LOAD(glTexImage2D); GL_LOAD(glTexStorage2D);
    GL_LOAD(glTexSubImage2D); GL_LOAD(glDeleteTextures); GL_LOAD(glPixelStorei);
    GL_LOAD(glGenFramebuffers); GL_LOAD(glBindFramebuffer);
    GL_LOAD(glFramebufferTexture2D); GL_LOAD(glCheckFramebufferStatus);
    GL_LOAD(glReadPixels); GL_LOAD(glDeleteFramebuffers); GL_LOAD(glFinish);
    GL_LOAD(glGenBuffers); GL_LOAD(glBindBuffer); GL_LOAD(glBufferData);
    GL_LOAD(glMapBufferRange); GL_LOAD(glUnmapBuffer); GL_LOAD(glDeleteBuffers);
    printf("renderer=%s version=%s\n", p_glGetString(GL_RENDERER), p_glGetString(GL_VERSION));
    int failures = 0, cases = 0;
    const int widths[] = {108, 109, 112, 127};
    for (int wi = 0; wi < 4; wi++) for (int pad = 0; pad < 2; pad++)
    for (int storage = 0; storage < 2; storage++) for (int mode = 0; mode < 3; mode++) {
        int w = widths[wi], h = 103, stride = w + pad * 3;
        size_t bytes = (size_t)stride * h * 4;
        unsigned char *src = malloc(bytes), *dst = malloc((size_t)w * h * 4);
        if (!src || !dst) return 5;
        memset(src, 0xa5, bytes);
        for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
            unsigned char *p = src + ((size_t)y * stride + x) * 4;
            p[0] = (x * 17 + y * 31) & 255; p[1] = (x * 11 ^ y * 7) & 255;
            p[2] = (x + y * 3) & 255; p[3] = 255;
        }
        GLuint tex, fbo, pbo = 0;
        p_glGenTextures(1, &tex); p_glBindTexture(GL_TEXTURE_2D, tex);
        if (storage) p_glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, w, h);
        else p_glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
        p_glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        p_glPixelStorei(GL_UNPACK_ROW_LENGTH, stride);
        const void *upload = src;
        if (mode) {
            p_glGenBuffers(1, &pbo); p_glBindBuffer(GL_PIXEL_UNPACK_BUFFER, pbo);
            p_glBufferData(GL_PIXEL_UNPACK_BUFFER, bytes, mode == 1 ? src : NULL, GL_STREAM_DRAW);
            if (mode == 2) {
                void *mapped = p_glMapBufferRange(GL_PIXEL_UNPACK_BUFFER, 0, bytes,
                        GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_BUFFER_BIT);
                if (!mapped) { puts("PBO map failed"); return 6; }
                memcpy(mapped, src, bytes);
                if (!p_glUnmapBuffer(GL_PIXEL_UNPACK_BUFFER)) return 7;
            }
            upload = NULL;
        }
        p_glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, upload);
        p_glBindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
        p_glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
        p_glGenFramebuffers(1, &fbo); p_glBindFramebuffer(GL_FRAMEBUFFER, fbo);
        p_glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
        if (p_glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) return 8;
        p_glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, dst);
        p_glFinish();
        GLenum err = p_glGetError();
        size_t mismatch = 0;
        for (int y = 0; y < h; y++) for (int x = 0; x < w * 4; x++)
            mismatch += src[(size_t)y * stride * 4 + x] != dst[(size_t)y * w * 4 + x];
        printf("width=%d stride=%d immutable=%d mode=%d mismatched_bytes=%zu gl_error=0x%x\n",
               w, stride, storage, mode, mismatch, err);
        failures += mismatch != 0 || err != GL_NO_ERROR; cases++;
        p_glDeleteFramebuffers(1, &fbo); p_glDeleteTextures(1, &tex);
        if (pbo) p_glDeleteBuffers(1, &pbo);
        free(src); free(dst);
    }
    p_eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    p_eglDestroySurface(display, surface); p_eglDestroyContext(display, context);
    p_eglTerminate(display);
    printf("cases=%d failures=%d\n", cases, failures);
    return failures ? 9 : 0;
}
