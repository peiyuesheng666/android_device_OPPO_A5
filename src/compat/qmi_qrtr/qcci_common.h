// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "qmi_cci.h"
#include "qmi_common.h"

// The original CCI core owns this object. The QRTR transport never accesses it.
typedef struct qmi_cci_client_s qcci_client_type;
typedef struct {
    uint8_t xport, version, instance, reserved;
    uint8_t addr[MAX_ADDR_LEN];
} qcci_service_info;
typedef struct {
    void *(*open)(void *, qcci_client_type *, uint32_t, uint32_t, void *, uint32_t);
    qmi_cci_error_type (*send)(void *, void *, uint8_t *, uint32_t);
    void (*close)(void *);
    uint32_t (*lookup)(void *, uint8_t, uint32_t, uint32_t, uint32_t *, qcci_service_info *);
    uint32_t (*addr_len)(void);
} qcci_xport_ops_type;
_Static_assert(sizeof(qcci_service_info) == 20, "A.35 service-info ABI");
_Static_assert(sizeof(qcci_xport_ops_type) == 5 * sizeof(void *), "A.35 transport ABI");

void qcci_xport_closed(qcci_client_type *);
void qcci_xport_resume(qcci_client_type *);
qmi_cci_error_type qcci_xport_recv(qcci_client_type *, void *, uint8_t *, uint32_t);
void qcci_xport_event_new_server(qcci_client_type *, void *);
void qcci_xport_event_remove_server(qcci_client_type *, void *);
