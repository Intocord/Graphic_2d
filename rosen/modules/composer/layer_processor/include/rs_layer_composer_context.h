/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * 
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef RS_LAYER_COMPOSER_CONTEXT_H
#define RS_LAYER_COMPOSER_CONTEXT_H

#include "hdi_backend.h"
#include "hdi_layer.h"
#include "hdi_layer_info.h"
#include "rs_render_layer.h"

namespace OHOS::Rosen {
class RSLayerComposerContext {
public:
    RSLayerComposerContext(std::shared_ptr<HdiOutput>& output);
    ~RSLayerComposerContext() = default;
    
    // 维护layer
    void AddRenderLayer(NodeId layerId);
    void UpdateRenderLayer(NodeId layerId);
    void DeleteRenderLayer(NodeId layerId);

    std::unordered_map<NodeId layerId, std::shared_ptr<RSRenderLayer>>& GetLayersMap();
    std::vector<LayerInfoPtr>& GetLayersVec();
    HdiBackend* GetHdiBackend();
    std::shared_ptr<HdiOutput> GetOutput();
    int32_t GetThreadId();
    ScreenId GetScreenId();

private:
    std::unordered_map<NodeId layerId, std::shared_ptr<RSRenderLayer>> layersMap_;
    std::vector<LayerInfoPtr> layersVec_;
    HdiBackend* hdiBackend_ = nullptr;
    std::shared_ptr<HdiOutput> hdiOutput_;
    ScreenId screenId_;
    int32_t threadTid_ = -1;
}
} // namespace OHOS
#endif // RS_LAYER_COMPOSER_CONTEXT_H