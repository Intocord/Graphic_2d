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
#include "rs_render_layer_composer_manager.h"
#include "platform/common/rs_log.h"
#include "rs_trace.h"

namespace OHOS {
namespace Rosen {
RSRenderLayerComposerManager::RSRenderLayerComposerManager(std::shared_ptr<AppExecFwk::EventHandler>& handler) :
    handler_(handler)
{
    RS_LOGI("Create RSRenderLayerComposerManager");
}

void RSRenderLayerComposerManager::OnScreenConnect(std::shared_ptr<HdiOutput>& output)
{
    if (output == nullptr) {
        return;
    }
    RS_LOGI("OnScreenConnect screenId: %{public}u", output->GetScreenId());
    std::function<void()> task = [this, output = output]() {
        auto layerProcessor = std::make_shared<RSRenderLayerProcessor>(output);
        layerProcessor->Start();
        {
            std::lock_guard<std::mutex> lock(mutex_);
            layerComposerMap_.insert(std::pair(output->GetScreenId(), layerProcessor));
        }
    };
    PostTask(task);
}

void RSRenderLayerComposerManager::OnScreenDisconnect(std::shared_ptr<HdiOutput>& output)
{
    if (output == nullptr) {
        return;
    }
    RS_LOGI("OnScreenDisconnect screenId: %{public}u", output->GetScreenId());
    std::function<void()> task = [this, output = output]() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            layerComposerMap_.erase(output->GetScreenId());
        }
    };
    PostTask(task);
}

void RSRenderLayerComposerManager::OnScreenChange(std::shared_ptr<HdiOutput>& output)
{
    (void)output;
}

std::shared_ptr<RSRenderLayerComposer> RSRenderLayerComposerManager::GetRenderLayerComposer(ScreenId screenId)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto iter = layerComposerMap_.find(screenId);
    if (iter == layerComposerMap_.end()) {
        RS_LOGE("Not find screenId: %{public}u", screenId);
        return nullptr;
    }
    return iter->sencond;
}

void RSRenderLayerComposerManager::PostTask(const std::function<void()>& task)
{
    if (handler_) {
        handler_->PostTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}

void RSRenderLayerComposerManager::PostSyncTask(const std::function<void()>& task)
{
    if (handler_) {
        handler_->PostSyncTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}

void RSRenderLayerComposerManager::PostDelayTask(const std::function<void()>& task, int64_t delayTime)
{
    if (handler_) {
        handler_->PostTask(task, delayTime, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}
} // namespace Rosen
} // namespace OHOS