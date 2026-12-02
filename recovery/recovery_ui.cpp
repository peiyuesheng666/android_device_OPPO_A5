// SPDX-License-Identifier: Apache-2.0
#include <algorithm>
#include <string>
#include <vector>

#include <android-base/properties.h>
#include <minui/minui.h>
#include <recovery_ui/device.h>
#include <recovery_ui/screen_ui.h>

namespace {
class A5RecoveryUI : public ScreenRecoveryUI {
 public:
  void SetTitle(const std::vector<std::string>& lines) override {
    // The common UI draws the battery on the first title row. Reserve that
    // row, then wrap complete metadata below it for the 720-pixel panel.
    std::vector<std::string> fitted = { "" };
    const int width = std::max(1, ScreenWidth() - 48);
    const std::string release = android::base::GetProperty(
        "ro.system.build.version.release_or_codename", "");
    const std::string suffix = " (" + release + ")";
    for (size_t i = 0; i < lines.size(); ++i) {
      std::string line = lines[i];
      // Remove only the redundant suffix added by recovery.cpp. The actual
      // build version (including its date/time) remains unchanged.
      if (i == 0 && line.size() >= suffix.size() &&
          line.compare(line.size() - suffix.size(), suffix.size(), suffix) == 0) {
        line.resize(line.size() - suffix.size());
      }
      if (line.empty()) {
        fitted.emplace_back();
        continue;
      }
      while (!line.empty()) {
        size_t count = line.size();
        while (count > 1 &&
               gr_measure(gr_sys_font(), line.substr(0, count).c_str()) > width) {
          --count;
        }
        fitted.push_back(line.substr(0, count));
        line.erase(0, count);
      }
    }
    ScreenRecoveryUI::SetTitle(fitted);
  }
};
}  // namespace

Device* make_device() {
  return new Device(new A5RecoveryUI);
}
