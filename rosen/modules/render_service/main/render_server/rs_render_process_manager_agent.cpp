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

#include "rs_render_process_manager_agent.h"
#include "rs_render_multi_process_manager.h"

#undef LOG_TAG
#define LOG_TAG "RSRenderProcessManagerAgent"

namespace OHOS {
namespace Rosen {
RSRenderProcessManagerAgent::RSRenderProcessManagerAgent(sptr<RSRenderProcessManager> renderProcessManager) :
    renderProcessManager_(renderProcessManager) {}

std::promise<bool>& RSRenderProcessManagerAgent::GetRenderProcessReadyPromise(pid_t pid)
{
    auto renderProcessManager = static_cast<RSMultiRenderProcessManager*>(renderProcessManager_.GetRefPtr());
    std::promise<bool>& promise = renderProcessManager->GetRenderProcessReadyPromise(pid);
    return promise;
}

void RSRenderProcessManagerAgent::HandleHwcPackageEvent(uint32_t listSize, const std::vector<std::string>& packageList)
{
    renderProcessManager_->HandleHwcPackageEvent(listSize, packageList);
}

bool RSRenderProcessManagerAgent::RegisterTypeface(uint64_t globalUniqueId,
    std::shared_ptr<Drawing::Typeface>& typeface)
{
    if (renderProcessManager_ == nullptr) {
        RS_LOGE("dmulti_process RSRenderProcessManagerAgent renderProcessManager_ is nullptr");
        return false;
    }
    return renderProcessManager_->RegisterTypeface(globalUniqueId, typeface);
}

bool RSRenderProcessManagerAgent::UnRegisterTypeface(uint64_t globalUniqueId)
{
    if (renderProcessManager_ == nullptr) {
        RS_LOGE("dmulti_process RSRenderProcessManagerAgent renderProcessManager_ is nullptr");
        return false;
    }
    return renderProcessManager_->UnRegisterTypeface(globalUniqueId);
}

sptr<RSIServiceToRenderConnection> RSRenderProcessManagerAgent::GetServiceToRenderConn(ScreenId screenId)
{
    return renderProcessManager_->GetServiceToRenderConn(screenId);
}

std::vector<sptr<RSIServiceToRenderConnection>> RSRenderProcessManagerAgent::GetServiceToRenderConns()
{
    return renderProcessManager_->GetServiceToRenderConns();
}
} // namespace Rosen
} // namespace OHOS