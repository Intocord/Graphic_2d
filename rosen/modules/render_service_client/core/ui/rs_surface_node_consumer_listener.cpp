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

#include "rs_surface_node_consumer_listener.h"

#include "platform/common/rs_log.h"
#include "frame_report.h"
#include "sync_fence.h"
#include "rs_trace.h"
#include "cstdint"

namespace OHOS {
namespace Rosen {

RSSurfaceNodeConsumerListener::~RSSurfaceNodeConsumerListener() {}

RSSurfaceNodeConsumerListener::RSSurfaceNodeConsumerListener(std::weak_ptr<RSSurfaceNode>& surfaceNode)
    : surfaceNode_(surfaceNode)
{}

void RSSurfaceNodeConsumerListener::OnBufferAvailable()
{
    auto node = surfaceNode_.lock();
    IConsumerSurface::AcquireBufferReturnValue returnValue;
    int32_t ret = node->GetConsumerSurface()->AcquireBuffer(returnValue, INT64_MAX, true);
    if (ret != GSERROR_OK || returnValue.buffer == nullptr) {
        RS_LOGE("Surface node acquire buffer failed");
        return;
    }
    sptr<Transaction> transaction = new Transaction(returnValue.buffer, returnValue.fence, returnValue.damages,
        returnValue.timestamp);
    std::static_pointer_cast<RSRenderServiceClient>(
            RSIRenderClient::CreateRenderServiceClient())->QueueTransaction(node->GetId(), transaction);
}

void RSSurfaceNodeConsumerListener::OnTunnelHandleChange()
{
    auto node = surfaceNode_.lock();
    std::static_pointer_cast<RSRenderServiceClient>(
            RSIRenderClient::CreateRenderServiceClient())->OnTunnelHandleChange(node->GetId());
}

void RSSurfaceNodeConsumerListener::OnCleanCache(uint32_t *bufSeqNum)
{
    (void) bufSeqNum;
    auto node = surfaceNode_.lock();
    std::static_pointer_cast<RSRenderServiceClient>(
            RSIRenderClient::CreateRenderServiceClient())->OnCleanCache(node->GetId());
}

void RSSurfaceNodeConsumerListener::OnGoBackground()
{
    auto node = surfaceNode_.lock();
    std::static_pointer_cast<RSRenderServiceClient>(
            RSIRenderClient::CreateRenderServiceClient())->OnGoBackground(node->GetId());
}

void RSSurfaceNodeConsumerListener::OnTransformChange()
{
    auto node = surfaceNode_.lock();
    std::static_pointer_cast<RSRenderServiceClient>(
            RSIRenderClient::CreateRenderServiceClient())->OnTransformChange(node->GetId());
}
} // namespace Rosen
} // namespace OHOS
