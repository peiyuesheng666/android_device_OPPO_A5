// SPDX-License-Identifier: Apache-2.0
// A.35 callers use the pre-tag LogMessage constructor and string/int file API.
#include <android-base/file.h>
#include <android-base/logging.h>
#include <android-base/unique_fd.h>
#include <string>
#include <string_view>

extern "C" void* _ZN7android4base10LogMessageC1EPKcjNS0_5LogIdENS0_11LogSeverityES3_i(
        void* self, const char* file, unsigned int line, android::base::LogId id,
        android::base::LogSeverity severity, const char* tag, int error);

extern "C" void* _ZN7android4base10LogMessageC1EPKcjNS0_5LogIdENS0_11LogSeverityEi(
        void* self, const char* file, unsigned int line, android::base::LogId id,
        android::base::LogSeverity severity, int error) {
    return _ZN7android4base10LogMessageC1EPKcjNS0_5LogIdENS0_11LogSeverityES3_i(
            self, file, line, id, severity, nullptr, error);
}

namespace android::base {
bool WriteStringToFd(const std::string& content, int fd) {
    return WriteStringToFd(std::string_view(content), borrowed_fd(fd));
}
}  // namespace android::base
