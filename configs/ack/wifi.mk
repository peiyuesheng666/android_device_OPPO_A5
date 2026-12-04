# SPDX-License-Identifier: Apache-2.0
ifeq ($(PBAM00_ACK_GRAPHICS),true)
# Use real wificond for ACK wcn36xx; retain normal supplicant and vendor HAL.
PRODUCT_PACKAGES += AckWifiResOverlayPBAM00
endif
