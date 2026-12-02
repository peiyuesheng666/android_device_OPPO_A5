// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <stdint.h>
#include <sys/select.h>
typedef int qmi_csi_error_type;
enum { QCSI_NO_ERR = 0, QCSI_CONN_REFUSED, QCSI_CONN_BUSY, QCSI_INVALID_HANDLE,
       QCSI_INVALID_ARGS, QCSI_ENCODE_ERR, QCSI_DECODE_ERR, QCSI_NO_MEM, QCSI_INTERNAL_ERR };
typedef struct { fd_set fds; int max_fd; } qcsi_os_params;
