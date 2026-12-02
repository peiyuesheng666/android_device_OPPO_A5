// SPDX-License-Identifier: Apache-2.0
// A5 diagnostic only. Bounded kernel perf-ring sampling, no application files.
// Emits one readiness line before enabling, then no output until disabled.
#include <errno.h>
#include <inttypes.h>
#include <linux/perf_event.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

#define STORE_SIZE (8U * 1024U * 1024U)
#define STACK_DEPTH 16

struct capture {
    struct perf_event_mmap_page *meta;
    unsigned char *ring, *store;
    size_t ring_size, used;
    uint64_t tail, lost_events, lost_records, other_records;
    int bad, full;
};

static uint64_t now_ns(void) {
    struct timespec t;
    if (clock_gettime(CLOCK_MONOTONIC, &t)) { perror("clock_gettime"); exit(8); }
    return (uint64_t)t.tv_sec * 1000000000ULL + (uint64_t)t.tv_nsec;
}

static int number(const char *s, long low, long high, long *v) {
    char *end = NULL;
    errno = 0;
    *v = strtol(s, &end, 10);
    return !errno && end != s && *end == '\0' && *v >= low && *v <= high;
}

static void ring_copy(struct capture *c, void *dst, uint64_t at, size_t size) {
    size_t pos = at & (c->ring_size - 1);
    size_t first = c->ring_size - pos;
    if (first > size) first = size;
    memcpy(dst, c->ring + pos, first);
    if (first < size) memcpy((unsigned char *)dst + first, c->ring, size - first);
}

static void drain(struct capture *c) {
    uint64_t head = __atomic_load_n(&c->meta->data_head, __ATOMIC_ACQUIRE);
    if (head < c->tail || head - c->tail > c->ring_size) { c->bad = 1; return; }
    while (c->tail < head) {
        struct perf_event_header h;
        if (head - c->tail < sizeof(h)) { c->bad = 1; break; }
        ring_copy(c, &h, c->tail, sizeof(h));
        if (h.size < sizeof(h) || h.size > c->ring_size || h.size > head - c->tail) {
            c->bad = 1; break;
        }
        if (h.type == PERF_RECORD_SAMPLE) {
            if (h.size > STORE_SIZE - c->used) { c->full = 1; break; }
            ring_copy(c, c->store + c->used, c->tail, h.size);
            c->used += h.size;
        } else if (h.type == PERF_RECORD_LOST) {
            uint64_t payload[2];
            if (h.size < sizeof(h) + sizeof(payload)) { c->bad = 1; break; }
            ring_copy(c, payload, c->tail + sizeof(h), sizeof(payload));
            c->lost_records++;
            c->lost_events += payload[1];
        } else {
            c->other_records++;
        }
        c->tail += h.size;
    }
    __atomic_store_n(&c->meta->data_tail, c->tail, __ATOMIC_RELEASE);
}

static uint64_t u64_at(const unsigned char *p) { uint64_t v; memcpy(&v, p, 8); return v; }
static uint32_t u32_at(const unsigned char *p) { uint32_t v; memcpy(&v, p, 4); return v; }

static int output_samples(struct capture *c, int callchain) {
    size_t off = 0;
    while (off < c->used) {
        struct perf_event_header h;
        memcpy(&h, c->store + off, sizeof(h));
        const unsigned char *p = c->store + off + sizeof(h);
        size_t minimum = sizeof(h) + 32 + (callchain ? 8 : 0);
        if (h.size < minimum || h.size > c->used - off) return 1;
        uint64_t nr = callchain ? u64_at(p + 32) : 0;
        if (nr > (h.size - minimum) / 8) return 1;
        printf("{\"type\":\"sample\",\"ip\":\"%" PRIx64 "\",\"pid\":%" PRIu32
               ",\"tid\":%" PRIu32 ",\"time_ns\":%" PRIu64 ",\"cpu\":%" PRIu32
               ",\"callchain\":[", u64_at(p), u32_at(p + 8), u32_at(p + 12),
               u64_at(p + 16), u32_at(p + 24));
        for (uint64_t i = 0; i < nr; ++i)
            printf("%s\"%" PRIx64 "\"", i ? "," : "", u64_at(p + 40 + i * 8));
        puts("]}");
        off += h.size;
    }
    return 0;
}

