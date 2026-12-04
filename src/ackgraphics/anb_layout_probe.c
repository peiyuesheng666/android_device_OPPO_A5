// SPDX-License-Identifier: Apache-2.0
// Offscreen ANB import/copy diagnostic; no display or partition writes.
// Run with LD_LIBRARY_PATH=/vendor/lib64:/vendor/lib64/hw on this bring-up
// image. The alias mode passes a non-null swapchain marker solely to Mesa's
// image classifier, then binds a real gralloc handle with
// VK_ANDROID_native_buffer. It never dereferences the marker or calls a
// WSI/presentation operation.
#include <dlfcn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vulkan/vk_android_native_buffer.h>
#include <vulkan/vulkan.h>
struct desc {
   uint32_t w, h, layers, format;
   uint64_t usage;
   uint32_t stride, rfu0;
   uint64_t rfu1;
};
#define CHECK(expr)                                                            \
   do {                                                                        \
      VkResult r = (expr);                                                     \
      if (r != VK_SUCCESS) {                                                   \
         printf("FAIL %s=%d line%d\n", #expr, r, __LINE__);                    \
         return 2;                                                             \
      }                                                                        \
   } while (0)
#define LOAD(lib, name, ret, args)                                             \
   ret(*name) args = (ret(*) args)dlsym(lib, #name);                           \
   if (!name)                                                                  \
   return 3
#define V(name)                                                                \
   PFN_##name name = (PFN_##name)dlsym(v, #name);                              \
   if (!name)                                                                  \
   return 3
int main(int argc, char **argv) {
   setbuf(stdout, NULL);
   unsigned height = argc > 1 ? strtoul(argv[1], NULL, 10) : 128;
   if (height < 16 || height > 2048)
      return 1;
   void *v = dlopen("libvulkan.so", RTLD_NOW),
        *n = dlopen("libnativewindow.so", RTLD_NOW);
   if (!v || !n)
      return 3;
   LOAD(n, AHardwareBuffer_allocate, int, (const struct desc *, void **));
   LOAD(n, AHardwareBuffer_release, void, (void *));
   LOAD(n, AHardwareBuffer_describe, void, (void *, struct desc *));
   LOAD(n, AHardwareBuffer_getNativeHandle, const native_handle_t *, (void *));
   LOAD(n, AHardwareBuffer_lock, int,
        (void *, uint64_t, int, const void *, void **));
   LOAD(n, AHardwareBuffer_unlock, int, (void *, int *));
   V(vkCreateInstance);
   V(vkEnumeratePhysicalDevices);
   V(vkGetPhysicalDeviceProperties);
   V(vkGetPhysicalDeviceMemoryProperties);
   V(vkCreateDevice);
   V(vkGetDeviceQueue);
   V(vkCreateImage);
   V(vkBindImageMemory2);
   V(vkDestroyImage);
   V(vkCreateBuffer);
   V(vkGetBufferMemoryRequirements);
   V(vkAllocateMemory);
   V(vkFreeMemory);
   V(vkBindBufferMemory);
   V(vkMapMemory);
   V(vkUnmapMemory);
   V(vkCreateCommandPool);
   V(vkAllocateCommandBuffers);
   V(vkBeginCommandBuffer);
   V(vkCmdPipelineBarrier);
   V(vkCmdCopyBufferToImage);
   V(vkEndCommandBuffer);
   V(vkQueueSubmit);
   V(vkQueueWaitIdle);
   V(vkFreeCommandBuffers);
   V(vkDestroyBuffer);
   V(vkDestroyCommandPool);
   V(vkDestroyDevice);
   V(vkDestroyInstance);
   VkApplicationInfo app = {.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
                            .apiVersion = VK_API_VERSION_1_3};
   VkInstance in;
   VkInstanceCreateInfo ici = {.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
                               .pApplicationInfo = &app};
   CHECK(vkCreateInstance(&ici, NULL, &in));
   VkPhysicalDevice ph;
   uint32_t ct = 1;
   CHECK(vkEnumeratePhysicalDevices(in, &ct, &ph));
   if (!ct || !ph) {
      puts("NO_PHYSICAL_DEVICE");
      return 7;
   }
   VkPhysicalDeviceProperties props;
   vkGetPhysicalDeviceProperties(ph, &props);
   printf("DEVICE=%s\n", props.deviceName);
   VkPhysicalDeviceMemoryProperties mp;
   vkGetPhysicalDeviceMemoryProperties(ph, &mp);
   float priority = 1;
   VkDeviceQueueCreateInfo qi = {.sType =
                                     VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                                 .queueFamilyIndex = 0,
                                 .queueCount = 1,
                                 .pQueuePriorities = &priority};
   VkDeviceCreateInfo di = {.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
                            .queueCreateInfoCount = 1,
                            .pQueueCreateInfos = &qi};
   VkDevice d;
   CHECK(vkCreateDevice(ph, &di, NULL, &d));
   VkQueue q;
   vkGetDeviceQueue(d, 0, 0, &q);
   VkCommandPool pool;
   VkCommandPoolCreateInfo pci = {
       .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
       .queueFamilyIndex = 0};
   CHECK(vkCreateCommandPool(d, &pci, NULL, &pool));
   int alias = argc > 2 && !strcmp(argv[2], "alias");
   unsigned widths[] = {64, 720, 768};
   unsigned total = 0;
   printf("ALIAS=%d\n", alias);
   for (unsigned t = 0; t < 3; t++) {
      struct desc desc = {widths[t], height, 1, 1, 0x333, 0, 0, 0};
      void *ahb = NULL;
      int r = AHardwareBuffer_allocate(&desc, &ahb);
      if (r)
         return 4;
      AHardwareBuffer_describe(ahb, &desc);
      const native_handle_t *handle = AHardwareBuffer_getNativeHandle(ahb);
      VkNativeBufferANDROID nb = {.sType =
                                      VK_STRUCTURE_TYPE_NATIVE_BUFFER_ANDROID,
                                  .handle = handle,
                                  .stride = desc.stride,
                                  .format = 1,
                                  .usage = 0x333};
      VkImageCreateInfo ii = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
                              .pNext = &nb,
                              .imageType = VK_IMAGE_TYPE_2D,
                              .format = VK_FORMAT_R8G8B8A8_UNORM,
                              .extent = {desc.w, desc.h, 1},
                              .mipLevels = 1,
                              .arrayLayers = 1,
                              .samples = VK_SAMPLE_COUNT_1_BIT,
                              .tiling = VK_IMAGE_TILING_OPTIMAL,
                              .usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                                       VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
                                       VK_IMAGE_USAGE_SAMPLED_BIT,
                              .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED};
      VkImageSwapchainCreateInfoKHR sw = {
          .sType = VK_STRUCTURE_TYPE_IMAGE_SWAPCHAIN_CREATE_INFO_KHR,
          .swapchain = (VkSwapchainKHR)(uintptr_t)1};
      if (alias)
         ii.pNext = &sw;
      VkImage image;
      CHECK(vkCreateImage(d, &ii, NULL, &image));
      if (alias) {
         VkBindImageMemoryInfo bind = {
             .sType = VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_INFO,
             .pNext = &nb,
             .image = image,
             .memory = VK_NULL_HANDLE};
         CHECK(vkBindImageMemory2(d, 1, &bind));
      }
      VkDeviceSize bytes = (VkDeviceSize)desc.w * desc.h * 4;
      VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
                               .size = bytes,
                               .usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT};
      VkBuffer b;
      CHECK(vkCreateBuffer(d, &bi, NULL, &b));
      VkMemoryRequirements req;
      vkGetBufferMemoryRequirements(d, b, &req);
      unsigned mt = 0;
      while (mt < mp.memoryTypeCount &&
             (!(req.memoryTypeBits & (1u << mt)) ||
              (mp.memoryTypes[mt].propertyFlags &
               (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) !=
                  (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                   VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)))
         mt++;
      if (mt == mp.memoryTypeCount)
         return 5;
      VkMemoryAllocateInfo ai = {.sType =
                                     VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
                                 .allocationSize = req.size,
                                 .memoryTypeIndex = mt};
      VkDeviceMemory mem;
      CHECK(vkAllocateMemory(d, &ai, NULL, &mem));
      CHECK(vkBindBufferMemory(d, b, mem, 0));
      void *data;
      CHECK(vkMapMemory(d, mem, 0, bytes, 0, &data));
      for (unsigned y = 0; y < desc.h; y++)
         for (unsigned x = 0; x < desc.w; x++) {
            uint8_t *px = (uint8_t *)data + ((size_t)y * desc.w + x) * 4;
            px[0] = x % 251;
            px[1] = y % 251;
            px[2] = (x + y) % 251;
            px[3] = 255;
         }
      vkUnmapMemory(d, mem);
      VkCommandBufferAllocateInfo cai = {
          .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
          .commandPool = pool,
          .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
          .commandBufferCount = 1};
      VkCommandBuffer cb;
      CHECK(vkAllocateCommandBuffers(d, &cai, &cb));
      VkCommandBufferBeginInfo cbi = {
          .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
      CHECK(vkBeginCommandBuffer(cb, &cbi));
      VkImageMemoryBarrier ib = {
          .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
          .dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
          .oldLayout = VK_IMAGE_LAYOUT_UNDEFINED,
          .newLayout = VK_IMAGE_LAYOUT_GENERAL,
          .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
          .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
          .image = image,
          .subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1}};
      vkCmdPipelineBarrier(cb, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                           VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, NULL, 0, NULL,
                           1, &ib);
      VkBufferImageCopy region = {
          .imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1},
          .imageExtent = {desc.w, desc.h, 1}};
      vkCmdCopyBufferToImage(cb, b, image, VK_IMAGE_LAYOUT_GENERAL, 1, &region);
      ib.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
      ib.dstAccessMask = VK_ACCESS_HOST_READ_BIT;
      ib.oldLayout = VK_IMAGE_LAYOUT_GENERAL;
      vkCmdPipelineBarrier(cb, VK_PIPELINE_STAGE_TRANSFER_BIT,
                           VK_PIPELINE_STAGE_HOST_BIT, 0, 0, NULL, 0, NULL, 1,
                           &ib);
      CHECK(vkEndCommandBuffer(cb));
      VkSubmitInfo si = {.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
                         .commandBufferCount = 1,
                         .pCommandBuffers = &cb};
      CHECK(vkQueueSubmit(q, 1, &si, VK_NULL_HANDLE));
      CHECK(vkQueueWaitIdle(q));
      void *map = NULL;
      r = AHardwareBuffer_lock(ahb, 3, -1, NULL, &map);
      if (r) {
         printf("LOCK=%d\n", r);
         return 6;
      }
      unsigned bad = 0;
      for (unsigned y = 0; y < desc.h; y++)
         for (unsigned x = 0; x < desc.w; x++) {
            uint8_t *px = (uint8_t *)map + ((size_t)y * desc.stride + x) * 4;
            if (px[0] != x % 251 || px[1] != y % 251 ||
                px[2] != (x + y) % 251 || px[3] != 255) {
               if (bad < 5)
                  printf("BAD %u,%u=%u,%u,%u,%u\n", x, y, px[0], px[1], px[2],
                         px[3]);
               bad++;
            }
         }
      AHardwareBuffer_unlock(ahb, NULL);
      printf("ANB %ux%u stride=%u BAD=%u/%u\n", desc.w, desc.h, desc.stride,
             bad, desc.w * desc.h);
      total += bad;
      vkFreeCommandBuffers(d, pool, 1, &cb);
      vkDestroyBuffer(d, b, NULL);
      vkFreeMemory(d, mem, NULL);
      vkDestroyImage(d, image, NULL);
      AHardwareBuffer_release(ahb);
   }
   vkDestroyCommandPool(d, pool, NULL);
   vkDestroyDevice(d, NULL);
   vkDestroyInstance(in, NULL);
   printf("TOTAL_BAD=%u\n", total);
   return total ? 10 : 0;
}
