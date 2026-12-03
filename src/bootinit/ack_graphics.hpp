// SPDX-License-Identifier: Apache-2.0
// A hash-pinned boot resource supplies an ephemeral vendor view for ACK probes.
// The physical vendor, system, recovery and userdata partitions are untouched.
#pragma once
#include <cstdint>
#include <vector>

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
    if (mkdir(stage.c_str(), 0700) ||
        mount("tmpfs", stage.c_str(), "tmpfs", MS_NOSUID | MS_NODEV, "mode=0700,size=192m")) return false;
    constexpr char stage_context[] = "u:object_r:overlayfs_file:s0";
    if (setxattr(stage.c_str(), "security.selinux", stage_context, sizeof(stage_context), 0)) return false;
    const std::string upper = stage + "/upper", work = stage + "/work";
    if (mkdir(upper.c_str(), 0755) || mkdir(work.c_str(), 0700)) return false;
    if (setxattr(work.c_str(), "security.selinux", stage_context, sizeof(stage_context), 0)) return false;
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
        android::base::unique_fd fd(open((upper + "/" + file.path).c_str(),
            O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, file.mode));
        if (fd < 0 || !android::base::WriteFully(fd, file.data, file.size) || fchmod(fd, file.mode) ||
            fsetxattr(fd, "security.selinux", file.context.c_str(), file.context.size() + 1, 0)) return false;
    }
    ack_graphics_ready = true;
    report += "native ACK graphics overlay staged, files=" + std::to_string(files.size()) +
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
    const std::string options = "lowerdir=/vendor,upperdir=" + std::string(ack_graphics_stage) + "/upper,workdir=" + std::string(ack_graphics_stage) + "/work";
    if (mount("overlay", "/vendor", "overlay", MS_RDONLY | MS_NOSUID | MS_NODEV, options.c_str())) return false;
    report += "native ACK graphics overlay mounted after configuration staging; no vendor child binds\n";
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
