/* SPDX-License-Identifier: Apache-2.0 */
/* PBAM00 MSM shared-VM lifetime regression; no GPU submission or modeset. */
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <drm.h>
#include <msm_drm.h>

static void checked(int rc, const char *what)
{
    if (rc < 0) { perror(what); exit(2); }
}
static int open_drm(const char *node)
{
    int fd = open(node, O_RDWR | O_CLOEXEC);
    checked(fd, node);
    return fd;
}
static uint32_t new_bo(int fd)
{
    struct drm_msm_gem_new arg = {.size = 65536, .flags = MSM_BO_WC};
    checked(ioctl(fd, DRM_IOCTL_MSM_GEM_NEW, &arg), "GEM_NEW");
    return arg.handle;
}
static uint64_t iova(int fd, uint32_t handle)
{
    struct drm_msm_gem_info arg = {.handle = handle, .info = MSM_INFO_GET_IOVA};
    checked(ioctl(fd, DRM_IOCTL_MSM_GEM_INFO, &arg), "GET_IOVA");
    if (!arg.value) { fprintf(stderr, "zero IOVA\n"); exit(2); }
    return arg.value;
}
static void close_bo(int fd, uint32_t handle)
{
    struct drm_gem_close arg = {.handle = handle};
    checked(ioctl(fd, DRM_IOCTL_GEM_CLOSE, &arg), "GEM_CLOSE");
}
int main(int argc, char **argv)
{
    if (argc > 2) return 2;
    const char *node = argc == 2 ? argv[1] : "/dev/dri/renderD128";
    unsigned failures = 0;
    setvbuf(stdout, NULL, _IONBF, 0);
    for (unsigned mode = 0; mode < 2; mode++) {
        for (unsigned n = 0; n < 8; n++) {
            int a = open_drm(node), b = open_drm(node), c = open_drm(node);
            uint32_t source = new_bo(a);
            struct drm_prime_handle share = {.handle = source, .flags = DRM_CLOEXEC | DRM_RDWR};
            checked(ioctl(a, DRM_IOCTL_PRIME_HANDLE_TO_FD, &share), "PRIME export");
            struct drm_prime_handle imported = {.fd = share.fd};
            checked(ioctl(b, DRM_IOCTL_PRIME_FD_TO_HANDLE, &imported), "PRIME import");
            uint64_t producer = iova(a, source), before = iova(b, imported.handle);
            if (mode) { checked(close(a), "close producer"); a = -1; }
            else close_bo(a, source);
            /* Occupy any erroneously released address before querying b again. */
            uint32_t churn = new_bo(c);
            uint64_t churn_addr = iova(c, churn), after = iova(b, imported.handle);
            failures += before != after;
            printf("mode=%s round=%u producer=%#" PRIx64 " before=%#" PRIx64
                   " churn=%#" PRIx64 " after=%#" PRIx64 " %s\n",
                   mode ? "file" : "handle", n, producer, before, churn_addr,
                   after, before == after ? "PASS" : "FAIL");
            close_bo(c, churn);
            close_bo(b, imported.handle);
            checked(close(share.fd), "close dma-buf");
            if (a >= 0) checked(close(a), "close producer file");
            checked(close(b), "close consumer");
            checked(close(c), "close churn file");
        }
    }
    printf("checks=16 failures=%u\n", failures);
    return failures ? 1 : 0;
}
