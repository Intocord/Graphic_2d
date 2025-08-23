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

#ifndef RS_SCREEN_MANAGER_AGENT_H
#define RS_SCREEN_MANAGER_AGENT_H

#include "screen_manager/rs_screen_manager.h"
#include "ipc_callbacks/screen_change_callback.h"

namespace OHOS {
namespace Rosen {
class RSScreenManagerAgent;
// This class is designed to notify external modules (such as DMS and SCB) of screen events.
class RSScreenManagerAgentListener : public RSIScreenManagerAgentListener {
public:
    explicit RSScreenManagerAgentListener(wptr<RSScreenManagerAgent> owner)
        : owner_(owner) {}
    void OnScreenConnected(ScreenId id, ScreenChangeReason reason, sptr<IRemoteObject> obj) override;
    void OnScreenDisconnected(ScreenId id, ScreenChangeReason reason) override;
    void OnScreenPropertyChanged(ScreenId id, const ScreenInfo& info) override;

private:
    wptr<RSScreenManagerAgent> owner_;
};

class RSScreenManagerAgent : public RefBase {
public:
    RSScreenManagerAgent(sptr<RSScreenManager> sm);
    ~RSScreenManagerAgent();

    int32_t AddScreenChangeCallback(const sptr<RSIScreenChangeCallback>& callback);
    void RemoveScreenChangeCallback(const sptr<RSIScreenChangeCallback>& callback);
private:
    void OnScreenConnected(ScreenId id, ScreenChangeReason reason, sptr<IRemoteObject> obj);
    void OnScreenDisconnected(ScreenId id, ScreenChangeReason reason, sptr<IRemoteObject> obj);

    sptr<RSScreenManager> screenManager_;
    sptr<RSScreenManagerAgentListener> agentListener_;
    std::vector<sptr<RSIScreenManagerAgentListener>> screenChangeCallbacks_;
    mutable std::shared_mutex screenChangeCallbackMutex_;

    friend class RSScreenManagerAgentListener;
};
} // namespace Rosen
} // namespace OHOS

#endif // RS_SCREEN_MANAGER_AGENT_H
