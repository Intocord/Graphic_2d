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
#include "rs_render_composer_manager.h"
#include "platform/common/rs_log.h"
#include "rs_trace.h"

namespace OHOS {
namespace Rosen {
RSRenderComposerManager::RSRenderComposerManager(std::shared_ptr<AppExecFwk::EventHandler>& handler) :
    handler_(handler)
{
    RS_LOGI("Create RSRenderComposerManager");
}

void RSRenderComposerManager::OnScreenConnect(const OutputPtr& output)
{
    if (output == nullptr) {
        return;
    }
    RS_LOGI("OnScreenConnect screenId: %{public}u", output->GetScreenId());
    std::function<void()> task = [this, output = output]() {
        auto renderComposer = std::make_shared<RSRenderComposer>(output);
        rsRenderComposerMap_.insert(std::pair(output->GetScreenId(), renderComposer));
    };
    PostTask(task);
}

void RSRenderComposerManager::OnScreenDisconnect(const OutputPtr& output)
{
    if (output == nullptr) {
        return;
    }
    RS_LOGI("OnScreenDisconnect screenId: %{public}u", output->GetScreenId());
    std::function<void()> task = [this, output = output]() {
        rsRenderComposerMap_.erase(output->GetScreenId());
    };
    PostTask(task);
}

void RSRenderComposerManager::OnScreenChange(const OutputPtr& output)
{
    (void)output;
}

std::shared_ptr<RSRenderComposer> RSRenderComposerManager::GetRSRenderComposer(ScreenId screenId)
{
    std::shared_ptr<RSRenderComposer> rsRenderComposer = nullptr;
    std::function<void()> task = [this, screenId = screenId, &rsRenderComposer]() {
        auto iter = rsRenderComposerMap_.find(screenId);
        if (iter == rsRenderComposerMap_.end()) {
            RS_LOGE("Not find screenId: %{public}" PRIu64, screenId);
            rsRenderComposer = nullptr;
            return;
        }
        rsRenderComposer = iter->second;
    };
    PostSyncTask(task);
    return rsRenderComposer;
}

void RSRenderComposerManager::PostTask(const std::function<void()>& task)
{
    if (handler_) {
        handler_->PostTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}

void RSRenderComposerManager::PostSyncTask(const std::function<void()>& task)
{
    if (handler_) {
        handler_->PostSyncTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}

void RSRenderComposerManager::PostDelayTask(const std::function<void()>& task, int64_t delayTime)
{
    if (handler_) {
        handler_->PostTask(task, delayTime, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}
} // namespace Rosen
} // namespace OHOS