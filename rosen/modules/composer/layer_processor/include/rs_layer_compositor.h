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
#ifndef RS_LAYER_COMPOSITOR_H
#define RS_LAYER_COMPOSITOR_H

#include "rs_layer_compisitor_context.h"

namespace OHOS::Rosen {
using UniFallbackCallback = std::function<void(const sptr<Surface>& surface, const std::vector<LayerInfoPtr>& layers,
    uint32_t screenId)>;
class RSLayerCompositor {
public:
    RSLayerCompositor(OutputPtr output);
    ~RSLayerCompositor() = default;

    // 维护layer
    void AddRenderLayer(NodeId layerId);
    void UpdateRenderLayer(NodeId layerId);
    void DeleteRenderLayer(NodeId layerId);

    // 合成
    void PrepareComposeFrame();
    void ProcessComposeFrame();
    void CompleteComposeFrame();

    std::shared_ptr<RSLayerCompositorContext> GetLayerCompositorContext();
    void UpdateDelayTime(int64_t& delayTime);
    void DimensionalInfoCollect();
private:
    void init(OutputPtr output);
    void Redraw(const sptr<Surface>& surface, const std::vector<LayerInfoPtr>& layers, uint32_t screenId);
    void OnPrepareComplete(sptr<Surface>& surface, const PrepareCompleteParam& param, void* data);
    std::shared_ptr<RSLayerCompositorContext> layerCompositorContext_;
    UniFallbackCallback redrawCb_;
}
} // namespace OHOS
#endif // RS_LAYER_COMPOSITOR_H