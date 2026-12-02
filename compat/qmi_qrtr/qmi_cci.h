// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <stdint.h>

// These error values are the existing A.35 QMI client transport contract.
typedef int qmi_cci_error_type;
enum {
    QMI_NO_ERR = 0,
    QMI_INTERNAL_ERR = -1,
    QMI_SERVICE_ERR = -2,
    QMI_CLIENT_TRANSPORT_ERR = -16,
    QMI_XPORT_BUSY_ERR = -21,
};
