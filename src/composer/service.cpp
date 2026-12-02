// SPDX-License-Identifier: Apache-2.0
// A5's real HWC2 continues to compose buffers. Add the HWC 2.3 backlight
// contract using the panel driver's existing, kernel-scaled brightness node.
#define LOG_TAG "A5Composer"
#include <set>
#include <atomic>
#include <sched.h>
#include <android-base/file.h>
#include <binder/ProcessState.h>
#include <composer-hal/2.3/Composer.h>
#include <composer-passthrough/2.3/HwcHal.h>
#include <hardware/hardware.h>
#include <hardware/hwcomposer.h>
#include <hardware/hwcomposer2.h>
#include <hidl/HidlTransportSupport.h>
#include <log/log.h>
#include <fcntl.h>
#include <unistd.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <string>

namespace {
constexpr char kBrightness[] = "/sys/class/leds/lcd-backlight/brightness";
constexpr char kMaximum[] = "/sys/class/leds/lcd-backlight/max_brightness";
decltype(hwc2_device_t::getFunction) originalGetFunction;
HWC2_PFN_GET_DISPLAY_TYPE originalGetDisplayType;
HWC2_PFN_DUMP originalDump;
std::atomic<unsigned> supportQueries{0}, brightnessCalls{0}, brightnessErrors{0};
std::atomic<float> lastRequested{-2};
std::mutex backlightMutex;
int maximum;

int readMaximum() {
    std::string text;
    if (!android::base::ReadFileToString(kMaximum, &text)) return 0;
    char* end = nullptr;
    long value = strtol(text.c_str(), &end, 10);
    if (end == text.c_str() || value <= 0 || value > 65535) return 0;
    return static_cast<int>(value);
}

int32_t primary(hwc2_device_t* device, hwc2_display_t display) {
    int32_t type;
    int32_t error = originalGetDisplayType(device, display, &type);
    if (error != HWC2_ERROR_NONE) return error;
    // PBAM00 has one physical panel; never address virtual display backlights.
    return display == 0 && type == HWC2_DISPLAY_TYPE_PHYSICAL
            ? HWC2_ERROR_NONE : HWC2_ERROR_UNSUPPORTED;
}

int32_t brightnessSupport(hwc2_device_t* device, hwc2_display_t display, bool* support) {
    ++supportQueries;
    if (!support) return HWC2_ERROR_BAD_PARAMETER;
    int32_t error = primary(device, display);
    if (error != HWC2_ERROR_NONE) { *support = false; return error; }
    *support = maximum > 0 && access(kBrightness, W_OK) == 0;
    return HWC2_ERROR_NONE;
}

int32_t displayCapabilities(hwc2_device_t* device, hwc2_display_t display,
                            uint32_t* count, int32_t* capabilities) {
    if (!count) return HWC2_ERROR_BAD_PARAMETER;
    bool support = false;
    int32_t error = brightnessSupport(device, display, &support);
    if (error != HWC2_ERROR_NONE) return error;
    const uint32_t needed = support ? 1 : 0;
    if (capabilities && *count && support)
        capabilities[0] = HWC2_DISPLAY_CAPABILITY_BRIGHTNESS;
    *count = capabilities ? std::min(*count, needed) : needed;
    return HWC2_ERROR_NONE;
}

int32_t setBrightness(hwc2_device_t* device, hwc2_display_t display, float value) {
    ++brightnessCalls;
    lastRequested = value;
    if (!std::isfinite(value) || value > 1 || (value < 0 && value != -1))
        return HWC2_ERROR_BAD_PARAMETER;
    int32_t error = primary(device, display);
    if (error != HWC2_ERROR_NONE) return error;
    std::lock_guard<std::mutex> lock(backlightMutex);
    if (maximum <= 0) return HWC2_ERROR_UNSUPPORTED;
    const int raw = value < 0 ? 0 : static_cast<int>(std::lround(value * maximum));
    const std::string text = std::to_string(raw);
    if (!android::base::WriteStringToFile(text, kBrightness)) {
        ++brightnessErrors;
        ALOGE("panel brightness write failed: %s", strerror(errno));
        return HWC2_ERROR_NO_RESOURCES;
    }
    static bool logged = false;
    if (!logged) {
        ALOGI("real panel brightness applied: normalized=%f raw=%d max=%d", value, raw, maximum);
        logged = true;
    }
    return HWC2_ERROR_NONE;
}

void dump(hwc2_device_t* device, uint32_t* size, char* buffer) {
    if (!size) return;
    uint32_t originalSize = 0;
    originalDump(device, &originalSize, nullptr);
    std::string result(originalSize, '\0');
    if (originalSize) originalDump(device, &originalSize, result.data());
    result.resize(originalSize);
    std::string current;
    android::base::ReadFileToString(kBrightness, &current);
    result += "\nA5_PANEL: max=" + std::to_string(maximum) + " current=" + current +
            " support_queries=" + std::to_string(supportQueries.load()) +
            " brightness_calls=" + std::to_string(brightnessCalls.load()) +
            " write_errors=" + std::to_string(brightnessErrors.load()) +
            " last_requested=" + std::to_string(lastRequested.load()) + "\n";
    if (buffer) {
        const uint32_t copied = std::min(*size, static_cast<uint32_t>(result.size()));
        memcpy(buffer, result.data(), copied);
        *size = copied;
    } else {
        *size = result.size();
    }
}

hwc2_function_pointer_t getFunction(hwc2_device_t* device, int32_t descriptor) {
    switch (descriptor) {
    case HWC2_FUNCTION_DUMP:
        return reinterpret_cast<hwc2_function_pointer_t>(dump);
    case HWC2_FUNCTION_GET_DISPLAY_CAPABILITIES:
        return reinterpret_cast<hwc2_function_pointer_t>(displayCapabilities);
    case HWC2_FUNCTION_GET_DISPLAY_BRIGHTNESS_SUPPORT:
        return reinterpret_cast<hwc2_function_pointer_t>(brightnessSupport);
    case HWC2_FUNCTION_SET_DISPLAY_BRIGHTNESS:
        return reinterpret_cast<hwc2_function_pointer_t>(setBrightness);
    default:
        return originalGetFunction(device, descriptor);
    }
}
}  // namespace

