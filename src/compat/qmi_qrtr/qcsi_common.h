// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "qmi_csi.h"
#include "qmi_common.h"
typedef struct qmi_csi_xport_s qcsi_xport_type;
#define QCSI_SEND_FLAG_RATE_LIMITED 1
typedef struct { uint32_t rate_limited_queue_size; } qcsi_xport_options_type;
typedef void *(*qcsi_open_fn)(void *, qcsi_xport_type *, uint32_t, qcsi_os_params *, qcsi_xport_options_type *);
typedef qmi_csi_error_type (*qcsi_send_fn)(void *, void *, uint8_t *, uint32_t, uint32_t, void **);
typedef qmi_csi_error_type (*qcsi_reg_fn)(void *, uint32_t, uint32_t);
typedef void (*qcsi_event_fn)(void *, qcsi_os_params *);
typedef void (*qcsi_close_fn)(void *);
typedef uint32_t (*qcsi_addr_len_fn)(void);
typedef struct {
    qcsi_reg_fn reg, unreg;
    qcsi_event_fn handle_event;
    qcsi_close_fn close;
    qcsi_addr_len_fn addr_len;
    qcsi_open_fn open;
    qcsi_send_fn send;
} qcsi_xport_ops_type;
typedef struct {
    void *(*open_legacy)(void *, qcsi_xport_type *, uint32_t, qcsi_os_params *);
    qcsi_reg_fn reg, unreg;
    qmi_csi_error_type (*send_legacy)(void *, void *, uint8_t *, uint32_t);
    qcsi_event_fn handle_event;
    qcsi_close_fn close;
    qcsi_addr_len_fn addr_len;
    qcsi_open_fn open;
    qcsi_send_fn send;
} pbam00_csi_ops;
_Static_assert(sizeof(pbam00_csi_ops) == 9 * sizeof(void *), "A.35 CSI transport ABI");
void qcsi_xport_closed(qcsi_xport_type *);
void qcsi_xport_resume_client(qcsi_xport_type *, void *);
qmi_csi_error_type qcsi_xport_recv(qcsi_xport_type *, void *, uint8_t *, uint32_t);
qmi_csi_error_type qcsi_xport_disconnect(qcsi_xport_type *, void *);
