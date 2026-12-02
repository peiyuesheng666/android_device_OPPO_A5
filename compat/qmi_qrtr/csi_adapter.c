// SPDX-License-Identifier: Apache-2.0
#include <android/log.h>
#include <dlfcn.h>
#include <stdarg.h>
#include "qcsi_common.h"
extern qcsi_xport_ops_type qcsi_qrtr_ops;
static void (*closed_cb)(qcsi_xport_type *);
static void (*resume_cb)(qcsi_xport_type *, void *);
static qmi_csi_error_type (*recv_cb)(qcsi_xport_type *, void *, uint8_t *, uint32_t);
static qmi_csi_error_type (*disconnect_cb)(qcsi_xport_type *, void *);

void pbam00_qcsi_log(int priority, const char *fmt, ...) {
    if (priority < ANDROID_LOG_INFO) return;
    va_list ap;
    va_start(ap, fmt);
    __android_log_vprint(priority, "A5QMI-CSI-QRTR", fmt, ap);
    va_end(ap);
}
static void *required_symbol(void *h, const char *name) {
    void *p = dlsym(h, name);
    if (!p) __android_log_assert("CSI transport ABI", "A5QMI-CSI-QRTR", "%s: %s", name, dlerror());
    return p;
}
static void *legacy_open(void *d, qcsi_xport_type *x, uint32_t n, qcsi_os_params *p) {
    return qcsi_qrtr_ops.open(d, x, n, p, NULL);
}
static qmi_csi_error_type legacy_send(void *h, void *a, uint8_t *m, uint32_t n) {
    return qcsi_qrtr_ops.send(h, a, m, n, 0, NULL);
}
__attribute__((constructor)) static void install_qrtr_transport(void) {
    void *h = dlopen("libqmi_csi.so", RTLD_NOW | RTLD_NOLOAD);
    if (!h) __android_log_assert("A.35 CSI loaded", "A5QMI-CSI-QRTR", "%s", dlerror());
    pbam00_csi_ops *stock = required_symbol(h, "qcsi_ipc_router_ops");
    closed_cb = required_symbol(h, "qmi_csi_xport_closed");
    resume_cb = required_symbol(h, "qmi_csi_xport_resume_client");
    recv_cb = required_symbol(h, "qmi_csi_xport_recv");
    disconnect_cb = required_symbol(h, "qmi_csi_xport_disconnect");
    *stock = (pbam00_csi_ops) { legacy_open, qcsi_qrtr_ops.reg, qcsi_qrtr_ops.unreg,
        legacy_send, qcsi_qrtr_ops.handle_event, qcsi_qrtr_ops.close,
        qcsi_qrtr_ops.addr_len, qcsi_qrtr_ops.open, qcsi_qrtr_ops.send };
    __android_log_print(ANDROID_LOG_INFO, "A5QMI-CSI-QRTR", "Installed QRTR transport for A.35 QMI CSI");
    dlclose(h);
}
void qcsi_xport_closed(qcsi_xport_type *x) { closed_cb(x); }
void qcsi_xport_resume_client(qcsi_xport_type *x, void *a) { resume_cb(x, a); }
qmi_csi_error_type qcsi_xport_recv(qcsi_xport_type *x, void *a, uint8_t *m, uint32_t n) {
    return recv_cb(x, a, m, n);
}
qmi_csi_error_type qcsi_xport_disconnect(qcsi_xport_type *x, void *a) { return disconnect_cb(x, a); }
