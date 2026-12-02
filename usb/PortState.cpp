// SPDX-License-Identifier: Apache-2.0
#include "PortState.h"

#include <dirent.h>
#include <fstream>
#include <map>
#include <sstream>
#include <vector>

namespace pbam00::usb {
namespace {
bool read(const std::string& path, std::string* value) {
    std::ifstream stream(path);
    if (!stream.is_open()) return false;
    std::ostringstream contents;
    contents << stream.rdbuf();
    if (stream.bad()) return false;
    *value = contents.str();
    while (!value->empty() && (value->back() == '\n' || value->back() == '\r')) value->pop_back();
    return true;
}

std::vector<std::string> entries(const std::string& path) {
    std::vector<std::string> result;
    DIR* dir = opendir(path.c_str());
    if (!dir) return result;
    while (dirent* entry = readdir(dir)) {
        if (entry->d_name[0] != '.') result.emplace_back(path + "/" + entry->d_name);
    }
    closedir(dir);
    return result;
}

bool parseExtcon(const std::string& text, bool* device, bool* host) {
    std::map<std::string, std::string> values;
    std::istringstream stream(text);
    std::string line;
    while (std::getline(stream, line)) {
        auto split = line.find('=');
        if (split == std::string::npos) continue;
        auto [it, inserted] = values.emplace(line.substr(0, split), line.substr(split + 1));
        if (!inserted) return false;
    }
    if ((values["USB"] != "0" && values["USB"] != "1") ||
        (values["USB-HOST"] != "0" && values["USB-HOST"] != "1")) return false;
    *device = values["USB"] == "1";
    *host = values["USB-HOST"] == "1";
    return true;
}

bool readCableNodes(const std::string& extcon, bool* device, bool* host) {
    std::map<std::string, std::string> values;
    for (const auto& entry : entries(extcon)) {
        if (entry.substr(entry.find_last_of('/') + 1).find("cable.") != 0) continue;
        std::string name, value;
        if (!read(entry + "/name", &name)) return false;
        if (name != "USB" && name != "USB-HOST") continue;
        if (!read(entry + "/state", &value) || (value != "0" && value != "1")) return false;
        if (!values.emplace(name, value).second) return false;
    }
    if (values.size() != 2) return false;
    *device = values["USB"] == "1";
    *host = values["USB-HOST"] == "1";
    return true;
}
}  // namespace

PortState readPortState(const std::string& root) {
    PortState result;
    std::string connector, present;
    if (!read(root + "/class/power_supply/usb/connector_type", &connector) || connector != "1") {
        result.error = "missing or non-microUSB connector_type";
        return result;
    }
    bool device = false, host = false;
    for (const auto& entry : entries(root + "/class/extcon")) {
        std::string name, state;
        if (!read(entry + "/name", &name) || name.find("qpnp-smb5") == std::string::npos) continue;
        if (!result.extcon.empty()) {
            result.error = "ambiguous SMB5 extcon";
            return result;
        }
        result.extcon = entry;
        if (read(entry + "/state", &state)) {
            if (!parseExtcon(state, &device, &host)) {
                result.error = "malformed SMB5 extcon state";
                return result;
            }
            result.evidence = "extcon-state";
        } else {
            // A second real kernel ABI, never a cached or configured gadget role.
            // Both reads must agree because separate cable files are not atomic.
            bool nextDevice = false, nextHost = false;
            if (!readCableNodes(entry, &device, &host) ||
                !readCableNodes(entry, &nextDevice, &nextHost) ||
                device != nextDevice || host != nextHost) {
                result.error = "SMB5 state and stable cable evidence unavailable";
                return result;
            }
            result.evidence = "extcon-cables";
        }
    }
    if (result.extcon.empty()) {
        result.error = "SMB5 extcon not found";
        return result;
    }
    if (device && host) {
        result.error = "contradictory USB and USB-HOST states";
        return result;
    }
    // UDC is diagnostic only: it may be unbound temporarily during function changes.
    // Its class path is discovered; never assume a controller address.
    for (const auto& entry : entries(root + "/class/udc")) {
        std::string state;
        if (read(entry + "/state", &state)) result.udcState += entry + "=" + state + ";";
    }
    if (host) {
        // smb5-lib.c publishes USB-HOST only after OTG_EN_BIT write succeeds.
        result.connection = Connection::HOST;
    } else if (device) {
        result.connection = Connection::DEVICE;
    } else {
        if (!read(root + "/class/power_supply/usb/present", &present) ||
            (present != "0" && present != "1")) {
            result.error = "USB present unavailable";
            return result;
        }
        result.connection = present == "1" ? Connection::CHARGER : Connection::DISCONNECTED;
    }
    result.valid = true;
    return result;
}
}  // namespace pbam00::usb
