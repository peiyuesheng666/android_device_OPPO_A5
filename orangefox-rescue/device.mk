LOCAL_PATH := device/oppo/PBAM00
PRODUCT_USE_DYNAMIC_PARTITIONS := false
PRODUCT_SHIPPING_API_LEVEL := 27
PRODUCT_PROPERTY_OVERRIDES += \
    ro.secure=0 \
    ro.debuggable=1 \
    ro.adb.secure=0 \
    service.adb.root=1 \
    persist.sys.usb.config=adb
PRODUCT_PACKAGES += recovery adbd
# Root files are installed through TARGET_RECOVERY_DEVICE_DIRS, then checked by
# the device preparation hook. No boot/vendor/system image is built here.
