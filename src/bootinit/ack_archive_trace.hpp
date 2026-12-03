// SPDX-License-Identifier: Apache-2.0
// Optional test input: reclaim only exact, host-archived kernel trace copies.
#include <openssl/sha.h>
#include <sstream>

namespace {
std::string ReclaimArchivedAckTraces(int cache) {
    std::string report;
#ifdef PBAM00_ACK_ARCHIVED_CACHE
    std::istringstream plan(PBAM00_ACK_ARCHIVED_CACHE);
    std::string digest, path;
    unsigned count = 0;
    while (plan >> digest >> path) {
        if (++count > 8 || digest.size() != SHA256_DIGEST_LENGTH * 2 ||
            digest.find_first_not_of("0123456789abcdef") != std::string::npos ||
            path.size() != 63 || path.compare(0, 11, "a5-pixelos-") ||
            path.compare(47, 16, "/late-kernel.bin") ||
            path.substr(11, 36).find_first_not_of("0123456789abcdef-") != std::string::npos) {
            report += "archived trace plan invalid\n";
            break;
        }
        const std::string dir = path.substr(0, 47);
        android::base::unique_fd folder(openat(cache, dir.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW));
        if (folder < 0) { report += path + " archive directory absent\n"; continue; }
        android::base::unique_fd file(openat(folder, "late-kernel.bin", O_RDONLY | O_CLOEXEC | O_NOFOLLOW));
        struct stat st{}, actual{}, parent{};
        if (file < 0 || fstat(file, &st) || fstat(cache, &parent) || !S_ISREG(st.st_mode) ||
            st.st_nlink != 1 || st.st_size != 8*1024*1024 || st.st_dev != parent.st_dev) {
            report += path + " archive file unavailable\n"; continue;
        }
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
            fstatat(folder, "late-kernel.bin", &actual, AT_SYMLINK_NOFOLLOW) ||
            actual.st_dev != st.st_dev || actual.st_ino != st.st_ino || actual.st_size != st.st_size) {
            report += path + " archive mismatch; retained\n"; continue;
        }
        if (unlinkat(folder, "late-kernel.bin", 0) || fsync(folder))
            report += path + " archive reclaim failed\n";
        else
            report += path + " host archive verified; reclaimed 8388608 bytes\n";
    }
#else
    (void)cache;
#endif
    return report;
}
}
