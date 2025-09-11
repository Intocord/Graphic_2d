/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#include "rs_render_composer_client.h"

namespace OHOS {
namespace Rosen {

RSRenderComposerClient::RSRenderComposerClient(bool isMultiProcess, const sptr<IRSComposerConnection>& conn)
    : isMultiProcess_(isMultiProcess)
{
    rsLayerContext_ = std::make_shared<RSLayerContext>();
    rsLayerContext_->SetRSRenderComposerClientConnection(conn);
}

std::shared_ptr<RSRenderComposerClient> RSRenderComposerClient::Create(bool isMultiProcess,
    const sptr<IRSComposerConnection>& conn)
{
    return std::make_shared<RSRenderComposerClient>(isMultiProcess, conn);
}

void RSRenderComposerClient::AddRSLayer(const std::shared_ptr<RSLayer>& rsLayer)
{
    std::unique_lock<std::mutex> lock(clientMutex_);
    rsLayerContext_->AddRSLayer(rsLayer);
}

void RSRenderComposerClient::RemoveRSLayer(const std::shared_ptr<RSLayer>& rsLayer)
{
    std::unique_lock<std::mutex> lock(clientMutex_);
    rsLayerContext_->RemoveRSLayer(rsLayer);
}


void RSRenderComposerClient::ClearAllRSLayer()
{
    std::unique_lock<std::mutex> lock(clientMutex_);
    rsLayerContext_->ClearAllRSLayer();
}


void RSRenderComposerClient::UpdateLayerProperty(RSLayerId rsLayerId)
{
    std::unique_lock<std::mutex> lock(clientMutex_);
    rsLayerContext_->UpdateRSLayerCmdProperty(rsLayerId);
}


std::shared_ptr<RSLayer> RSRenderComposerClient::GetRSLayer(RSLayerId rsLayerId) const
{
    std::unique_lock<std::mutex> lock(clientMutex_);
    return rsLayerContext_->GetRSLayer(rsLayerId);
}


void RSRenderComposerClient::CommitRSLayer(ScreenInfo& screenInfo)
{
    std::unique_lock<std::mutex> lock(clientMutex_);
    rsLayerContext_->CommitRSLayer(screenInfo);
}


void RSRenderComposerClient::ReleaseLayerBuffers(uint64_t screenId,
    std::vector<std::pair<uint64_t, sptr<SyncFence>>> releaseBufferFenceVec)
{
    std::unique_lock<std::mutex> lock(clientMutex_);
    rsLayerContext_->ReleaseLayerBuffers(screenId, releaseBufferFenceVec);
}

std::shared_ptr<RSLayerContext> RSRenderComposerClient::GetRSLayerContext() const
{
    std::unique_lock<std::mutex> lock(clientMutex_);
    return rsLayerContext_;
}

} // namespace Rosen
} // namespace OHOS