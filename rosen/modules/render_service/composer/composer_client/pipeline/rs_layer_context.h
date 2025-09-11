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

#ifndef COMPOSER_CLIENT_PIPELINE_RS_LAYER_CONTEXT_H
#define COMPOSER_CLIENT_PIPELINE_RS_LAYER_CONTEXT_H

#include <functional>
#include <memory>
#include <mutex>

#include "rs_layer.h"
#include "rs_layer_transaction_handler.h"
#include "irs_composer_connection.h"

namespace OHOS {
namespace Rosen {

class RSLayerContext : public std::enable_shared_from_this<RSLayerContext> {
public:
    RSLayerContext();
    RSLayerContext(const RSLayerContext&) = delete;
    RSLayerContext(const RSLayerContext&&) = delete;
    RSLayerContext& operator=(const RSLayerContext&) = delete;
    RSLayerContext& operator=(const RSLayerContext&&) = delete;
    virtual ~RSLayerContext() = default;

    std::shared_ptr<RSLayerTransactionHandler> GetRSLayerTransaction() const;
    void SetRSRenderComposerClientConnection(const sptr<IRSComposerConnection>& conn);

    void AddRSLayer(const std::shared_ptr<RSLayer>& rsLayer);
    void RemoveRSLayer(const std::shared_ptr<RSLayer>& rsLayer);
    void ClearAllRSLayer();
    void UpdateRSLayerCmdProperty(RSLayerId rsLayerId);
    std::shared_ptr<RSLayer> GetRSLayer(RSLayerId rsLayerId) const;

    void CommitRSLayer(ScreenInfo& screenInfo);
    void ReleaseLayerBuffers(uint64_t screenId,
        std::vector<std::pair<uint64_t, sptr<SyncFence>>>& releaseBufferFenceVec);

private:
    mutable std::recursive_mutex rsLayerTransMutex_;
    std::shared_ptr<RSLayerTransactionHandler> rsLayerTransactionHandler_;
    mutable std::mutex rsLayerMutex_;
    std::unordered_map<RSLayerId, std::shared_ptr<RSLayer>> rsLayers_;

};
}
}
#endif // COMPOSER_CLIENT_PIPELINE_RS_LAYER_CONTEXT_H