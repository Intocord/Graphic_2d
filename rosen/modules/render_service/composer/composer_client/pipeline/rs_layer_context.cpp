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

#include "rs_layer_context.h"
#include <mutex>

namespace OHOS {
namespace Rosen {
RSLayerContext::RSLayerContext()
    : rsLayerTransactionHandler_(std::make_shared<RSLayerTransactionHandler>())
{}

std::shared_ptr<RSLayerTransactionHandler> RSLayerContext::GetRSLayerTransaction() const
{
    std::unique_lock<std::recursive_mutex> lock(rsLayerTransMutex_);
    return rsLayerTransactionHandler_;
}
}

void RSLayerContext::SetRSRenderComposerClientConnection(const sptr<IRSComposerConnection>& conn)
{
    RS_LOGI("RSLayerContext::SetRSRenderComposerClientConnection");
    if (rsLayerTransactionHandler_ == nullptr) {
        return;
    }
    std::unique_lock<std::recursive_mutex> lock(rsLayerTransMutex_);
    rsLayerTransactionHandler_->SetRsComposerConnectionProxy(conn);
}

void RSLayerContext::AddRSLayer(const std::shared_ptr<RSLayer>& rsLayer)
{
    std::unique_lock<std::recursive_mutex> lock(rsLayerTransMutex_);
    if (rsLayer == nullptr) {
        return;
    }
    if (rsLayers_.count(rsLayer->GetRsLayerId()) > 0) {
        return;
    }
    RS_LOGI("RSLayerContext::AddRSLayer rsLayerId: %{public}llu", rsLayer->GetRsLayerId());
    rsLayers_.emplace(rsLayer->GetRsLayerId(), rsLayer);
}

void RSLayerContext::RemoveRSLayer(const std::shared_ptr<RSLayer>& rsLayer)
{
    std::unique_lock<std::recursive_mutex> lock(rsLayerTransMutex_);
    if (rsLayer == nullptr || rsLayers_.count(rsLayer->GetRsLayerId()) == 0) {
        return;
    }
    RS_LOGI("RSLayerContext::RemoveRSLayer rsLayerId: %{public}llu", rsLayer->GetRsLayerId());
    rsLayers_.erase(rsLayer->GetRsLayerId());
}


void RSLayerContext::ClearAllRSLayer()
{
    std::unique_lock<std::recursive_mutex> lock(rsLayerTransMutex_);
    rsLayers_.clear();
}


void RSLayerContext::UpdateRSLayerCmdProperty(RSLayerId rsLayerId)
{
}


std::shared_ptr<RSLayer> RSLayerContext::GetRSLayer(RSLayerId rsLayerId) const
{
    std::unique_lock<std::recursive_mutex> lock(rsLayerTransMutex_);
    auto it = rsLayers_.find(rsLayerId);
    if (it != rsLayers_.end()) {
        return it->second;
    }
    return nullptr;
}

void RSLayerContext::CommitRSLayer(ScreenInfo& screenInfo)
{
    if (rsLayerTransactionHandler_ == nullptr) {
        RS_LOGE("RSLayerContext::CommitRSLayer rsLayerTransactionHandler_ is nullptr");
        return;
    }
    rsLayerTransactionHandler_->CommitRsLayerTransaction(screenInfo);
}

void RSLayerContext::ReleaseLayerBuffers(uint64_t screenId,
    std::vector<std::pair<uint64_t, sptr<SyncFence>>> releaseBufferFenceVec)
{
    auto releaseBuffer = [](sptr<SurfaceBuffer> buffer, sptr<SyncFence> releaseFence,
        sptr<IConsumerSurface> cSurface) -> void {
        if (cSurface == nullptr) {
            RS_LOGD("RSLayerContext::ReleaseLayerBuffers cSurface is nullptr");
            return;
        }
        if (buffer == nullptr) {
            RS_LOGD("RSLayerContext::ReleaseLayerBuffers buffer is nullptr");
            return;
        }
        auto ret = cSurface->ReleaseBuffer(buffer, releaseFence);
        if (ret != OHOS::SURFACE_ERROR_OK) {
            RS_LOGD("RSLayerContext::ReleaseLayerBuffers ReleaseBuffer failed ret:%{public}d", ret);
    };
    RS_LOGI("RSLayerContext::ReleaseLayerBuffers screenId: %{public}llu", screenId);
    for (const auto& [id, layer] : rsLayers_) {
        if (layer == nullptr || layer->GetLayerInfo() == nullptr || layer->GetLayerInfo()->GetSurface() == nullptr) {
            RS_LOGD("RSLayerContext::ReleaseLayerBuffers layer or layerInfo or layer's cSurface is nullptr");
            continue;
        }
        auto preBuffer = layer->GetLayerInfo()->GetPreBuffer();
        auto consumer = layer->GetLayerInfo()->GetSurface();
        releaseBuffer(preBuffer, releaseBufferFenceVec[id].second, consumer);
    }
}
}