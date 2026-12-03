// SPDX-License-Identifier: Apache-2.0
// PBAM00 boot-only setup, immediately before the real SELinux setup exec.
#include <android-base/unique_fd.h>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <linux/magic.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <sys/vfs.h>
#include <sys/xattr.h>
#include <unistd.h>

#include "ack_stage.hpp"

extern "C" int __real_execv(const char*, char* const[]);

namespace {
int Fail(const char* operation) {
    const int error = errno;
    std::fprintf(stderr, "PBAM00_METADATA failed %s: %s\n", operation, std::strerror(error));
    errno = error;
    return -1;
}

int PrepareSensorsMountpoint() {
    android::base::unique_fd mount_root(open("/mnt", O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC));
    if (mount_root < 0) return Fail("open mnt for sensors");
    struct statfs filesystem {};
    if (fstatfs(mount_root, &filesystem) != 0) return Fail("stat mnt for sensors");
    if (filesystem.f_type != TMPFS_MAGIC) {
        errno = ENODEV;
        return Fail("mnt is not tmpfs");
    }
    if (mkdirat(mount_root, "sns", 0755) != 0 && errno != EEXIST)
        return Fail("mkdir mnt sns");
    struct stat sns {};
    if (fstatat(mount_root, "sns", &sns, AT_SYMLINK_NOFOLLOW) != 0 || !S_ISDIR(sns.st_mode))
        return Fail("validate mnt sns");
    constexpr char context[] = "u:object_r:persist_file:s0";
    android::base::unique_fd sns_fd(openat(mount_root, "sns", O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC));
    if (sns_fd < 0) return Fail("open mnt sns");
    if (fsetxattr(sns_fd, "security.selinux", context, sizeof(context), 0) != 0 &&
        errno != ENOTSUP && errno != EOPNOTSUPP)
        return Fail("label mnt sns");
    std::fprintf(stderr, "PBAM00_SENSORS_MOUNTPOINT ready=/mnt/sns\n");
    return 0;
}

int PrepareMetadata() {
    // cache is an explicit non-formattable first_stage_mount in A5 fstab.
    android::base::unique_fd cache(open("/cache", O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC));
    if (cache < 0) return Fail("open cache");
    struct statfs filesystem {};
    if (fstatfs(cache, &filesystem) != 0) return Fail("stat cache filesystem");
    if (filesystem.f_type != EXT4_SUPER_MAGIC) {
        errno = ENODEV;
        return Fail("cache is not the mounted ext4 backend");
    }
    if (mkdirat(cache, "metadata", 0775) != 0 && errno != EEXIST) return Fail("mkdir cache metadata");
    android::base::unique_fd source(openat(cache, "metadata", O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC));
    if (source < 0) return Fail("open cache metadata");
    if (fchown(source, 0, 1000) != 0 || fchmod(source, 0775) != 0) return Fail("cache metadata ownership");
    constexpr char context[] = "u:object_r:metadata_file:s0";
    if (fsetxattr(source, "security.selinux", context, sizeof(context), 0) != 0) return Fail("cache metadata label");

    // The system root already provides this mount point. Never alter its
    // directory, permissions or files on the read-only C17/PixelOS system.
    android::base::unique_fd destination(open("/metadata", O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC));
    if (destination < 0) return Fail("existing metadata mount point");
    struct stat from {}, to {};
    if (fstat(source, &from) != 0 || fstat(destination, &to) != 0) return Fail("stat metadata paths");
    if (from.st_dev != to.st_dev || from.st_ino != to.st_ino) {
        if (mount("/cache/metadata", "/metadata", nullptr, MS_BIND | MS_REC, nullptr) != 0) return Fail("bind metadata");
    }
    if (stat("/metadata", &to) != 0 || from.st_dev != to.st_dev || from.st_ino != to.st_ino) {
        errno = EIO;
        return Fail("metadata bind identity");
    }
    std::fprintf(stderr, "PBAM00_METADATA ready backend=/cache/metadata before=selinux_setup\n");
    return 0;
}
}  // namespace

extern "C" int __wrap_execv(const char* path, char* const argv[]) {
    if (path && argv && argv[0] && argv[1] && std::strcmp(path, "/system/bin/init") == 0 &&
        std::strcmp(argv[1], "selinux_setup") == 0) {
        if (PrepareSensorsMountpoint() != 0 || PrepareMetadata() != 0) return -1;
        PrepareAckStage();
    }
    return __real_execv(path, argv);
}
