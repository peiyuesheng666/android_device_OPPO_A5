// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <string>

namespace pbam00::usb {

enum class Connection { DISCONNECTED, DEVICE, CHARGER, HOST, UNKNOWN };

struct PortState {
    Connection connection = Connection::UNKNOWN;
    bool valid = false;
    std::string error;
    std::string extcon;
    std::string evidence;
    std::string udcState;
    bool operator==(const PortState& other) const {
        return connection == other.connection && valid == other.valid &&
               error == other.error && extcon == other.extcon && evidence == other.evidence &&
               udcState == other.udcState;
    }
};

// All inputs are kernel metadata; no gadget configuration or user files are read.
PortState readPortState(const std::string& sysRoot = "/sys");

}  // namespace pbam00::usb
