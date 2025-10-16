/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "rs_render_process_manager.h"

#include "rs_render_composer_manager.h"
#include "rs_render_service.h"
#include "pipeline/main_thread/rs_main_thread.h"
#include "rs_render_pipeline.h"
#include "transaction/rs_service_to_render_connection.h"

#undef LOG_TAG
#define LOG_TAG "RSRenderProcessManager"

namespace OHOS {
namespace Rosen {
sptr<RSRenderProcessManager> RSRenderProcessManager::Create(RSRenderService& renderService)
{
    sptr<RSRenderProcessManager> renderProcessManager;
    if (renderService.renderModeConfig_->GetIsMultiProcessModeEnabled()) {
        RS_LOGI("dmulti_process multi process manager init");
        renderProcessManager = new RSMultiRenderProcessManager(renderService);
    } else {
        RS_LOGI("dmulti_process single process manager init");
        renderProcessManager = new RSSingleRenderProcessManager(renderService);
    }
    return renderProcessManager;
}

sptr<IRemoteObject> RSRenderProcessManager::OnScreenConnected(ScreenId id, const ScreenEventData& data, const sptr<RSScreenProperty>& property)
{
    RS_LOGI("dmulti_process %{public}s: OnScreenConnected start", __func__);
    renderService_.rsRenderComposerManager_->OnScreenConnected(data.output, property);
    RS_LOGI("dmulti_process %{public}s: OnScreenConnected rsScreenProperty.id[%{public}" PRIu64 "] .width[%{public}d] .height[%{public}d]",
        __func__, property->GetScreenId(), property->GetWidth(), property->GetHeight());
    renderService_.GetHgmContext()->AddScreenToHgm(id);
    return nullptr;
}

void RSRenderProcessManager::OnScreenDisconnected(ScreenId id)
{
    RS_LOGI("dmulti_process %{public}s: OnScreenDisconnected start", __func__);
    renderService_.rsRenderComposerManager_->OnScreenDisconnected(id);
    renderService_.RemoveScreenFromHgm(id);
}

void RSRenderProcessManager::OnScreenPropertyChanged(ScreenId id, const sptr<RSScreenProperty>& property,
    std::optional<ScreenId> associatedScreenId)
{
    RS_LOGI("dmulti_process %{public}s: OnScreenPropertyChanged start", __func__);
}

void RSRenderProcessManager::OnScreenRefresh(ScreenId id)
{
    RS_LOGI("dmulti_process %{public}s: OnScreenRefresh start", __func__);
}

void RSRenderProcessManager::HandleHwcPackageEvent(uint32_t listSize, const std::vector<std::string>& packageList)
{
    auto serviceToRenderConns = GetServiceToRenderConns();
    for (const auto& conn : serviceToRenderConns) {
        conn->HandleHwcPackageEvent(listSize, packageList);
    }
}

void RSRenderProcessManager::HgmForceUpdateTask(bool flag, const std::string& fromWhom)
{
    auto serviceToRenderConns = GetServiceToRenderConns();
    for (const auto& conn : serviceToRenderConns) {
        RS_LOGI("dmulti_process %{public}s: HgmForceUpdateTask start", __func__);
        conn->HgmForceUpdateTask(flag, fromWhom);
    }
}

void RSRenderProcessManager::OnHwcEvent(uint32_t deviceId, uint32_t eventId, const std::vector<int32_t>& eventData)
{
    auto serviceToRenderConns = GetServiceToRenderConns();
    for (const auto& conn : serviceToRenderConns) {
        RS_LOGI("dmulti_process %{public}s: OnHwcEvent start", __func__);
        conn->HandleHwcEvent(deviceId, eventId, eventData);
    }
}

void RSRenderProcessManager::OnActiveScreenIdChanged(ScreenId activeScreenId)
{
    RS_LOGI("dmulti_process %{public}s", __func__);
    HgmCore::Instance().SetActiveScreenId(activeScreenId);
}

} // namespace Rosen
} // namespace OHOS
