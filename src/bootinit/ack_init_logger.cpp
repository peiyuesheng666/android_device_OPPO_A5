// SPDX-License-Identifier: Apache-2.0
// A5 diagnostic second-stage init: retain its original kernel logger, while
// durably copying policy-setup messages before the normal fatal reboot path.
#include <android-base/logging.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstdio>
#include <cerrno>
#include <sys/stat.h>
#include <cstdarg>

static void PolicyPhase(const char* format, ...) {
    int saved = errno;
    int fd = open("/dev/pbam00-init-policy-log", O_WRONLY | O_APPEND | O_DSYNC | O_CLOEXEC | O_NOFOLLOW);
    if (fd >= 0) {
        va_list args;
        va_start(args, format);
        vdprintf(fd, format, args);
        va_end(args);
        close(fd);
    }
    errno = saved;
}

extern "C" int __real_security_setenforce(int);
extern "C" int __wrap_security_setenforce(int mode) {
    PolicyPhase("security_setenforce enter mode=%d\n", mode);
    int result = __real_security_setenforce(mode);
    PolicyPhase("security_setenforce leave result=%d errno=%d\n", result, errno);
    return result;
}
extern "C" int __real_selinux_android_restorecon(const char*, unsigned int);
extern "C" int __wrap_selinux_android_restorecon(const char* path, unsigned int flags) {
    PolicyPhase("restorecon enter path=%s flags=%u\n", path, flags);
    int result = __real_selinux_android_restorecon(path, flags);
    PolicyPhase("restorecon leave result=%d errno=%d\n", result, errno);
    return result;
}
extern "C" int __real_fexecve(int, char* const[], char* const[]);
extern "C" int __wrap_fexecve(int fd, char* const args[], char* const env[]) {
    PolicyPhase("fexecve enter argv0=%s fd=%d\n", args && args[0] ? args[0] : "", fd);
    int result = __real_fexecve(fd, args, env);
    PolicyPhase("fexecve leave result=%d errno=%d\n", result, errno);
    return result;
}

extern "C" int __real_security_load_policy(void*, size_t);
extern "C" int __wrap_security_load_policy(void* policy, size_t size) {
    int result = __real_security_load_policy(policy, size);
    int saved = errno;
    int fd = open("/dev/pbam00-init-policy-log", O_WRONLY | O_APPEND | O_DSYNC | O_CLOEXEC | O_NOFOLLOW);
    if (fd >= 0) {
        dprintf(fd, "security_load_policy result=%d errno=%d\n", result, saved);
        android::base::SetLogger([fd](android::base::LogId id, android::base::LogSeverity severity,
                const char* tag, const char* file, unsigned int line, const char* message) {
            struct stat st{};
            if (getpid() == 1 && fstat(fd, &st) == 0 && st.st_size < 256 * 1024)
                dprintf(fd, "%d %s %s:%u %.8192s\n", severity, tag ? tag : "", file ? file : "", line, message);
            android::base::KernelLogger(id, severity, tag, file, line, message);
        });
        PolicyPhase("policy logger installed\n");
    }
    errno = saved;
    return result;
}
