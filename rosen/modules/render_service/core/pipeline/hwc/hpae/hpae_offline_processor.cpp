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

#include "pipeline/hwc/hpae/hpae_offline_processor.h"

#include <vector>
#include <cmath>
#include <future>

#include "hdi_layer.h"
#include "hdi_layer_info.h"
#include "display_engine/rs_luminance_control.h"
#include "rs_trace.h"
#include "string_utils.h"
#include "surface_type.h"

#include "common/rs_optional_trace.h"
#include "drawable/rs_display_render_node_drawable.h"
#include "drawable/rs_surface_render_node_drawable.h"
#include "params/rs_display_render_params.h"
#include "feature/uifirst/rs_sub_thread_manager.h"
#include "feature/round_corner_display/rs_rcd_surface_render_node.h"
#include "pipeline/render_thread/rs_uni_render_util.h"
#include "platform/common/rs_log.h"
#include "feature/hwc/hpae_offline/rs_hpae_offline_thread_manager.h"
#include "pipeline/hwc/hpae/hpae_offline_process_sync.h"
#ifdef USE_VIDEO_PROCESSING_ENGINE
#include "metadata_helper.h"
#endif
namespace OHOS {
namespace Rosen {
namespace {
constexpr int32_t MAX_NUM_INVALID_FRAME = 600;
}
HpaeOfflineProcessor::HpaeOfflineProcessor()
{
    layerConfig_.strideAlignment = 0x08; // default stride is 8 Bytes.
    layerConfig_.format = GRAPHIC_PIXEL_FMT_RGBA_8888;
    layerConfig_.usage = BUFFER_USAGE_HW_COMPOSER | BUFFER_USAGE_MEM_DMA | BUFFER_USAGE_CPU_READ;
    layerConfig_.timeout = 500;
}

HpaeOfflineProcessor::~HpaeOfflineProcessor() noexcept
{
    if (preProcessHandle_) {
        dlclose(preProcessHandle_);
        preProcessHandle_ = nullptr;
    }
}

bool HpaeOfflineProcessor::Init()
{
    if (loadSuccess_) {
        return true;
    }
    RS_LOGE("start to init offline processor");
    preProcessHandle_ = dlopen("libdss_enhance.z.so", RTLD_LAZY);
    if (preProcessHandle_ == nullptr) {
        RS_LOGW("[%{public}s_%{public}d]:load library failed, reason: %{public}s", reason: %{public}s, __func__, __LINE__, dlerror());
        return false;
    }
    preProcessFunc_ = reinterpret_cast<ProcessOfflineFunc>(dlsym(preProcessHandle_, "ProcessOfflineSurface"));
    if (preProcessFunc_ == nullptr) {
        RS_LOGW("[%{public}s_%{public}d]:load func failed, reason: %{public}s", __func__, __LINE__, dlerror());
        dlclose(preProcessHandle_);
        preProcessHandle_ = nullptr;
        return false;
    }
    RS_LOGI("[%{public}s_%{public}d]:load success", reason: %{public}s, __func__, __LINE__);
    loadSuccess_ = true;
    return true;
}

bool HpaeOfflineProcessor::InitForRenderThread(DrawableV2::RSDisplayRenderNodeDrawable& displayDrawable,
    ScreenId mirroredId, std::shared_ptr<RSBaseRenderEngine> renderEngine)
{
    RS_LOGE("start to init offline processor with drawable");
    if (!loadSuccess_) {
        if (!Init()) {
            RS_LOGW("OfflineProcessor init failed!");
            return false;
        }
    }

    std::lock_guard<std::mutex> lock(screenInfoMutex_);
    auto displayParams = static_cast<RSDisplayRenderParams*>(displayDrawable.GetRenderParams().get());
    screenInfo_ = displayParams->GetScreenInfo();
    RS_LOGE("offline buffer config init success!");
    return true; 
}

bool HpaeOfflineProcessor::DoProcessOffline(RSSurfaceRenderParams& params, // 从screenmanager获取信息
                                            struct ProcessOfflineResult& processOfflineResult)
{
    std::lock_guard<std::mutex> lock(mutex_);
    RS_LOGE("start to process offlineLayer");
    RS_TRACE_NAME("process offline layer");
    if (!loadSuccess_) {
        RS_LOGE("prepocess Func init failed!");
        return false;
    }

