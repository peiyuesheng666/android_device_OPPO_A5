# SPDX-License-Identifier: Apache-2.0
# Use only for the explicit ACK hardware port. Missing ALSA is reported ENODEV.
ifeq ($(PBAM00_ACK_GRAPHICS),true)
PRODUCT_PACKAGES += audio.primary.pbam00_ack
PRODUCT_VENDOR_PROPERTIES := $(filter-out ro.hardware.audio.primary=%,$(PRODUCT_VENDOR_PROPERTIES))
PRODUCT_VENDOR_PROPERTIES += ro.hardware.audio.primary=pbam00_ack
endif
