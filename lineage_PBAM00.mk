# SPDX-License-Identifier: Apache-2.0
TARGET_SUPPORTS_OMX_SERVICE := false
$(call inherit-product, $(SRC_TARGET_DIR)/product/core_64_bit.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/full_base_telephony.mk)
$(call inherit-product, vendor/lineage/config/common_full_phone.mk)
$(call inherit-product, device/oppo/PBAM00/device.mk)
include device/oppo/PBAM00/product-common.mk
PRODUCT_NAME := lineage_PBAM00
