// SPDX-License-Identifier: MIT
// A5 CPU-renderer adapter: AHB images learn the real gralloc layout at bind.
// Preserve real imports; apply gralloc layouts to AHB binds and deferred ANB aliases.
#include "lvp_private.h"
#include "vk_android.h"
#include "frontend/winsys_handle.h"
#include "util/u_inlines.h"
#include <drm_fourcc.h>
#include <sys/system_properties.h>
#include "util/log.h"

VKAPI_ATTR VkResult VKAPI_CALL
__real_lvp_BindImageMemory2(VkDevice device, uint32_t count,
                          const VkBindImageMemoryInfo *infos);
VKAPI_ATTR VkResult VKAPI_CALL
__wrap_lvp_BindImageMemory2(VkDevice device, uint32_t count,
                          const VkBindImageMemoryInfo *infos);

static VkResult
pbam00_ahb_layout(struct lvp_device *device, struct lvp_image *image,
                 struct lvp_device_memory *mem, VkDeviceSize offset)
{
   VkImageDrmFormatModifierExplicitCreateInfoEXT modifier;
   VkSubresourceLayout layouts[LVP_MAX_PLANE_COUNT];
   VkResult result = vk_android_get_ahb_layout(mem->vk.ahardware_buffer,
                                              &modifier, layouts,
                                              LVP_MAX_PLANE_COUNT);
   if (result != VK_SUCCESS)
      return result;
   if (modifier.drmFormatModifier != DRM_FORMAT_MOD_LINEAR ||
       modifier.drmFormatModifierPlaneCount != image->plane_count ||
       image->disjoint || image->vk.mip_levels != 1 ||
       image->vk.array_layers != 1)
      return VK_ERROR_FORMAT_NOT_SUPPORTED;

   struct pipe_resource *resources[LVP_MAX_PLANE_COUNT] = {0};
   uint64_t sizes[LVP_MAX_PLANE_COUNT] = {0};
   uint64_t total = 0;
   for (unsigned p = 0; p < image->plane_count; p++) {
      if (!layouts[p].rowPitch || layouts[p].rowPitch > UINT32_MAX) {
         result = VK_ERROR_INVALID_EXTERNAL_HANDLE;
         goto fail;
      }
      struct winsys_handle handle = {
         .type = WINSYS_HANDLE_TYPE_UNBACKED,
         .plane = p,
         .stride = layouts[p].rowPitch,
         .array_stride = layouts[p].arrayPitch,
         .image_stride = layouts[p].depthPitch,
         .format = image->planes[p].bo->format,
         .modifier = modifier.drmFormatModifier,
      };
      resources[p] = device->pscreen->resource_from_handle(device->pscreen,
                               image->planes[p].bo, &handle,
                               PIPE_HANDLE_USAGE_EXPLICIT_FLUSH);
      if (!resources[p]) {
         result = VK_ERROR_OUT_OF_HOST_MEMORY;
         goto fail;
      }
      sizes[p] = align64(handle.size, image->alignment);
      if (offset > mem->vk.size || layouts[p].offset > mem->vk.size - offset ||
          sizes[p] > mem->vk.size - offset - layouts[p].offset) {
         result = VK_ERROR_INVALID_EXTERNAL_HANDLE;
         goto fail;
      }
      total = MAX2(total, layouts[p].offset + sizes[p]);
   }
   for (unsigned p = 0; p < image->plane_count; p++) {
      pipe_resource_reference(&image->planes[p].bo, NULL);
      image->planes[p].bo = resources[p];
      image->planes[p].plane_offset = layouts[p].offset;
      image->planes[p].size = sizes[p];
   }
   image->size = total;
   return VK_SUCCESS;
fail:
   for (unsigned p = 0; p < image->plane_count; p++)
      pipe_resource_reference(&resources[p], NULL);
   return result;
}

