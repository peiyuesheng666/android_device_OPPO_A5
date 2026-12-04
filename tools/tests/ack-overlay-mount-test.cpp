// SPDX-License-Identifier: Apache-2.0
#include <cassert>
#include "../../src/bootinit/ack_overlay_mount.hpp"
int main() {
    // Exact flags/options from the PBAM00 probe36 failure.
    unsigned long flags = MS_RDONLY | MS_NOATIME;
    auto options = PbAm00OverlayMountOptions("nosuid,nodev,relatime,lowerdir=/vendor,upperdir=/dev/pbam00-ack-graphics/upper,workdir=/dev/pbam00-ack-graphics/work,uuid=on", flags);
    assert(options == "lowerdir=/vendor,upperdir=/dev/pbam00-ack-graphics/upper,workdir=/dev/pbam00-ack-graphics/work,uuid=on");
    assert((flags & (MS_RDONLY|MS_NOSUID|MS_NODEV|MS_RELATIME)) == (MS_RDONLY|MS_NOSUID|MS_NODEV|MS_RELATIME));
    assert(!(flags & MS_NOATIME));
    // Keep all execution restrictions, and never consume FS-specific data.
    flags = MS_RDONLY;
    options = PbAm00OverlayMountOptions("noexec,nosuid,nodev,noatime,nodiratime,lowerdir=/vendor,redirect_dir=off", flags);
    assert((flags & (MS_NOEXEC|MS_NOSUID|MS_NODEV|MS_NOATIME|MS_NODIRATIME|MS_RDONLY)) == (MS_NOEXEC|MS_NOSUID|MS_NODEV|MS_NOATIME|MS_NODIRATIME|MS_RDONLY));
    assert(options == "lowerdir=/vendor,redirect_dir=off");
    // The real vendor fstab uses ro without NOSUID/NODEV. Do not invent
    // extra mount restrictions which prevent legitimate SELinux transitions.
    flags = 0;
    assert(PbAm00OverlayMountOptions("ro,seclabel,relatime", flags).empty());
    assert(flags == (MS_RDONLY | MS_RELATIME));
    flags = MS_RDONLY | MS_NODEV;
    assert(PbAm00OverlayMountOptions(nullptr, flags).empty());
    assert(flags == (MS_RDONLY | MS_NODEV));
}
