// SPDX-License-Identifier: Apache-2.0
// A5 A.35 TFTP sockaddr_msm_ipc ABI, carried over the real QRTR transport.
#include <android/log.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/qrtr.h>
#include <poll.h>
#include <pthread.h>
#include <stdint.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

struct legacy_addr {
    uint16_t family, reserved;
    uint8_t type, pad[3];
    uint32_t first, second, trailing;
};
_Static_assert(sizeof(struct legacy_addr) == 20, "A.35 TFTP address ABI");
#define MAX_FD 4096
static unsigned char legacy_fd[MAX_FD];
static unsigned char service_fd[MAX_FD];
static struct legacy_addr service_address[MAX_FD];
static pthread_mutex_t fd_lock = PTHREAD_MUTEX_INITIALIZER;

static int tracked(int fd) {
    int yes = 0;
    pthread_mutex_lock(&fd_lock);
    if (fd >= 0 && fd < MAX_FD) yes = legacy_fd[fd];
    pthread_mutex_unlock(&fd_lock);
    return yes;
}

int socket(int family, int type, int protocol) {
    int fd = syscall(__NR_socket, family == 27 ? AF_QIPCRTR : family, type, protocol);
    if (fd >= 0 && family == 27) {
        if (fd >= MAX_FD) { syscall(__NR_close, fd); errno = EMFILE; return -1; }
        pthread_mutex_lock(&fd_lock);
        legacy_fd[fd] = 1;
        pthread_mutex_unlock(&fd_lock);
    }
    return fd;
}

int close(int fd) {
    pthread_mutex_lock(&fd_lock);
    if (fd >= 0 && fd < MAX_FD) {
        legacy_fd[fd] = 0;
        service_fd[fd] = 0;
    }
    int rc = syscall(__NR_close, fd);
    pthread_mutex_unlock(&fd_lock);
    return rc;
}

static int endpoint(const struct sockaddr *address, socklen_t length,
                    struct sockaddr_qrtr *qrtr) {
    if (!address || length < sizeof(struct legacy_addr)) { errno = EINVAL; return -1; }
    const struct legacy_addr *old = (const void *)address;
    if (old->family != 27 || old->type != 2) { errno = EAFNOSUPPORT; return -1; }
    *qrtr = (struct sockaddr_qrtr){.sq_family=AF_QIPCRTR,
        .sq_node=old->first, .sq_port=old->second};
    return 0;
}

static int announce_service(int fd, const struct legacy_addr *old) {
    struct sockaddr_qrtr local = {.sq_family=AF_QIPCRTR};
    socklen_t size = sizeof(local);
    if (syscall(__NR_getsockname, fd, &local, &size) < 0) return -1;
    // QRTR binds to an endpoint and announces its name through the name server.
    if (syscall(__NR_bind, fd, &local, size) < 0) return -1;
    size = sizeof(local);
    if (syscall(__NR_getsockname, fd, &local, &size) < 0) return -1;
    struct qrtr_ctrl_pkt packet = {.cmd=QRTR_TYPE_NEW_SERVER};
    packet.server.service = old->first;
    packet.server.instance = old->second;
    packet.server.node = local.sq_node;
    packet.server.port = local.sq_port;
    local.sq_port = QRTR_PORT_CTRL;
    ssize_t sent = syscall(__NR_sendto, fd, &packet, sizeof(packet), 0, &local, sizeof(local));
    if (sent < 0) return -1;
    if (sent != sizeof(packet)) { errno = EIO; return -1; }
    __android_log_print(ANDROID_LOG_INFO, "A5TFTP-QRTR", "registered service=%u instance=%u node=%u port=%u",
        old->first, old->second, packet.server.node, packet.server.port);
    return 0;
}

int bind(int fd, const struct sockaddr *address, socklen_t length) {
    if (!tracked(fd)) return syscall(__NR_bind, fd, address, length);
    if (!address || length < sizeof(struct legacy_addr)) { errno = EINVAL; return -1; }
    const struct legacy_addr *old = (const void *)address;
    if (old->family != 27 || old->type != 1) { errno = EAFNOSUPPORT; return -1; }
    if (announce_service(fd, old)) return -1;
    pthread_mutex_lock(&fd_lock);
    service_address[fd] = *old;
    service_fd[fd] = 1;
    pthread_mutex_unlock(&fd_lock);
    return 0;
}

/* A new QRTR controller resets previously opened ports with ENETRESET.
 * The legacy router had a different restart protocol. Recreate the actual
 * listener and announce its service again, keeping the daemon's fd stable.
 */
static int restore_service(int fd) {
    int error = 0;
    socklen_t size = sizeof(error);
    struct legacy_addr old;
    pthread_mutex_lock(&fd_lock);
    if (fd < 0 || fd >= MAX_FD || !service_fd[fd]) {
        pthread_mutex_unlock(&fd_lock);
        return 0;
    }
    old = service_address[fd];
    pthread_mutex_unlock(&fd_lock);
    if (syscall(__NR_getsockopt, fd, SOL_SOCKET, SO_ERROR, &error, &size) < 0)
        return -1;
    if (error != ENETRESET) return 0;
    int status = syscall(__NR_fcntl, fd, F_GETFL);
    int descriptor = syscall(__NR_fcntl, fd, F_GETFD);
    if (status < 0 || descriptor < 0) return -1;
    int replacement = syscall(__NR_socket, AF_QIPCRTR, SOCK_DGRAM | SOCK_CLOEXEC, 0);
    if (replacement < 0) return -1;
    int rc = announce_service(replacement, &old);
    if (!rc) rc = syscall(__NR_fcntl, replacement, F_SETFL, status);
    if (!rc) rc = syscall(__NR_dup3, replacement, fd,
                         descriptor & FD_CLOEXEC ? O_CLOEXEC : 0);
    int saved = errno;
    syscall(__NR_close, replacement);
    errno = saved;
    if (rc < 0) return -1;
    __android_log_print(ANDROID_LOG_INFO, "A5TFTP-QRTR",
        "restored ENETRESET service=%u instance=%u fd=%d",
        old.first, old.second, fd);
    return 1;
}

