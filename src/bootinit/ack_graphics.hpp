// SPDX-License-Identifier: Apache-2.0
// A hash-pinned boot resource supplies an ephemeral vendor view for ACK probes.
// The physical vendor, system, recovery and userdata partitions are untouched.
#pragma once
#include <cstdint>
#include <vector>
#include <sys/vfs.h>
#include <linux/magic.h>
#include "ack_overlay_mount.hpp"

#ifdef PBAM00_ACK_GRAPHICS_BUNDLE
extern "C" const unsigned char pbam00_ack_graphics_start[];
extern "C" const unsigned char pbam00_ack_graphics_end[];
namespace {
static bool ack_graphics_ready;
static constexpr char ack_graphics_stage[] = "/dev/pbam00-ack-graphics";
struct AckGraphicsFile {
    std::string path;
    std::string context;
    mode_t mode;
    const unsigned char* data;
    size_t size;
};
bool PrepareAckGraphics(std::string& report) {
    const unsigned char* cursor = pbam00_ack_graphics_start;
    const unsigned char* end = pbam00_ack_graphics_end;
    auto take = [&](void* value, size_t size) {
        if (size > static_cast<size_t>(end - cursor)) return false;
        memcpy(value, cursor, size); cursor += size; return true;
    };
    char magic[8]; uint32_t count = 0, renderer = 0;
    if (!take(magic, sizeof(magic)) || memcmp(magic, "A5GFX001", 8) ||
        !take(&count, 4) || !take(&renderer, 4) || count == 0 || count > 96 || renderer > 1) return false;
    std::vector<AckGraphicsFile> files;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t path_size = 0, context_size = 0, mode = 0; uint64_t size = 0;
        if (!take(&path_size, 4) || !take(&context_size, 4) || !take(&mode, 4) || !take(&size, 8) ||
            path_size < 8 || path_size > 240 || context_size == 0 || context_size > 120 ||
            (mode != 0644 && mode != 0755) || size > 128 * 1024 * 1024 ||
            path_size + context_size + size > static_cast<size_t>(end - cursor)) return false;
        std::string path(reinterpret_cast<const char*>(cursor), path_size); cursor += path_size;
        std::string context(reinterpret_cast<const char*>(cursor), context_size); cursor += context_size;
        if (path.compare(0, 7, "vendor/") || path.find("..") != std::string::npos ||
            path.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789@._-/+") != std::string::npos ||
            context.compare(0, 11, "u:object_r:") || context.find('\0') != std::string::npos) return false;
        files.push_back({path.substr(7), context, static_cast<mode_t>(mode), cursor, static_cast<size_t>(size)});
        cursor += size;
    }
    if (cursor != end) return false;
    const std::string& stage = ack_graphics_stage;
    // ext4 stores the raw SELinux xattrs before policy loading. tmpfs inodes
    // created here instead resolved to tmpfs:s0 after the first policy load.
    // Reuse only this resource's private directory, checking each file's bytes.
    const std::string stored = "/cache/a5-ack-graphics-" PBAM00_ACK_GRAPHICS_BUNDLE_SHA256;
    android::base::unique_fd cache(open("/cache", O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW));
    struct statfs space{};
    uint64_t resource_bytes = 0;
    for (const auto& file : files) resource_bytes += file.size;
    if (cache < 0 || fstatfs(cache, &space) || space.f_type != EXT4_SUPER_MAGIC) return false;
    bool created = mkdir(stored.c_str(), 0700) == 0;
    if (!created && errno != EEXIST) return false;
    android::base::unique_fd stored_fd(open(stored.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW));
    struct stat cache_stat{}, stored_stat{};
    if (stored_fd < 0 || fstat(cache, &cache_stat) || fstat(stored_fd, &stored_stat) ||
        cache_stat.st_dev != stored_stat.st_dev || stored_stat.st_uid ||
        (stored_stat.st_mode & 0777) != 0700) return false;
    // Metadata services run without root and cannot use ext4 reserved blocks.
    // Keep at least 16MiB of ordinary-user space after a fresh resource copy.
    if (static_cast<uint64_t>(space.f_bavail) * space.f_bsize <
            (created ? resource_bytes : 0) + 16 * 1024 * 1024) {
        if (created) rmdir(stored.c_str());
        errno = ENOSPC; return false;
    }
    if (mkdir(stage.c_str(), 0700) || mount(stored.c_str(), stage.c_str(), nullptr, MS_BIND, nullptr)) return false;
    constexpr char stage_context[] = "u:object_r:overlayfs_file:s0";
    if (setxattr(stage.c_str(), "security.selinux", stage_context, sizeof(stage_context), 0)) return false;
    const std::string upper = stage + "/upper";
    if (mkdir(upper.c_str(), 0755) && errno != EEXIST) return false;
    auto label_dir = [&](const std::string& target, const std::string& original) {
        char label[256];
        ssize_t size = getxattr(original.c_str(), "security.selinux", label, sizeof(label));
        if (size <= 0) return false;
        return setxattr(target.c_str(), "security.selinux", label, size, 0) == 0;
    };
    if (!label_dir(upper, "/vendor")) return false;
    for (const auto& file : files) {
        for (size_t pos = file.path.find('/'); pos != std::string::npos; pos = file.path.find('/', pos + 1)) {
            const std::string relative = file.path.substr(0, pos), target = upper + "/" + relative;
            if (mkdir(target.c_str(), 0755) && errno != EEXIST) return false;
            if (!label_dir(target, "/vendor/" + relative)) return false;
        }
        const std::string target = upper + "/" + file.path;
        android::base::unique_fd fd(open(target.c_str(), O_RDWR | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, file.mode));
        if (fd < 0 && errno == EEXIST) {
            fd.reset(open(target.c_str(), O_RDWR | O_NOFOLLOW | O_CLOEXEC));
            struct stat existing{};
            if (fd < 0 || fstat(fd, &existing) || !S_ISREG(existing.st_mode) ||
                existing.st_dev != cache_stat.st_dev || existing.st_nlink != 1 ||
                existing.st_size != static_cast<off_t>(file.size)) return false;
            unsigned char buffer[16384];
            for (size_t offset = 0; offset < file.size;) {
                size_t wanted = std::min(sizeof(buffer), file.size - offset);
                if (pread(fd, buffer, wanted, offset) != static_cast<ssize_t>(wanted) ||
                    memcmp(buffer, file.data + offset, wanted)) { errno = EINVAL; return false; }
                offset += wanted;
            }
        } else if (fd < 0 || !android::base::WriteFully(fd, file.data, file.size)) return false;
        if (fchmod(fd, file.mode) || fsetxattr(fd, "security.selinux", file.context.c_str(),
            file.context.size() + 1, 0) || fsync(fd)) return false;
    }
    if (fsync(stored_fd) || syncfs(cache)) return false;
    ack_graphics_ready = true;
    report += "native ACK graphics ext4 xattrs staged, files=" + std::to_string(files.size()) +
        (renderer ? "; SwiftShader CPU diagnostic, GPU unverified\n" : "; external renderer\n");
    return true;
}
bool AckGraphicsConfig(const char* path, const std::string& content) {
    if (!ack_graphics_ready || strncmp(path, "/vendor/", 8)) return false;
    const std::string relative = path + 8;
    for (size_t pos = relative.find('/'); pos != std::string::npos; pos = relative.find('/', pos + 1)) {
        const std::string parent = relative.substr(0, pos), target = std::string(ack_graphics_stage) + "/upper/" + parent;
        if (mkdir(target.c_str(), 0755) && errno != EEXIST) return false;
        char label[256];
        ssize_t size = getxattr(("/vendor/" + parent).c_str(), "security.selinux", label, sizeof(label));
        if (size <= 0 || setxattr(target.c_str(), "security.selinux", label, size, 0)) return false;
    }
    std::string target = std::string(ack_graphics_stage) + "/upper/" + relative;
    char label[256];
    ssize_t size = getxattr(path, "security.selinux", label, sizeof(label));
    if (size <= 0) return false;
    android::base::unique_fd fd(open(target.c_str(), O_CREAT | O_TRUNC | O_WRONLY | O_CLOEXEC | O_NOFOLLOW, 0444));
    return fd >= 0 && android::base::WriteStringToFd(content, fd) && fchmod(fd, 0444) == 0 &&
        fsetxattr(fd, "security.selinux", label, size, 0) == 0;
}
bool MountAckGraphics(std::string& report) {
    if (!ack_graphics_ready) return true;
    // Both layers are immutable while mounted; no writable overlay/work dir
    // is needed for this startup diagnostic.
    const std::string options = "lowerdir=" + std::string(ack_graphics_stage) + "/upper:/vendor";
    // Match the mounted vendor's security flags. Adding NOSUID to a vendor
    // originally mounted without it prevents legitimate SELinux domain exec
    // transitions (including Android's mandatory BoringSSL self-test).
    std::string mounts;
    unsigned long flags = 0;
    bool found = false;
    if (!android::base::ReadFileToString("/proc/mounts", &mounts, true)) return false;
    for (const auto& line : android::base::Split(mounts, "\n")) {
        const auto bits = android::base::Split(line, " ");
        if (bits.size() < 4 || bits[1] != "/vendor") continue;
        if (found || bits[2] != "ext4") { errno = EINVAL; return false; }
        PbAm00OverlayMountOptions(bits[3].c_str(), flags);
        report += "native ACK graphics original vendor options=" + bits[3] + "\n";
        found = true;
    }
    if (!found || !(flags & MS_RDONLY)) { errno = EINVAL; return false; }
    if (mount("overlay", "/vendor", "overlay", flags, options.c_str())) return false;
    report += "native ACK graphics overlay mounted with original vendor VFS flags; no vendor child binds\n";
    return true;
}
}
#else
namespace {
static constexpr bool ack_graphics_ready = false;
bool PrepareAckGraphics(std::string&) { return true; }
bool AckGraphicsConfig(const char*, const std::string&) { return false; }
bool MountAckGraphics(std::string&) { return true; }
}
#endif
