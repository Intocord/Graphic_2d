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
    SetBuffer(buffer.buffer, buffer.acquireFence, buffer.damageRect, buffer.timestamp);
    SetBufferSizeChanged(buffer.buffer);
    SetCurrentFrameBufferConsumed();
    RS_LOGD("RsDebug surfaceHandler(id: %{public}" PRIu64 ") buffer update, "\
        "buffer[timestamp:%{public}" PRId64 ", seq:%{public}" PRIu32 "]",
        GetNodeId(), buffer.timestamp, buffer.buffer->GetSeqNum());
}

bool RSSurfaceHandler::AcquireBuffer(int64_t acquireTimeStamp, bool useAutoTimeStamp,
    std::shared_ptr<RSSurfaceHandler::SurfaceBufferEntry> surfaceBuffer)
{
    if (consumer_ == nullptr || surfaceBuffer == nullptr) {
        RS_LOGE("Consume and update buffer fail for consumer is nullptr");
        return false;
    }

    IConsumerSurface::AcquireBufferReturnValue returnValue;
    int32_t ret = consumer_->AcquireBuffer(returnValue, acquireTimeStamp, false);
    if (returnValue.buffer == nullptr || ret != SURFACE_ERROR_OK) {
        RS_LOGE("RsDebug surfaceHandler(id: %{public}" PRIu64 ") AcquireBuffer failed(ret: %{public}d)!",
            GetNodeId(), ret);
        surfaceBuffer = nullptr;
        return false;
    }
    surfaceBuffer->buffer = returnValue.buffer;
    surfaceBuffer->acquireFence = returnValue.fence;
    surfaceBuffer->timestamp = returnValue.timestamp;

    // The damages of buffer will be merged here, only single damage is supported so far
    Rect damageAfterMerge = MergeBufferDamages(returnValue.damages);
    if (damageAfterMerge.h <= 0 || damageAfterMerge.w <= 0) {
        RS_LOGW("RsDebug surfaceHandler(id: %{public}" PRIu64 ") buffer damage is invalid",
            GetNodeId());
    }
    // Flip damage because the rect is specified relative to the bottom-left of the surface in gl,
    // but the damages is specified relative to the top-left in rs.
    // The damages in vk is also transformed to the same as gl now.
    // [planning]: Unify the damage's coordinate systems of vk and gl.
    damageAfterMerge.y = surfaceBuffer->buffer->GetHeight() - damageAfterMerge.y - damageAfterMerge.h;
    surfaceBuffer->damageRect = damageAfterMerge;

    RS_LOGD("RsDebug surfaceHandler(id: %{public}" PRIu64 ") AcquireBuffer success, "
        "buffer timestamp = %{public}" PRId64 ", seq = %{public}" PRIu32 ".",
        GetNodeId(), surfaceBuffer->timestamp, surfaceBuffer->buffer->GetSeqNum());
    RS_TRACE_NAME_FMT("RsDebug surfaceHandler(id: %" PRIu64 ") AcquireBuffer success, "
        "buffer timestamp = %" PRId64 ", seq = %" PRIu32 ".",
        GetNodeId(), surfaceBuffer->timestamp, surfaceBuffer->buffer->GetSeqNum());
    return true;
}

Rect RSSurfaceHandler::MergeBufferDamages(const std::vector<Rect>& damages)
{
    RectI damage;
    std::for_each(damages.begin(), damages.end(), [&damage](const Rect& damageRect) {
        damage = damage.JoinRect(RectI(damageRect.x, damageRect.y, damageRect.w, damageRect.h));
    });
    return {damage.left_, damage.top_, damage.width_, damage.height_};
}
#endif
}
}