VKAPI_ATTR VkResult VKAPI_CALL
__wrap_lvp_BindImageMemory2(VkDevice handle, uint32_t count,
                          const VkBindImageMemoryInfo *infos)
{
   VK_FROM_HANDLE(lvp_device, device, handle);
   VkResult result = VK_SUCCESS;
   for (uint32_t i = 0; i < count; i++) {
      VK_FROM_HANDLE(lvp_device_memory, mem, infos[i].memory);
      VK_FROM_HANDLE(lvp_image, image, infos[i].image);
      VkResult bound = VK_SUCCESS;
      char trace[PROP_VALUE_MAX] = {0};
      __system_property_get("debug.pbam00.ack.ahb_layout", trace);
      const bool tracing = trace[0] == '1';
      uint64_t before = 0, after = 0;
      if (tracing && image->planes[0].bo)
         device->pscreen->resource_get_param(device->pscreen, NULL,
            image->planes[0].bo, 0, 0, 0, PIPE_RESOURCE_PARAM_STRIDE, 0, &before);
      if (mem && mem->vk.ahardware_buffer &&
          !vk_image_is_android_native_buffer(&image->vk))
         bound = pbam00_ahb_layout(device, image, mem,
                                 infos[i].memoryOffset + image->offset);
      if (bound == VK_SUCCESS)
         bound = __real_lvp_BindImageMemory2(handle, 1, &infos[i]);
      if (tracing) {
         static unsigned traced;
         if (__atomic_fetch_add(&traced, 1, __ATOMIC_RELAXED) < 128) {
            if (image->planes[0].bo)
               device->pscreen->resource_get_param(device->pscreen, NULL,
                  image->planes[0].bo, 0, 0, 0, PIPE_RESOURCE_PARAM_STRIDE, 0, &after);
            mesa_logi("PBAM00_AHB image=%p %ux%u format=%u ahb=%p anb=%u pitch=%llu->%llu result=%d",
                      (void *)image, image->vk.extent.width, image->vk.extent.height,
                      image->vk.format, mem ? mem->vk.ahardware_buffer : NULL,
                      vk_image_is_android_native_buffer(&image->vk),
                      (unsigned long long)before, (unsigned long long)after, bound);
         }
      }
      const VkBindMemoryStatus *status =
         vk_find_struct_const(&infos[i], BIND_MEMORY_STATUS);
      if (status)
         *status->pResult = bound;
      if (bound != VK_SUCCESS)
         result = bound;
   }
   return result;
}

// ANB aliases are created before the gralloc handle is known. Mesa reconstructs
// their create info at bind, but the image retains NATIVE_ALIAS (not NATIVE), so
// lvp_image_init's native-buffer check skips its pitch lookup. Supply the same
// verified linear layout through its existing explicit-modifier path instead.
VkResult
__real_lvp_image_init(struct lvp_device *device, struct lvp_image *image,
                      const VkImageCreateInfo *info);
VkResult
__wrap_lvp_image_init(struct lvp_device *device, struct lvp_image *image,
                      const VkImageCreateInfo *info);

VkResult
__wrap_lvp_image_init(struct lvp_device *device, struct lvp_image *image,
                      const VkImageCreateInfo *info)
{
   if (!vk_image_is_android_native_buffer_alias(&image->vk) ||
       !vk_find_struct_const(info->pNext, NATIVE_BUFFER_ANDROID))
      return __real_lvp_image_init(device, image, info);

   VkImageDrmFormatModifierExplicitCreateInfoEXT modifier;
   VkSubresourceLayout layouts[LVP_MAX_PLANE_COUNT];
   VkResult result = vk_android_get_anb_layout(info, &modifier, layouts,
                                               LVP_MAX_PLANE_COUNT);
   if (result != VK_SUCCESS)
      return result;
   if (modifier.drmFormatModifier != DRM_FORMAT_MOD_LINEAR ||
       !modifier.drmFormatModifierPlaneCount)
      return VK_ERROR_FORMAT_NOT_SUPPORTED;

   VkImageCreateInfo explicit_info = *info;
   modifier.pNext = info->pNext;
   explicit_info.pNext = &modifier;
   explicit_info.tiling = VK_IMAGE_TILING_DRM_FORMAT_MODIFIER_EXT;
   result = __real_lvp_image_init(device, image, &explicit_info);
   char trace[PROP_VALUE_MAX] = {0};
   __system_property_get("debug.pbam00.ack.ahb_layout", trace);
   if (trace[0] == '1')
      mesa_logi("PBAM00_ANB_ALIAS %ux%u pitch=%llu result=%d",
                info->extent.width, info->extent.height,
                (unsigned long long)layouts[0].rowPitch, result);
   return result;
}
