// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <sys/mount.h>
#include <string>

// /proc/mounts combines VFS flags and filesystem-specific options. Convert
// VFS flags back into mount(2)'s flags argument without relaxing restrictions.
inline std::string PbAm00OverlayMountOptions(const char* data, unsigned long& flags) {
    std::string input = data ? data : "", output;
    for (size_t start = 0; start < input.size();) {
        size_t end = input.find(',', start);
        std::string option = input.substr(start, end == std::string::npos ? end : end - start);
        if (option == "nosuid") flags |= MS_NOSUID;
        else if (option == "nodev") flags |= MS_NODEV;
        else if (option == "noexec") flags |= MS_NOEXEC;
        else if (option == "noatime") { flags &= ~(MS_RELATIME | MS_STRICTATIME); flags |= MS_NOATIME; }
        else if (option == "relatime") { flags &= ~(MS_NOATIME | MS_STRICTATIME); flags |= MS_RELATIME; }
        else if (option == "strictatime") { flags &= ~(MS_NOATIME | MS_RELATIME); flags |= MS_STRICTATIME; }
        else if (option == "nodiratime") flags |= MS_NODIRATIME;
        else if (option == "sync") flags |= MS_SYNCHRONOUS;
        else if (option == "dirsync") flags |= MS_DIRSYNC;
        else if (option == "lazytime") flags |= MS_LAZYTIME;
        else if (option == "ro") flags |= MS_RDONLY;
        else if (option != "seclabel" && !option.empty()) {
            if (!output.empty()) output += ',';
            output += option;
        }
        if (end == std::string::npos) break;
        start = end + 1;
    }
    return output;
}
