// Observe the actual bootanimation calls without consuming GL error state.
#include <unistd.h>
static _Atomic(unsigned) a5_gl_trace_count;
static _Atomic(int) a5_gl_trace_process;
static int a5_is_bootanimation(void) {
 int state=atomic_load(&a5_gl_trace_process);
 if (!state) {
  char path[256]={0};
  ssize_t n=readlink("/proc/self/exe",path,sizeof(path)-1);
  state=(n>0 && strstr(path,"/bootanimation"))?1:-1;
  atomic_store(&a5_gl_trace_process,state);
 }
 return state==1;
}
static void a5_gl_record(const char* api, long a,long b,long c,long d,long e,long f) {
 if (!a5_is_bootanimation()) return;
 unsigned sequence=atomic_fetch_add(&a5_gl_trace_count,1)+1;
 if (sequence>160) return;
 __android_log_print(ANDROID_LOG_INFO,"A5BootGL","n=%u %s args=%lx,%lx,%lx,%lx,%lx,%lx",sequence,api,a,b,c,d,e,f);
}
