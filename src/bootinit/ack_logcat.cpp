// SPDX-License-Identifier: Apache-2.0
// A single real logcat reader, with a bounded and immediately written tail.
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <sys/prctl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <time.h>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {
constexpr size_t kMaximum = 512 * 1024;
constexpr size_t kRetained = 256 * 1024;
long long NowMs() {
    timespec t{};
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000LL + t.tv_nsec / 1000000;
}
constexpr char kServiceExpression[] =
    "QSEE|qsee|Key[Mm]aster|keymaster|[Kk]eystore|RPMB|[Ss]hutdown|powerctl|[Rr]eboot|"
    "[Ff]atal|FATAL|[Cc]ritical|[Aa]bort|CANNOT.LINK|SurfaceFlinger|surfaceflinger|composer|"
    "gralloc|[Aa]lloc|[Gg][Bb][Mm]|cros|HidlServiceManagement|Zygote|SystemServer|"
    "ActivityManager|BootAnimation|RenderEngine|Vulkan|Watchdog|SDM|BpfLoader|libbpf|security.maintenance";
bool ServiceLine(const char* message) {
    std::string lower(message);
    for (char& ch : lower) if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
    // A deliberate superset of the original message regexp: include all
    // casing variants, CANNOT*LINK and security*maintenance diagnostics.
    // Full multiline crash reports are retained by the unfiltered stream.
    static constexpr const char* terms[] = {
        "qsee", "keymaster", "keystore", "rpmb", "shutdown", "powerctl", "reboot",
        "fatal", "critical", "abort", "cannot", "surfaceflinger", "composer", "gralloc",
        "alloc", "gbm", "cros", "hidlservicemanagement", "zygote", "systemserver",
        "activitymanager", "bootanimation", "renderengine", "vulkan", "watchdog",
        "sdm", "bpfloader", "libbpf", "security"
    };
    for (const char* term : terms) if (strstr(lower.c_str(), term)) return true;
    return false;
}
bool WriteAll(int fd, const char* data, size_t size) {
    while (size) {
        const ssize_t n = write(fd, data, size);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) return false;
        data += n;
        size -= n;
    }
    return true;
}
bool Compact(int fd, off_t* size) {
    if (*size < static_cast<off_t>(kMaximum)) return true;
    std::vector<char> tail(kRetained);
    const off_t start = *size - kRetained;
    size_t read_bytes = 0;
    while (read_bytes < tail.size()) {
        const ssize_t n = pread(fd, tail.data() + read_bytes,
                                tail.size() - read_bytes, start + read_bytes);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) return false;
        read_bytes += n;
    }
    // Start at a whole line; leave the existing inode visible to collectors.
    const char* newline = static_cast<const char*>(memchr(tail.data(), '\n', tail.size()));
    const size_t skip = newline ? newline - tail.data() + 1 : 0;
    if (lseek(fd, 0, SEEK_SET) != 0 ||
        !WriteAll(fd, tail.data() + skip, tail.size() - skip) ||
        ftruncate(fd, tail.size() - skip)) return false;
    *size = tail.size() - skip;
    return true;
}
}

