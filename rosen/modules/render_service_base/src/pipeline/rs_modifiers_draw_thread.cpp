/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "pipeline/rs_modifiers_draw_thread.h"

#include "rs_trace.h"

#include "command/rs_canvas_node_command.h" //RSCanvasNodeUpdateRecording
#include "platform/common/rs_log.h"
#include "platform/ohos/rs_modifiers_draw.h"

namespace OHOS {
namespace Rosen {

RSModifiersDrawThread::RSModifiersDrawThread() {}

RSModifiersDrawThread::~RSModifiersDrawThread()
{
    if (!isStarted_) {
        return;
    }
    if (handler_) {
        handler_->RemoveAllEvents();
        handler_ = nullptr;
    }
    if (runner_) {
        runner_->Stop();
    }
}

RSModifiersDrawThread& RSModifiersDrawThread::Instance()
{
    static RSModifiersDrawThread instance;
    return instance;
}

void RSModifiersDrawThread::SetCacheDir(std::string path)
{
    shaderCacheDir_ = path;
    RS_LOGE("zzk RSModifierDrawThread SetCacheDir:%{public}s", shaderCacheDir_.c_str());
}

void RSModifiersDrawThread::Start()
{
    if (isStarted_) {
        return;
    }
    runner_ = AppExecFwk::EventRunner::Create("ModifiersDraw");
    handler_ = std::make_shared<AppExecFwk::EventHandler>(runner_);
    runner_->Run();
}

void RSModifiersDrawThread::PostTask(const std::function<void()>&& task)
{
    if (!isStarted_) {
        Start();
    }
    if (handler_) {
        handler_->PostTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}

void RSModifiersDrawThread::DrawAsync(
    std::shared_ptr<Drawing::DrawCmdList>& recording, DrawCallback drawCallback, uint64_t nodeId)
{
    if (!isStarted_) {
        Start();
        isStarted_ = true;
    }

#if 1
    auto future = RSModifiersDrawThread::Instance().ScheduleTask(
        [=, &recording]() { return RSModifersDraw::MakePixelMapDrawCmdList(recording, nodeId, shaderCacheDir_); });
    drawCallback(future.get());
//    drawCallback(std::move(future.get()));
#endif
}

std::shared_ptr<Drawing::DrawCmdList> RSModifiersDrawThread::DrawSync(
    std::shared_ptr<Drawing::DrawCmdList>& recording, uint64_t nodeId)
{
    if (!isStarted_) {
        Start();
        isStarted_ = true;
    }
    auto future = RSModifiersDrawThread::Instance().ScheduleTask(
        [=, &recording]() { return RSModifersDraw::MakePixelMapDrawCmdList(recording, nodeId, shaderCacheDir_); });

    return future.get();
}
} // namespace Rosen
} // namespace OHOS