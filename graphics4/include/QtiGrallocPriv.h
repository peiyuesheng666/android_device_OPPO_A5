#pragma once
/*
 * Copyright (c) 2020 The Linux Foundation. All rights reserved.
 *
 * Copyright (c) 2022 Qualcomm Innovation Center, Inc. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *    * Redistributions of source code must retain the above copyright
 *      notice, this list of conditions and the following disclaimer.
 *    * Redistributions in binary form must reproduce the above
 *      copyright notice, this list of conditions and the following
 *      disclaimer in the documentation and/or other materials provided
 *      with the distribution.
 *    * Neither the name of The Linux Foundation. nor the names of its
 *      contributors may be used to endorse or promote products derived
 *      from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED "AS IS" AND ANY EXPRESS OR IMPLIED
 * WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS
 * BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
 * BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
 * OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN
 * IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 * Changes from Qualcomm Innovation Center are provided under the following license:
 *
 * Copyright (c) 2022-2024 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */

#ifndef __QTIGRALLOCPRIV_H__
#define __QTIGRALLOCPRIV_H__

#include <color_metadata.h>
#include <cutils/native_handle.h>
#include <log/log.h>

#include <cinttypes>
#include <cstddef>
#include <string>

#include "QtiGrallocMetadata.h"


/*
 *
 * DISCLAIMER:
 * INTERNAL GRALLOC USE ONLY - THIS FILE SHOULD NOT BE INCLUDED BY GRALLOC CLIENTS
 * The location will be changed and this file will not be exposed
 * once qdMetaData copy functions are deprecated
 *
 */

#define METADATA_V2

// TODO: MetaData_t should be in qtigralloc namespace
struct MetaData_t {
  int32_t operation;
  int32_t interlaced;
  struct { int32_t sliceWidth, sliceHeight; } bufferDim;
  float refreshrate;
  int32_t colorSpace;
  int32_t igc;
  int32_t mapSecureBuffer;
  uint32_t s3dFormat;
  uint32_t linearFormat;
  uint32_t isSingleBufferMode;
  struct { int32_t displayId; uint32_t s3dMode; } s3dComp;
  uint64_t vtTimeStamp __attribute__((aligned(8)));
  uint8_t legacy_color[0x6e8];
  struct UBWCStats ubwcCRStats[UBWC_STATS_ARRAY_SIZE];
  // The A.35 metadata ABI ends here (0x838). Mapper4 data follows.
  uint32_t isVideoPerfMode;
  ColorMetaData color;  // modern HDR extension; legacy prefix stays 1768 bytes
  GraphicsMetadata graphics_metadata;
  /* Video histogram stats populated by video decoder */
  struct VideoHistogramMetadata video_histogram_stats;
  /*
   * Producer (camera) will set cvp metadata and consumer (video) will
   * use it. The format of metadata is known to producer and consumer.
   */
  CVPMetadata cvpMetadata;
  CropRectangle_t crop;
  int32_t blendMode;
  char name[MAX_NAME_LEN];
  ReservedRegion reservedRegion;
  bool isStandardMetadataSet[METADATA_SET_SIZE];
  bool isVendorMetadataSet[METADATA_SET_SIZE];
  uint64_t reservedSize;
  VideoTimestampInfo videoTsInfo;
  BufferPermission bufferPerm[BUFFER_CLIENT_MAX];
  int64_t memHandle;

  /* Set by clients to indicate that timed rendering will be enabled
   * or disabled for this buffer. */
  uint32_t timedRendering;
  /* Video transcode stat populated by video decoder */
  struct VideoTranscodeStatsMetadata video_transcode_stats;
  int32_t videoEarlyNotifyLineCount;
  char heapName[MAX_NAME_LEN];
  /* Last buffer dequeue duration used by SmoMo to detect blocking */
  int64_t bufferDequeueDuration;
};

namespace qtigralloc {
#define QTI_HANDLE_CONST(exp) static_cast<const private_handle_t *>(exp)


struct private_handle_t : public native_handle_t {
  // file-descriptors dup'd over IPC
  int fd;
  int fd_metadata;

  // values sent over IPC
  int magic;
  int flags;
  int width;             // holds width of the actual buffer allocated
  int height;            // holds height of the  actual buffer allocated
  int unaligned_width;   // holds width client asked to allocate
  int unaligned_height;  // holds height client asked to allocate
  int format;
  int buffer_type;
  unsigned int size;
  unsigned int offset;
  unsigned int offset_metadata;
  uint64_t base __attribute__((aligned(8)));
  uint64_t base_metadata __attribute__((aligned(8)));
  uint64_t gpuaddr __attribute__((aligned(8)));
  uint64_t id __attribute__((aligned(8)));
  uint64_t producer_usage __attribute__((aligned(8)));
  uint64_t consumer_usage __attribute__((aligned(8)));
  unsigned int layer_count;
  uint32_t abi_tail;  // transmitted alignment bytes; always initialized
  static const int kNumFds = 2;
  static const int kMagic = 'gmsm';

  static uint64_t ProducerUsage(uint64_t usage) {
    uint64_t out = usage & ~uint64_t(0xff);
    if ((usage & 0xf) == 3) out |= 6;
    else if (usage & 0xf) out |= 2;
    if ((usage & 0xf0) == 0x30) out |= 0x60;
    else if (usage & 0xf0) out |= 0x20;
    return out;
  }
  static uint64_t ConsumerUsage(uint64_t usage) {
    uint64_t out = usage & ~uint64_t(0xff);
    if ((usage & 0xf) == 3) out |= 6;
    else if (usage & 0xf) out |= 2;
    return out;
  }
  uint64_t GetUsage() const {
    const uint64_t both = producer_usage | consumer_usage;
    uint64_t out = both & ~uint64_t(0xff);
    if ((both & 6) == 6) out |= 3;
    else if (both & 2) out |= 2;
    if ((producer_usage & 0x60) == 0x60) out |= 0x30;
    else if (producer_usage & 0x20) out |= 0x20;
    return out;
  }

