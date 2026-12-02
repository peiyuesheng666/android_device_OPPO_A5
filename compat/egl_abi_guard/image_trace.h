// Bounded A5 diagnostics at the actual vendor EGL native-buffer boundary.
#include <unistd.h>
static _Atomic(unsigned) a5_image_trace_count;
static unsigned a5_trace_image_begin(EGLenum target, EGLClientBuffer buffer) {
 if (target != 0x3140 || !buffer) return 0;
 const uint32_t *b=(const uint32_t*)buffer;
 const uint32_t *h=*(const uint32_t*const*)((const char*)buffer+0x60);
 if ((b[14]!=32 || b[15]!=32) && h && h[0]==12 && h[1]==2 && h[2]==25) return 0;
 unsigned sequence=atomic_fetch_add(&a5_image_trace_count,1)+1;
 if (sequence > 96) return 0;
 __android_log_print(ANDROID_LOG_INFO,"A5ImageTrace",
   "begin n=%u tid=%d client=%p magic=%08x size=%u wh=%ux%u stride=%u fmt=%u handle=%p v/f/i=%u/%u/%u hmagic=%08x",
   sequence,gettid(),buffer,b[0],b[1],b[14],b[15],b[16],b[17],h,
   h?h[0]:0,h?h[1]:0,h?h[2]:0,h?h[5]:0);
 return sequence;
}
static void a5_trace_image_end(unsigned sequence, EGLClientBuffer buffer, EGLImageKHR result) {
 if (!sequence) return;
 const uint32_t *h=*(const uint32_t*const*)((const char*)buffer+0x60);
 __android_log_print(ANDROID_LOG_INFO,"A5ImageTrace",
   "end n=%u image=%p handle=%p v/f/i=%u/%u/%u hmagic=%08x",
   sequence,result,h,h?h[0]:0,h?h[1]:0,h?h[2]:0,h?h[5]:0);
}
