# SPDX-License-Identifier: Apache-2.0
# Explicit ACK selection; the verified downstream product remains the default.
ifeq ($(PBAM00_ACK_GRAPHICS),true)
PRODUCT_PACKAGES := $(filter-out pbam00_display_% pbam00_graphics_composer23 pbam00_graphics_mapper4 pbam00_graphics_allocator4 pbam00_libGLES_abi_guard,$(PRODUCT_PACKAGES))
PRODUCT_COPY_FILES += $(LOCAL_PATH)/configs/ack/init.pbam00.ack.rc:$(TARGET_COPY_OUT_SYSTEM)/etc/init/init.pbam00.ack.rc
PRODUCT_PACKAGES += overlay_remounter.pbam00 pbam00-ack-logcat \
    android.hardware.composer.hwc3-service.drm \
    android.hardware.graphics.allocator@4.0-service.minigbm_msm \
    android.hardware.graphics.mapper@4.0-impl.minigbm_msm \
    gralloc.minigbm_msm
PRODUCT_COPY_FILES := $(filter-out $(LOCAL_PATH)/rootdir/init.pbam00.display.rc:%,$(PRODUCT_COPY_FILES))
PRODUCT_VENDOR_PROPERTIES := $(filter-out ro.hardware.egl=% ro.hardware.gralloc=% ro.hardware.hwcomposer=%,$(PRODUCT_VENDOR_PROPERTIES))
PRODUCT_VENDOR_PROPERTIES += ro.hardware.gralloc=minigbm_msm ro.hardware.hwcomposer=drm
ifeq ($(PBAM00_ACK_FREEDRENO),true)
ifeq ($(PBAM00_ACK_SOFTWARE_RENDERER),true)
$(error Select exactly one A5 ACK renderer)
endif
PRODUCT_PACKAGES += $(foreach a,arm64 arm,$(foreach l,libEGL_mesa libGLESv1_CM_mesa libGLESv2_mesa libgallium_dri,$(l).pbam00.$(a)))
PRODUCT_VENDOR_PROPERTIES += ro.hardware.egl=mesa ro.hardware.vulkan=none
PRODUCT_SYSTEM_PROPERTIES += debug.renderengine.backend=skiaglthreaded debug.hwui.renderer=skiagl
endif
# CPU rendering is an explicit startup diagnostic, never a GPU acceptance claim.
# RenderEngine needs sync-FD semaphore import/export, implemented by Lavapipe.
ifeq ($(PBAM00_ACK_SOFTWARE_RENDERER),true)
PRODUCT_PACKAGES += vulkan.lvp.pbam00 libEGL_angle libGLESv2_angle AckSoftwareDisplayResOverlayPBAM00
PRODUCT_VENDOR_PROPERTIES += ro.hardware.egl=angle ro.hardware.vulkan=lvp
PRODUCT_SYSTEM_PROPERTIES += debug.renderengine.backend=skiavkthreaded \
    service.sf.prime_shader_cache=false
endif
endif
