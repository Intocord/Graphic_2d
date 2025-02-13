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

#include "pipeline/rs_render_service_listener.h"

#include "platform/common/rs_log.h"
#include "pipeline/rs_main_thread.h"
#include "frame_report.h"
#include "sync_fence.h"
#include "pipeline/rs_uni_render_thread.h"
#include "rs_trace.h"
#include "cstdint"
#include "transaction/rs_render_service_client.h"

namespace OHOS {
namespace Rosen {

RSSurfaceNodeTransactionCallback::~RSSurfaceNodeTransactionCallback() {}

RSSurfaceNodeTransactionCallback::RSSurfaceNodeTransactionCallback(std::weak_ptr<RSSurfaceNode> surfaceNode)
    : surfaceNode_(surfaceNode)
{}

int32_t RSSurfaceNodeTransactionCallback::OnCompleted(const OnCompletedRet& ret)
{
    auto node = surfaceRenderNode_.lock();
    int32_t ret = node->GetConsumerSurface()->ReleaseBuffer(ret.bufferSeqNum, ret.releaseFence);
    if (ret != GSERROR_OK) {
        RS_LOGE("Surface node release buffer failed");
    }
    return ret; 
}

int32_t RSSurfaceNodeTransactionCallback::CleanCache(const CleanCacheRet& ret)
{
    return 0; 
}

int32_t RSSurfaceNodeTransactionCallback::GoBackground()
{
    auto node = surfaceRenderNode_.lock();
    int32_t ret = node->GetConsumerSurface()->GoBackground();
    if (ret != GSERROR_OK) {
        RS_LOGE("Surface node GoBackground failed");
    }
    return ret; 
}
} // namespace Rosen
} // namespace OHOS
