/*
 * Copyright (c) 2021-2025 Huawei Device Co., Ltd.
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
    if (node == nullptr) {
        RS_LOGE("RSSurfaceNodeConsumerListener node is nullptr");
        return;
    }
    auto ret = node->ConsumeAndUpdateBuffer();
    if (ret != GSERROR_OK) {
        RS_LOGE("surfaceNode ConsumeAndUpdateBuffer failed, ret: %{public}d", ret);
        return;
    }
}

void RSSurfaceNodeConsumerListener::OnTunnelHandleChange()
{
    auto node = surfaceNode_.lock();
    if (node == nullptr) {
        RS_LOGE("RSSurfaceNodeConsumerListener node is nullptr");
        return;
    }
    std::static_pointer_cast<RSRenderServiceClient>(RSIRenderClient::CreateRenderServiceClient())->OnTunnelHandleChange(
        node->GetId(), node->GetConsumerSurface()->GetTunnelHandle());
}

void RSSurfaceNodeConsumerListener::OnCleanCache(uint32_t *bufSeqNum)
{
    (void) bufSeqNum;
    auto node = surfaceNode_.lock();
    if (node == nullptr) {
        RS_LOGE("RSSurfaceNodeConsumerListener node is nullptr");
        return;
    }
    std::static_pointer_cast<RSRenderServiceClient>(RSIRenderClient::CreateRenderServiceClient())->OnCleanCache(
        node->GetId());
}

void RSSurfaceNodeConsumerListener::OnGoBackground()
{
    auto node = surfaceNode_.lock();
    if (node == nullptr) {
        RS_LOGE("RSSurfaceNodeConsumerListener node is nullptr");
        return;
    }
    std::static_pointer_cast<RSRenderServiceClient>(RSIRenderClient::CreateRenderServiceClient())->OnGoBackground(
        node->GetId());
}

void RSSurfaceNodeConsumerListener::OnTransformChange()
{
    auto node = surfaceNode_.lock();
    if (node == nullptr) {
        RS_LOGE("RSSurfaceNodeConsumerListener node is nullptr");
        return;
    }
    std::static_pointer_cast<RSRenderServiceClient>(RSIRenderClient::CreateRenderServiceClient())->OnTransformChange(
        node->GetId());
}
} // namespace Rosen
} // namespace OHOS