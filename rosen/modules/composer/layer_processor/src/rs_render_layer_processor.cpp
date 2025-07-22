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
RSRenderLayerProcessor::RSRenderLayerProcessor(OutputPtr output) : output_(output) {}

void RSRenderLayerProcessor::Start()
{
    RS_LOGI("Start RSRenderLayerProcessor, screenId : %{public}u", output_->GetScreenId());
    std::string threadName = "RSRenderLayerProcessor_" + std::to_string(output_->GetScreenId());
    runner_ = AppExecFwk::EventRunner::Create(threadName);
    handler_ = std::make_shared<AppExecFwk::EventHandler>(runner_);

    ScheduleTask([this]() {
        layerCompositor_ = std::make_shared<RSLayerCompositor>(output_);
    }).wait();;
}

void RSRenderLayerProcessor::PostTask(const std::function<void()>& task)
{
    if (handler_) {
        handler_->PostTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}

void RSRenderLayerProcessor::PostSyncTask(const std::function<void()>& task)
{
    if (handler_) {
        handler_->PostSyncTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}

void RSRenderLayerProcessor::PostDelayTask(const std::function<void()>& task, int64_t delayTime)
{
    if (handler_) {
        handler_->PostTask(task, delayTime, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}

void RSRenderLayerProcessor::ProcessLayerPostTask(ProcessLayerType layerType, NodeId layerId)
{
    std::function<void()> task = [this, layerType = layerType, layerId = layerId]() {
        switch (layerType) {
            case ADD_COMPOSE_LAYER:
                layerCompositor_->AddRenderLayer(layerId);
                break;
            case UPDATE_COMPOSE_LAYER:
                layerCompositor_->UpdateRenderLayer(layerId);
                break;
            case DELETE_COMPOSE_LAYER:
                layerCompositor_->DeleteRenderLayer(layerId);
                break;
            default:
                break;
        }
    };
    PostTask(task);
}

void RSRenderLayerProcessor::DoComposeFramePostTask()
{
    RefreshRateParam param;
    uint32_t currentRate;
    bool hasGameScene;
    ScreenId curScreenId;
    int64_t delayTime = 0;
    layerCompositor_->PrepareComposeFrame(param, currentRate, hasGameScene, curScreenId, delayTime);

    std::function<void()> task = [this, param = param, currentRate = currentRate,
        hasGameScene = hasGameScene, curScreenId = curScreenId]() {
        layerCompositor_->ProceseComposeFrame(param, currentRate, hasGameScene, curScreenId);
    };
    PostDelayTask(task, delayTime);
}
} // namespace Rosen
} // namespace OHOSl