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

#include "rs_trace.h"
#include "platform/common/rs_log.h"

#include "drawable/rs_render_layer.h"
#include "pipeline/rs_paint_filter_canvas.h"
#include "pipeline/main_thread/rs_uni_render_listener.h"
#include "pipeline/rs_surface_handler.h"
#include "pipeline/render_thread/rs_uni_render_util.h"
#include "pipeline/render_thread/rs_uni_render_thread.h"
#include "pipeline/main_thread/rs_main_thread.h"
#include "memory/rs_tag_tracker.h"
#ifdef RS_ENABLE_VK
#include "platform/ohos/backend/rs_surface_ohos_vulkan.h"
#endif

namespace OHOS::Rosen{
namespace DrawableV2 {

RSRenderLayer::RSRenderLayer(const std::string& name, NodeId layerId)
    : surfaceHandler_(std::make_shared<RSSurfaceHandle>(layerId))
{
    layerName_ = name;
}

RsRenderLayer::~RSRenderLayer()
{
}

static BufferRequestConfig GetTestRequestConfig(int width, int height)
{
    BufferRequestConfig config {};
    config.width = static_cast<int32_t>(width);
    // need to plus 2 while calculating the bufferHeight in hardware dss way
    config.height = static_cast<int32_t>(height);
    config.strideAlignment = 0x08; //default stride is 8 Bytes.  // output parameter, system componments can ignore it
    config.format = GRAPHIC_PIXEL_FMT_RGBA_8888;
    config.usage = BUFFERUSAGE_HW_RENDER | BUFFER_USAGE_HW_TEXTURE | BUFFER_USAGE_HW_COMPOSER | BUFFER_USAGE_MEM_DMA;
    RS_LOGD("XXF: GetTestRequestConfig Buffer usage %{public}" PRIu64 ", width %{public}d, height %{public}d",
        config.usage, config.width, config.height);
    config.timeout = 0;

    return config;
}

// Reference: RSSubThread::CreateShareGrContext
std::shared_ptr<Drawing::GPUContext> CreateShareGrContext()
{
#if defined(RS_ENABLE_GL) || defined(RS_ENABLE_VK)
    if (RSSystemProperties::GetGpuApiType() == GpuApiType::OPENGL) {
        RS_TRACE_NAME("CreateShareGrContext GL");
        // CreateShareEglContext(); // TODO
        auto gpuContext = std::make_shared<Drawing::GPUContext>();
        Drawing::GPUContextOptions options;
        auto handler = std::make_shared<MemoryHandler>();
        auto glesVersion = reinterpret_cast<const char*>(glGetString(GL_VERSION));
        auto size = glesVersion ? strlen(glesVersion) : 0;
        handler->ConfigureContext(&options, glesVersion, size);

        if (!gpuContext->BuildFromGL(options)) {
            RS_LOGE("nullptr gpuContext is null");
            return nullptr;
        }
        return gpuContext;
    } else if (RSSystemProperties::IsUseVulkan()) {
        RS_TRACE_NAME("CreateShareGrContext Vulkan");
        auto gpuContext = std::make_shared<Drawing::GPUContext>();
        Drawing::GPUContextOptions options;
        auto handler = std::make_shared<MemoryHandler>();
        std::string vulkanVersion = RsVulkanContext::GetSingleton().GetVulkanVersion();
        auto size = vulkanVersion.size();
        handler->ConfigureContext(&options, vulkanVersion.c_str(), size);
        if (!gpuContext->BuildFromVK(RsVulkanContext::GetSingleton().GetGrVkBackendContext(), options)) {
            RS_LOGE("nullptr gpuContext is null");
            return nullptr;
        }
        return gpuContext;
    }
#endif
    return nullptr;
}

void RSRenderLayer::CheckAndCreateSurface()
{
    if (!surfaceCreated_) {
        sptr<IBufferConsumerListener> listener = new RSUniRenderListener(surfaceHandler_);
        RS_TRACE_NAME("XXF: create layer surface");
        if (!CreateSurface(listener)) {
            RS_LOGE("RSRenderLayer::RequestFrame CreateSurface failed");
        }
    }
}

sptr<SurfaceBuffer> RSRenderLayer::RequestSurfaceBuffer(
    BufferRequestConfig& config, int32_t &releaseFence)
{
    RS_TRACE_NAME("RSRenderLayer::RequestSurfaceBuffer");

    if (!surfaceCreated_) {
        sptr<IBufferConsumerListener> listener = new RSUniRenderListener(surfaceHandler_);
        RS_TRACE_NAME("XXF: create layer surface");
        if (!CreateSurface(listener)) {
            RS_LOGE("QM RSRenderLayer::CreateSurface failed");
            return nullptr;
        }
    }

    sptr<SurfaceBuffer> buffer = nullptr;
    GSError ret = surface_->RequestBuffer(buffer, releaseFence, config);
    if (ret != GSERROR_OK) {
        RS_LOGE("QM Surface RequestBuffer failed, %{public}s", GSErrorStr(ret).c_str());
    }
    if (buffer == nullptr) {
        RS_LOGE("QM RSRenderLayer::RequestBuffer failed");
    }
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

void RSRenderLayer::FlushSurfaceBuffer(sptr<SurfaceBuffer> &buffer, int32_t acquireFence,
    BufferFlushConfig &flushConfig)
{
    sptr<SyncFence> acquireFenceSp(new SyncFence(acquireFence));
    surface_->FlushBuffer(buffer, acquireFenceSp, flushConfig);
}

} // DrawableV2
} // OHOS::Rosen