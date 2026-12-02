// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "qcci_os.h"
typedef pthread_mutex_t qcsi_lock_type;
#define LOCK_INIT(ptr) do { \
    pthread_mutexattr_t a; pthread_mutexattr_init(&a); \
    pthread_mutexattr_settype(&a, PTHREAD_MUTEX_RECURSIVE); \
    pthread_mutex_init(ptr, &a); pthread_mutexattr_destroy(&a); \
} while (0)
#define LOCK_DEINIT(ptr) pthread_mutex_destroy(ptr)
#define LOCK(ptr) pthread_mutex_lock(ptr)
#define UNLOCK(ptr) pthread_mutex_unlock(ptr)
#define MALLOC malloc
#define CALLOC calloc
#define FREE free
#define qcsi_os_cpu_to_le32(x) htole32(x)
#define qcsi_os_le32_to_cpu(x) le32toh(x)
void pbam00_qcsi_log(int priority, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
#define QCSI_LOG_ERR(...) pbam00_qcsi_log(6, __VA_ARGS__)
#define QCSI_LOG_DBG(...) pbam00_qcsi_log(3, __VA_ARGS__)
#define QCSI_LOG_TRACE(...) pbam00_qcsi_log(2, __VA_ARGS__)
