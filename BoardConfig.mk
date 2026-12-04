# SPDX-License-Identifier: Apache-2.0
DEVICE_PATH := device/oppo/PBAM00

# Forward only host Go resource controls to the A5 Ninja/Siso executor.
BUILD_BROKEN_NINJA_USES_ENV_VARS += GOMEMLIMIT GOGC GOMAXPROCS

TARGET_BOARD_PLATFORM := msm8953
# Force the class-native graphics stack to build against the real A5
# mapper/allocator 4.0 implementation. HWC2.1's private mapper2 ABI is kept
# only for its vendor backend and is not exposed as a public HAL.
TARGET_USES_GRALLOC4 := true
# Select the existing real ION implementation used by A5 mapper4 and stock HALs.
# This selects ion_legacy.c; it does not select a legacy graphics mapper.
$(call soong_config_set_bool,libion,legacy_impl,true)
# Select the A5 source-built first-stage init through Soong's prebuilt selector.
# Other devices retain their original source module because this is A5-only.
$(call soong_config_set_bool,PBAM00,shared_boot_init,true)
# Match the original A.35 RFS links through existing platform modules.
$(call soong_config_set,rfs,persist_symlink_target,default)
$(call soong_config_set,rfs,firmware_symlink_target,firmware)
$(call soong_config_set,rfs,mpss_firmware_symlink_target,firmware)
TARGET_BOOTLOADER_BOARD_NAME := msm8953
TARGET_NO_BOOTLOADER := true
TARGET_OTA_ASSERT_DEVICE := PBAM00
TARGET_ARCH := arm64
TARGET_ARCH_VARIANT := armv8-a
TARGET_CPU_ABI := arm64-v8a
TARGET_CPU_VARIANT := cortex-a53
TARGET_2ND_ARCH := arm
TARGET_2ND_ARCH_VARIANT := armv8-a
TARGET_2ND_CPU_ABI := armeabi-v7a
TARGET_2ND_CPU_ABI2 := armeabi
TARGET_2ND_CPU_VARIANT := cortex-a53

TARGET_KERNEL_ARCH := arm64
TARGET_KERNEL_HEADER_ARCH := arm64
TARGET_KERNEL_SOURCE := kernel/oppo/PBAM00
TARGET_KERNEL_CONFIG := oppo_a5_419_defconfig
# Match the Clang/GNU toolchain used by the kernel that booted on PBAM00.
TARGET_KERNEL_CLANG_PATH := $(abspath prebuilts/clang/host/linux-x86/proton-a5)
KERNEL_CROSS_COMPILE := CROSS_COMPILE=aarch64-linux-gnu- CROSS_COMPILE_ARM32=arm-linux-gnueabi-
KERNEL_CC := CC=clang LD=aarch64-linux-gnu-ld
# This 4.19 tree treats LLVM=0 as enabled: an empty value selects GNU tools.
TARGET_KERNEL_ADDITIONAL_FLAGS += LLVM= LLVM_IAS=1
TARGET_KERNEL_ADDITIONAL_FLAGS += HOSTCC=/usr/bin/gcc HOSTCXX=/usr/bin/g++
TARGET_KERNEL_ADDITIONAL_FLAGS += HOSTCFLAGS="-O2 -fcommon" HOSTLDFLAGS=
BOARD_KERNEL_IMAGE_NAME := Image.gz-dtb
BOARD_KERNEL_BASE := 0x80000000
BOARD_KERNEL_PAGESIZE := 2048
BOARD_BOOT_HEADER_VERSION := 0
BOARD_MKBOOTIMG_ARGS += --header_version 0 --kernel_offset 0x00008000
BOARD_MKBOOTIMG_ARGS += --ramdisk_offset 0x01000000 --second_offset 0x00f00000 --tags_offset 0x00000100
BOARD_KERNEL_CMDLINE := console=ttyMSM0,115200,n8 androidboot.console=ttyMSM0 androidboot.hardware=qcom androidboot.bootdevice=7824900.sdhci
BOARD_KERNEL_CMDLINE += firmware_class.path=/vendor/firmware sdhci_msm.bus_mode=4 pstore.compress=none
BOARD_KERNEL_CMDLINE += ramoops.mem_address=0x93f00000 ramoops.mem_size=0x100000 ramoops.record_size=0x20000 ramoops.dump_oops=1
# Match the A5 DT fallback, including the driver's previously implicit defaults.
BOARD_KERNEL_CMDLINE += ramoops.ftrace_size=0x1000 ramoops.ecc=0 ramoops.mem_type=0
# Explicit A5 80-second boot deadline; sys.boot_completed disarms it.
BOARD_KERNEL_CMDLINE += ramoops.console_size=0x20000 ramoops.pmsg_size=0x20000 a5logpart=1 a5bootguard=80 panic=5 oops=panic