static int application_ready(int fd) {
    struct qrtr_ctrl_pkt packet;
    struct sockaddr_qrtr source;
    for (;;) {
        socklen_t size = sizeof(source);
        ssize_t n = syscall(__NR_recvfrom, fd, &packet, sizeof(packet),
                            MSG_PEEK | MSG_DONTWAIT, &source, &size);
        if (n < 0) return errno == EAGAIN || errno == EWOULDBLOCK ? 0 : -1;
        if (source.sq_port != QRTR_PORT_CTRL && n != 0) return 1;
        /* Transport notifications never go to the legacy TFTP parser. Drain
         * them before reporting readability, without waiting on this fd while
         * another service instance has an actual request pending.
         */
        if (syscall(__NR_recvfrom, fd, &packet, sizeof(packet), MSG_DONTWAIT,
                    NULL, NULL) < 0) return errno == EAGAIN ? 0 : -1;
    }
}

int poll(struct pollfd *fds, nfds_t count, int timeout) {
    struct timespec start, now, remaining;
    clock_gettime(CLOCK_MONOTONIC, &start);
    int wait_ms = timeout;
    for (;;) {
        struct timespec *limit = NULL;
        if (wait_ms >= 0) {
            remaining.tv_sec = wait_ms / 1000;
            remaining.tv_nsec = (wait_ms % 1000) * 1000000L;
            limit = &remaining;
        }
        int rc = syscall(__NR_ppoll, fds, count, limit, NULL, 8);
        if (rc <= 0) return rc;
        int ready = 0;
        for (nfds_t i = 0; i < count; ++i) {
            if ((fds[i].revents & POLLERR) && tracked(fds[i].fd)) {
                int restored = restore_service(fds[i].fd);
                if (restored < 0) return -1;
                if (restored) fds[i].revents = 0;
            }
            if ((fds[i].revents & POLLIN) && tracked(fds[i].fd)
                && application_ready(fds[i].fd) == 0)
                fds[i].revents &= ~POLLIN;
            if (fds[i].revents) ++ready;
        }
        if (ready) return ready;
        if (timeout >= 0) {
            clock_gettime(CLOCK_MONOTONIC, &now);
            long elapsed = (now.tv_sec - start.tv_sec) * 1000L
                         + (now.tv_nsec - start.tv_nsec) / 1000000L;
            if (elapsed >= timeout) return 0;
            wait_ms = timeout - elapsed;
        }
    }
}

int connect(int fd, const struct sockaddr *address, socklen_t length) {
    if (!tracked(fd)) return syscall(__NR_connect, fd, address, length);
    struct sockaddr_qrtr qrtr;
    if (endpoint(address, length, &qrtr)) return -1;
    return syscall(__NR_connect, fd, &qrtr, sizeof(qrtr));
}

ssize_t sendto(int fd, const void *buffer, size_t length, int flags,
               const struct sockaddr *address, socklen_t addrlen) {
    if (!tracked(fd) || !address) return syscall(__NR_sendto, fd, buffer, length, flags, address, addrlen);
    struct sockaddr_qrtr qrtr;
    if (endpoint(address, addrlen, &qrtr)) return -1;
    return syscall(__NR_sendto, fd, buffer, length, flags, &qrtr, sizeof(qrtr));
}

ssize_t recvfrom(int fd, void *buffer, size_t length, int flags,
                 struct sockaddr *address, socklen_t *addrlen) {
    if (!tracked(fd)) return syscall(__NR_recvfrom, fd, buffer, length, flags, address, addrlen);
    struct sockaddr_qrtr qrtr;
    socklen_t size;
    ssize_t received;
    do {
        size = sizeof(qrtr);
        received = syscall(__NR_recvfrom, fd, buffer, length, flags, &qrtr, &size);
        if (received < 0) return received;
        // Name-server control/flow-resume messages are not TFTP datagrams.
        if (qrtr.sq_port == QRTR_PORT_CTRL || received == 0)
            flags |= MSG_DONTWAIT;
    } while (qrtr.sq_port == QRTR_PORT_CTRL || received == 0);
    if (address && addrlen) {
        struct legacy_addr old = {.family=27,.type=2,.first=qrtr.sq_node,.second=qrtr.sq_port};
        memcpy(address, &old, *addrlen < sizeof(old) ? *addrlen : sizeof(old));
        *addrlen = sizeof(old);
    }
    if (received >= 3 && ((unsigned char *)buffer)[0] == 0 && ((unsigned char *)buffer)[1] == 1) {
        __android_log_print(ANDROID_LOG_INFO, "A5TFTP-QRTR", "RRQ node=%u port=%u file=%.*s",
            qrtr.sq_node, qrtr.sq_port, (int)(received-2), (char *)buffer+2);
    }
    return received;
}
