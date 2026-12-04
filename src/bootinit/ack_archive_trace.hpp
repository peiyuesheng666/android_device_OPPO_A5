// SPDX-License-Identifier: Apache-2.0
// Optional test input: reclaim exact cache copies already archived on the host.
#include <openssl/sha.h>
#include <sstream>

namespace {
[[maybe_unused]] std::string ReclaimArchivedAckFile(int cache, const std::string& path,
                                  const std::string& digest, off_t bytes) {
    if (digest.size() != SHA256_DIGEST_LENGTH * 2 ||
        digest.find_first_not_of("0123456789abcdef") != std::string::npos ||
        path.empty() || path.find_first_not_of("0123456789abcdefghijklmnopqrstuvwxyz-._/") != std::string::npos ||
        path.find("..") != std::string::npos || path.front() == '/' || bytes <= 0)
        return "archived cache plan invalid\n";
    struct stat parent{};
    if (fstat(cache, &parent)) return "cache archive stat failed\n";
    android::base::unique_fd folder(fcntl(cache, F_DUPFD_CLOEXEC, 0));
    size_t start = 0, slash;
    while ((slash = path.find('/', start)) != std::string::npos) {
        const std::string part = path.substr(start, slash - start);
        if (part.empty()) return "archived cache directory invalid\n";
        folder.reset(openat(folder, part.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW));
        struct stat st{};
        if (folder < 0 || fstat(folder, &st) || st.st_dev != parent.st_dev || st.st_uid)
            return path + " archive directory unavailable\n";
        start = slash + 1;
    }
    const std::string leaf = path.substr(start);
    android::base::unique_fd file(openat(folder, leaf.c_str(), O_RDONLY | O_CLOEXEC | O_NOFOLLOW));
    struct stat st{}, actual{};
    if (file < 0 || fstat(file, &st) || !S_ISREG(st.st_mode) || st.st_nlink != 1 ||
        st.st_size != bytes || st.st_dev != parent.st_dev || st.st_uid)
        return path + " archive file unavailable\n";
    SHA256_CTX sha;
    SHA256_Init(&sha);
    unsigned char buffer[64*1024], result[SHA256_DIGEST_LENGTH];
    ssize_t len;
    off_t total = 0;
    while ((len = read(file, buffer, sizeof(buffer))) > 0) {
        SHA256_Update(&sha, buffer, len); total += len;
    }
    SHA256_Final(result, &sha);
    char hex[SHA256_DIGEST_LENGTH*2+1];
    for (unsigned i = 0; i < sizeof(result); ++i) snprintf(hex+i*2, 3, "%02x", result[i]);
    if (len || total != st.st_size || digest != hex ||
        fstatat(folder, leaf.c_str(), &actual, AT_SYMLINK_NOFOLLOW) ||
        actual.st_dev != st.st_dev || actual.st_ino != st.st_ino || actual.st_size != st.st_size)
        return path + " archive mismatch; retained\n";
    if (unlinkat(folder, leaf.c_str(), 0) || fsync(folder))
        return path + " archive reclaim failed\n";
    return path + " host archive verified; reclaimed " + std::to_string(bytes) + " bytes\n";
}
std::string ReclaimArchivedAckTraces(int cache) {
    std::string report;
#ifdef PBAM00_ACK_ARCHIVED_CACHE
    std::istringstream plan(PBAM00_ACK_ARCHIVED_CACHE);
    std::string digest, path;
    unsigned count = 0;
    while (plan >> digest >> path) {
        if (++count > 8 || path.size() != 63 || path.compare(0, 11, "a5-pixelos-") ||
            path.compare(47, 16, "/late-kernel.bin") ||
            path.substr(11, 36).find_first_not_of("0123456789abcdef-") != std::string::npos) {
            report += "archived trace plan invalid\n"; break;
        }
        report += ReclaimArchivedAckFile(cache, path, digest, 8*1024*1024);
    }
#endif
#ifdef PBAM00_ACK_ARCHIVED_CACHE_RESOURCES
    std::istringstream resources(PBAM00_ACK_ARCHIVED_CACHE_RESOURCES);
    std::string resource_digest, resource_path;
    off_t resource_bytes;
    unsigned resource_count = 0;
    while (resources >> resource_digest >> resource_bytes >> resource_path) {
        const bool policy = resource_path.compare(0, 14, "a5-ack-policy-") == 0;
        const std::string prefix = policy ? "a5-ack-policy-" : "a5-ack-graphics-";
        const size_t hash_end = prefix.size() + 64;
        const std::string suffix = resource_path.size() >= hash_end ? resource_path.substr(hash_end) : "";
        const bool allowed_suffix = policy ?
            (suffix == "/upper/etc/selinux/vendor_sepolicy.cil" ||
             suffix == "/upper/etc/selinux/precompiled_sepolicy" ||
             suffix == "/upper/etc/selinux/precompiled_sepolicy.plat_sepolicy_and_mapping.sha256" ||
             suffix == "/upper/etc/selinux/precompiled_sepolicy.system_ext_sepolicy_and_mapping.sha256" ||
             suffix == "/upper/etc/selinux/precompiled_sepolicy.product_sepolicy_and_mapping.sha256") :
            (suffix == "/upper/lib64/hw/vulkan.lvp.so" ||
             suffix == "/upper/lib64/hw/vulkan.pastel.so" ||
             suffix == "/upper/lib64/libgallium_dri.so" ||
             suffix == "/upper/lib/libgallium_dri.so");
        if (++resource_count > 32 || resource_path.size() < hash_end ||
            resource_path.compare(0, prefix.size(), prefix) ||
            resource_path.substr(prefix.size(), 64).find_first_not_of("0123456789abcdef") != std::string::npos ||
            !allowed_suffix || resource_bytes <= 0 || resource_bytes > 128*1024*1024) {
            report += "archived graphics/policy resource plan invalid\n"; break;
        }
        report += ReclaimArchivedAckFile(cache, resource_path, resource_digest, resource_bytes);
    }
#endif
    (void)cache;
    return report;
}
}