int main(int argc, char** argv) {
    if (argc < 3) return 64;
    const char* path = argv[1];
    if (strcmp(path, "/dev/pbam00-service-logs/services.txt") &&
        strcmp(path, "/dev/pbam00-service-logs/crash.txt") &&
        strcmp(path, "/dev/pbam00-service-logs/graphics.txt")) return 64;
    // Crash reports stay synchronous. General debug traffic is committed at
    // most 100 ms after a write, rather than forcing an eMMC transaction for
    // every noisy vendor message. The file tail is visible immediately.
    const bool synchronous = !strcmp(path, "/dev/pbam00-service-logs/crash.txt");
    const int fd = open(path, O_RDWR | O_CREAT | O_CLOEXEC | O_NOFOLLOW |
                        (synchronous ? O_DSYNC : 0), 0640);
    struct stat st{};
    if (fd < 0 || fstat(fd, &st) || !S_ISREG(st.st_mode) ||
        st.st_nlink != 1 || st.st_uid != getuid() || st.st_size > static_cast<off_t>(2 * kMaximum)) return 73;
    off_t size = st.st_size;
    if (!Compact(fd, &size) || lseek(fd, 0, SEEK_END) < 0) return 74;
    // Regexp message filters cannot keep up with legacy HAL error storms on
    // this CPU. Match the fixed A5 service keywords without a regexp engine.
    // Crash and graphics streams have no message filter.
    // A line-level service view is supplementary to the full crash stream.
    const char* expression = nullptr;
    std::vector<char*> args{const_cast<char*>("/system/bin/logcat")};
    for (int i = 2; i < argc; ++i) {
        if (!strcmp(argv[i], "-e")) {
            if (expression || i + 1 >= argc) return 64;
            expression = argv[++i];
        } else args.push_back(argv[i]);
    }
    args.push_back(nullptr);
    if (expression && strcmp(expression, kServiceExpression)) return 64;
    int stream[2];
    if (pipe2(stream, O_CLOEXEC)) return 74;
    const pid_t child = fork();
    if (child < 0) return 74;
    if (!child) {
        // Init kills the service group; also avoid an orphan if only this
        // supervisor exits. The logcat's original filters stay unchanged.
        const pid_t parent = getppid();
        if (prctl(PR_SET_PDEATHSIG, SIGTERM) || parent == 1 || getppid() != parent) _exit(74);
        close(stream[0]);
        if (dup2(stream[1], STDOUT_FILENO) < 0) _exit(74);
        close(stream[1]);
        close(fd);
        execv(args[0], args.data());
        _exit(71);
    }
    close(stream[1]);
    bool ok = true;
    bool dirty = false;
    long long last_sync = NowMs();
    char buffer[8192];
    std::string pending;
    auto append = [&](const char* data, size_t count) {
        if (size + static_cast<off_t>(count) > static_cast<off_t>(kMaximum)) {
            // Reach the exact bound, compact its tail, then append the rest.
            const size_t fit = kMaximum - size;
            if (!WriteAll(fd, data, fit)) return false;
            size += fit;
            if (!Compact(fd, &size)) return false;
            data += fit;
            count -= fit;
        }
        if (!WriteAll(fd, data, count)) return false;
        size += count;
        dirty = !synchronous;
        return true;
    };
    for (;;) {
        if (dirty && NowMs() - last_sync >= 100) {
            if (fdatasync(fd)) { ok = false; break; }
            dirty = false;
            last_sync = NowMs();
        }
        pollfd event{stream[0], POLLIN, 0};
        const int ready = poll(&event, 1, dirty ? 100 : -1);
        if (ready < 0 && errno == EINTR) continue;
        if (ready < 0) { ok = false; break; }
        if (!ready) continue;
        const ssize_t n = read(stream[0], buffer, sizeof(buffer));
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) { if (n < 0) ok = false; break; }
        if (!expression) {
            if (!append(buffer, n)) { ok = false; break; }
            continue;
        }
        pending.append(buffer, n);
        size_t end, begin = 0;
        std::string selected;
        while ((end = pending.find('\n', begin)) != std::string::npos) {
            const std::string line = pending.substr(begin, end - begin + 1);
            const char* message = strstr(line.c_str(), ": ");
            if (!message) message = line.c_str();
            else message += 2;
            if (ServiceLine(message)) selected += line;
            begin = end + 1;
        }
        pending.erase(0, begin);
        if (!selected.empty() && !append(selected.data(), selected.size())) { ok = false; break; }
        // Real liblog entries are bounded, including multiline formatting.
        if (!ok || pending.size() > 65536) { ok = false; break; }
    }
    close(stream[0]);
    if (dirty && fdatasync(fd)) ok = false;
    close(fd);
    if (!ok) kill(child, SIGTERM);
    int status;
    while (waitpid(child, &status, 0) < 0) { if (errno != EINTR) return 74; }
    return ok && WIFEXITED(status) ? WEXITSTATUS(status) : 74;
}
