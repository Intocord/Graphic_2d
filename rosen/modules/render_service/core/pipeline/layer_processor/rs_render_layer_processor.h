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

#ifndef RS_RENDER_LAYER_PROCESSOR_H
#define RS_RENDER_LAYER_PROCESSOR_H

#include <mutex>
#include "event_handler.h"
#include "event_handler.h"
#include "rs_screen_manager.h"
#include "rs_layer_compositor.h"

namespace OHOS::Rosen {
enum ProcessLayerType {
    ADD_COMPOSE_LAYER,
    UPDATE_COMPOSE_LAYER,
    DELETE_COMPOSE_LAYER,
};
class RSRenderLayerProcessor {
public:
    RSRenderLayerProcessor() = default;
    ~RSRenderLayerProcessor() = default;
    void Start(std::shared_ptr<RSlayerCompositorContext> context);
    void PostTask(const std::function<void()>& task);
    void PostSyncTask(const std::function<void()>& task);
    void PostDelayTask(const std::function<void()>& task, int64_t delayTime);
    void ProcessLayer(ProcessLayerType layerType, NodeId layerId);
    void DoComposeFrame();

private:
    void InitLayerCompositorContext(std::shared_ptr<RSlayerCompositorContext> context);

    std::shared_ptr<RSLayerCompositor> layerCompositor_;
    std::shared_ptr<AppExecFwk::EventRunner> runner_ = nullptr;
    std::shared_ptr<AppExecFwk::EventHandler> handler_ = nullptr;
    uint32_t threadId_;
    std::mutex mutex_;
}
} // namespace OHOS
#endif // RS_RENDER_LAYER_PROCESSOR_H