int main(int argc, char** argv) {
    if (argc == 2 && std::string(argv[1]) == "--backlight-info") {
        std::string current;
        const bool readable = android::base::ReadFileToString(kBrightness, &current);
        printf("max=%d current=%s readable=%d writable=%d\n", readMaximum(),
               current.c_str(), readable, access(kBrightness, W_OK) == 0);
        return readable && readMaximum() > 0 ? 0 : 1;
    }
    android::ProcessState::initWithDriver("/dev/vndbinder");
    android::ProcessState::self()->setThreadPoolMaxThreadCount(4);
    android::ProcessState::self()->startThreadPool();
    android::hardware::configureRpcThreadpool(4, true);
    struct sched_param param = {};
    param.sched_priority = 2;
    if (sched_setscheduler(0, SCHED_FIFO | SCHED_RESET_ON_FORK, &param))
        ALOGW("Unable to select display thread priority: %s", strerror(errno));
    const hw_module_t* module = nullptr;
    if (hw_get_module(HWC_HARDWARE_MODULE_ID, &module) || !module) return 1;
    hw_device_t* opened = nullptr;
    if (module->methods->open(module, HWC_HARDWARE_COMPOSER, &opened) || !opened) return 1;
    if (((opened->version >> 24) & 0xf) != 2) {
        ALOGE("A5 requires its real HWC2 module");
        opened->close(opened);
        return 1;
    }
    auto* device = reinterpret_cast<hwc2_device_t*>(opened);
    originalGetFunction = device->getFunction;
    originalGetDisplayType = reinterpret_cast<HWC2_PFN_GET_DISPLAY_TYPE>(
            originalGetFunction(device, HWC2_FUNCTION_GET_DISPLAY_TYPE));
    originalDump = reinterpret_cast<HWC2_PFN_DUMP>(originalGetFunction(device, HWC2_FUNCTION_DUMP));
    maximum = readMaximum();
    if (!originalGetDisplayType || !originalDump || maximum <= 0 || access(kBrightness, W_OK)) {
        ALOGE("real panel backlight unavailable; max=%d errno=%d", maximum, errno);
        opened->close(opened);
        return 1;
    }
    device->getFunction = getFunction;
    namespace composer = android::hardware::graphics::composer::V2_3;
    auto hal = std::make_unique<composer::passthrough::HwcHal>();
    if (!hal->initWithDevice(device, true)) return 1;
    android::sp<composer::IComposer> service = composer::hal::Composer::create(std::move(hal)).release();
    if (!service || service->registerAsService() != android::NO_ERROR) return 1;
    ALOGI("A5 composer 2.3 registered, real panel max=%d", maximum);
    android::hardware::joinRpcThreadpool();
    return 1;
}
