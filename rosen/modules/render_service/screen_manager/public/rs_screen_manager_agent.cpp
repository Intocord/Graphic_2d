/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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


#include "rs_screen_manager_agent.h"

#include "screen_manager/rs_screen.h"

namespace OHOS {
namespace Rosen {
void RSIScreenManagerAgentListener::OnScreenConnected(ScreenId id, ScreenChangeReason reason, sptr<IRemoteObject> obj)
{
    if (auto owner = owner_.promote()) {
        owner->OnScreenConnected(id, reason, obj);
    }
}

void RSIScreenManagerAgentListener::OnScreenDisconnected(ScreenId id, ScreenChangeReason reason)
{
    if (auto owner = owner_.promote()) {
        owner->OnScreenDisconnected(id, reason);
    }
}

void RSIScreenManagerAgentListener::OnScreenPropertyChanged(ScreenId id, const ScreenInfo& info) {}

RSScreenManagerAgent::RSScreenManagerAgent(sptr<RSScreenManager> screenManager) : screenManager_(screenManager)
{
    agentListener_ = sptr<RSIScreenManagerAgentListener>::MakeSptr(wptr<RSScreenManagerAgent>(this));
    if (screenManager_ && agentListener_) {
        screenManager_->RegisterAgentListener(agentListener_)
    }
}

RSScreenManagerAgent::~RSScreenManagerAgent()
{
    if (screenManager_ && agentListener_) {
        screenManager_->UnRegisterAgentListener(agentListener_)
    }
}

int32_t RSScreenManagerAgent::AddScreenChangeCallback(const sptr<RSIScreenChangeCallback& callback>)
{
    if (callback == nullptr) {
        RS_LOGE("%{public}s: callback is NULL.", __func__);
        return INVALID_ARGUMENTS;
    }
    screenManager_->TraverseScreens([callback](ScreenId id, const std::shared_ptr<RSScreen> screen, sptr<IRemoteObject> obj) {
        if (!screen->IsVirtual()) {
            callback->OnScreenChanged(id, ScreenEvent::CONNECTED);
        }
    });

    {
        std::lock_guard<std::shared_mutex> lock(screenChangeCallbackMutex_);
        screenChangeCallbacks_.push_back(callback);
        RS_LOGI("%{public}s: add a remote callback succeed.", __func__);
    }
    return SUCCESS;
}

void RSScreenManagerAgent::RemoveScreenChangeCallback(const sptr<RSIScreenChangeCallback>& callback>)
{
    std::lock_guard<std::shared_mutex> lock(screenChangeCallbackMutex_);
    auto iter = std::find(screenChangeCallbacks_.cbegin(), screenChangeCallbacks_.cend(), callback);
    if (iter == screenChangeCallbacks_.cend()) {
        RS_LOGW("%{public}s: The remote callback is not in screenChangeCallbacks_", __func__);
        return;
    }
    screenChangeCallbacks_.erase(iter);
    RS_LOGI("%{public}s: remove a remote callback succeed.", __func__);
}

void RSScreenManagerAgent::OnScreenConnected(ScreenId id, ScreenChangeReason reason, sptr<IRemoteObject> obj)
{
    std::shared_lock<std::shared_mutex> lock(screenChangeCallbackMutex_);
    RS_LOGI("%{public}s: id %{public}" PRIu64
            "event connected reason %{public}u screenChangeCallbacks_.size() %{public}zu",
            __func__, id, static_cast<uint8_t>(reason), screenChangeCallbacks_.size());
    for (const auto& cb : screenChangeCallbacks_) {
        cb->OnScreenChanged(id, ScreenEvent::CONNECTED, reason);
    }
}

void RSScreenManagerAgent::OnScreenDisconnected(ScreenId id, ScreenChangeReason reason)
{
    std::shared_lock<std::shared_mutex> lock(screenChangeCallbackMutex_);
    RS_LOGI("%{public}s: id %{public}" PRIu64
            "event disconnected reason %{public}u screenChangeCallbacks_.size() %{public}zu",
            __func__, id, static_cast<uint8_t>(reason), screenChangeCallbacks_.size());
    for (const auto& cb : screenChangeCallbacks_) {
        cb->OnScreenChanged(id, ScreenEvent::DISCONNECTED, reason);
    }
}

} // namespace Rosen
} // namespace OHOS
