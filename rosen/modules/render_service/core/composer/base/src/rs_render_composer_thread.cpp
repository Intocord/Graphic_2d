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
#include "rs_render_layer_processor.h"
#include "platform/common/rs_log.h"
#include "rs_trace.h"

namespace OHOS {
namespace Rosen {
RSRendeComposerThread::RSRendeComposerThread(std::shared_ptr<HdiOutput>& output)
{
    RS_LOGI("Start RSRendeComposerThread, screenId : %{public}u", output->GetScreenId());
    std::string threadName = "RSRendeComposerThread_" + std::to_string(output->GetScreenId());
    runner_ = AppExecFwk::EventRunner::Create(threadName);
    handler_ = std::make_shared<AppExecFwk::EventHandler>(runner_);

    ScheduleTask([this, output = output]() {
        rsRenderComposer_ = std::make_shared<RSLayerCompositor>(output);
    }).wait();;
}

void RSRendeComposerThread::PostTask(const std::function<void()>& task)
{
    if (handler_) {
        handler_->PostTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}

void RSRendeComposerThread::PostSyncTask(const std::function<void()>& task)
{
    if (handler_) {
        handler_->PostSyncTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}

void RSRendeComposerThread::PostDelayTask(const std::function<void()>& task, int64_t delayTime)
{
    if (handler_) {
        handler_->PostTask(task, delayTime, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}

void RSRendeComposerThread::AddComposerLayer()
{

}

void RSRendeComposerThread::UpdateComposerLayer()
{

}
    
void RSRendeComposerThread::DeleteComposerLayer()
{

}

void RSRendeComposerThread::ComposerFrame()
{
    RefreshRateParam param;
    uint32_t currentRate = 0;
    bool hasGameScene = false;
    ScreenId curScreenId = 0;
    int64_t delayTime = 0;
    rsRenderComposer_->PrepareComposeFrame(param, currentRate, hasGameScene, curScreenId, delayTime);

    std::function<void()> task = [this, param = param, currentRate = currentRate,
        hasGameScene = hasGameScene, curScreenId = curScreenId]() {
        rsRenderComposer_->ProcessComposeFrame(param, currentRate, hasGameScene, curScreenId);
    };
    PostDelayTask(task, delayTime);
}
} // namespace Rosen
} // namespace OHOSl