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
#include "rs_layer_conpositor_context.h"

namespace OHOS {
namespace Rosen {
RSLayerCompositorContext::RSLayerCompositorContext(OutputPtr output) : hdiOutput_(output)
{
    screenId_ = output->GetScreenId();
    hdiBackend_ = HdiBackend::GetInstance();
    uniRenderEngine_ = std::make_shared<RSUniRenderEngine>();
    hgmHardwareUtils_ = std::make_shared<HgmHardwareUtils>();
    threadTid_ = gettid();
}

void RSLayerCompositorContext::AddRenderLayer(NodeId layerId)
{

}

void RSLayerCompositorContext::UpdateRenderLayer(NodeId layerId)
{

}

void RSLayerCompositorContext::DeleteRenderLayer(NodeId layerId)
{
    
}

std::unordered_map<NodeId layerId, std::shared_ptr<RSRenderLayer>>& RSLayerCompositorContext::GetLayersMap()
{
    return layersMap_;
}

std::vector<LayerInfoPtr> RSLayerCompositorContext::GetLayersVec()
{

}

HdiBackend* RSLayerCompositorContext::GetHdiBackend()
{
    return hdiBackend_;
}

OutputPtr RSLayerCompositorContext::GetOutput()
{
    return hdiOutput_;
}

std::shared_ptr<HgmHardwareUtils> RSLayerCompositorContext::GetHgmHardwareUtils()
{
    return hgmHardwareUtils_;
}

int32_t RSLayerCompositorContext::GetThreadId()
{
    return threadTid_;
}

std::shared_ptr<RSBaseRenderEngine> RSLayerCompositorContext::GetUniRenderEngine()
{
    return uniRenderEngine_;
}

ScreenId RSLayerCompositorContext::GetScreenId()
{
    return screenId_;
}
} // namespace Rosen
} // namespace OHOSl