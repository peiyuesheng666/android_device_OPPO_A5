// SPDX-License-Identifier: Apache-2.0
#include <linux/loop.h>
#include <sys/ioctl.h>
#include <sys/statvfs.h>

namespace {
// Use private temporary device nodes while first-stage ueventd is not running.
static int TraceDevice(const char* path, mode_t type, dev_t dev, int flags) {
    if (mknod(path, type | 0600, dev) != 0) return -1;
    int fd = open(path, flags | O_CLOEXEC | O_NOFOLLOW);
    int error = errno;
    unlink(path);
    errno = error;
    return fd;
}
static bool StartCacheTrace(const std::string& dir) {
    struct statvfs space{};
    if (statvfs(dir.c_str(), &space) != 0) return false;
    if (uint64_t(space.f_bavail) * space.f_frsize < 32U*1024*1024) { errno = ENOSPC; return false; }
    const std::string path = dir + "/late-kernel.bin";
    android::base::unique_fd file(open(path.c_str(), O_RDWR|O_CREAT|O_EXCL|O_CLOEXEC|O_NOFOLLOW,0600));
    static constexpr off_t bytes = 8*1024*1024;
    if (file < 0 || fallocate(file, 0, 0, bytes) || fsync(file)) return false;
    android::base::unique_fd directory(open(dir.c_str(), O_RDONLY|O_DIRECTORY|O_CLOEXEC|O_NOFOLLOW));
    if (directory < 0 || fsync(directory)) return false;
    android::base::unique_fd control(TraceDevice("/dev/.pbam00-loopctl", S_IFCHR, makedev(10,237), O_RDWR));
    if (control < 0) return false;
    int idx = ioctl(control, LOOP_CTL_GET_FREE);
    if (idx < 0) return false;
    // The loop number can differ from the minor when partitions are enabled.
    std::string sysdev;
    if (!android::base::ReadFileToString("/sys/class/block/loop"+std::to_string(idx)+"/dev", &sysdev)) return false;
    unsigned int ma=0, mi=0;
    if (sscanf(sysdev.c_str(), "%u:%u", &ma, &mi)!=2 || ma!=7) { errno=ENODEV; return false; }
    android::base::unique_fd loop(TraceDevice("/dev/.pbam00-traceloop", S_IFBLK, makedev(ma,mi), O_RDWR));
    if (loop < 0) return false;
    struct loop_config config{};
    config.fd=file.get(); config.info.lo_flags=LO_FLAGS_AUTOCLEAR;
    if (ioctl(loop, LOOP_CONFIGURE, &config)) return false;
    struct stat st{};
    struct loop_info64 bound{};
    if (ioctl(loop, LOOP_GET_STATUS64, &bound) || fstat(file, &st)) return false;
    if (bound.lo_inode!=st.st_ino || bound.lo_device!=st.st_dev || bound.lo_offset ||
        st.st_size!=bytes || !S_ISREG(st.st_mode) || st.st_nlink!=1) { errno=EINVAL; return false; }
    android::base::unique_fd sink(open("/sys/kernel/a5_cache_trace/loop_fd",O_WRONLY|O_CLOEXEC));
    return sink>=0 && android::base::WriteStringToFd(std::to_string(loop.get()), sink);
}
}
