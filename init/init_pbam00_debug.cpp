// SPDX-License-Identifier: Apache-2.0
#include <cstdint>
#include <string>

// init invokes the vendor hook while read-only boot-property overrides are
// explicitly permitted. Use its property setter rather than editing /data keys
// or bypassing the property service from a separate process.
namespace android::init {
uint32_t InitPropertySet(const std::string&, const std::string&);
}

void vendor_load_properties() {
    android::init::InitPropertySet("ro.adb.secure", "0");
    android::init::InitPropertySet("persist.sys.usb.config", "adb");
}
