# SPDX-License-Identifier: Apache-2.0
# A real mount point is required: A.35 sns_fsa rejects dirname != realpath(dirname).
# Keep the normal fstab mount at /mnt/vendor/persist and bind its filesystem here.
BOARD_VENDOR_SEPOLICY_DIRS += $(DEVICE_PATH)/configs/sensors/sepolicy
