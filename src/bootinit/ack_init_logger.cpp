// SPDX-License-Identifier: Apache-2.0
// A5 diagnostic second-stage init: retain its original kernel logger, while
// durably copying policy-setup messages before the normal fatal reboot path.
#include <android-base/logging.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstdio>
#include <cerrno>
#include <sys/stat.h>

extern "C" int __real_security_load_policy(void*, size_t);
extern "C" int __wrap_security_load_policy(void* policy, size_t size) {
    int result = __real_security_load_policy(policy, size);
    int saved = errno;
    int fd = open("/dev/pbam00-init-policy-log", O_WRONLY | O_APPEND | O_DSYNC | O_CLOEXEC | O_NOFOLLOW);
    if (fd >= 0) {
        dprintf(fd, "security_load_policy result=%d errno=%d\n", result, saved);
        android::base::SetLogger([fd](android::base::LogId id, android::base::LogSeverity severity,
                const char* tag, const char* file, unsigned int line, const char* message) {
            android::base::KernelLogger(id, severity, tag, file, line, message);
            struct stat st{};
            if (getpid() == 1 && fstat(fd, &st) == 0 && st.st_size < 256 * 1024)
                dprintf(fd, "%d %s %s:%u %.8192s\n", severity, tag ? tag : "", file ? file : "", line, message);
        });
    }
    errno = saved;
    return result;
}
