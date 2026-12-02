// SPDX-License-Identifier: Apache-2.0
// Bounded real perf-service GPU request; observe its actual node and expiry.
#include <dlfcn.h>
#include <stdio.h>
#include <unistd.h>

static void show(const char *tag) {
    const char *paths[] = {
        "/sys/class/kgsl/kgsl-3d0/devfreq/min_freq",
        "/sys/class/kgsl/kgsl-3d0/devfreq/max_freq",
        "/sys/class/kgsl/kgsl-3d0/devfreq/cur_freq"
    };
    printf("%s", tag);
    for (unsigned i = 0; i < sizeof(paths)/sizeof(paths[0]); i++) {
        long value = -1;
        FILE *file = fopen(paths[i], "r");
        if (file) { if (fscanf(file, "%ld", &value) != 1) value = -1; fclose(file); }
        printf(" %ld", value);
    }
    puts(""); fflush(stdout);
}

int main(void) {
    void *lib = dlopen("/vendor/lib64/libqti-perfd-client.so", RTLD_NOW);
    if (!lib) { puts(dlerror()); return 1; }
    int (*acquire)(int,int,int*,int) = dlsym(lib,"perf_lock_acq");
    int (*release)(int) = dlsym(lib,"perf_lock_rel");
    if (!acquire || !release) return 2;
    // Stock commonresourceconfigs GPU major 0xA, minor 3 (min_freq).
    int resources[] = {0x4280c000, 510};
    show("before");
    int handle = acquire(0,1200,resources,2);
    printf("acquire=%d\n",handle);
    for (int i=0;i<12;i++) { usleep(200000); show("sample"); }
    if (handle>0) printf("release=%d\n",release(handle));
    usleep(300000);show("after");
    dlclose(lib);
    return handle>0 ? 0 : 3;
}