int main(int argc, char **argv) {
    long tid, duration = 12000, hz = 99, callchain = 0;
    if (argc < 2 || argc > 5 || !number(argv[1], 1, 2147483647, &tid) ||
        (argc > 2 && !number(argv[2], 100, 30000, &duration)) ||
        (argc > 3 && !number(argv[3], 1, 400, &hz)) ||
        (argc > 4 && !number(argv[4], 0, 1, &callchain))) {
        fprintf(stderr, "usage: %s TID [duration_ms 100..30000] [Hz 1..400] [callchain 0|1]\n", argv[0]);
        return 2;
    }
    struct perf_event_attr a = {0};
    a.type = PERF_TYPE_SOFTWARE; a.size = sizeof(a); a.config = PERF_COUNT_SW_CPU_CLOCK;
    a.freq = 1; a.sample_freq = (uint64_t)hz;
    a.sample_type = PERF_SAMPLE_IP | PERF_SAMPLE_TID | PERF_SAMPLE_TIME | PERF_SAMPLE_CPU;
    if (callchain) { a.sample_type |= PERF_SAMPLE_CALLCHAIN; a.sample_max_stack = STACK_DEPTH; }
    a.disabled = 1; a.exclude_kernel = 1; a.exclude_hv = 1; a.exclude_callchain_kernel = 1;
    a.use_clockid = 1; a.clockid = CLOCK_MONOTONIC; a.wakeup_events = 16;
    a.read_format = PERF_FORMAT_TOTAL_TIME_ENABLED | PERF_FORMAT_TOTAL_TIME_RUNNING;
    int fd = syscall(__NR_perf_event_open, &a, (pid_t)tid, -1, -1, 0);
    if (fd < 0) { perror("perf_event_open"); return 3; }
    size_t page = (size_t)sysconf(_SC_PAGESIZE), length = page * 17;
    struct capture c = {0};
    c.meta = mmap(NULL, length, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (c.meta == MAP_FAILED) { perror("mmap"); close(fd); return 4; }
    c.ring = (unsigned char *)c.meta + page; c.ring_size = page * 16;
    c.store = malloc(STORE_SIZE);
    if (!c.store) { perror("malloc"); munmap(c.meta, length); close(fd); return 4; }
    // Fault in the storage before the measured interval, with no output streaming.
    memset(c.store, 0, STORE_SIZE);
    puts("{\"type\":\"ready\",\"version\":1}"); fflush(stdout);
    int status = 0;
    uint64_t start = now_ns(), stop;
    if (ioctl(fd, PERF_EVENT_IOC_RESET, 0) || ioctl(fd, PERF_EVENT_IOC_ENABLE, 0)) {
        perror("enable"); free(c.store); munmap(c.meta, length); close(fd); return 5;
    }
    uint64_t deadline = start + (uint64_t)duration * 1000000ULL;
    struct timespec pause = { .tv_sec = 0, .tv_nsec = 10000000 };
    do {
        drain(&c);
        if (c.bad || c.full) break;
        while (nanosleep(&pause, NULL) && errno == EINTR) { }
    } while (now_ns() < deadline);
    if (ioctl(fd, PERF_EVENT_IOC_DISABLE, 0)) { perror("disable"); status = 5; }
    stop = now_ns();
    drain(&c); // Include records produced between the last polling drain and disable.
    uint64_t totals[3] = {0};
    ssize_t count = read(fd, totals, sizeof(totals));
    if (count != sizeof(totals)) { perror("read event totals"); status = 6; }
    printf("{\"type\":\"meta\",\"clock\":\"CLOCK_MONOTONIC\",\"tid\":%ld,\"requested_hz\":%ld,"
           "\"callchain_enabled\":%ld,\"max_stack\":%d,\"start_ns\":%" PRIu64 ",\"stop_ns\":%" PRIu64
           ",\"cpu_clock_count\":%" PRIu64 ",\"enabled_ns\":%" PRIu64 ",\"running_ns\":%" PRIu64
           ",\"lost_records\":%" PRIu64 ",\"lost_events\":%" PRIu64 ",\"other_records\":%" PRIu64
           ",\"bad_record\":%d,\"store_full\":%d}\n", tid, hz, callchain, STACK_DEPTH,
           start, stop, totals[0], totals[1], totals[2], c.lost_records, c.lost_events,
           c.other_records, c.bad, c.full);
    if (output_samples(&c, (int)callchain)) { fprintf(stderr, "bad buffered sample\n"); status = 6; }
    if (c.bad || c.full || c.lost_events) status = 6;
    free(c.store); munmap(c.meta, length); close(fd);
    return status;
}
