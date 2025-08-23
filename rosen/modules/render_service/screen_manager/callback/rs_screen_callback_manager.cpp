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

#include "rs_screen_callback_manager.h"

namespace OHOS {
namespace Rosen {
void RSScreenCallbackManager::RegisterCoreCallback(const sptr<RSIScreenManagerListener>& listener)
{
    std::lock_guard<std::mutex> lock(mtx_);
    coreListeners_.push_back(listener);
}

void RSScreenCallbackManager::UnRegisterCoreCallback(const sptr<RSIScreenManagerListener>& listener)
{
    std::lock_guard<std::mutex> lock(mtx_);
    auto iter = std::find(coreListeners_.cbegin(), coreListeners_.cend(), listener);
    if (iter != coreListeners_.cend()) {
        coreListeners_.erase(iter);
    }
}

void RSScreenCallbackManager::RegisterAgentCallback(const sptr<RSIScreenManagerAgentListener>& listener)
{
    std::lock_guard<std::mutex> lock(mtx_);
    agentListeners_.push_back(listener);
}

void RSScreenCallbackManager::UnRegisterAgentCallback(const sptr<RSIScreenManagerAgentListener>& listener)
{
    std::lock_guard<std::mutex> lock(mtx_);
    auto iter = std::find(agentListeners_.cbegin(), agentListeners_.cend(), listener);
    if (iter != agentListeners_.cend()) {
        agentListeners_.erase(iter);
    }
}

void RSScreenCallbackManager::NotifyScreenConnected(ScreenId id, const ScreenEventData& data, const ScreenInfo& info)
{
    std::lock_guard<std::mutex> lock(mtx_);
    for (const auto& coreListener : coreListeners_) {
        auto obj = coreListener->OnScreenConnected(id, data, info);
        auto iter = remoteObjMap_.find(id);
        if (iter != remoteObjMap_.end()) {
            iter->second = obj;
        } else {
            remoteObjMap_[id] = obj;
        }
        for (const auto& agentListener : agentListeners_) {
            agentListener->OnScreenConnected(id, data.reason, obj);
        }
    }
}

void RSScreenCallbackManager::NotifyScreenDisconnected(ScreenId id, const ScreenEventData& data)
{
    std::lock_guard<std::mutex> lock(mtx_);
    for (const auto& coreListener : coreListeners_) {
        coreListener->OnScreenDisconnected(id, data);
        auto iter = remoteObjMap_.find(id);
        if (iter != remoteObjMap_.end()) {
            remoteObjMap_.erase(iter);
        }
        for (const auto& agentListener : agentListeners_) {
            agentListener->OnScreenDisconnected(id, data.reason);
        }
    }
}

sptr<IRemoteObject> RSScreenCallbackManager::GetScreenRemoteObj(ScreenId id) const
{
    std::lock_guard<std::mutex> lock(mtx_);
    auto iter = remoteObjMap_.find(id);
    if (iter == remoteObjMap_.end()) {
        return nullptr;
    }
    return iter->second;
}
} // namespace Rosen
} // namespace OHOS
