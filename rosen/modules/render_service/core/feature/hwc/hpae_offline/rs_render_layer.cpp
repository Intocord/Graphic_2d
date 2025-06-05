/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "rs_trace.h"
#include "platform/common/rs_log.h"

#include "feature/hwc/hpae_offline/rs_render_layer.h"
#include "pipeline/render_thread/rs_base_render_engine.h"

#include "pipeline/rs_paint_filter_canvas.h"
#include "pipeline/rs_surface_handler.h"
#include "pipeline/render_thread/rs_uni_render_util.h"
#include "pipeline/render_thread/rs_uni_render_thread.h"
#include "pipeline/main_thread/rs_main_thread.h"
#include "pipeline/main_thread/rs_uni_render_listener.h"
#include "memory/rs_tag_tracker.h"
#ifdef RS_ENABLE_VK
#include "platform/ohos/backend/rs_surface_ohos_vulkan.h"
#endif

namespace OHOS::Rosen {

RSRenderLayer::RSRenderLayer(const std::string& name, NodeId layerId)
    : surfaceHandler_(std::make_shared<RSSurfaceHandler>(layerId))
{
    layerName_ = name;
}

RSRenderLayer::~RSRenderLayer()
{
}

sptr<SurfaceBuffer> RSRenderLayer::RequestSurfaceBuffer(
    BufferRequestConfig& config, int32_t &releaseFence)
{
    RS_TRACE_NAME("RSRenderLayer:RequestSurfaceBuffer");
    auto renderEngine = RSUniRenderThread::Instance().GetRenderEngine();

    if (!surfaceCreated_) {
        sptr<IBufferConsumerListener> listener = new RSUniRenderListener(surfaceHandler_);
        RS_TRACE_NAME("XXF: create layer surface");
        if (!CreateSurface(listener)) {
            RS_LOGE("RSRenderLayer::RequestFrame CreateSurface failed");
            return nullptr;
        }
    }

    sptr<SurfaceBuffer> buffer = nullptr;
    surface_->RequestBuffer(buffer, releaseFence, config);
    return buffer;
}

#ifndef ROSEN_CROSS_PLATFORM
// reference to RSDisplayRenderNodeDrawable::CreateSurface
bool RSRenderLayer::CreateSurface(sptr<IBufferConsumerListener> listener)
{
    auto consumer = surfaceHandler_->GetConsumer();
    if (consumer != nullptr && surface_ != nullptr) {
        RS_LOGI("RSRenderLayer::CreateSurface already created, return");
        return true;
    }
    consumer = IConsumerSurface::Create(layerName_);
    if (consumer == nullptr) {
        RS_LOGE("RSRenderLayer::CreateSurface get consumer surface fail");
        return false;
    }
    SurfaceError ret = consumer->RegisterConsumerListener(listener);
    if (ret != SURFACE_ERROR_OK) {
        RS_LOGE("RSRenderLayer::CreateSurface RegisterConsumerListener fail");
        return false;
    }
    // consumerListener_ = listener;
    auto producer = consumer->GetProducer();
    surface_ = Surface::CreateSurfaceAsProducer(producer);
    if (!surface_) {
        RS_LOGE("RSRenderLayer::CreateSurface CreateSurfaceAsProducer fail");
        return false;
    }
    surface_->SetQueueSize(BUFFER_SIZE);
    RS_LOGI("RSRenderLayer::CreateSurface end");
    surfaceCreated_ = true;
    surfaceHandler_->SetConsumer(consumer);
    return true;
}
#endif

void RSRenderLayer::FlushSurfaceBuffer(
    sptr<SurfaceBuffer> &buffer, int32_t acquireFence, BufferFlushConfig &flushConfig)
{
    sptr<SyncFence> acquireFenceSp(new SyncFence(acquireFence));
    surface_->FlushBuffer(buffer, acquireFenceSp, flushConfig);
}

void RSRenderLayer::CleanCache(bool cleanAll)
{
    if (surface_ != nullptr) {
        surface_ ->CleanCache(cleanAll);
    }
}
} // OHOS::Rosen