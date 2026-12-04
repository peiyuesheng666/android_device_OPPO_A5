# SPDX-License-Identifier: Apache-2.0
ifeq ($(TARGET_DEVICE):$(PBAM00_ACK_GRAPHICS):$(PBAM00_ACK_FREEDRENO),PBAM00:true:true)
ifeq ($(strip $(PBAM00_ACK_FREEDRENO_ARM64)),)
$(error Build arm64 with tools/build-ack-freedreno.py and set PBAM00_ACK_FREEDRENO_ARM64)
endif
ifeq ($(strip $(PBAM00_ACK_FREEDRENO_ARM)),)
$(error Build arm with tools/build-ack-freedreno.py and set PBAM00_ACK_FREEDRENO_ARM)
endif
pbam00_freedreno_device := $(LOCAL_PATH)
pbam00_freedreno_stamp := $(call intermediates-dir-for,PACKAGING,pbam00-ack-freedreno)/verified.stamp
$(pbam00_freedreno_stamp): PRIVATE_ARM64 := $(PBAM00_ACK_FREEDRENO_ARM64)
$(pbam00_freedreno_stamp): PRIVATE_ARM := $(PBAM00_ACK_FREEDRENO_ARM)
$(pbam00_freedreno_stamp): PRIVATE_VERIFIER := $(LOCAL_PATH)/tools/verify-ack-freedreno.py
$(pbam00_freedreno_stamp): $(LOCAL_PATH)/tools/verify-ack-freedreno.py $(LOCAL_PATH)/tools/ack_freedreno.py \
    $(LOCAL_PATH)/tools/ack_freedreno_gmem.py $(LOCAL_PATH)/tools/build-ack-freedreno.py \
    $(PBAM00_ACK_FREEDRENO_ARM64)/build-manifest.json $(PBAM00_ACK_FREEDRENO_ARM)/build-manifest.json \
    $(foreach d,$(PBAM00_ACK_FREEDRENO_ARM64) $(PBAM00_ACK_FREEDRENO_ARM),$(foreach f,libEGL_mesa libGLESv1_CM_mesa libGLESv2_mesa libgallium_dri,$(d)/runtime/$(f).so))
	python3 $(PRIVATE_VERIFIER) --arm64 $(PRIVATE_ARM64) --arm $(PRIVATE_ARM) --stamp $@

define pbam00-freedreno-prebuilt
include $$(CLEAR_VARS)
LOCAL_MODULE := $(1).pbam00.$(2)
LOCAL_MODULE_CLASS := SHARED_LIBRARIES
LOCAL_MODULE_STEM := $(1)
LOCAL_MODULE_SUFFIX := .so
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := $(3)
LOCAL_PREBUILT_MODULE_FILE := $(4)/runtime/$(1).so
LOCAL_MODULE_RELATIVE_PATH := $(5)
LOCAL_SHARED_LIBRARIES := $(6)
LOCAL_ADDITIONAL_DEPENDENCIES := $$(pbam00_freedreno_stamp)
include $$(BUILD_PREBUILT)
endef
$(foreach a,arm64 arm,\
  $(eval $(call pbam00-freedreno-prebuilt,libgallium_dri,$(a),$(if $(filter arm64,$(a)),64,32),$(if $(filter arm64,$(a)),$(PBAM00_ACK_FREEDRENO_ARM64),$(PBAM00_ACK_FREEDRENO_ARM)),,libcutils liblog libsync libdrm libz libm libdl libc))\
  $(eval $(call pbam00-freedreno-prebuilt,libEGL_mesa,$(a),$(if $(filter arm64,$(a)),64,32),$(if $(filter arm64,$(a)),$(PBAM00_ACK_FREEDRENO_ARM64),$(PBAM00_ACK_FREEDRENO_ARM)),egl,libgallium_dri.pbam00.$(a) libcutils libhardware liblog libnativewindow libsync libdrm libm libdl libc))\
  $(foreach l,libGLESv1_CM_mesa libGLESv2_mesa,$(eval $(call pbam00-freedreno-prebuilt,$(l),$(a),$(if $(filter arm64,$(a)),64,32),$(if $(filter arm64,$(a)),$(PBAM00_ACK_FREEDRENO_ARM64),$(PBAM00_ACK_FREEDRENO_ARM)),egl,libgallium_dri.pbam00.$(a) libc))))
endif
