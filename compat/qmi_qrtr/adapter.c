// SPDX-License-Identifier: Apache-2.0
#include <android/log.h>
#include <dlfcn.h>
#include <stdarg.h>
#include <stdlib.h>
#include "qcci_common.h"

extern qcci_xport_ops_type qcci_qrtr_ops;
static void (*closed_cb)(qcci_client_type *);
static void (*resume_cb)(qcci_client_type *);
static qmi_cci_error_type (*recv_cb)(qcci_client_type *, void *, uint8_t *, uint32_t);
static void (*new_server_cb)(qcci_client_type *, void *);
static void (*remove_server_cb)(qcci_client_type *, void *);

void pbam00_qrtr_log(int priority, const char *fmt, ...) {
    // Routine packet tracing is disabled; genuine errors still reach logcat.
    if (priority < ANDROID_LOG_INFO) return;
    va_list ap;
    va_start(ap, fmt);
    __android_log_vprint(priority, "A5QMI-QRTR", fmt, ap);
    va_end(ap);
}

static void *required_symbol(void *library, const char *name) {
    void *symbol = dlsym(library, name);
    if (!symbol) {
        __android_log_assert("CCI transport ABI", "A5QMI-QRTR", "%s: %s", name, dlerror());
    }
    return symbol;
}

__attribute__((constructor)) static void install_qrtr_transport(void) {
    // A DT_NEEDED dependency constructor runs after parent relocations and
    // before its constructors. NOLOAD obtains that existing local load group.
    void *library = dlopen("libqmi_cci.so", RTLD_NOW | RTLD_NOLOAD);
    if (!library) {
        __android_log_assert("A.35 CCI loaded", "A5QMI-QRTR", "%s", dlerror());
    }
    qcci_xport_ops_type *stock = required_symbol(library, "qcci_ipc_router_ops");
    closed_cb = required_symbol(library, "qmi_cci_xport_closed");
    resume_cb = required_symbol(library, "qmi_cci_xport_resume");
    recv_cb = required_symbol(library, "qmi_cci_xport_recv");
    new_server_cb = required_symbol(library, "qmi_cci_xport_event_new_server");
    remove_server_cb = required_symbol(library, "qmi_cci_xport_event_remove_server");
    // Replace the real transport operations, preserving CCI client ownership,
    // encoding, transaction dispatch, and error handling in the stock library.
    *stock = qcci_qrtr_ops;
    __android_log_print(ANDROID_LOG_INFO, "A5QMI-QRTR", "Installed QRTR transport for A.35 QMI CCI");
    dlclose(library);
}

void qcci_xport_closed(qcci_client_type *c) { closed_cb(c); }
void qcci_xport_resume(qcci_client_type *c) { resume_cb(c); }
qmi_cci_error_type qcci_xport_recv(qcci_client_type *c, void *a, uint8_t *m, uint32_t n) {
    return recv_cb(c, a, m, n);
}
void qcci_xport_event_new_server(qcci_client_type *c, void *a) { new_server_cb(c, a); }
void qcci_xport_event_remove_server(qcci_client_type *c, void *a) { remove_server_cb(c, a); }
