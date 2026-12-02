// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <endian.h>
#include <errno.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

typedef pthread_mutex_t qcci_os_lock_type;
#define QCCI_OS_LOCK_INIT(ptr) pthread_mutex_init(ptr, NULL)
#define QCCI_OS_LOCK_DEINIT(ptr) pthread_mutex_destroy(ptr)
#define QCCI_OS_LOCK(ptr) pthread_mutex_lock(ptr)
#define QCCI_OS_UNLOCK(ptr) pthread_mutex_unlock(ptr)
#define QCCI_OS_UNUSED_PARAM(param) ((void)(param))
#define qcci_os_cpu_to_le32(x) htole32(x)
#define qcci_os_le32_to_cpu(x) le32toh(x)
void pbam00_qrtr_log(int priority, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
#define QCCI_LOG_ERR(...) pbam00_qrtr_log(6, __VA_ARGS__)
#define QCCI_LOG_WARN(...) pbam00_qrtr_log(5, __VA_ARGS__)
#define QCCI_LOG_DBG(...) pbam00_qrtr_log(3, __VA_ARGS__)
