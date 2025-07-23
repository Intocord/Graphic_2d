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

#ifndef RS_RENDER_LAYER_COMPOSER_AGENT_H
#define RS_RENDER_LAYER_COMPOSER_AGENT_H

#include "rs_render_layer_composer.h"

namespace OHOS::Rosen {
class RSRenderLayerComposerAgent {
public:
    RSRenderLayerComposerAgent(std::shared_ptr<RSRenderLayerComposer> rsRenderLayerComposer);
    ~RSRenderLayerComposerAgent() = default;
    
    void HandleComposerLayer(NodeId layerId, ComposerLayerTaskType taskType);
    void ComposerFrame();

prvate:
    std::shared_ptr<RSRenderLayerComposer> rsRenderLayerComposer_;
}
} // namespace OHOS
#endif // RS_RENDER_LAYER_COMPOSER_AGENT_H