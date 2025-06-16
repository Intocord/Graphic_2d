/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef UNI_HWC_PREVALIDATE_UTIL_H
#define UNI_HWC_PREVALIDATE_UTIL_H

#include <array>
#include <map>
#include <vector>

#include "screen_manager/screen_types.h"
#include "screen_manager/rs_screen_manager.h"
#include "feature/round_corner_display/rs_rcd_surface_render_node.h"
#include "feature/round_corner_display/rs_rcd_surface_render_node_drawable.h"
#include "pipeline/rs_display_render_node.h"
#include "pipeline/rs_surface_render_node.h"

namespace OHOS {
namespace Rosen {

#include <cstdint>
// #include <linux/dpu.h>
#include <buffer_handle.h>

// for scene id capbility bit0 ~ bit55
constexpr uint64_t MDC_CAP_HEBCE = 1;
constexpr uint64_t MDC_CAP_UVUP = 1 << 1;
constexpr uint64_t MDC_CAP_SCALE = 1 << 2;
constexpr uint64_t MDC_CAP_ROT = 1 << 3;
constexpr uint64_t MDC_CAP_HDR =1 << 4;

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
     * This is the information of the destination buffer to copybit. This handle
     * is guaranteed to have been allocated from gralloc by caller.
     * The width, height and format have been set.
     */
    union {
        BufferHandle *src_handle;

        BufferHandle *srcHandle;

        uint64_t srcHandle_padding;
    };

    /*
     * This is the information of the source buffer to copybit. This handle
     * is grauanteed to have been allocated from gralloc by caller.
     * The width, height nad format have been set.
     */
    union {
        BufferHandle *dst_handle;

        BufferHandle *dstHandle;

        uint64_t dstHandle_padding;
    };

    /*
     * Area of the source to consider, the origin is the top-left conner of
     * the buffer.
     */
    mdc_rect_t src_rect;

    /* where to copybit the source rect onto the display. The sourceCrop
     * is scaled using linear filtering to the displayFrame. The origin is the
     */
    mdc_rect_t dst_rect;

    /*
     * Sync fence object that will be signaled when the buffer's
     * contents are available. May be -1 if this contents are already
     * available. but the MDC must wait for the source buffer
     * to be signaled before reading from them.
     */
    int32_t acquireFenceFd;

    /*
     * Sync fence object that will be signaled when the buffer's
     * contents are available. May be -1 if this contents are already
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
    void ** task_ptr;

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

/**
 * Every device data structure must begin with hw_device_t
 * followed by module specific public methods and attributes.
 */
struct mdc_device_t {
    int (* copybit)(struct mdc_device_t *dev, int channel, mdc_contents_t *hwLayers);
    int (* requestPowerMode)(struct mdc_device_t *dev, int powerMode);
    int (* requestVoltaLev)(struct mdc_device_t *dev, int voltaLev);
    int (* requestCoreClkLev)(struct mdc_device_t *dev, int coreClkLev);
    int (* requestChannel)(struct mdc_device_t *dev);
    int (* requestChannel)(struct mdc_device_t *dev, int channel);
    int (* requestChannelByCap)(struct mdc_device_t *dev, uint64_t needCaps);
    void (* dump) (struct mdc_device_t *dev);
    int (*setMultiPreLayers) (std::vector<mdc_layer_info_t> &preLayers);
    void (* destroyTask) (uint32_t taskId);
};

struct RequestRect {
    uint32_t x = 0;
    uint32_t y = 0;
    uint32_t w = 0;
    uint32_t h = 0;
};

typedef struct RequestLayerInfo {
    uint64_t id;                          /**< Layer ID */
    RequestRect srcRect;                         /**< Source Rect of Surface */
    RequestRect dstRect;                         /**< Destination Rect of Surface */
    uint32_t zOrder;                      /**< Zorder of Surface */
    int format;                           /**< Format of Surface Buffer */
    int transform;                        /**< Transform of Surface Buffer */
    int compressType;                     /**< CompressType of Surface Buffer */
    uint64_t bufferUsage;                 /**< Usage of Surface Buffer */
    uint64_t layerUsage;                  /**< Usage of RequestLayerInfo */
    /**< Extra parameters of frame, format: [key, parameter] */
    std::unordered_map<std::string, std::vector<int8_t>> perFrameParameters;
    CldInfo cldInfo;
    uint32_t fps = 120;
    BufferHandle* bufferHandle = nullptr;
} RequestLayerInfo;

using RequestCompositionType = enum class RequestComposition : int32_t {
    INVALID = 0,
    CLIENT = 1,
    DEVICE = 2,
    OFFLINE_DEVICE = 3,
    DEVICE_VSCF = 4,
};

using PreValidateFunc = int32_t (*)(uint32_t,
    const std::vector<RequestLayerInfo> &, std::map<uint64_t, RequestCompositionType> &);

class RSUniHwcPrevalidateUtil {
public:
    static RSUniHwcPrevalidateUtil& GetInstance();
    bool PreValidate(
        ScreenId id, std::vector<RequestLayerInfo> infos, std::map<uint64_t, RequestCompositionType> &strategy);
    bool CreateSurfaceNodeLayerInfo(uint32_t zorder,
        RSSurfaceRenderNode::SharedPtr node, GraphicTransformType transform, uint32_t fps, RequestLayerInfo &info);
    bool CreateDisplayNodeLayerInfo(uint32_t zorder,
        RSDisplayRenderNode::SharedPtr node, const ScreenInfo &screenInfo, uint32_t fps, RequestLayerInfo &info);
    bool CreateRCDLayerInfo(
        RSRcdSurfaceRenderNode::SharedPtr node, const ScreenInfo &screenInfo, uint32_t fps, RequestLayerInfo &info);
    bool IsPrevalidateEnable();
    bool GetPrevalidateEnabled();
    void CollectSurfaceNodeLayerInfo(
        std::vector<RequestLayerInfo>& prevalidLayers, std::vector<RSBaseRenderNode::SharedPtr>& surfaceNodes,
        uint32_t curFps, uint32_t& zOrder, const ScreenInfo& screenInfo);
    void ProcessHdrByCopybit(void** taskPtr, uint32_t* taskId, mdc_rect_t &srcRect, mdc_rect_t &dstRect, int transform, BufferHandle* srcHandle,
        BufferHandle* dstHandle, int32_t acquireFenceFd = -1, int32_t releaseFenceFd = -1, float displayNits = 500.0f);

