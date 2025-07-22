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

#ifndef IRS_RENDER_LAYER_PROCESSOR_MANAGER_H
#define IRS_RENDER_LAYER_PROCESSOR_MANAGER_H

#include <memory>
#include "hdi_output.h"

namespace OHOS::Rosen {
enum ProcessSubThreadTaskType {
    ADD_COMPOSE_LAYER,
    UPDATE_COMPOSE_LAYER,
    DELETE_COMPOSE_LAYER,
    DO_COMPOSER_FRAME,
};
class IRSRenderLayerProcessorManager {
public:
    IRSRenderLayerProcessorManager() = default;
    virtual ~IRSRenderLayerProcessorManager() = default;
    virtual void Start() = 0;
    virtual void CreateRenderLayerProcessor(OutputPtr& output) = 0;
    virtual void DestroyRenderLayerProcessor(OutputPtr& output) = 0;
    virtual void PostTask(const std::function<void()>& task) = 0;
    virtual void PostSyncTask(const std::function<void()>& task) = 0;
    virtual void PostDelayTask(const std::function<void()>& task, int64_t delayTime) = 0;
    template<typename T>
    virtual void DistributeTaskToSubThread(ProcessSubThreadTaskType taskType, T data) = 0;
}
} // namespace OHOS
#endif // IRS_RENDER_LAYER_PROCESSOR_MANAGER_H
