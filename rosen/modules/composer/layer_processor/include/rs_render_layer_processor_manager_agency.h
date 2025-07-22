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

#ifndef RS_RENDER_LAYER_PROCESSOR_MANAGER_AGENCY_H
#define RS_RENDER_LAYER_PROCESSOR_MANAGER_AGENCY_H

#include "irs_render_layer_processor_manager.h"
#include "rs_render_layer_processor.h"

namespace OHOS::Rosen {
class RSRenderLayerProcessorManagerAgency : public IRSRenderLayerProcessorManager {
public:
    RSRenderLayerProcessorManagerAgency();
    ~RSRenderLayerProcessorManagerAgency() = default;
    void Start() override;
    void CreateRenderLayerProcessor(OutputPtr& output) override;
    void DestroyRenderLayerProcessor(OutputPtr& output) override;
    void PostTask(const std::function<void()>& task) override;
    void PostSyncTask(const std::function<void()>& task) override;
    void PostDelayTask(const std::function<void()>& task, int64_t delayTime) override;
    template<typename T>
    void DistributeTaskToSubThread(ProcessSubThreadTaskType taskType, T data) override
    {
        rsRenderLayerProcessorManager_->DistributeTaskToSubThread(taskType, data);
    }
prvate:
    RSRenderLayerProcessorManager& rsRenderLayerProcessorManager_;
}
} // namespace OHOS
#endif // RS_RENDER_LAYER_PROCESSOR_MANAGER_AGENCY_H