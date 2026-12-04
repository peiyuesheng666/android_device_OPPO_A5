// SPDX-License-Identifier: Apache-2.0
// A5 diagnostic: compare real ANGLE/Lavapipe rendering with CPU-visible AHB
// rows. Creates offscreen buffers only; never takes DRM master or writes
// partitions.
#include <dlfcn.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
struct desc {
   uint32_t w, h, layers, format;
   uint64_t usage;
   uint32_t stride, rfu0;
   uint64_t rfu1;
};
struct handle {
   int version, fds, ints;
   int data[64];
};
#define LOAD(lib, name, ret, args)                                             \
   ret(*name) args = (ret(*) args)dlsym(lib, #name);                           \
   if (!name) {                                                                \
      puts(#name);                                                             \
      return 2;                                                                \
   }
int main(int argc, char **argv) {
   unsigned height = argc >= 2 ? (unsigned)strtoul(argv[1], NULL, 10) : 128;
   if (height < 128 || height > 4096 || (height & 1))
      return 2;
   setbuf(stdout, NULL);
   void *n = dlopen("libnativewindow.so", RTLD_NOW),
        *e = dlopen("libEGL.so", RTLD_NOW),
        *g = dlopen("libGLESv2.so", RTLD_NOW);
   if (!n || !e || !g) {
      puts(dlerror());
      return 1;
   }
   LOAD(n, AHardwareBuffer_allocate, int, (const struct desc *, void **));
   LOAD(n, AHardwareBuffer_release, void, (void *));
   LOAD(n, AHardwareBuffer_describe, void, (void *, struct desc *));
   LOAD(n, AHardwareBuffer_getNativeHandle, const struct handle *, (void *));
   LOAD(n, AHardwareBuffer_lock, int,
        (void *, uint64_t, int, const void *, void **));
   LOAD(n, AHardwareBuffer_unlock, int, (void *, int *));
   LOAD(e, eglGetProcAddress, void *, (const char *));
   LOAD(e, eglGetDisplay, void *, (void *));
   LOAD(e, eglInitialize, unsigned, (void *, int *, int *));
   LOAD(e, eglChooseConfig, unsigned,
        (void *, const int *, void **, int, int *));
   LOAD(e, eglCreateContext, void *, (void *, void *, void *, const int *));
   LOAD(e, eglCreatePbufferSurface, void *, (void *, void *, const int *));
   LOAD(e, eglMakeCurrent, unsigned, (void *, void *, void *, void *));
   LOAD(e, eglGetError, int, (void));
#define PROC(name, ret, args)                                                  \
   ret(*name) args = (ret(*) args)eglGetProcAddress(#name);                    \
   if (!name)                                                                  \
   return 2
   PROC(eglGetNativeClientBufferANDROID, void *, (void *));
   PROC(eglCreateImageKHR, void *,
        (void *, void *, unsigned, void *, const int *));
   PROC(eglDestroyImageKHR, unsigned, (void *, void *));
   PROC(glEGLImageTargetTexture2DOES, void, (unsigned, void *));
   LOAD(g, glGenTextures, void, (int, unsigned *));
   LOAD(g, glBindTexture, void, (unsigned, unsigned));
   LOAD(g, glDeleteTextures, void, (int, const unsigned *));
   LOAD(g, glGenFramebuffers, void, (int, unsigned *));
   LOAD(g, glBindFramebuffer, void, (unsigned, unsigned));
   LOAD(g, glFramebufferTexture2D, void,
        (unsigned, unsigned, unsigned, unsigned, int));
   LOAD(g, glCheckFramebufferStatus, unsigned, (unsigned));
   LOAD(g, glDeleteFramebuffers, void, (int, const unsigned *));
   LOAD(g, glClearColor, void, (float, float, float, float));
   LOAD(g, glClear, void, (unsigned));
   LOAD(g, glScissor, void, (int, int, int, int));
   LOAD(g, glEnable, void, (unsigned));
   LOAD(g, glDisable, void, (unsigned));
   LOAD(g, glFinish, void, (void));
   LOAD(g, glGetError, unsigned, (void));
   LOAD(g, glReadPixels, void,
        (int, int, int, int, unsigned, unsigned, void *));
   LOAD(g, glGetString, const char *, (unsigned));
   void *d = eglGetDisplay(NULL);
   int major = 0, minor = 0;
   if (!eglInitialize(d, &major, &minor)) {
      printf("INIT_FAIL=%x\n", eglGetError());
      return 3;
   }
   const int ca[] = {0x3024, 8, 0x3023, 8, 0x3022, 8,
                     0x3033, 1, 0x3040, 4, 0x3038};
   void *config = NULL;
   int count = 0;
   if (!eglChooseConfig(d, ca, &config, 1, &count) || !count)
      return 4;
   const int ctxa[] = {0x3098, 2, 0x3038},
             pba[] = {0x3057, 16, 0x3056, 16, 0x3038};
   void *ctx = eglCreateContext(d, config, NULL, ctxa),
        *surface = eglCreatePbufferSurface(d, config, pba);
   if (!eglMakeCurrent(d, surface, surface, ctx))
      return 5;
   printf("RENDERER=%s VERSION=%s\n", glGetString(0x1f01), glGetString(0x1f02));

   LOAD(g, glViewport, void, (int, int, int, int));
   LOAD(g, glCreateShader, unsigned, (unsigned));
   LOAD(g, glShaderSource, void,
        (unsigned, int, const char *const *, const int *));
   LOAD(g, glCompileShader, void, (unsigned));
   LOAD(g, glGetShaderiv, void, (unsigned, unsigned, int *));
   LOAD(g, glCreateProgram, unsigned, (void));
   LOAD(g, glAttachShader, void, (unsigned, unsigned));
   LOAD(g, glBindAttribLocation, void, (unsigned, unsigned, const char *));
   LOAD(g, glLinkProgram, void, (unsigned));
   LOAD(g, glUseProgram, void, (unsigned));
   LOAD(g, glGetUniformLocation, int, (unsigned, const char *));
   LOAD(g, glUniform1f, void, (int, float));
   LOAD(g, glVertexAttribPointer, void,
        (unsigned, int, unsigned, unsigned, int, const void *));
   LOAD(g, glEnableVertexAttribArray, void, (unsigned));
   LOAD(g, glDrawArrays, void, (unsigned, int, int));
   unsigned program = 0;
   int sample = argc > 2 && !strcmp(argv[2], "sample");
   if (argc > 2 && (!strcmp(argv[2], "draw") || sample)) {
      const char *vs =
          "attribute vec2 pos; void main(){gl_Position=vec4(pos,0.,1.);}";
      const char *fs = "precision highp float; uniform float boundary; void "
                       "main(){gl_FragColor=gl_FragCoord.y<boundary?vec4(1.,0.,"
                       "0.,1.):vec4(0.,1.,0.,1.);}";
      if (sample)
         fs = "precision highp float; uniform sampler2D source; uniform float "
              "boundary; uniform float width; void "
              "main(){gl_FragColor=texture2D(source,gl_FragCoord.xy/"
              "vec2(width,2.*boundary));}";
      unsigned v = glCreateShader(0x8b31), f = glCreateShader(0x8b30);
      glShaderSource(v, 1, &vs, NULL);
      glShaderSource(f, 1, &fs, NULL);
      glCompileShader(v);
      glCompileShader(f);
      int ok = 0;
      glGetShaderiv(f, 0x8b81, &ok);
      if (!ok)
         return 11;
      program = glCreateProgram();
      glAttachShader(program, v);
      glAttachShader(program, f);
      glBindAttribLocation(program, 0, "pos");
      glLinkProgram(program);
      glUseProgram(program);
      glUniform1f(glGetUniformLocation(program, "boundary"), height / 2);
      puts("MODE=shader-draw");
   }
   unsigned total_bad = 0;
   const unsigned widths[] = {64, 720, 768};
   for (unsigned s = 0; s < 3; s++) {
      struct desc desc = {widths[s], height, 1, 1, 0x333, 0, 0, 0};
      void *buf = NULL;
      int ret = AHardwareBuffer_allocate(&desc, &buf);
      printf("ALLOC w=%u ret=%d\n", desc.w, ret);
      if (ret)
         return 6;
      AHardwareBuffer_describe(buf, &desc);
      const struct handle *h = AHardwareBuffer_getNativeHandle(buf);
      printf("AHB %ux%u stride=%u handle=%d/%d/%d\n", desc.w, desc.h,
             desc.stride, h->version, h->fds, h->ints);
      for (int j = 0; j < h->fds + h->ints; j++)
         printf(" H%d=%08x", j, h->data[j]);
      puts("");
      const int ia[] = {0x30d2, 1, 0x3038};
      void *im = eglCreateImageKHR(d, NULL, 0x3140,
                                   eglGetNativeClientBufferANDROID(buf), ia);
      if (!im) {
         printf("IMAGE_FAIL=%x\n", eglGetError());
         return 7;
      }
      void *source_buf = NULL, *source_im = NULL;
      unsigned source_tex = 0;
      if (sample) {
         ret = AHardwareBuffer_allocate(&desc, &source_buf);
         if (ret)
            return 12;
         struct desc sd;
         AHardwareBuffer_describe(source_buf, &sd);
         void *sm = NULL;
         ret = AHardwareBuffer_lock(source_buf, 0x30, -1, NULL, &sm);
         if (ret)
            return 12;
         for (unsigned y = 0; y < sd.h; y++)
            for (unsigned x = 0; x < sd.w; x++) {
               unsigned char *q =
                   (unsigned char *)sm + ((size_t)y * sd.stride + x) * 4;
               q[0] = y < height / 2 ? 255 : 0;
               q[1] = y < height / 2 ? 0 : 255;
               q[2] = 0;
               q[3] = 255;
            }
         AHardwareBuffer_unlock(source_buf, NULL);
         source_im = eglCreateImageKHR(
             d, NULL, 0x3140, eglGetNativeClientBufferANDROID(source_buf), ia);
         if (!source_im)
            return 12;
         glGenTextures(1, &source_tex);
         glBindTexture(0xde1, source_tex);
         glEGLImageTargetTexture2DOES(0xde1, source_im);
      }
      unsigned tex = 0, fb = 0;
      glGenTextures(1, &tex);
      glBindTexture(0xde1, tex);
      glEGLImageTargetTexture2DOES(0xde1, im);
      glGenFramebuffers(1, &fb);
      glBindFramebuffer(0x8d40, fb);
      glFramebufferTexture2D(0x8d40, 0x8ce0, 0xde1, tex, 0);
      unsigned status = glCheckFramebufferStatus(0x8d40);
      if (status != 0x8cd5) {
         printf("FBO_FAIL=%x\n", status);
         return 8;
      }
      glViewport(0, 0, desc.w, desc.h);
      glDisable(0x0bd0);
      glDisable(0x0c11);
      glClearColor(1, 0, 0, 1);
      glClear(0x4000);
      glEnable(0x0c11);
      glScissor(0, height / 2, desc.w, height / 2);
      glClearColor(0, 1, 0, 1);
      glClear(0x4000);
      glDisable(0x0c11);
      if (program) {
         if (sample) {
            LOAD(g, glTexParameteri, void, (unsigned, unsigned, int));
            LOAD(g, glUniform1i, void, (int, int));
            glBindTexture(0xde1, source_tex);
            glTexParameteri(0xde1, 0x2801, 0x2600);
            glTexParameteri(0xde1, 0x2800, 0x2600);
            glTexParameteri(0xde1, 0x2802, 0x812f);
            glTexParameteri(0xde1, 0x2803, 0x812f);
            glUniform1i(glGetUniformLocation(program, "source"), 0);
            glUniform1f(glGetUniformLocation(program, "width"), desc.w);
         }
         const float xy[] = {-1, -1, 1, -1, -1, 1, 1, 1};
         glVertexAttribPointer(0, 2, 0x1406, 0, 0, xy);
         glEnableVertexAttribArray(0);
         glDrawArrays(5, 0, 4);
      }
      glFinish();
      unsigned char rgba[4] = {0};
      glReadPixels(1, 1, 1, 1, 0x1908, 0x1401, rgba);
      printf("GL_READ=%u,%u,%u,%u ERROR=%x\n", rgba[0], rgba[1], rgba[2],
             rgba[3], glGetError());
      void *map = NULL;
      ret = AHardwareBuffer_lock(buf, 0x3, -1, NULL, &map);
      printf("CPU_LOCK=%d\n", ret);
      if (ret)
         return 9;
      unsigned bad = 0;
      for (unsigned y = 0; y < desc.h; y++)
         for (unsigned x = 0; x < desc.w; x++) {
            unsigned char *v =
                (unsigned char *)map + ((size_t)y * desc.stride + x) * 4;
            if (v[0] != (y < height / 2 ? 255 : 0) ||
                v[1] != (y < height / 2 ? 0 : 255) || v[2] != 0 ||
                v[3] != 255) {
               if (bad < 8)
                  printf("BAD x=%u y=%u rgba=%u,%u,%u,%u\n", x, y, v[0], v[1],
                         v[2], v[3]);
               bad++;
            }
         }
      printf("CPU_BAD_PIXELS=%u/%u\n", bad, desc.w * desc.h);
      total_bad += bad;
      AHardwareBuffer_unlock(buf, NULL);
      glBindFramebuffer(0x8d40, 0);
      glDeleteFramebuffers(1, &fb);
      glDeleteTextures(1, &tex);
      eglDestroyImageKHR(d, im);
      AHardwareBuffer_release(buf);
      if (source_tex) {
         glDeleteTextures(1, &source_tex);
         eglDestroyImageKHR(d, source_im);
         AHardwareBuffer_release(source_buf);
      }
   }
   printf("TOTAL_BAD=%u\n", total_bad);
   return total_bad ? 10 : 0;
}