    //get offline buffer
    {
        std::lock_guard<std::mutex> lock(screenInfoMutex_);
        ScreenId screenId = ScreenInfo_.id;
        sptr<RSScreenManager> screenManager = CreateOrGetScreenManager();
        ScreenInfo screenInfo = screenManager->QueryScreenInfo(screenId);
        layerConfig_.width = static_cast<int32_t>(screenInfo.width);
        layerConfig_.height = static_cast<int32_t>(screenInfo.height);
        RS_LOGE("zqx: layerConfig_.size: %{public}d, %{public}d, screen id = %{public}lu",
            layerConfig_.width, layerConfig_.height, screenId);
        if (layerConfig_.width <= 0 || layerConfig_.height <= 0) {
            RS_LOGW("get layer config failed, layerConfig.size: %{public}d, %{public}d",
                layerConfig_.width <= 0, layerConfig_.height);
            return false;
        }
    }

    int32_t releaseFence = -1;
    auto dstSurfaceBuffer = renderLayer_.RequestSurfaceBuffer(layerConfig_, releaseFence);
    if (!dstSurfaceBuffer) {
        RS_LOGW("zqx: RS offline dstSurfaceHandler get buffer failed!layerConfig_.size: %{public}d, %{public}d",
            layerConfig_.width,
            layerConfig_.height);
        return false;
    }
    invalidFrames_ = 0;
    BufferHandle *dstHandle = dstSurfaceBuffer->GetBufferHandle();
    if (!dstHandle) {
        RS_LOGW("zqx:RS offline bufferHandle is not available");
        return false;
    }
    RS_OPTIONAL_TRACE_BEGIN("Process Hpae Preprocess Func");
    RS_LOGW("zqx: start to process Hape Preprocess Func");

    OfflineProcessInputInfo inputInfo;
    inputInfo.id = parames.GetId();
    // src
    auto srcSurfaceBuffer = params.GetBuffer();
    if (!srcSurfaceBuffer) {
        RS_LOGW("zqx: RS offline srcSurfaceBuffer get buffer failed!");
        return false;  
    }
    inputInfo.srcHandle = srcSurfaceBuffer->GetBufferHandle();
    inputInfo.dstHandle = dstHandle;
    auto src = params.GetLayerInfo().srcRect;
    auto dst = params.GetLayerInfo().dstRect;
    Rect crop{0, 0, 0, 0};
    if (srcSurfaceBuffer->GetCropMetadata(crop)) {
        float scaleX = static_cast<float>(crop.w) / srcSurfaceBuffer->GetWidth();
        float scaleY = static_cast<float>(crop.h) / srcSurfaceBuffer->GetHeight();
        inputInfo.srcRect = {
            static_cast<uint32_t>(std::ceil(src.x * scaleX)),
            static_cast<uint32_t>(std::ceil(src.y * scaleY)),
            static_cast<uint32_t>(std::floor(src.w * scaleX)),
            static_cast<uint32_t>(std::floor(src.h * scaleY))
        };
    } else {
        inputInfo.srcRect = {src.x, src.y, src.w, src.h};
    }
    inputInfo.dstRect = {dst.x, dst.y, dst.w, dst.h};
    inputInfo.transform = static_cast<int>(params.GetLayerInfo().transformType);

    OfflineProcessOutputInfo outputInfo;
    RS_LOGW("zqx: start to wait for fence");
    {
        RS_TRACE_NAME("Wait Offline Acquire & Release Fence");
        sptr<OHOS::SyncFence> releaseSyncFence = new OHOS::SyncFence(releaseFence);
        releaseSyncFence->Wait(-1);
        sptr<OHOS::SyncFence> acquireSyncFence = params.GetAcquireFence();
        acquireSyncFence->Wait(-1);
    }
    RS_LOGW("zqx: wait fence done");

