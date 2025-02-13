/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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

#include "pipeline/rs_surface_handler.h"
#ifndef ROSEN_CROSS_PLATFORM
#include "metadata_helper.h"
#endif
#include "rs_trace.h"

namespace OHOS {
namespace Rosen {
RSSurfaceHandler::~RSSurfaceHandler() noexcept
{
}
#ifndef ROSEN_CROSS_PLATFORM
void RSSurfaceHandler::SetConsumer(sptr<IConsumerSurface> consumer)
{
    consumer_ = consumer;
}
#endif

void RSSurfaceHandler::IncreaseAvailableBuffer()
{
    bufferAvailableCount_++;
}

void RSSurfaceHandler::ReduceAvailableBuffer()
{
    --bufferAvailableCount_;
}

void RSSurfaceHandler::SetGlobalZOrder(float globalZOrder)
{
    globalZOrder_ = globalZOrder;
}

float RSSurfaceHandler::GetGlobalZOrder() const
{
    return globalZOrder_;
}

#ifndef ROSEN_CROSS_PLATFORM
void RSSurfaceHandler::ConsumeAndUpdateBuffer(SurfaceBufferEntry buffer)
{
    ConsumeAndUpdateBufferInner(buffer);
}

void RSSurfaceHandler::ConsumeAndUpdateBufferInner(SurfaceBufferEntry& buffer)
{
    if (!buffer.buffer) {
        return;
    }
    using namespace OHOS::HDI::Display::Graphic::Common::V1_0;
    BufferHandleMetaRegion crop;
    if (MetadataHelper::GetCropRectMetadata(buffer.buffer, crop) == GSERROR_OK) {
        buffer.buffer->SetCropMetadata({crop.left, crop.top, crop.width, crop.height});
    }
    ReleasePreBufferIfNeeded();
    SetBuffer(buffer.buffer, buffer.acquireFence, buffer.damageRect, buffer.timestamp);
    SetBufferSizeChanged(buffer.buffer);
    SetCurrentFrameBufferConsumed();
    RS_LOGD_IF(DEBUG_PIPELINE,
        "RsDebug surfaceHandler(id: %{public}" PRIu64 ") buffer update, "
        "buffer[timestamp:%{public}" PRId64 ", seq:%{public}" PRIu32 "]",
        GetNodeId(), buffer.timestamp, buffer.buffer->GetSeqNum());
}

void RSSurfaceHandler::ReleasePreBufferIfNeeded()
{
    if (!preBuffer_.buffer) {
        return;
    }
    auto task = [consumer = consumer_, preBuffer = preBuffer_, nodeId = GetNodeId()]() mutable {
        if (!consumer || !preBuffer.buffer) {
            return;
        }
        RS_TRACE_NAME_FMT("surfaceHandler::ReleasePreBuffer ReleaseBuffer "
            "(id: %" PRIu64 ", seq: %" PRIu32 ")", nodeId, preBuffer.buffer->GetSeqNum());
        auto ret = consumer->ReleaseBuffer(preBuffer.buffer, preBuffer.releaseFence);
        if (ret != OHOS::SURFACE_ERROR_OK) {
            RS_LOGD_IF(DEBUG_PIPELINE,
                "RsDebug surfaceHandler(id: %{public}" PRIu64 ") preBuffer release failed, ret: %{public}d",
                nodeId, ret);
        }
        preBuffer.Reset();
    };
    PostTask(task);
}
#endif

namespace {
std::function<void(RSSurfaceHandler::Task)> g_taskHandler;
}

void RSSurfaceHandler::RegisterTaskHandler(std::function<void(Task)> handler)
{
    g_taskHandler = handler;
}

void RSSurfaceHandler::PostTask(Task task)
{
    if (g_taskHandler) {
        std::invoke(g_taskHandler, task);
    } else {
        std::invoke(task);
    }
}
}
}
