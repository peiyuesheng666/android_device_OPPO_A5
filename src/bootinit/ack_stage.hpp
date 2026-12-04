// SPDX-License-Identifier: Apache-2.0
// Boot-only ACK adaptation after first-stage mount, before init reads vendor rc.
#include <android-base/file.h>
#include <android-base/strings.h>
#include <linux/fs.h>
#include <sys/klog.h>
#include <sys/sysmacros.h>
#include <algorithm>
#include <string>
#include "ack_cache_trace.hpp"
#include "ack_cpu_probe.hpp"
#include "ack_archive_trace.hpp"
#include "ack_graphics.hpp"

namespace {
bool AdaptConfig(const char* path, const char* old_value, const char* new_value,
                 const std::string& extra = {}) {
    std::string content;
    if (!android::base::ReadFileToString(path, &content)) return false;
    if (content.find(old_value) != std::string::npos) {
        content = android::base::StringReplace(content, old_value, new_value, true);
    } else if (content.find(new_value) == std::string::npos) {
        errno = EINVAL;
        return false;
    } else if (extra.empty()) {
        return true;
    }
    content += extra;
    if (ack_graphics_ready && !strncmp(path, "/vendor/", 8)) return AckGraphicsConfig(path, content);
    // Persist the source inode's vendor SELinux label on ext4. tmpfs inodes
    // created before the first policy load can resolve to tmpfs:s0 afterward.
    char tmp[] = "/cache/.pbam00-config-XXXXXX";
    char label[256];
    const ssize_t size = getxattr(path, "security.selinux", label, sizeof(label));
    if (size <= 0) return false;
    android::base::unique_fd fd(mkstemp(tmp));
    if (fd < 0) return false;
    bool ok = android::base::WriteStringToFd(content, fd) && fchmod(fd, 0444) == 0 &&
        fsetxattr(fd, "security.selinux", label, size, 0) == 0 &&
        mount(tmp, path, nullptr, MS_BIND, nullptr) == 0 &&
        mount(nullptr, path, nullptr, MS_BIND | MS_REMOUNT | MS_RDONLY | MS_NODEV | MS_NOSUID | MS_NOEXEC, nullptr) == 0;
    int saved = errno;
    unlink(tmp);
    errno = saved;
    return ok;
}

// Optional host-issued token for one fully archived old log bank. The kernel
// rechecks every identity field and refuses a current-boot or changed bank.
std::string AcknowledgeArchivedBootlog() {
#ifdef PBAM00_ACK_ARCHIVED_BOOTLOG_TOKEN
    std::string before, after;
    if (!android::base::ReadFileToString("/sys/kernel/a5_bootlog/status", &before))
        return "archived bootlog status unavailable\n";
    android::base::unique_fd ack(open("/sys/kernel/a5_bootlog/ack", O_WRONLY | O_CLOEXEC | O_NOFOLLOW));
    bool ok = ack >= 0 && android::base::WriteStringToFd(PBAM00_ACK_ARCHIVED_BOOTLOG_TOKEN, ack);
    int saved = errno;
    android::base::ReadFileToString("/sys/kernel/a5_bootlog/status", &after);
    return std::string("archived bootlog SHA256=" PBAM00_ACK_ARCHIVED_BOOTLOG_SHA256 "\n") +
        "before: " + before + (ok ? "explicit archived bank ACK accepted\n" :
        "explicit archived bank ACK rejected: " + std::string(strerror(saved)) + "\n") + "after: " + after;
#else
    return {};
#endif
}

#ifdef PBAM00_ACK_OVERLAY_REMOUNTER
extern "C" const unsigned char pbam00_ack_remounter_start[];
extern "C" const unsigned char pbam00_ack_remounter_end[];
bool StageAckRemounter(const std::string& dir) {
    const std::string binary = dir + "/ack-remounter";
    constexpr char target[] = "/system/xbin/overlay_remounter";
    android::base::unique_fd executable(open(binary.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0755));
    char label[256];
    ssize_t size = getxattr(target, "security.selinux", label, sizeof(label));
    if (executable < 0 || size <= 0 || !android::base::WriteFully(executable, pbam00_ack_remounter_start,
            pbam00_ack_remounter_end - pbam00_ack_remounter_start) || fchmod(executable, 0755) ||
        fsetxattr(executable, "security.selinux", label, size, 0) || fsync(executable) ||
        mount(binary.c_str(), target, nullptr, MS_BIND, nullptr)) return false;
    return unlink(binary.c_str()) == 0;
}
#endif

#ifdef PBAM00_ACK_CONTINUOUS_LOGCAT
extern "C" const unsigned char pbam00_ack_logcat_start[];
extern "C" const unsigned char pbam00_ack_logcat_end[];
bool StageAckLogcat(const std::string& dir) {
    const std::string binary = dir + "/ack-logcat";
    constexpr char target[] = "/dev/pbam00-ack-logcat";
    android::base::unique_fd executable(open(binary.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0755));
    android::base::unique_fd alias(open(target, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0755));
    char label[256];
    const ssize_t size = getxattr("/system/bin/logcat", "security.selinux", label, sizeof(label));
    // A bind inherits the cache source's NOSUID restriction. Preserve the
    // trusted system executable's real VFS flags on this one read-only bind;
    // otherwise SELinux correctly refuses its normal logpersist transition.
    std::string mounts;
    unsigned long flags = 0;
    size_t longest = 0;
    const std::string system_executable = "/system/bin/logcat";
    if (!android::base::ReadFileToString("/proc/mounts", &mounts, true)) return false;
    for (const auto& line : android::base::Split(mounts, "\n")) {
        const auto bits = android::base::Split(line, " ");
        if (bits.size() < 4 || bits[1].size() <= longest ||
            (bits[1] != "/" && system_executable.rfind(bits[1] + "/", 0) != 0)) continue;
        flags = 0;
        PbAm00OverlayMountOptions(bits[3].c_str(), flags);
        longest = bits[1].size();
    }
    if (!longest || !(flags & MS_RDONLY) || (flags & MS_NOEXEC)) { errno = EINVAL; return false; }
    return executable >= 0 && alias >= 0 && size > 0 &&
        android::base::WriteFully(executable, pbam00_ack_logcat_start, pbam00_ack_logcat_end - pbam00_ack_logcat_start) &&
        fchmod(executable, 0755) == 0 && fsetxattr(executable, "security.selinux", label, size, 0) == 0 &&
        fsync(executable) == 0 && mount(binary.c_str(), target, nullptr, MS_BIND, nullptr) == 0 &&
        mount(nullptr, target, nullptr, MS_BIND | MS_REMOUNT | flags, nullptr) == 0;
}
#endif

#ifdef PBAM00_ACK_INIT_DIAGNOSTIC
extern "C" const unsigned char pbam00_ack_init_start[];
extern "C" const unsigned char pbam00_ack_init_end[];
bool StageAckPolicyLogger(const std::string& dir) {
    const std::string binary = dir + "/diagnostic-init";
    android::base::unique_fd executable(open(binary.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0755));
    char label[256];
    ssize_t size = getxattr("/system/bin/init", "security.selinux", label, sizeof(label));
    if (executable < 0 || size <= 0 || !android::base::WriteFully(executable, pbam00_ack_init_start,
            pbam00_ack_init_end - pbam00_ack_init_start) || fchmod(executable, 0755) ||
        fsetxattr(executable, "security.selinux", label, size, 0) || fsync(executable) ||
        mount(binary.c_str(), "/system/bin/init", nullptr, MS_BIND, nullptr)) return false;
    unlink(binary.c_str());
    const std::string log = dir + "/selinux-init.txt";
    android::base::unique_fd output(open(log.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0600));
    constexpr char context[] = "u:object_r:tmpfs:s0";
    constexpr char alias[] = "/dev/pbam00-init-policy-log";
    android::base::unique_fd target(open(alias, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0600));
    return output >= 0 && target >= 0 && fsetxattr(output, "security.selinux", context, sizeof(context), 0) == 0 &&
        fsync(output) == 0 && mount(log.c_str(), alias, nullptr, MS_BIND, nullptr) == 0;
}
#endif

void PrepareAckStage() {
    std::string board, cmd, bootid;
    if (!android::base::ReadFileToString("/proc/cmdline", &cmd) ||
        !android::base::ReadFileToString("/proc/sys/kernel/random/boot_id", &bootid)) return;
    const auto args = android::base::Split(android::base::Trim(cmd), " ");
    auto has_arg = [&](const char* arg) { return std::find(args.begin(), args.end(), arg) != args.end(); };
    if (!has_arg("androidboot.serialno=b658f72c") ||
        !(has_arg("a5bootguard=80") || has_arg("a5bootguard=300"))) return;
    bootid = android::base::Trim(bootid);
    if (bootid.size() != 36 || bootid.find_first_not_of("0123456789abcdef-") != std::string::npos) return;
    std::string dir = "/cache/a5-pixelos-" + bootid;
    struct stat mounted{}, device{};
    if (stat("/cache", &mounted) || stat("/dev/block/mmcblk0p33", &device) ||
        !S_ISBLK(device.st_mode) || mounted.st_dev != device.st_rdev ||
        !android::base::ReadFileToString("/sys/class/block/mmcblk0p33/uevent", &board) ||
        board.find("\nPARTNAME=cache\n") == std::string::npos || mkdir(dir.c_str(), 0700)) return;
#ifdef PBAM00_ACK_OVERLAY_REMOUNTER
    const bool remounter_ready = StageAckRemounter(dir);
#endif
#ifdef PBAM00_ACK_INIT_DIAGNOSTIC
    const bool policy_logger_ready = StageAckPolicyLogger(dir);
#endif
    // Vendor init writes a boot-specific timestamp on each real action/property transition.
    std::string trace;
    for (const char* stage : {"early-init", "init", "early-fs", "fs", "post-fs", "late-fs", "post-fs-data", "boot"}) {
        trace += "\non " + std::string(stage) + "\n    write " + dir + "/" + stage + " stage-" + stage + "\n";
    }
    for (const char* service : {"adbd", "servicemanager", "logd", "apexd", "zygote", "surfaceflinger", "bootanim"}) {
        trace += "\non property:init.svc." + std::string(service) + "=running\n    copy /proc/uptime " + dir + "/svc-" + service + "\n";
    }
    trace += "\non post-fs-data\n    write " + dir + "/post-fs-data stage-post-fs-data\n";
    trace += "\non property:sys.boot_completed=1\n    write " + dir + "/boot-completed sys.boot_completed-1\n";
    // logcat runs under Android's existing logpersist domain. Bind the ext4
    // directory so it keeps the same label and ownership as a logd spool.
    const std::string service_logs = dir + "/android-logd";
    const char* alias = "/dev/pbam00-service-logs";
    const char context[] = "u:object_r:misc_logd_file:s0";
    bool have_service_log = mkdir(service_logs.c_str(), 0700) == 0 &&
        chown(service_logs.c_str(), 1036, 1007) == 0 &&
        setxattr(service_logs.c_str(), "security.selinux", context, sizeof(context), 0) == 0 &&
        mkdir(alias, 0700) == 0 && mount(service_logs.c_str(), alias, nullptr, MS_BIND, nullptr) == 0;
    android::base::unique_fd cache_fd(open("/cache", O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW));
    std::string report = cache_fd >= 0 ? ReclaimArchivedAckTraces(cache_fd) : "cache archive open failed\n";
#ifdef PBAM00_ACK_INIT_DIAGNOSTIC
    report += policy_logger_ready ? "diagnostic init and durable policy logger staged\n" : "diagnostic policy logger staging failed\n";
#endif
#ifdef PBAM00_ACK_OVERLAY_REMOUNTER
    report += remounter_ready ? "A5 overlay remounter VFS flag adapter staged\n" : "A5 overlay remounter staging failed\n";
#endif
    report += AcknowledgeArchivedBootlog();
    report += AckCpuProbe();
    if (!PrepareAckGraphics(report)) {
        report += "native ACK graphics overlay failed: " + std::string(strerror(errno)) + "\n";
    }
    bool continuous_logcat = false;
#ifdef PBAM00_ACK_CONTINUOUS_LOGCAT
    continuous_logcat = StageAckLogcat(dir);
    report += continuous_logcat ? "continuous ACK logcat staged; line-flushed new messages only\n" :
        "continuous ACK logcat staging failed: " + std::string(strerror(errno)) + "; periodic fallback\n";
#endif
    if (have_service_log) {
        // ext4 passes its synchronous-write flag to newly created and rotated log files.
        android::base::unique_fd log_dir(open(service_logs.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC));
        long flags = 0;
        bool durable = log_dir >= 0 && ioctl(log_dir, FS_IOC_GETFLAGS, &flags) == 0;
        if (durable) {
            flags |= FS_SYNC_FL;
            durable = ioctl(log_dir, FS_IOC_SETFLAGS, &flags) == 0 && fsync(log_dir) == 0;
        }
        report += durable ? "service log synchronous writes enabled\n" :
                "service log synchronous writes failed: " + std::string(strerror(errno)) + "\n";
        // Bound synchronous log traffic while retaining shutdown requests and HAL failures.
        // Short dumps exit normally, flushing logcat's FILE buffer before a warm reset.
        trace += "\nservice pbam00-trace-services /system/bin/logcat -d -t 1200 -b main -b system -v monotonic -f /dev/pbam00-service-logs/services.txt -r 256 -n 2 "
                 "-e QSEE|qsee|Key[Mm]aster|keymaster|[Kk]eystore|RPMB|[Ss]hutdown|powerctl|[Rr]eboot|[Ff]atal|FATAL|[Cc]ritical|[Aa]bort|CANNOT.LINK|SurfaceFlinger|surfaceflinger|composer|gralloc|[Aa]lloc|[Gg][Bb][Mm]|cros|HidlServiceManagement|Zygote|SystemServer|ActivityManager|BootAnimation|RenderEngine|Vulkan|Watchdog|SDM|BpfLoader|libbpf|security.maintenance *:V\n"
                 "    class core\n    user logd\n    group log\n    disabled\n    restart_period 4\n"
                 "\nservice pbam00-trace-crash /system/bin/logcat -d -t 400 -b crash -v monotonic -f /dev/pbam00-service-logs/crash.txt -r 128 -n 1 *:V\n"
                 "    class core\n    user logd\n    group log\n    disabled\n    restart_period 4\n"
                 // logcat -e matches message text only. Keep graphics tags in an
                 // independent small dump so terse Vulkan BAIL/loader errors survive.
                 "\nservice pbam00-trace-graphics /system/bin/logcat -d -t 1600 -b main -b system -v monotonic -f /dev/pbam00-service-logs/graphics.txt -r 128 -n 1 "
                 "RenderEngine:V vulkan:V Vulkan:V libEGL:V SwiftShader:V SurfaceFlinger:V GraphicBufferAllocator:V Gralloc4:V minigbm:V hwc-drm:V hwc3:V *:S\n"
                 "    class core\n    user logd\n    group log\n    disabled\n    restart_period 2\n"
                 "\non early-fs\n    start pbam00-trace-services\n    start pbam00-trace-crash\n    start pbam00-trace-graphics\n";
    }
    if (continuous_logcat) {
        // stdout is flushed by the actual logcat after every message. No -d:
        // retain a single live reader; only a failed reader is restarted.
        trace = android::base::StringReplace(trace,
            "/system/bin/logcat -d -t 1200 -b main -b system -v monotonic -f /dev/pbam00-service-logs/services.txt -r 256 -n 2",
            "/dev/pbam00-ack-logcat /dev/pbam00-service-logs/services.txt -T 1200 -b main -b system -v monotonic", true);
        trace = android::base::StringReplace(trace,
            "/system/bin/logcat -d -t 400 -b crash -v monotonic -f /dev/pbam00-service-logs/crash.txt -r 128 -n 1",
            "/dev/pbam00-ack-logcat /dev/pbam00-service-logs/crash.txt -T 400 -b crash -v monotonic", true);
        trace = android::base::StringReplace(trace,
            "/system/bin/logcat -d -t 1600 -b main -b system -v monotonic -f /dev/pbam00-service-logs/graphics.txt -r 128 -n 1",
            "/dev/pbam00-ack-logcat /dev/pbam00-service-logs/graphics.txt -T 1600 -b main -b system -v monotonic", true);
        trace = android::base::StringReplace(trace, "restart_period 4", "restart_period 10", true);
        trace = android::base::StringReplace(trace, "restart_period 2", "restart_period 10", true);
    }
    const char* old_mmc = "/dev/block/platform/soc/7824900.sdhci";
    const char* new_mmc = "/dev/block/platform/soc@0/7824900.mmc";
    auto apply = [&](const char* path, const char* oldval, const char* newval, const std::string& extra = {}) {
        bool ok = AdaptConfig(path, oldval, newval, extra);
        report += std::string(path) + (ok ? " ok\n" : " failed: " + std::string(strerror(errno)) + "\n");
    };
    apply("/vendor/etc/fstab.qcom", old_mmc, new_mmc, "");
    // Older PBAM00 vendor builds still declare only the downstream controller path.
    const char* context_path = "/vendor/etc/selinux/vendor_file_contexts";
    const std::string ssd_rule = "/dev/block/platform/soc@0/7824900\\.mmc/by-name/ssd    u:object_r:ssd_device:s0\n";
    const char* legacy_rule = "/dev/block/platform/soc/7824900.sdhci/by-name/ssd                   u:object_r:ssd_device:s0\n";
    std::string contexts;
    if (!android::base::ReadFileToString(context_path, &contexts)) {
        report += "SSD label map read failed\n";
    } else if (contexts.find(ssd_rule) != std::string::npos) {
        report += "ACK SSD label map present\n";
    } else if (contexts.find("/dev/block/platform/soc@0/7824900\\.mmc/by-name/ssd") == std::string::npos) {
        apply(context_path, legacy_rule, legacy_rule, "\n" + ssd_rule);
    } else {
        report += "unexpected ACK SSD label map\n";
    }
    // Provide the device-tree rule to probes booting a previously installed vendor.
    apply("/vendor/etc/ueventd.rc",
          "# SPDX-License-Identifier: Apache-2.0\n# PBAM00 A.35 graphics nodes;",
          "# SPDX-License-Identifier: Apache-2.0\n"
          "# Parallelize the complete sysfs labeling pass on PBAM00.\n"
          "parallel_restorecon enabled\n"
          "parallel_restorecon_dir /sys\n"
          "parallel_restorecon_dir /sys/module\n"
          "parallel_restorecon_dir /sys/devices\n"
          "parallel_restorecon_dir /sys/devices/virtual\n"
          "\n"
          "# A.35 librpmb opens the MMC RPMB character device under /dev/block.\n"
          "subsystem mmc_rpmb\n"
          "    devname uevent_devpath\n"
          "    dirname /dev/block\n"
          "\n"
          "# PBAM00 A.35 graphics nodes;");
    apply("/vendor/etc/init/hw/init.pbam00.usb.rc", "setprop sys.usb.controller 7000000.dwc3", "setprop sys.usb.controller 7000000.usb");
#ifdef PBAM00_ACK_EARLY_ADB_RC
    // The framework owns apexd.status. Parse this device action from a
    // system rc so it runs in init, matching the formal product install.
    apply("/system/etc/init/hw/init.rc", "on early-init", "on early-init",
          "\n" PBAM00_ACK_EARLY_ADB_RC);
#endif
    apply("/vendor/etc/init/hw/init.qcom.rc",
          "symlink /dev/block/platform/soc/7824900.sdhci /dev/block/bootdevice",
          "symlink /dev/block/platform/soc@0/7824900.mmc /dev/block/7824900.sdhci\n"
          "    symlink /dev/block/7824900.sdhci /dev/block/bootdevice", trace);
    // Match the complete legacy service; current vendor sources already declare its interface.
    apply("/vendor/etc/init/init.pbam00.hardware.rc",
          "service keymaster-3-0 /vendor/bin/hw/android.hardware.keymaster@3.0-service-qti\n"
          "    class early_hal\n    user system\n    group system drmrpc\n\n",
          "service keymaster-3-0 /vendor/bin/hw/android.hardware.keymaster@3.0-service-qti\n"
          "    class early_hal\n    user system\n    group system drmrpc\n"
          "    interface android.hardware.keymaster@3.0::IKeymasterDevice default\n\n");
    if (!MountAckGraphics(report)) report += "native graphics mount failed: " + std::string(strerror(errno)) + "\n";
    if (cmd.find("a5cachetrace=1")!=std::string::npos) {
        report += StartCacheTrace(dir) ? "late cache trace started\n" : "late cache trace failed: " + std::string(strerror(errno)) + "\n";
    }
    android::base::unique_fd first_report(open((dir + "/first-stage.txt").c_str(),
        O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC | O_NOFOLLOW, 0600));
    if (first_report >= 0 && android::base::WriteStringToFd(report, first_report)) fsync(first_report);
    android::base::unique_fd trace_directory(open(dir.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC));
    if (trace_directory >= 0) fsync(trace_directory);
    // Keep init as PID 1. Access checks on later samples remain under the real policy.
    auto snapshot = [&](const char* suffix) {
        static char buffer[512 * 1024];
        int len = klogctl(3, buffer, sizeof(buffer));
        if (len <= 0) return;
        android::base::unique_fd out(open((dir + suffix).c_str(), O_CREAT|O_EXCL|O_WRONLY|O_CLOEXEC|O_NOFOLLOW, 0600));
        if (out >= 0 && android::base::WriteFully(out, buffer, len)) fsync(out);
    };
    snapshot("/kmsg-00.txt");
    if (fork() == 0) {
        for (unsigned i = 1; i <= 8; ++i) {
            usleep(i <= 4 ? 300000 : 5000000);
            char name[32]; snprintf(name, sizeof(name), "/kmsg-%02u.txt", i);
            snapshot(name);
        }
        _exit(0);
    }
}
}
