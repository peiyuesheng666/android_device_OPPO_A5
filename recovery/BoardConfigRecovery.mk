# Dedicated PBAM00 rescue kernel; provenance records the tested build.
PBAM00_RECOVERY_KERNEL := $(DEVICE_PATH)/recovery/prebuilt/Image.gz-dtb
# Preserve the failed system's logdump and OOPS records on rescue startup.
# Recovery still exposes its live dmesg through root ADB.
PBAM00_RECOVERY_CMDLINE := console=ttyMSM0,115200,n8 androidboot.console=ttyMSM0 androidboot.hardware=qcom msm_rtb.filter=0x237 ehci-hcd.park=3 lpm_levels.sleep_disabled=1 androidboot.bootdevice=7824900.sdhci earlycon=msm_serial_dm,0x78af000 ramoops.mem_address=0x91400000 ramoops.mem_size=0x100000 ramoops.record_size=0x20000 ramoops.dump_oops=0 ramoops.console_size=0 ramoops.pmsg_size=0x40000 pstore.compress=none a5logpart=0 a5bootguard=0 sdhci_msm.bus_mode=4 panic=0 loglevel=8 buildvariant=userdebug

# mkbootimg uses the last value for these arguments. The existing recovery-only
# argument hook selects a separately embedded kernel without shared rule changes.
BOARD_RECOVERY_MKBOOTIMG_ARGS := $(BOARD_MKBOOTIMG_ARGS)
BOARD_RECOVERY_MKBOOTIMG_ARGS += --kernel $(PBAM00_RECOVERY_KERNEL)
BOARD_RECOVERY_MKBOOTIMG_ARGS += --cmdline "$(PBAM00_RECOVERY_CMDLINE)"
BOARD_RECOVERY_MKBOOTIMG_ARGS += --os_version 8.1.0 --os_patch_level 2021-03
TARGET_RECOVERY_FSTAB := $(DEVICE_PATH)/recovery/recovery.fstab
TARGET_RECOVERY_DEVICE_DIRS := $(DEVICE_PATH)
BOARD_RECOVERY_IMAGE_PREPARE = python3 $(DEVICE_PATH)/tools/prepare-recovery.py --root $(TARGET_RECOVERY_ROOT_OUT)
TARGET_RECOVERY_UI_SCREEN_WIDTH := 720
TARGET_RECOVERY_UI_SCREEN_HEIGHT := 1520
TARGET_RECOVERY_UI_LIB := librecovery_ui_pbam00
# Device UI reserves the battery row and wraps complete version information.
# prepare-recovery.py applies recovery-only 280 dpi and 16x28 bitmap fonts.
TARGET_RECOVERY_UI_BRIGHTNESS_FILE := /sys/class/leds/lcd-backlight/brightness
TARGET_RECOVERY_UI_MAX_BRIGHTNESS_FILE := /sys/class/leds/lcd-backlight/max_brightness
TARGET_RECOVERY_UI_BRIGHTNESS_NORMAL := 68
TARGET_RECOVERY_UI_BRIGHTNESS_DIMMED := 30
