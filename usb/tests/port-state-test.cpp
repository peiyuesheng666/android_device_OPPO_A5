// SPDX-License-Identifier: Apache-2.0
#include "PortState.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <unistd.h>

namespace fs = std::filesystem;
using pbam00::usb::Connection;
int main() {
    char pattern[] = "/tmp/pbam00-usb-test-XXXXXX";
    char* temporary = mkdtemp(pattern);
    if (!temporary) return 1;
    const fs::path root(temporary);
    int count = 0;
    auto write = [&](const std::string& path, const std::string& value) {
        fs::create_directories((root / path).parent_path());
        std::ofstream(root / path) << value;
    };
    auto check = [&](Connection expected, bool valid, const char* description) {
        const auto state = pbam00::usb::readPortState(root);
        if (state.connection != expected || state.valid != valid)
            throw std::runtime_error(std::string(description) + ": " + state.error);
        ++count;
    };
    try {
        check(Connection::UNKNOWN, false, "missing connector is unknown");
        write("class/power_supply/usb/connector_type", "1\n");
        write("class/power_supply/usb/present", "1\n");
        write("class/extcon/extcon0/name", "soc:qcom,mdss_wb_panel\n");
        write("class/extcon/extcon0/state", "(null)=0\n");
        check(Connection::UNKNOWN, false, "display extcon is ignored");
        write("class/extcon/extcon7/name", "spmi:qcom,qpnp-smb5\n");
        auto cable = [&](const std::string& value) { write("class/extcon/extcon7/state", value); };
        cable("USB=1\nUSB-HOST=0\n");
        write("class/udc/dynamic-controller/state", "configured\n");
        check(Connection::DEVICE, true, "USB present independent of extcon index");
        write("class/udc/dynamic-controller/state", "not attached\n");
        check(Connection::DEVICE, true, "gadget reconfiguration preserves physical device role");
        cable("USB=0\nUSB-HOST=0\n");
        check(Connection::CHARGER, true, "VBUS without USB data is charger");
        write("class/power_supply/usb/present", "0\n");
        check(Connection::DISCONNECTED, true, "unplug follows actual nodes");
        cable("USB=0\nUSB-HOST=1\n");
        check(Connection::HOST, true, "real OTG indication");
        cable("USB=1\nUSB-HOST=1\n");
        check(Connection::UNKNOWN, false, "contradictory roles rejected");
        cable("USB=1\n");
        check(Connection::UNKNOWN, false, "missing host key rejected");
        cable("USB=2\nUSB-HOST=0\n");
        check(Connection::UNKNOWN, false, "out of range key rejected");
        cable("USB=1\nUSB=0\nUSB-HOST=0\n");
        check(Connection::UNKNOWN, false, "duplicate key rejected");
        cable("USB=1\nUSB-HOST=0\n");
        fs::remove(root / "class/extcon/extcon7/state");
        check(Connection::UNKNOWN, false, "read failure never reuses connected state");
        write("class/extcon/extcon7/cable.0/name", "USB\n");
        write("class/extcon/extcon7/cable.0/state", "1\n");
        write("class/extcon/extcon7/cable.1/name", "USB-HOST\n");
        write("class/extcon/extcon7/cable.1/state", "0\n");
        check(Connection::DEVICE, true, "independent real cable nodes provide evidence");
        write("class/extcon/extcon7/cable.0/state", "0\n");
        check(Connection::DISCONNECTED, true, "fallback cable nodes detect physical detach");
        write("class/extcon/extcon7/cable.1/state", "1\n");
        check(Connection::HOST, true, "fallback cable nodes detect real OTG");
        write("class/extcon/extcon7/cable.0/state", "1\n");
        check(Connection::UNKNOWN, false, "fallback contradictory roles rejected");
        fs::remove(root / "class/extcon/extcon7/cable.1/state");
        check(Connection::UNKNOWN, false, "partial fallback does not invent a host value");
        write("class/extcon/extcon7/cable.1/state", "0\n");
        cable("USB=2\nUSB-HOST=0\n");
        check(Connection::UNKNOWN, false, "fallback cannot hide malformed primary evidence");
        cable("USB=1\nUSB-HOST=0\n");
        write("class/power_supply/usb/connector_type", "0\n");
        check(Connection::UNKNOWN, false, "non microUSB rejected");
        write("class/power_supply/usb/connector_type", "1\n");
        write("class/extcon/extcon8/name", "another-qpnp-smb5\n");
        write("class/extcon/extcon8/state", "USB=0\nUSB-HOST=0\n");
        check(Connection::UNKNOWN, false, "ambiguous controllers rejected");
        fs::remove_all(root / "class/extcon/extcon8");
        cable("USB=0\nUSB-HOST=0\n");
        fs::remove(root / "class/power_supply/usb/present");
        check(Connection::UNKNOWN, false, "no VBUS evidence is not disconnected success");
        std::cout << count << " kernel metadata cases passed\n";
        fs::remove_all(root);
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        fs::remove_all(root);
        return 1;
    }
}
