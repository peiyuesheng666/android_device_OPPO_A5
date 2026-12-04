// SPDX-License-Identifier: Apache-2.0
// Bounded startup diagnostic. Counts real PMU cycles; never programs CPU clocks.
#include <linux/perf_event.h>
#include <sched.h>
#include <sys/syscall.h>
#include <time.h>

namespace {
static uint64_t AckClockNs(clockid_t clock) {
    timespec now{};
    if (clock_gettime(clock, &now)) return 0;
    return uint64_t(now.tv_sec) * 1000000000ULL + now.tv_nsec;
}
static std::string AckCpuProbe() {
    std::string report = "CPU diagnostic: PMU user cycles / thread CPU time; estimate only\n";
    for (const char* path : {"/sys/devices/system/cpu/online", "/proc/stat", "/proc/diskstats", "/proc/pressure/io"}) {
        std::string value;
        if (android::base::ReadFileToString(path, &value)) report += std::string(path) + ":\n" + value;
        else report += std::string(path) + " unavailable errno=" + std::to_string(errno) + "\n";
    }
    cpu_set_t original;
    if (sched_getaffinity(0, sizeof(original), &original))
        return report + "CPU diagnostic affinity unavailable errno=" + std::to_string(errno) + "\n";
    const uint64_t budget_start = AckClockNs(CLOCK_MONOTONIC);
    // PBAM00 has eight CPUs. Keep total wall time bounded even under contention.
    for (int cpu = 0; cpu < 8; ++cpu) {
        if (!CPU_ISSET(cpu, &original)) continue;
        if (AckClockNs(CLOCK_MONOTONIC) - budget_start > 250000000ULL) break;
        cpu_set_t one;
        CPU_ZERO(&one); CPU_SET(cpu, &one);
        if (sched_setaffinity(0, sizeof(one), &one)) continue;
        perf_event_attr attr{};
        attr.size = sizeof(attr); attr.type = PERF_TYPE_HARDWARE;
        attr.config = PERF_COUNT_HW_CPU_CYCLES;
        attr.disabled = 1; attr.pinned = 1; attr.exclude_kernel = 1; attr.exclude_hv = 1;
        attr.read_format = PERF_FORMAT_TOTAL_TIME_ENABLED | PERF_FORMAT_TOTAL_TIME_RUNNING;
        android::base::unique_fd counter(syscall(__NR_perf_event_open, &attr, 0, -1, -1, PERF_FLAG_FD_CLOEXEC));
        if (counter < 0) {
            report += "CPU" + std::to_string(cpu) + " PMU unavailable errno=" + std::to_string(errno) + "\n";
            continue;
        }
        if (ioctl(counter, PERF_EVENT_IOC_RESET, 0) || ioctl(counter, PERF_EVENT_IOC_ENABLE, 0)) {
            report += "CPU" + std::to_string(cpu) + " PMU enable failed errno=" + std::to_string(errno) + "\n";
            continue;
        }
        const uint64_t wall_start = AckClockNs(CLOCK_MONOTONIC);
        const uint64_t thread_start = AckClockNs(CLOCK_THREAD_CPUTIME_ID);
        volatile uint64_t work = 1;
        do {
            for (unsigned i = 0; i < 1024; ++i) work = work * 1664525 + 1013904223;
        } while (AckClockNs(CLOCK_MONOTONIC) - wall_start < 15000000ULL);
        const uint64_t thread_ns = AckClockNs(CLOCK_THREAD_CPUTIME_ID) - thread_start;
        const uint64_t wall_ns = AckClockNs(CLOCK_MONOTONIC) - wall_start;
        const int stopped = ioctl(counter, PERF_EVENT_IOC_DISABLE, 0);
        uint64_t values[3]{};
        const ssize_t n = read(counter, values, sizeof(values));
        report += "CPU" + std::to_string(cpu) + " cycles=" + std::to_string(values[0]) +
            " thread_ns=" + std::to_string(thread_ns) + " wall_ns=" + std::to_string(wall_ns) +
            " enabled_ns=" + std::to_string(values[1]) + " running_ns=" + std::to_string(values[2]);
        if (!stopped && n == sizeof(values) && thread_ns > 1000000 && values[0] &&
            values[1] && values[2] >= values[1] - values[1] / 20)
            report += " estimated_user_MHz=" + std::to_string(values[0] * 1000 / thread_ns);
        else report += " invalid PMU sample";
        report += "\n";
    }
    // PID1 must retain its original scheduling mask before continuing Android.
    if (sched_setaffinity(0, sizeof(original), &original)) {
        report += "CPU diagnostic affinity restore failed errno=" + std::to_string(errno) + "\n";
    }
    return report;
}
}
