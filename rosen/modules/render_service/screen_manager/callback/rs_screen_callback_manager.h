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

#ifndef RS_SCREEN_CALLBACK_MANAGER_H
#define RS_SCREEN_CALLBACK_MANAGER_H

#include <memory>
#include <vector>

#include <screen_manager/callback/rs_screen_callback_types.h>
#include <screen_manager/public/rs_iscreen_manager_listener.h>
#include <screen_manager/public/rs_iscreen_manager_agent_listener.h>

namespace OHOS {
namespace Rosen {
class RSScreenCallbackManager {
public:
    void RegisterCoreCallback(const sptr<RSIScreenManagerListener>& listener);
    void UnRegisterCoreCallback(const sptr<RSIScreenManagerListener>& listener);

    void RegisterAgentCallback(const sptr<RSIScreenManagerAgentListener>& listener);
    void UnRegisterAgentCallback(const sptr<RSIScreenManagerAgentListener>& listener);

    void NotifyScreenConnected(ScreenId id, const ScreenEventData& data, const ScreenInfo& info);
    void NotifyScreenDisconnected(ScreenId id, const ScreenEventData& data);
    void NotifyScreenPropertyChanged(ScreenId id, const ScreenInfo& info);

    sptr<IRemoteObject> GetScreenRemoteObj(ScreenId id) const;

private:
    std::vector<sptr<RSIScreenManagerListener>> coreListeners_;
    std::vector<sptr<RSIScreenManagerAgentListener>> agentListeners_;
    std::unordered_map<ScreenId, sptr<IRemoteObject>> remoteObjMap_;
    mutable std::mutex mtx_;
};
} // namespace Rosen
} // namespace OHOS

#endif // RS_SCREEN_CALLBACK_MANAGER_H
