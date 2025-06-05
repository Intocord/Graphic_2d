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

#include "rs_surface_node_transaction_callback.h"

#include "platform/common/rs_log.h"
#include "frame_report.h"
#include "sync_fence.h"
#include "rs_trace.h"
#include "cstdint"
#include "transaction/rs_render_service_client.h"
#include "graphic_common.h"

namespace OHOS {
namespace Rosen {

RSSurfaceNodeTransactionCallback::RSSurfaceNodeTransactionCallback(std::weak_ptr<RSSurfaceNode>& surfaceNode)
    : surfaceNode_(surfaceNode)
{}
RSSurfaceNodeTransactionCallback::~RSSurfaceNodeTransactionCallback() {}

GSError RSSurfaceNodeTransactionCallback::OnCompleted(const OnCompletedRet& onCompletedRet)
{
    auto node = surfaceNode_.lock();
    if (!node) {
        RS_LOGE("RSSurfaceNodeTransactionCallback node is nullptr");
        return GSERROR_INTERNAL;
    }
    node->SetIsTransactionActiveGame(onCompletedRet.isActiveGame);
    auto ret = node->ReleaseBuffer(OnCompletedRet.bufferSeqNum, onCompletedRet.releaseFence);
    return ret;
}

GSError RSSurfaceNodeTransactionCallback::CleanCache(const CleanCacheRet& ret)
{
    return GSERROR_OK;
}

GSError RSSurfaceNodeTransactionCallback::GoBackground()
{
    auto node = surfaceNode_.lock();
    if (!node) {
        RS_LOGE("RSSurfaceNodeTransactionCallback node is nullptr");
        return GSERROR_INTERNAL;
    }
    auto ret = node->GoBackground();
    return ret;
}

GSError RSSurfaceNodeTransactionCallback::OnDropBuffers(const OnDropBuffersRet& ret)
{
    auto node = surfaceNode_.lock();
    if (!node) {
        RS_LOGE("RSSurfaceNodeTransactionCallback node is nullptr");
        return GSERROR_INTERNAL;
    }
    for (auto& bufferSeqNum : Ret.bufferSeqNums) {
        if (!node->ReleaseBuffer(bufferSeqNum, SyncFence::InvalidFence())) {
            RS_LOGE("RSSurfaceNodeTransactionCallback::OnDropBuffers failed");
        }
    }
    return GSERROR_OK;
}

GSError RSSurfaceNodeTransactionCallback::SetDefaultWidthAndHeight(const OnSetDefaultWidthAndHeightRet& ret)
{
    auto node = surfaceNode_.lock();
    if (!node) {
        RS_LOGE("RSSurfaceNodeTransactionCallback node is nullptr");
        return GSERROR_INTERNAL;
    }
    if (!node->SetDefaultWidthAndHeight(ret.width, ret.height)) {
        RS_LOGE("RSSurfaceNodeTransactionCallback::SetDefaultWidthAndHeight failed");
    }
    return GSERROR_OK;
}

GSError RSSurfaceNodeTransactionCallback::OnSurfaceDump(OnSurfaceDumpRet& ret)
{
    auto node = surfaceNode_.lock();
    if (!node) {
        RS_LOGE("RSSurfaceNodeTransactionCallback node is nullptr");
        return GSERROR_INTERNAL;
    }
    if (!node->OnSurfaceDump(ret.dumpString)) {
        RS_LOGE("RSSurfaceNodeTransactionCallback::OnSurfaceDump failed");
    }
    return GSERROR_OK;
}
} // namespace Rosen
} // namespace OHOS