BOARD_FLASH_BLOCK_SIZE := 131072
BOARD_BOOTIMAGE_PARTITION_SIZE := 67108864
# Keep the actual A5 boot ramdisk (including standard early /dev nodes) in
# target-files instead of legacy releasetools rebuilding it without node data.
BOARD_COPY_BOOT_IMAGE_TO_TARGET_FILES := true
BOARD_RECOVERYIMAGE_PARTITION_SIZE := 67108864
BOARD_SYSTEMIMAGE_PARTITION_SIZE := 10737418240
BOARD_VENDORIMAGE_PARTITION_SIZE := 1476395008
BOARD_CACHEIMAGE_PARTITION_SIZE := 268435456
BOARD_SYSTEMIMAGE_FILE_SYSTEM_TYPE := ext4
BOARD_VENDORIMAGE_FILE_SYSTEM_TYPE := ext4
BOARD_CACHEIMAGE_FILE_SYSTEM_TYPE := ext4
BOARD_USERDATAIMAGE_FILE_SYSTEM_TYPE := f2fs
TARGET_COPY_OUT_VENDOR := vendor
TARGET_USERIMAGES_USE_EXT4 := true
TARGET_USERIMAGES_USE_F2FS := true
BOARD_USES_RECOVERY_AS_BOOT := false
BOARD_AVB_ENABLE := false
include $(DEVICE_PATH)/recovery/BoardConfigRecovery.mk

# Legacy A.35 HAL inventory; Android 17 FCM acceptance remains to be tested.
DEVICE_MANIFEST_FILE := vendor/oppo/PBAM00/hardware-manifest.xml
DEVICE_MANIFEST_FILE += $(DEVICE_PATH)/configs/vintf/audio-manifest.xml
DEVICE_MANIFEST_FILE += $(DEVICE_PATH)/interfaces/radio/ims-radio-manifest.xml
ifneq ($(PBAM00_ACK_GRAPHICS),true)
DEVICE_MANIFEST_FILE += $(DEVICE_PATH)/src/graphics4/manifest.xml
endif
DEVICE_FRAMEWORK_COMPATIBILITY_MATRIX_FILE += $(DEVICE_PATH)/configs/vintf/framework-compatibility-matrix.xml
BOARD_VENDOR_SEPOLICY_DIRS += $(DEVICE_PATH)/sepolicy/vendor
# C17 uses hal_imsrtp as a platform attribute. Keep the A5 vendor process
# type in a private namespace through the existing policy/context m4 API.
BOARD_SEPOLICY_M4DEFS += hal_imsrtp=a5_hal_imsrtp hal_imsrtp_exec=a5_hal_imsrtp_exec
DEVICE_MANIFEST_FILE += $(DEVICE_PATH)/src/opluscompat/manifest.xml
# The target checkout carries a policy family that explicitly supports msm8953.
include device/qcom/sepolicy-legacy-um/SEPolicy.mk
TARGET_SYSTEM_PROP += $(DEVICE_PATH)/configs/properties/system.prop
TARGET_VENDOR_PROP += $(DEVICE_PATH)/configs/properties/vendor.prop