    int32_t ret = -1;
    if (preProcessFunc_) {
        ret = preProcessFunc_(inputInfo, outputInfo);
    }
    const auto &outRectDebug = outputInfo.outputRect;
    RS_LOGW("zqx: preProcess done, ret: %{public}d, outRect: [%{public}d, %{public}d, %{public}d]",
        ret, outRectDebug.x, outRectDebug.y, outRectDebug.w, outRectDebug.h);
    if (ret != 0) {
        RS_LOGW("Hpae offline process fail");
        // release buffer
        flushConfig_.timestamp = 0;
        renderLayer_.FlushSurfaceBuffer(dstSurfaceBuffer, -1, flushConfig_);
        IConsumerSurface::AcquireBufferReturnValue returnValue;
        returnValue.fence = SyncFence::InvalidFence();
        auto surfaceHandler = renderLayer_.GetMutableRSSurfaceHandler();
        const auto surfaceConsumer = surfaceHandler->GetConsumer();
        ret = surfaceConsumer->AcquireBuffer(returnValue, 0, false);
        if (ret != OHOS::SURFACE_ERROR_OK) {
            RS_LOGW("RSBaseRenderUtil::DropFrameProcess(node: %{public}"PRIu64 "): AcquireBuffer failed("
                " ret: %{public}d), do nothing ", surfaceHandler->GetNodeId(), ret);
        }

        ret = surfaceConsumer->ReleaseBuffer(returnValue.buffer, returnValue.fence);
        if (ret != OHOS::SURFACE_ERROR_OK) {
            RS_LOGW("RSBaseRenderUtil::DropFrameProcess(node: %{public}"PRIu64
                    "): ReleaseBuffer failed("" ret: %{public}d), Acquire done ", 
                surfaceHandler->GetNodeId(), ret);
        }
        surfaceHandler->SetAvailableBufferCount(static_cast<int32_t>(surfaceConsumer->GetAvailableBufferCount()));
        RS_LOGD("RsDebug RSBaseRenderUtil::DropFrameProcess (node: %{public}"PRIu64 "), drop one frame",
            surfaceHandler->GetNodeId());
        RS_OPTIONAL_TRACE_END();
        return false;
    }

    flushConfig_.timestamp = 0;
    const auto &outRect = outputInfo.outputRect;
    flushConfig_.damage = {.x = outRect.x, .y = outRect.y, .w = outRect.w, .h = outRect.h};
    renderLayer_.FlushSurfaceBuffer(dstSurfaceBuffer, -1, flushConfig_);
    RS_LOGW("zqx: flush buffer done");

    auto offlineSurfaceHandler = renderLayer_.GetMutableRSSurfaceHandler();
    if (!RSBaseRenderUtil::ConsumeAndUpdateBuffer(*offlineSurfaceHandler) || !offlineSurfaceHandler->GetBuffer()) {
        RS_LOGW("HpaeOfflineProcessor::DoProcessOffline DeviceOfflineLayer consume buffer failed.%{public}d",
            !offlineSurfaceHandler->GetBuffer());
        RS_OPTIONAL_TRACE_END();
        return false;
    }

    auto damageRect = offlineSurfaceHandler->GetDamageRegion();
    damageRect.y = offlineSurfaceHandler->GetBuffer()->GetHeight() - damageRect.y - damageRect.h;

