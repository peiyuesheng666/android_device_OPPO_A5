// SPDX-License-Identifier: Apache-2.0
// Keep the real platform logcat, with its stdout flush after each message.
// One continuous reader avoids periodically writing the same log history.
#include <fcntl.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstdio>
#include <cstring>
#include <vector>

int main(int argc, char** argv) {
    if (argc < 3) return 64;
    const char* path = argv[1];
    if (strcmp(path, "/dev/pbam00-service-logs/services.txt") &&
        strcmp(path, "/dev/pbam00-service-logs/crash.txt") &&
        strcmp(path, "/dev/pbam00-service-logs/graphics.txt")) return 64;
    const int fd = open(path, O_WRONLY | O_CREAT | O_APPEND | O_CLOEXEC | O_NOFOLLOW | O_DSYNC, 0640);
    struct stat st{};
    if (fd < 0 || fstat(fd, &st) || !S_ISREG(st.st_mode) || st.st_nlink != 1 || st.st_uid != getuid()) return 73;
    // Hard reset may precede normal exit: bound storage, flush each new entry.
    constexpr rlim_t maximum = 512 * 1024;
    struct rlimit limit{maximum, maximum};
    if (setrlimit(RLIMIT_FSIZE, &limit) || dup2(fd, STDOUT_FILENO) < 0) return 74;
    close(fd);
    std::vector<char*> args{const_cast<char*>("/system/bin/logcat")};
    for (int i = 2; i < argc; ++i) args.push_back(argv[i]);
    args.push_back(nullptr);
    execv(args[0], args.data());
    perror("PBAM00 continuous logcat exec");
    return 71;
}