  static inline int NumInts() {
    return ((sizeof(private_handle_t) - sizeof(native_handle_t)) / sizeof(int)) - kNumFds;
  }

  private_handle_t(int fd, int meta_fd, int flags, int width, int height, int uw, int uh,
                   int format, int buf_type, unsigned int size, uint64_t usage = 0)
      : fd(fd),
        fd_metadata(meta_fd),
        magic(kMagic),
        flags(flags),
        width(width),
        height(height),
        unaligned_width(uw),
        unaligned_height(uh),
        format(format),
        buffer_type(buf_type),
        size(size), offset(0), offset_metadata(0),
        base(0), base_metadata(0), gpuaddr(0), id(0),
        producer_usage(ProducerUsage(usage)), consumer_usage(ConsumerUsage(usage)),
        layer_count(1), abi_tail(0)
  {
    version = static_cast<int>(sizeof(native_handle));
    numInts = NumInts();
    numFds = kNumFds;
  }

  ~private_handle_t() { magic = 0; }

  static int validate(const native_handle *h) {
    auto *hnd = static_cast<const private_handle_t *>(h);
    if (!h || h->version != sizeof(native_handle) || h->numInts != NumInts() ||
        h->numFds != kNumFds) {
      ALOGW("Invalid gralloc handle (at %p): ver(%d/%zu) ints(%d/%d) fds(%d/%d)", h,
            h ? h->version : -1, sizeof(native_handle), h ? h->numInts : -1, NumInts(),
            h ? h->numFds : -1, kNumFds);
      return -1;
    }
    if (hnd->magic != kMagic) {
      ALOGE("handle = %p  invalid  magic(%c%c%c%c/%c%c%c%c)", hnd,
            hnd ? (((hnd->magic >> 24) & 0xFF) ? ((hnd->magic >> 24) & 0xFF) : '-') : '?',
            hnd ? (((hnd->magic >> 16) & 0xFF) ? ((hnd->magic >> 16) & 0xFF) : '-') : '?',
            hnd ? (((hnd->magic >> 8) & 0xFF) ? ((hnd->magic >> 8) & 0xFF) : '-') : '?',
            hnd ? (((hnd->magic >> 0) & 0xFF) ? ((hnd->magic >> 0) & 0xFF) : '-') : '?',
            (kMagic >> 24) & 0xFF, (kMagic >> 16) & 0xFF, (kMagic >> 8) & 0xFF,
            (kMagic >> 0) & 0xFF);
      return -1;
    }

    return 0;
  }

  static void Dump(const private_handle_t *hnd) {
    ALOGD("handle id:%" PRIu64
          " wxh:%dx%d uwxuh:%dx%d size: %d fd:%d fd_meta:%d flags:0x%x "
          "usage:0x%" PRIx64 "  format:0x%x layer_count: %d",
          hnd->id, hnd->width, hnd->height, hnd->unaligned_width, hnd->unaligned_height, hnd->size,
          hnd->fd, hnd->fd_metadata, hnd->flags, hnd->GetUsage(), hnd->format, hnd->layer_count);
  }
};


}  // namespace qtigralloc

#endif  //__QTIGRALLOCPRIV_H__

static_assert(offsetof(MetaData_t, bufferDim) == 8, "A.35 buffer geometry");
static_assert(offsetof(MetaData_t, refreshrate) == 0x10, "A.35 refresh rate");
static_assert(offsetof(MetaData_t, colorSpace) == 0x14, "A.35 color space");
static_assert(offsetof(MetaData_t, vtTimeStamp) == 0x38, "A.35 VT timestamp");
static_assert(offsetof(MetaData_t, legacy_color) == 0x40, "A.35 color metadata");
static_assert(offsetof(MetaData_t, ubwcCRStats) == 0x728, "A.35 UBWC metadata");
static_assert(offsetof(MetaData_t, isVideoPerfMode) == 0x838, "A.35 metadata prefix");
static_assert(sizeof(qtigralloc::private_handle_t) == 120, "A.35 native handle");
static_assert(offsetof(qtigralloc::private_handle_t, size) == 0x34, "A.35 allocation size");
static_assert(offsetof(qtigralloc::private_handle_t, base) == 0x40, "A.35 base");
static_assert(offsetof(qtigralloc::private_handle_t, base_metadata) == 0x48, "A.35 metadata base");
static_assert(offsetof(qtigralloc::private_handle_t, producer_usage) == 0x60, "A.35 producer usage");
static_assert(offsetof(qtigralloc::private_handle_t, consumer_usage) == 0x68, "A.35 consumer usage");
static_assert(offsetof(qtigralloc::private_handle_t, layer_count) == 0x70, "A.35 layers");

inline void A5ReadLegacyMetadata(MetaData_t *data) {
  if (data->operation & 0x2)
    __builtin_memcpy(&data->color, data->legacy_color, sizeof(data->legacy_color));
  if (data->operation & 0x80)
    data->crop = {0, 0, data->bufferDim.sliceWidth, data->bufferDim.sliceHeight};
}
inline void A5WriteLegacyColor(MetaData_t *data) {
  __builtin_memcpy(data->legacy_color, &data->color, sizeof(data->legacy_color));
}
