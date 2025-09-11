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

#ifndef COMPOSER_CLIENT_PIPELINE_RS_RENDER_COMPOSER_CLIENT_H
#define COMPOSER_CLIENT_PIPELINE_RS_RENDER_COMPOSER_CLIENT_H

#include <memory>
#include <mutex>
#include <vector>
#include <map>
#include <functional>

#include "rs_layer_context.h"
#include "irs_composer_connection.h"

namespace OHOS {
namespace Rosen {
class RSRenderComposerClient {
public:
    RSRenderComposerClient(bool isMultiProcess, const sptr<IRSComposerConnection>& conn);
    ~RSRenderComposerClient() = default;

    static std::shared_ptr<RSRenderComposerClient> Create(bool isMultiProcess,
        const sptr<IRSComposerConnection>& conn);
    
    void AddRSLayer(const std::shared_ptr<RSLayer>& rsLayer);
    void RemoveRSLayer(const std::shared_ptr<RSLayer>& rsLayer);
    void ClearAllRSLayer();
    void UpdateLayerProperty(RSLayerId rsLayerId);
    std::shared_ptr<RSLayer> GetRSLayer(RSLayerId rsLayerId) const;

    void CommitRSLayer(ScreenInfo& screenInfo);
    void ReleaseLayerBuffers(uint64_t screenId,
        std::vector<std::pair<uint64_t, sptr<SyncFence>>> releaseBufferFenceVec);

    std::shared_ptr<RSLayerContext> GetRSLayerContext() const;

    inline bool IsMultiProcess() const
    {
        return isMultiProcess_;
    }
private:
    std::mutex clientMutex_;
    std::shared_ptr<RSLayerContext> rsLayerContext_;
    bool isMultiProcess_;
};
} // namespace Rosen
} // namespace OHOS
#endif // COMPOSER_CLIENT_PIPELINE_RS_RENDER_COMPOSER_CLIENT_H