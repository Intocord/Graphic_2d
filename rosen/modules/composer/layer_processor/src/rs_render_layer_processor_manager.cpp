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
#include "rs_render_layer_processor_manager.h"
#include "platform/common/rs_log.h"
#include "rs_trace.h"

namespace OHOS {
namespace Rosen {
RSRenderLayerProcessorManager& RSRenderLayerProcessorManager::GetInstance()
{
    static RSRenderLayerProcessorManager instance;
    return instance;
}

void RSRenderLayerProcessorManager::Start()
{
    RS_LOGI("Start RSRenderLayerProcessorManager");
    runner_ = AppExecFwk::EventRunner::Create("RSRenderLayerProcessorMainThread");
    handler_ = std::make_shared<AppExecFwk::EventHandler>(runner_);
    PostSyncTask([this]() {
        // 向屏幕管理注册热插拔函数
        tid_ = gettid();
    });
}

void RSRenderLayerProcessorManager::CreateRenderLayerProcessor(std::shared_ptr<HdiOutput>& output)
{
    if (output == nullptr) {
        return;
    }
    RS_LOGI("CreateRenderLayerProcessor screenId: %{public}u", output->GetScreenId());
    std::function<void()> task = [this, output = output]() {
        auto layerProcessor = std::make_shared<RSRenderLayerProcessor>(output);
        layerProcessor->Start();
        {
            std::lock_guard<std::mutex> lock(mutex_);
            layerProcessorMap_.insert(std::pair(output->GetScreenId(), layerProcessor));
        }
    };
    PostTask(task);
}

void RSRenderLayerProcessorManager::DestroyRenderLayerProcessor(std::shared_ptr<HdiOutput>& output)
{
    if (output == nullptr) {
        return;
    }
    RS_LOGI("DestroyRenderLayerProcessor screenId: %{public}u", output->GetScreenId());
    std::function<void()> task = [this, output = output]() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            layerProcessorMap_.erase(output->GetScreenId());
        }
    };
    PostTask(task);
}

std::shared_ptr<RSRenderLayerProcessor> RSRenderLayerProcessorManager::GetRenderLayerProcessorLocked(ScreenId screenId)
{
    auto iter = layerProcessorMap_.find(screenId);
    if (iter == layerProcessorMap_.end()) {
        RS_LOGE("Not find screenId: %{public}u", screenId);
        return nullptr;
    }
    return iter->sencond;
}

void RSRenderLayerProcessorManager::PostTask(const std::function<void()>& task)
{
    if (handler_) {
        handler_->PostTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}

void RSRenderLayerProcessorManager::PostSyncTask(const std::function<void()>& task)
{
    if (handler_) {
        handler_->PostSyncTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}

void RSRenderLayerProcessorManager::PostDelayTask(const std::function<void()>& task, int64_t delayTime)
{
    if (handler_) {
        handler_->PostTask(task, delayTime, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}

void RSRenderLayerProcessorManager::PostLayerProcessorTask(const std::function<void()>& task, ScreenId screenId, bool isSyncTask)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto layerProcess = GetRenderLayerProcessorLocked(screenId);
    if (layerProcess == nullptr) {
        RS_LOGE("PostLayerProcessorTask failed screenId: %{public}u", screenId);
        return;
    }
    if (isSyncTask) {
        layerProcess->PostSyncTask(task);
    } else {
        layerProcess->PostTask(task);
    }
}

void RSRenderLayerProcessorManager::PostLayerProcessorDelayTask(const std::function<void()>& task, ScreenId screenId, int64_t delayTime)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto layerProcess = GetRenderLayerProcessorLocked(screenId);
    if (layerProcess == nullptr) {
        RS_LOGE("PostLayerProcessorTask failed screenId: %{public}u", screenId);
        return;
    }
    layerProcess->PostDelayTask(task, delayTime);
}
} // namespace Rosen
} // namespace OHOS