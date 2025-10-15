/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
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

#include "rs_render_to_composer_connection.h"
#include "platform/common/rs_log.h"
#include "rs_trace.h"

namespace OHOS {
namespace Rosen {
RSRenderToComposerConnection::RSRenderToComposerConnection(std::string name, uint64_t screenId,
    std::shared_ptr<RSRenderComposerAgent> rsRenderComposerAgent)
{
    screenId_ = screenId;
    rsRenderComposerAgent_ = rsRenderComposerAgent;
}

void RSRenderToComposerConnection::CommitLayers(std::unique_ptr<RSLayerTransactionData>& transactionData)
{
    RS_TRACE_NAME_FMT("RSRenderToComposerConnection::CommitLayers screenId:%lu", screenId_);
    if (transactionData == nullptr || rsRenderComposerAgent_ == nullptr) {
        RS_LOGE("RSRenderToComposerConnection::CommitLayers param nullptr");
        return;
    }
    rsRenderComposerAgent_->ComposerProcess(std::move(transactionData));
}

void RSRenderToComposerConnection::ClearFrameBuffers()
{
    RS_TRACE_NAME_FMT("RSRenderToComposerConnection::ClearFrameBuffers screenId:%lu", screenId_);
    if (rsRenderComposerAgent_ == nullptr) {
        RS_LOGE("RSRenderToComposerConnection::ClearFrameBuffers param illegal");
        return;
    }
    rsRenderComposerAgent_->ClearFrameBuffers();
}

void RSRenderToComposerConnection::CleanLayerBufferBySurfaceId(uint64_t surfaceId)
{
    RS_TRACE_NAME_FMT("RSRenderToComposerConnection::CleanLayerBufferBySurfaceId screenId:%lu", screenId_);
    if (surfaceId == 0 || rsRenderComposerAgent_ == nullptr) {
        RS_LOGE("RSRenderToComposerConnection::CleanLayerBufferBySurfaceId param illegal");
        return;
    }
    rsRenderComposerAgent_->CleanLayerBufferBySurfaceId(surfaceId);
}

void RSRenderToComposerConnection::OnScreenVBlankIdleCallback(ScreenId screenId, uint64_t timestamp)
{
    RS_TRACE_NAME_FMT("RSComposerConnection::OnScreenVBlankIdleCallback screenId:%lu", screenId);
    rsRenderComposerAgent_->OnScreenVBlankIdleCallback(screenId, timestamp);
}
} // namespace Rosen
} // namespace OHOS