    bool RequestHWChannel();
    void ReleaseHWChannel();
    int32_t BuildAAEHdrTask(void** taskPtr, uint32_t* taskId, mdc_rect_t &srcRect, mdc_rect_t &dstRect, int transform, BufferHandle* srcHandle,
        BufferHandle* dstHandle, int32_t acquireFenceFd = -1, int32_t releaseFenceFd = -1, float displaySDRNits = 500.0f,float displayHDRNits = 500.0f);
    
    void DestroyAAEHdrTask(uint32_t taskId);

private:
    RSUniHwcPrevalidateUtil();
    ~RSUniHwcPrevalidateUtil();

    bool IsYUVBufferFormat(RSSurfaceRenderNode::SharedPtr node) const;
    bool IsNeedDssRotate(GraphicTransformType transform) const;
    void CopyCldInfo(const CldInfo& src, RequestLayerInfo& info);
    void LayerRotate(
        RequestLayerInfo& info, const sptr<IConsumerSurface>& surface, const ScreenInfo &screenInfo);
    bool CheckIfDoArsrPre(const RSSurfaceRenderNode::SharedPtr node);
    void CheckIfDoCopybit(const RSSurfaceRenderNode::SharedPtr node, GraphicTransformType transform,
        RequestLayerInfo& info);
    static bool CheckHwcNodeAndGetPointerWindow(
        const RSSurfaceRenderNode::SharedPtr& node, RSSurfaceRenderNode::SharedPtr& pointerWindow);
    static void EmplaceSurfaceNodeLayer(
        std::vector<RequestLayerInfo>& prevalidLayers, RSSurfaceRenderNode::SharedPtr node,
        uint32_t curFps, uint32_t& zOrder, const ScreenInfo& screenInfo);

    void *preValidateHandle_ = nullptr;
    PreValidateFunc preValidateFunc_ = nullptr;
    bool loadSuccess_ = false;
    bool isPrevalidateHwcNodeEnable_ = false;
    bool arsrPreEnabled_ = false;
    bool isCopybitSupported_ = false;

    void* mdcHandle = nullptr;
    const char* mdcLib = "/vendor/lib64/libmediacomm.z.so";
    mdc_device_t*(*_GetMdcDevice)() = nullptr;
    mdc_device_t* mdcDev = nullptr;
    mdc_contents_t mdcContent;
    std::mutex mdcMtx_;
    std::atomic<bool> mdcStatus_{false};
};
} // namespace Rosen
} // namespace OHOS
#endif // UNI_HWC_PREVALIDATE_UTIL_H