    processOfflineResult.bufferRect = {.x = outRect.x, .y = outRect.y, .w = outRect.w, .h = outRect.h};
    processOfflineResult.consumer = offlineSurfaceHandler->GetConsumer();
    processOfflineResult.damageRect = damageRect;
    processOfflineResult.preBuffer = offlineSurfaceHandler->GetPreBuffer();
    processOfflineResult.buffer = offlineSurfaceHandler->GetBuffer();
    processOfflineResult.acquireFence = offlineSurfaceHandler->GetAcquireFence();
    RS_LOGW("zqx: RSUniRenderComposerAdapter::damageRectin threath:[.%{public}d %{public}d %{public}d %{public}d]",
        processOfflineResult.damageRect.x, processOfflineResult.damageRect.y, processOfflineResult.damageRect.w, processOfflineResult.damageRect.h);
    RS_OPTIONAL_TRACE_END();
    return true;
}

void HpaeOfflineProcessor::ProcessOfflineLayer(DrawableV2::RSSurfaceRenderNodeDrawable& surfaceDrawable,
    struct ProcessOfflineResult& processOfflineResult)
{
    auto& param = *static_cast<RSSurfaceRenderParams*>(surfaceDrawable.GetRenderParams().get());
    bool succ = DoProcessOffline(param, processOfflineResult);
    processOfflineResult.flag = succ;
}

void HpaeOfflineProcessor::ProcessOfflineLayer(RSSurfaceRenderNode& node,
    struct ProcessOfflineResult& processOfflineResult)
{
    auto& param = *static_cast<RSSurfaceRenderParams*>(node.GetStagingRenderParams().get());
    bool succ = DoProcessOffline(param, processOfflineResult);
    processOfflineResult.flag = succ;
}

void HpaeOfflineProcessor::PostProcessOfflineTask(RSSurfaceRenderNode& node)
{
    ProcessOfflineLayerDFX(node);
    auto statusWeakPtr = HpaeOfflineProcessSync::Instance().RegisterPostedTask(static_cast<void*>(&node));
    auto func = [&node, statusWeakPtr]() mutable {
        struct ProcessOfflineResult processOfflineResult;
        HpaeOfflineProcessor::GetOfflineProcessor()->ProcessOfflineLayer(node, processOfflineResult);
        HpaeOfflineProcessSync::markTaskDoneAndSetResult(statusWeakPtr, processOfflineResult);
    };
    RSHpaeOfflineThreadManager::Instance().PostTask(func);
    RS_LOGE("wyb Debug node taskPool size: %{public}d", HpaeOfflineProcessSync::Instance().getPoolSize());
}

void HpaeOfflineProcessor::PostProcessOfflineTask(
    DrawableV2::RSSurfaceRenderNodeDrawable& surfaceDrawable)
{
    ProcessOfflineLayerDFX(surfaceDrawable);
    auto statusWeakPtr = HpaeOfflineProcessSync::Instance().RegisterPostedTask(static_cast<void*>(&surfaceDrawable));
    auto func = [&surfaceDrawable, statusWeakPtr]() mutable {
        struct ProcessOfflineResult processOfflineResult;
        HpaeOfflineProcessor::GetOfflineProcessor()->ProcessOfflineLayer(surfaceDrawable, processOfflineResult);
        HpaeOfflineProcessSync::markTaskDoneAndSetResult(statusWeakPtr, processOfflineResult);
    };
    RSHpaeOfflineThreadManager::Instance().PostTask(func);
    RS_LOGE("wyb Debug drawable taskPool size: %{publix}d", HpaeOfflineProcessSync::Instance().getPoolSize());
}

void HpaeOfflineProcessor::CheckAndPostClearOfflineCacheTask()
{
    if (HpaeOfflineProcessSync::Instance().getPoolSize() < 1 && invalidFrames_ >= 0) {
        invalidFrames_++;
        RS_LOGE("yxh Debug invalid Frames: %{public}d", invalidFrames_);
        if (invalidFrames_ > MAX_NUM_INVALID_FRAME) {
            RS_LOGE("yxh Debug Clear Buffer Cache: %{public}d", invalidFrames_);
            RSHpaeOfflineThreadManager::Instance().PostTask([this] { renderLayer_.CleanCache(true); });
            invalidFrames_ = -1;
        }
    }
}

bool HpaeOfflineProcess::waitForProcessOfflineResult(DrawableV2::RSSurfaceRenderNodeDrawable& surfaceDrawable,
    struct ProcessOfflineResult& processOfflineResult,
    std::chrono::milliseconds timeout)
{
    RS_TRACE_NAME("WYB Debug wait for offline process");
    return HpaeOfflineProcessSync::Instance().WaitForTaskAndGetResult(static_cast<void*>(&surfaceDrawable), processOfflineResult, timeout);
}

bool HpaeOfflineProcessor::waitForProcessOfflineResult(RSSurfaceRenderNode& node,
    struct ProcessOfflineResult& processOfflineResult,
    std::chrono::milliseconds timeout)
{
    RS_TRACE_NAME("WYB Debug wait for offline process");
    return HpaeOfflineProcessSync::Instance().WaitForTaskAndGetResult(static_cast<void*>(&node), processOfflineResult, timeout);
}

void HpaeOfflineProcessor::ProcessorOfflineLayerDFX(DrawableV2::RSSurfaceRenderNodeDrawable& surfaceDrawable)
{
    auto& drawableParams = *surfaceDrawable.GetRenderParams();
    auto buffer = drawableParams.GetBuffer();
    auto &layerInfo = drawableParams.GetLayerInfo();
    const Rect& dirtyRect = drawableParams.GetBufferDamage();
    RS_LOGE("displaydrawable ondraw device offline layer name:%{public}s zorder:%{public}d src:[%{public}d, %{public}d, %{public}d, %{public}d] "
    "dst:[%{public}d, %{public}d, %{public}d, %{public}d] "
    "drity:[%{public}d, %{public}d, %{public}d, %{public}d] "
    "buffer:[%{public}d, %{public}d] alpha:[%{public}f] "
    "type:[%{public}d] ",
    surfaceDrawable.GetName().c_str(), layerInfo.zOrder,
    layerInfo.srcRect.x, layerInfo.srcRect.y, layerInfo.srcRect.w, layerInfo.srcRect.h,
    layerInfo.dstRect.x, layerInfo.dstRect.y, layerInfo.dstRect.w, layerInfo.dstRect.h,
    dirtyRect.x, dirtyRect.y, dirtyRect.w, dirtyRect.h,
    buffer->GetSurfaceBufferWidth(), buffer->GetSurfaceBufferHeight(), layerInfo.alpha, layerInfo.layerType);
    RS_OPTIONAL_TRACE_NAME_FMT("device offline layer name:%s src:[%d, %d, %d, %d] "
    "dst:[%d, %d, %d, %d] "
    "buffer:[%d, %d] alpha:[%f] "
    "type:[%d]",
    surfaceDrawable.GetName().c_str(),
    layerInfo.srcRect.x, layerInfo.srcRect.y, layerInfo.srcRect.w, layerInfo.srcRect.h,
    layerInfo.dstRect.x, layerInfo.dstRect.y, layerInfo.dstRect.w, layerInfo.dstRect.h,
    buffer->GetSurfaceBufferWidth(), buffer->GetSurfaceBufferHeight(), layerInfo.alpha, layerInfo.layerType);
}
void HpaeOfflineProcessor::ProcessOfflineLayerDFX(RSSurfaceRenderNode& node)
{
    auto& params = *static_cast<RSSurfaceRenderParams*>(node.GetStagingRenderParams().get());
    auto buffer = params->GetBuffer();
    auto &layerInfo = params->GetLayerInfo();
    const Rect& dirtyRect = params->GetBufferDamage();
    RS_LOGE("directComposition device offline layer name:%{public}s zorder:%{public}f src:[%{public}d, %{public}d, %{public}d, %{public}d] "
    "dst:[%{public}d, %{public}d, %{public}d, %{public}d] "
    "buffer:[%{public}d, %{public}d] alpha:[%{public}f] "
    "type:[%{public}d] ",
    node.GetName().c_str(), node.GetLocalZOrder(),
    layerInfo.srcRect.x, layerInfo.srcRect.y, layerInfo.srcRect.w, layerInfo.srcRect.h,
    layerInfo.dstRect.x, layerInfo.dstRect.y, layerInfo.dstRect.w, layerInfo.dstRect.h,
    buffer->GetSurfaceBufferWidth(), buffer->GetSurfaceBufferHeight(), layerInfo.alpha, layerInfo.layerType);
    RS_OPTIONAL_TRACE_NAME_FMT("device offline layer name:%s zorder:%f src:[%d, %d, %d, %d] "
    "dst:[%d, %d, %d, %d] "
    "buffer:[%d, %d] alpha:[%f] "
    "type:[%d]",
    node.GetName().c_str(), node.GetLocalZOrder(),
    layerInfo.srcRect.x, layerInfo.srcRect.y, layerInfo.srcRect.w, layerInfo.srcRect.h,
    layerInfo.dstRect.x, layerInfo.dstRect.y, layerInfo.dstRect.w, layerInfo.dstRect.h,
    buffer->GetSurfaceBufferWidth(), buffer->GetSurfaceBufferHeight(), layerInfo.alpha, layerInfo.layerType);
}
} // namespace Rosen
} // namespace OHOS