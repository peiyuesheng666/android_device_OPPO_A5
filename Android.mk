LOCAL_PATH := $(call my-dir)
ifeq ($(TARGET_DEVICE),PBAM00)
# Track device-only preparation code and independent kernel as real inputs.
$(call intermediates-dir-for,PACKAGING,recovery)/ramdisk_files-timestamp: \
    $(LOCAL_PATH)/tools/prepare-recovery.py \
    $(LOCAL_PATH)/recovery/root/init.recovery.qcom.rc \
    $(LOCAL_PATH)/recovery/root/system/bin/a5-recovery-usb-log.sh \
    $(LOCAL_PATH)/recovery/prebuilt/Image.gz-dtb
$(PRODUCT_OUT)/recovery.img: $(LOCAL_PATH)/recovery/prebuilt/Image.gz-dtb
endif

include $(LOCAL_PATH)/configs/ack/freedreno.mk
