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
#include "rs_render_layer_processor_manager_proxy.h"
#include "rs_render_layer_processor_manager.h"
#include "platform/common/rs_log.h"
#include "rs_trace.h"

namespace OHOS {
namespace Rosen {
RSRenderLayerProcessorManagerProxy::RSRenderLayerProcessorManagerProxy()
{
    rsRenderLayerProcessorManager_ = RSRenderLayerProcessorManager::GetInstance();
}

void RSRenderLayerProcessorManagerProxy::Start()
{
    rsRenderLayerProcessorManager_.Start();
}

void RSRenderLayerProcessorManagerProxy::CreateRenderLayerProcessor(std::shared_ptr<HdiOutput>& output)
{
    rsRenderLayerProcessorManager_.CreateRenderLayerProcessor(output);
}

void RSRenderLayerProcessorManagerProxy::DestroyRenderLayerProcessor(std::shared_ptr<HdiOutput>& output)
{
    rsRenderLayerProcessorManager_.DestroyRenderLayerProcessor(output);
}

std::shared_ptr<RSRenderLayerProcessor> RSRenderLayerProcessorManagerProxy::GetRenderLayerProcessor(ScreenId screenId)
{
    return rsRenderLayerProcessorManager_.GetRenderLayerProcessor(screenId);
}

void RSRenderLayerProcessorManagerProxy::PostTask(const std::function<void()>& task)
{
    rsRenderLayerProcessorManager_.PostTask(task);
}

void RSRenderLayerProcessorManagerProxy::PostSyncTask(const std::function<void()>& task)
{
    rsRenderLayerProcessorManager_.PostSyncTask(task);
}

void RSRenderLayerProcessorManagerProxy::PostDelayTask(const std::function<void()>& task, int64_t delayTime)
{
    rsRenderLayerProcessorManager_.PostDelayTask(task, delayTime);
}

void RSRenderLayerProcessorManagerProxy::PostLayerProcessorTask(const std::function<void()>& task,
    std::shared_ptr<RSRenderLayerProcessor> layerProcess, bool isSyncTask)
{
    rsRenderLayerProcessorManager_.PostLayerProcessorTask(task, layerProcess, isSyncTask);
}

void RSRenderLayerProcessorManagerProxy::PostLayerProcessorDelayTask(const std::function<void()>& task,
    std::shared_ptr<RSRenderLayerProcessor> layerProcess, int64_t delayTime)
{
    rsRenderLayerProcessorManager_.PostLayerProcessorDelayTask(task, layerProcess, isSyncTask);
}
} // namespace Rosen
} // namespace OHOS