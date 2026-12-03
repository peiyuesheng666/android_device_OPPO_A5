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
#include <sys/xattr.h>
#include <sys/syscall.h>
#include <openssl/sha.h>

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
    struct stat st{};
    char label[256] = {}, domain[256] = {};
    ssize_t label_size = fgetxattr(fd, "security.selinux", label, sizeof(label)-1);
    int current = open("/proc/self/attr/current", O_RDONLY | O_CLOEXEC);
    if (current >= 0) { read(current, domain, sizeof(domain)-1); close(current); }
    SHA256_CTX hash;
    SHA256_Init(&hash);
    unsigned char buffer[16384], digest[SHA256_DIGEST_LENGTH];
    off_t offset = 0;
    ssize_t bytes;
    while ((bytes = pread(fd, buffer, sizeof(buffer), offset)) > 0) {
        SHA256_Update(&hash, buffer, bytes);
        offset += bytes;
    }
    SHA256_Final(digest, &hash);
    char hex[2*SHA256_DIGEST_LENGTH+1];
    for (unsigned i=0; i<SHA256_DIGEST_LENGTH; i++) snprintf(hex+2*i, 3, "%02x", digest[i]);
    if (fstat(fd, &st) == 0)
        PolicyPhase("exec fd size=%lld read=%lld sha256=%s label_len=%zd label=%s current=%s\n",
                    static_cast<long long>(st.st_size), static_cast<long long>(offset), hex, label_size, label, domain);
#ifdef PBAM00_ACK_INIT_EXECVEAT
    PolicyPhase("exec handoff via execveat AT_EMPTY_PATH\n");
    int result = syscall(__NR_execveat, fd, "", args, env, AT_EMPTY_PATH);
#else
    int result = __real_fexecve(fd, args, env);
#endif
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
