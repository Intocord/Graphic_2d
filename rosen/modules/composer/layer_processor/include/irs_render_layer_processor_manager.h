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

#include "rs_render_layer_processor.h"

namespace OHOS::Rosen {
class IRSRenderLayerProcessorManager {
public:
    IRSRenderLayerProcessorManager() = default;
    virtual ~IRSRenderLayerProcessorManager() = default;
    virtual void Start() = 0;
    virtual void CreateRenderLayerProcessor(std::shared_ptr<HdiOutput>& output) = 0;
    virtual void DestroyRenderLayerProcessor(std::shared_ptr<HdiOutput>& output) = 0;
    virtual std::shared_ptr<RSRenderLayerProcessor> GetRenderLayerProcessor(ScreenId screenId) = 0;
    virtual void PostTask(const std::function<void()>& task) = 0;
    virtual void PostSyncTask(const std::function<void()>& task) = 0;
    virtual void PostDelayTask(const std::function<void()>& task, int64_t delayTime) = 0;
    virtual void PostLayerProcessorTask(const std::function<void()>& task,
        std::shared_ptr<RSRenderLayerProcessor> layerProcess, bool isSyncTask) = 0;
    virtual void PostLayerProcessorDelayTask(const std::function<void()>& task,
        std::shared_ptr<RSRenderLayerProcessor> layerProcess, int64_t delayTime) = 0;
}
} // namespace OHOS
#endif // IRS_RENDER_LAYER_PROCESSOR_MANAGER_H
