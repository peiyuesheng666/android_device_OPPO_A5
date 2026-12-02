// SPDX-License-Identifier: Apache-2.0
#include <atomic>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include <audio_utils/fifo.h>

// Original AOSP android-8.1.0_r1 declarations, with private include guards.
namespace pbam00_a35 {
#include "fifo_v1.h"
}

#define CHECK_LAYOUT(type) \
    static_assert(sizeof(type) == sizeof(pbam00_a35::type), "A.35 " #type " size changed"); \
    static_assert(alignof(type) == alignof(pbam00_a35::type), "A.35 " #type " alignment changed")
CHECK_LAYOUT(audio_utils_fifo_index);
CHECK_LAYOUT(audio_utils_fifo_base);
CHECK_LAYOUT(audio_utils_fifo);
CHECK_LAYOUT(audio_utils_fifo_provider);
CHECK_LAYOUT(audio_utils_fifo_reader);
CHECK_LAYOUT(audio_utils_fifo_writer);
#undef CHECK_LAYOUT

extern "C" void* _ZN16audio_utils_fifoC1EjjPvb21audio_utils_fifo_sync(
        void* self, uint32_t count, uint32_t size, void* buffer, bool throttles,
        audio_utils_fifo_sync sync);

extern "C" void* _ZN16audio_utils_fifoC1EjjPvb(
        void* self, uint32_t count, uint32_t size, void* buffer, bool throttles) {
    return _ZN16audio_utils_fifoC1EjjPvb21audio_utils_fifo_sync(
            self, count, size, buffer, throttles, AUDIO_UTILS_FIFO_SYNC_PRIVATE);
}
