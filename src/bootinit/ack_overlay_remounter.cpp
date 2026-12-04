// SPDX-License-Identifier: Apache-2.0
// Reuse the platform remounter unchanged; translate only its overlay mount
// argument so ACK receives VFS restrictions as flags, not filesystem options.
#include <sys/mount.h>
#include <cstring>
#include "ack_overlay_mount.hpp"

static int PbAm00OverlayMount(const char* source, const char* target,
                             const char* filesystem, unsigned long flags,
                             const void* data) {
    if (!filesystem || strcmp(filesystem, "overlay"))
        return mount(source, target, filesystem, flags, data);
    std::string options = PbAm00OverlayMountOptions(static_cast<const char*>(data), flags);
    return mount(source, target, filesystem, flags, options.c_str());
}

#define mount PbAm00OverlayMount
#include "overlay_remounter.cpp"
#undef mount
