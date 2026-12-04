// SPDX-License-Identifier: MIT
// PBAM00's CPU Vulkan diagnostic uses Mesa's real llvmpipe screen. Android's
// generic loader omits the null winsys even though Lavapipe selects it when
// HAVE_DRI is absent. Keep the common source and replace just that probe.
#include "pipe_loader.h"

bool pbam00_original_sw_probe_null(struct pipe_loader_device **devs);
int pbam00_original_sw_probe(struct pipe_loader_device **devs, int ndev);
#define pipe_loader_sw_probe_null pbam00_original_sw_probe_null
#define pipe_loader_sw_probe pbam00_original_sw_probe
#include "pipe_loader_sw.c"
#undef pipe_loader_sw_probe
#undef pipe_loader_sw_probe_null

bool
pipe_loader_sw_probe_null(struct pipe_loader_device **devs)
{
   struct pipe_loader_sw_device *sdev = CALLOC_STRUCT(pipe_loader_sw_device);
   if (!sdev)
      return false;
   if (!pipe_loader_sw_probe_init_common(sdev)) {
      FREE(sdev);
      return false;
   }
   sdev->ws = null_sw_create();
   if (!sdev->ws) {
      FREE(sdev);
      return false;
   }
   *devs = &sdev->base;
   return true;
}

int
pipe_loader_sw_probe(struct pipe_loader_device **devs, int ndev)
{
   return ndev == 0 || pipe_loader_sw_probe_null(devs) ? 1 : 0;
}
