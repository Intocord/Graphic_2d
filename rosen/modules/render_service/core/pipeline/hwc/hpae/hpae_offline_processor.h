/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#ifndef RS_CORE_PIPELINE_HPAE_OFFLINE_PROCESSOR_H
#define RS_CORE_PIPELINE_HPAE_OFFLINE_PROCESSOR_H

//#include "pipeline/rs_processor.h"
#include "feature/hwc/hpae_offline/rs_render_layer.h"
#include "feature/hwc/rs_uni_hwc_prevalidate_util.h"
#include <cstdint>
//#include <linux/dpu.h>
#include <buffer_handle.h>

namespace OHOS {
namespace Rosen {
typedef struct OfflineProcessInputInfo_ {
    uint64_t id;
    BufferHandle *srcHandle = nullptr;     /**< Input Surface Buffer Handle */
    BufferHandle *dstHandle = nullptr;     /**< Output Surface Buffer Handle */
    RequestRect srcRect;                   /**< Crop Rect of Input Surface */
    RequestRect dstRect;                   /**< Crop Rect of Output Surface */
    uint32_t transform = 0;                /**< Transform of Surface Buffer */
    uint32_t acquireFencefd = 0;           /**< Acquire Fence Fd of Surface Buffer */
    bool timeout = false;                  /**< Timeout Flag of Surface Buffer */
} OfflineProcessInputInfo;

typedef struct OfflineProcessOutputInfo_ {
    RequestRect outputRect;                /**< Crop Rect of Output Surface for hwc */
    uint32_t releaseFencefd = 0;           /**< Release Fence Fd of Output Buffer */
} OfflineProcessOutputInfo;

using ProcessOfflineFunc = int32_t (*)(const OfflineProcessInputInfo &, OfflineProcessOutputInfo &);
class HpaeOfflineProcessor: public std::enable_shared_from_this<HpaeOfflineProcessor> {
public:
    struct ProcessOfflineResult {
        sptr<IConsumerSurface> consumer = nullptr;
        Rect damageRect = {0, 0, 0, 0};
        sptr<SurfaceBuffer> preBuffer = nullptr;
        sptr<SurfaceBuffer> buffer = nullptr;
        sptr<SyncFence> acquireFence = nullptr;
        GraphicIRect bufferRect = {0, 0, 0, 0};
        bool flag = false;
    };
    struct ProcessOfflineStatus {
        bool done = false;
        ProcessOfflineResult result;
        std::mutex mtx;
        std::condition_variable cv;
    };
    static inline constexpr RSProcessorType Type = RSProcessorType::RS_PROCESSOR;
    RSProcessorType GetType() const
    {
        return Type;
    }
    static std::shared_ptr<HpaeOfflineProcessor> GetOfflineProcessor() {
        static std::shared_ptr<HpaeOfflineProcessor> processor(new HpaeOfflineProcessor());
        return processor;
    }
    HpaeOfflineProcessor(const HpaeOfflineProcessor&) = delete;
    HpaeOfflineProcessor(const HpaeOfflineProcessor&&) = delete;
    HpaeOfflineProcessor& operator=(const HpaeOfflineProcessor&) = delete;
    HpaeOfflineProcessor& operator=(const HpaeOfflineProcessor&&) = delete;
    ~HpaeOfflineProcessor();

    bool Init();
    void ProcessOfflineLayer(DrawableV2::RSSurfaceRenderNodeDrawable& surfaceDrawable,
        struct ProcessOfflineResult& processOfflineResult);
    void ProcessOfflineLayer(RSSurfaceRenderNode& node, struct ProcessOfflineResult& processOfflineResult);
    void PostProcessOfflineTask(DrawableV2::RSSurfaceRenderNodeDrawable& surfaceDrawable);
    void PostProcessOfflineTask(RSSurfaceRenderNode& node);

    void CheckAndPostClearOfflineCacheTask();

    bool waitForProcessOfflineResult(DrawableV2::RSSurfaceRenderNodeDrawable& surfaceDrawable,
                                    struct ProcessOfflineResult& processOfflineResult,
                                    std::chrono::milliseconds timeout = std::chrono::milliseconds::max());
    bool waitForProcessOfflineResult(RSSurfaceRenderNode& node,
                                    struct ProcessOfflineResult& processOfflineResult,
                                    std::chrono::milliseconds timeout = std::chrono::milliseconds::max());
    
    // called by render thread
    bool InitForRenderThread(DrawableV2::RSDisplayRenderNodeDrawable& displayDrawable, ScreenId mirroredId,
        std::shared_ptr<RSBaseRenderEngine> renderEngine);

private:
    HpaeOfflineProcessor();
    void ProcessOfflineLayerDFX(DrawableV2::RSSurfaceRenderNodeDrawable& surfaceDrawable);
    void ProcessOfflineLayerDFX(RSSurfaceRenderNode& node);
    bool DoProcessOffline(RSSurfaceRenderParams& params,
                            struct ProcessOfflineResult& ProcessOfflineResult);
    // so handler
    bool loadSuccess_ = false;
    void *preProcessHandle_ = nullptr;
    ProcessOfflineFunc preProcessFunc_ = nullptr;

    // surface
    RSRenderLayer renderLayer_ = RSRenderLayer("DeviceOfflineLayer", 6666);
    BufferRequestConfig layerConfig_;
    BufferFlushConfig flushConfig_;

    std::mutex mutex_;
    ScreenInfo screenInfo_;
    std::mutex screenInfoMutex_;

    int32_t invalidFrames_ = 0;
};
} // namespace Rosen
} // namespace OHOS
#endif // RS_CORE_PIPELINE_HPAE_OFFLINE_PROCESSOR_H