# A-only: product and system_ext live inside the physical system partition.
TARGET_COPY_OUT_PRODUCT := system/product
TARGET_COPY_OUT_SYSTEM_EXT := system/system_ext
# A.35 rejects symlink components in sensor registry paths.
include $(DEVICE_PATH)/configs/sensors/BoardConfigSensors.mk
BOARD_VENDOR_SEPOLICY_DIRS += $(DEVICE_PATH)/configs/runtime/sepolicy
include $(DEVICE_PATH)/interfaces/usb/BoardConfigUsb.mk
BOARD_ROOT_EXTRA_SYMLINKS += /vendor/firmware_mnt:firmware /vendor/dsp:dsp

# Build Pronto from the matching 4.19 source; never ship A.35's 4.9 module.
BOARD_HAS_QCOM_WLAN := true
BOARD_WLAN_DEVICE := qcwcn
BOARD_WPA_SUPPLICANT_DRIVER := NL80211
# Select the real QCA callback library; an unset value compiles driver_cmd out.
BOARD_WPA_SUPPLICANT_PRIVATE_LIB := //hardware/qcom-caf/wlan/qcwcn:lib_driver_cmd_qcwcn
BOARD_HOSTAPD_DRIVER := NL80211
WPA_SUPPLICANT_VERSION := VER_0_8_X
WIFI_HIDL_UNIFIED_SUPPLICANT_SERVICE_RC_ENTRY := true
WIFI_DRIVER_FW_PATH_STA := sta
WIFI_DRIVER_FW_PATH_AP := ap
WIFI_DRIVER_FW_PATH_P2P := p2p
TARGET_SCREEN_DENSITY := 300
# Preserve the verified A.35 RFS directory/link ownership in future images.
TARGET_FS_CONFIG_GEN += vendor/oppo/PBAM00/rfs/config.fs

# Export this legacy kernel's header-generator variables to Soong.
include vendor/lineage/config/BoardConfigKernel.mk
include vendor/lineage/config/BoardConfigSoong.mk
# The header generator runs in a chdir-enabled sbox with declared kernel inputs.
# Keep its absolute genDir inside that sandbox instead of prefixing BUILD_TOP.
# These overrides affect Soong's UAPI action only, not the kernel image build.
# BoardConfigLineage exports these variables again after the device config.
# Keep only these A5 Soong values fixed across that later export.
override SOONG_CONFIG_lineageVarsPlugin_KERNEL_BUILD_OUT_PREFIX :=
override SOONG_CONFIG_lineageVarsPlugin_KERNEL_MAKE_FLAGS := $(KERNEL_MAKE_FLAGS) $(KERNEL_CC)
# Load the board's narrow macro restrictions after the original QCOM macros.
BOARD_VENDOR_SEPOLICY_DIRS += $(DEVICE_PATH)/sepolicy/shared

# The formal system image merges root_dir; supply the metadata mount point
# for PixelOS as well as the boot ramdisk. C17 system is unchanged.
BOARD_ROOT_EXTRA_FOLDERS += metadata

# Native minigbm uses ACK DRM; keep these grants out of the 4.19 product.
ifeq ($(PBAM00_ACK_GRAPHICS),true)
BOARD_VENDOR_SEPOLICY_DIRS += $(DEVICE_PATH)/sepolicy/ack
endif

# LLVM JIT permissions apply only to the explicit CPU startup diagnostic.
ifeq ($(PBAM00_ACK_GRAPHICS):$(PBAM00_ACK_SOFTWARE_RENDERER),true:true)
BOARD_VENDOR_SEPOLICY_DIRS += $(DEVICE_PATH)/sepolicy/ack-software
SYSTEM_EXT_PRIVATE_SEPOLICY_DIRS += $(DEVICE_PATH)/sepolicy/ack-software-system-ext
endif
