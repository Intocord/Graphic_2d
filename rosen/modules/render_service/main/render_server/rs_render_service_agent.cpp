/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#include "rs_render_service_agent.h"
#include "rs_trace.h"
#include "hgm_core.h"

#include <vector>

#include "pipeline/render_thread/rs_uni_render_thread.h"
#include "rs_layer_context.h"
#include "platform/common/rs_log.h"
#include "platform/common/rs_system_properties.h"

#undef LOG_TAG
#define LOG_TAG "RSRenderServiceAgent"

namespace OHOS {
namespace Rosen {
RSRenderServiceAgent::RSRenderServiceAgent(RSRenderService& renderService) :
    renderService_(renderService) {}

sptr<IRemoteObject> RSRenderServiceAgent::GetConnectToRenderToken(ScreenId screenId)
{
    auto renderProcessManager = renderService_.renderProcessManager_;
    if (auto remoteObj = renderProcessManager->GetConnectToRenderConnection(screenId)) {
        return remoteObj->AsObject();
    }
    RS_LOGE("RSRenderServiceAgent::GetConnectToRenderToken nullptr");
    return nullptr;
}

void RSRenderServiceAgent::HandleTouchEvent(int32_t touchStatus, int32_t touchCnt)
{
    RS_LOGI("dmulti_process yxp RSRenderServiceAgent::HandleTouchEvent");
    renderService_.HandleTouchEvent(touchStatus, touchCnt);
}

void RSRenderServiceAgent::ProcessHgmFrameRate(uint64_t timestamp, uint64_t vsyncId,
    std::unordered_set<ScreenId> screenIds,
    const sptr<HgmProcessToServiceInfo>& processToServiceInfo, sptr<HgmServiceToProcessInfo> serviceToProcessInfo)
{
    RS_LOGI("dmulti_process yxp RSRenderServiceAgent::ProcessHgmFrameRate");
    if (!renderService_.renderModeConfig_->GetIsMultiProcessModeEnabled()) {
        renderService_.ProcessHgmFrameRate(timestamp, vsyncId, processToServiceInfo, serviceToProcessInfo);
        return;
    }
    auto activeScreenId = HgmCore::Instance().GetActiveScreenId();
    RS_LOGI("fangqiyuan activeScreenId[%{public}" PRIu64 "]", activeScreenId);
    for (auto screenId : screenIds) {
        RS_LOGI("fangqiyuan screenId[%{public}" PRIu64 "]", screenId);
    }
    if (screenIds.find(activeScreenId) == screenIds.end()) {
        return;
    }
    PostSyncTaskImmediate([this, timestamp, vsyncId, processToServiceInfo, serviceToProcessInfo] {
        renderService_.ProcessHgmFrameRate(timestamp, vsyncId, processToServiceInfo, serviceToProcessInfo);
    });
}

void RSRenderServiceAgent::PostTaskImmediate(const std::function<void()>& task)
{
    auto handler = renderService_.handler_;
    if (handler) {
        handler->PostTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}

void RSRenderServiceAgent::PostTaskImmediateInPlace(const std::function<void()>& task)
{
    auto handler = renderService_.handler_;
    if (!handler) {
        return;
    }
    if (handler->GetEventRunner()->IsCurrentRunnerThread()) {
        task();
        return;
    }
    handler->PostTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
}

void RSRenderServiceAgent::PostSyncTaskImmediate(const std::function<void()>& task)
{
    auto handler = renderService_.handler_;
    if (handler) {
        handler->PostSyncTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
    }
}
} // namespace Rosen
} // namespace OHOS