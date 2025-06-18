/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef RS_HETERO_HDR_UTIL_H
#define RS_HETERO_HDR_UTIL_H

#include <condition_variable>
#include <unordered_map>
#include <set>
#include <vector>
    #include <cstdint>
//#include <linux/dpu.h>
#include <buffer_handle.h>
#include <dlfcn.h>
#include <stdio.h>

#include "screen_manager/screen_types.h"
#include "screen_manager/rs_screen_manager.h"
#include "feature/round_corner_display/rs_rcd_surface_render_node.h"
#include "pipeline/rs_display_render_node.h"
#include "pipeline/rs_surface_render_node.h"
#include "rs_trace.h"

namespace OHOS::Rosen {
#define DVFS_LEVEL_MIDDLE 3
#define DVFS_LEVEL_HIGH 4

// for scene id capbility bit0 ~ bit55
constexpr uint64_t MDC_CAP_HEBCE = 1;
constexpr uint64_t MDC_CAP_UVUP = 1 << 1;
constexpr uint64_t MDC_CAP_SCALE = 1 << 2;
constexpr uint64_t MDC_CAP_ROT = 1 << 3;
constexpr uint64_t MDC_CAP_HDR = 1 << 4;

/* Rectangle */
using mdc_rect_t = struct mdc_rect {
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
};

using mdc_contents_t = struct mdc_copybit_contents {
    /*
     * Request Direct Mdc Channel
     *
     * MDC_POWER_UP = 0x1,
     * MDC_POWER_DOWN = 0x2,
     *
     */
    union {
        uint32_t powerMode;
        uint32_t mdc_power_mode;
    };

    /*
     * Request Direct Mdc Channel
     *
     * MDC_VOLTAGE_LOW = 0x1,
     * MDC_VOLTAGE_NORMAL = 0x2,
     * MDC_VOLTAGE_HIGH = 0x3,
     */
    union {
        uint32_t mdc_voltaLev;
        uint32_t perfLev;
    };

    /*
     * MUST use copybit to compose,
     * input param: 1 is needed.
     * only for ISP and online play used.
     */
    union {
        uint32_t need_hold;
        uint32_t hold;
    };
    /*
     * handle secure buffer(drm),
     * input param: 1 is secure.
     * default 0 is non-secure
     */
    uint32_t secure;

    /*
     * Transformation to apply to the buffer during copybit.
     * Reference system/core/include/system/window.h defined
     * Set default value: 0
     *        90 degrees: NATIVE_WINDOW_TRANSFORM_ROT_90
     */
    uint32_t transform;

    /*
     * This is the information of the source buffer to copybit. This handle
     * is guaranteed to have been allocated from gralloc by caller.
     * The width, height and format have been set.
     */
    union {
        BufferHandle *src_handle;

        BufferHandle *srcHandle;

        uint64_t srcHandle_padding;
    };

    /*
     * This is the information of the destination buffer to copybit. This handle
     * is guaranteed to have been allocated from gralloc by caller.
     * The width, height and format have been set.
     */
    union {
        BufferHandle *dst_handle;

        BufferHandle *dstHandle;

        uint64_t dstHandle_padding;
    };

    /*
     * Area of the source to consider, the origin is the top-left corner of
     * the buffer.
     */
    mdc_rect_t src_rect;

    /* where to copybit the source rect onto the display. The sourceCrop
     * is scaled using linear filtering to the displayFrame. The origin is the
     */
    mdc_rect_t dst_rect;

    /*
     * Sync fence object that will be signaled when the buffer's
     * contents are available. May be -1 if the contents are already
     * available. but the MDC must wait for the source buffer
     * to be signaled before reading from them.
     */
    int32_t acquireFenceFd;

    /*
     * Sync fence object that will be signaled when the buffer's
     * contents are available. May be -1 if the contents are already
     * available. but the caller must wait for the destination buffer
     * to be signaled before reading from them. The destination buffer will
     * be signaled when MDC copybit operation had been finished.
     */
    int32_t releaseFenceFd;

    /*
     * Request MDC effect resources
     *
     * EFFECT_ARSR = 1ULL << 0,
     * AIHDR_LUT = 1ULL << 1,
     * ROUNDED_CORNER = 1ULL << 2,
     * AIHDR_ENHANCE_MODE = 1ULL << 3,
     * AIHDR_HIGHLIGHT_MODE = 1ULL << 4,
     */
    uint64_t effectResourceRequest = 0;

    /*
    * MDC support async & sync ffts task
    */
    bool isAsyncTask = false;

    /*
    * taskId For async mode to destroy cmdlist
    */
    uint32_t *taskId;

    /*
    * task_ptr(cmdlistHeader) For async mode to submit task
    */
    void **task_ptr;

    int32_t expectRunTime = -1;

    /*
    * accept nit from rs
    */
    float displaySdrNit;
    float displayHdrNit;
};

/*
 * Support set more prelayers
 * for aihdr lut layer
 * for cld top bottom layers.
 */
struct mdc_layer_info_t {
    uint32_t transform = 0;
    uint64_t effectResourceRequest = 0;
    mdc_rect_t src_rect;
    mdc_rect_t dst_rect;
    BufferHandle *handle;
};

/*
 * Every device data structure must begin with hw_device_t
 * followed by module specific public methods and attributes.
 */
struct mdc_device_t {
    int (* copybit)(struct mdc_device_t *dev, int channel, mdc_contents_t *hwLayers);
    int (* requestPowerMode) (struct mdc_device_t *dev, int powerMode);
    int (* requestVoltaLev) (struct mdc_device_t *dev, int voltaLev);
    int (* requestCoreClkLev) (struct mdc_device_t *dev, int coreClkLev);
    int (* requestChannel) (struct mdc_device_t *dev);
    int (* releaseChannel) (struct mdc_device_t *dev, int channel);
    int (* requestChannelByCap) (struct mdc_device_t *dev, uint64_t needCaps);
    void (* dump) (struct mdc_device_t *dev);
    int (* setMultiPreLayers) (std::vector<mdc_layer_info_t> &preLayers);
    void (* destroyTask) (uint32_t taskId);
};

struct hape_task_info_t {
    void** taskPtr;
    uint32_t* taskId;
    mdc_rect_t srcRect;
    mdc_rect_t dstRect;
    int transform=0;
    BufferHandle* srcHandle;
    BufferHandle* dstHandle;
    int32_t acquireFenceFd = -1;
    int32_t releaseFenceFd = -1;
    float displaySDRNits = 500.0f;
    float displayHDRNits = 500.0f;
};

class RSHeteroHdrUtil  {
public:
    static RSHeteroHdrUtil  &GetInstance();
    int32_t BuildHpaeHdrTask(hape_task_info_t& taskinfo);

    int32_t RequestHpaeChannel();
    void DestroyHpaeHdrTask(uint32_t taskId);
    void ReleaseHpaeHdrChannel();

private:
    RSHeteroHdrUtil ();
    ~RSHeteroHdrUtil ();
    RSHeteroHdrUtil (const RSHeteroHdrUtil  &);
    RSHeteroHdrUtil (const RSHeteroHdrUtil  &&);
    RSHeteroHdrUtil  &operator = (const RSHeteroHdrUtil  &);
    RSHeteroHdrUtil  &operator = (const RSHeteroHdrUtil  &&);

    void* mdcHandle = nullptr;
    const char* mdcLib = "/vendor/lib64/libmediacomm.z.so";
    mdc_device_t*(*_GetMdcDevice)() = nullptr;
    mdc_device_t* mdcDev = nullptr;
    mdc_contents_t mdcContent;
    std::mutex mdcMtx_;
    std::atomic<bool> mdcStatus_{false};
    std::atomic<bool> mdcExistedStatus_{false};
};
}
#endif // RS_HETERO_HDR_UTIL_H