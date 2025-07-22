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
#include "rs_render_layer_processor_manager_agency.h"
#include "rs_render_layer_processor_manager.h"
#include "platform/common/rs_log.h"
#include "rs_trace.h"

namespace OHOS {
namespace Rosen {
RSRenderLayerProcessorManagerAgency::RSRenderLayerProcessorManagerAgency()
{
    rsRenderLayerProcessorManager_ = RSRenderLayerProcessorManager::GetInstance();
}

void RSRenderLayerProcessorManagerAgency::Start()
{
    rsRenderLayerProcessorManager_.Start();
}

void RSRenderLayerProcessorManagerAgency::CreateRenderLayerProcessor(OutputPtr& output)
{
    rsRenderLayerProcessorManager_.CreateRenderLayerProcessor(output);
}

void RSRenderLayerProcessorManagerAgency::DestroyRenderLayerProcessor(OutputPtr& output)
{
    rsRenderLayerProcessorManager_.DestroyRenderLayerProcessor(output);
}

void RSRenderLayerProcessorManagerAgency::PostTask(const std::function<void()>& task)
{
    rsRenderLayerProcessorManager_.PostTask(task);
}

void RSRenderLayerProcessorManagerAgency::PostSyncTask(const std::function<void()>& task)
{
    rsRenderLayerProcessorManager_.PostSyncTask(task);
}

void RSRenderLayerProcessorManagerAgency::PostDelayTask(const std::function<void()>& task, int64_t delayTime)
{
    rsRenderLayerProcessorManager_.PostDelayTask(task, delayTime);
}
} // namespace Rosen
} // namespace OHOS