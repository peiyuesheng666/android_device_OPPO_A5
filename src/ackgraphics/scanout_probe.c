// SPDX-License-Identifier: Apache-2.0
/* Read-only A5 scanout capture: no modeset, plane update or framebuffer write. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <drm.h>
#include <drm_mode.h>
#include <linux/dma-buf.h>

int main(int argc, char **argv)
{
    if (argc != 3) { fprintf(stderr, "usage: %s FB_ID OUTPUT_RGBA\n", argv[0]); return 2; }
    char *end;
    unsigned long id = strtoul(argv[1], &end, 10);
    if (!id || *end || id > UINT32_MAX) return 2;
    int fd = open("/dev/dri/card0", O_RDWR | O_CLOEXEC);
    if (fd < 0) { perror("open card0"); return 1; }
    struct drm_mode_fb_cmd2 fb = {.fb_id = (uint32_t)id};
    if (ioctl(fd, DRM_IOCTL_MODE_GETFB2, &fb)) { perror("GETFB2"); close(fd); return 1; }
    fprintf(stderr, "fb=%u size=%ux%u fourcc=%08x pitch=%u offset=%u modifier=%016" PRIx64 " handle=%u\n",
            fb.fb_id, fb.width, fb.height, fb.pixel_format, fb.pitches[0], fb.offsets[0], (uint64_t)fb.modifier[0], fb.handles[0]);
    int result = 1, prime = -1, output = -1;
    void *map = MAP_FAILED;
    size_t length = 0;
    if (!fb.handles[0] || fb.modifier[0] || fb.handles[1] || !fb.height || !fb.pitches[0]) {
        fprintf(stderr, "requires visible single-plane linear framebuffer and privileged GETFB2\n"); goto done;
    }
    struct drm_prime_handle export = {.handle = fb.handles[0], .flags = DRM_CLOEXEC | DRM_RDWR};
    if (ioctl(fd, DRM_IOCTL_PRIME_HANDLE_TO_FD, &export)) { perror("PRIME_HANDLE_TO_FD"); goto done; }
    prime = export.fd;
    off_t size = lseek(prime, 0, SEEK_END);
    uint64_t need = (uint64_t)fb.offsets[0] + (uint64_t)fb.pitches[0] * fb.height;
    if (size < 0 || need > (uint64_t)size || need > SIZE_MAX) {
        fprintf(stderr, "dma_buf size=%jd insufficient for requested=%" PRIu64 "\n", (intmax_t)size, need); goto done;
    }
    length = (size_t)need;
    map = mmap(NULL, length, PROT_READ, MAP_SHARED, prime, 0);
    if (map == MAP_FAILED) { perror("mmap dma_buf"); goto done; }
    struct dma_buf_sync sync = {.flags = DMA_BUF_SYNC_START | DMA_BUF_SYNC_READ};
    if (ioctl(prime, DMA_BUF_IOCTL_SYNC, &sync)) { perror("DMA_BUF_SYNC_START"); goto done; }
    output = open(argv[2], O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC | O_NOFOLLOW, 0600);
    if (output < 0) { perror("open output"); goto end_sync; }
    const char *data = (const char *)map + fb.offsets[0];
    size_t remaining = (size_t)fb.pitches[0] * fb.height;
    while (remaining) {
        ssize_t n = write(output, data, remaining);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) { perror("write output"); goto end_sync; }
        data += n; remaining -= n;
    }
    result = 0;
end_sync:
    sync.flags = DMA_BUF_SYNC_END | DMA_BUF_SYNC_READ;
    if (ioctl(prime, DMA_BUF_IOCTL_SYNC, &sync)) { perror("DMA_BUF_SYNC_END"); result = 1; }
done:
    if (output >= 0) close(output);
    if (map != MAP_FAILED) munmap(map, length);
    if (prime >= 0) close(prime);
    for (unsigned i = 0; i < 4; i++) {
        if (!fb.handles[i]) continue;
        int duplicate = 0;
        for (unsigned j = 0; j < i; j++) duplicate |= fb.handles[j] == fb.handles[i];
        if (!duplicate) { struct drm_gem_close c = {.handle = fb.handles[i]}; ioctl(fd, DRM_IOCTL_GEM_CLOSE, &c); }
    }
    close(fd);
    return result;
}
