# SPDX-License-Identifier: Apache-2.0
PRODUCT_COPY_FILES += \
    device/oppo/PBAM00/configs/sensors/init.pbam00.sensors.rc:$(TARGET_COPY_OUT_VENDOR)/etc/init/init.pbam00.sensors.rc

# Exact PBAM00 A.35 options from build_18031.prop.
PRODUCT_VENDOR_PROPERTIES += \
    ro.oppo.sensors.gravity=true \
    ro.oppo.sensors.gyro=true \
    ro.oppo.sensors.laccel=true \
    ro.oppo.sensors.orientation=true \
    ro.oppo.sensors.pickwake=true \
    ro.oppo.sensors.rotvec=true
