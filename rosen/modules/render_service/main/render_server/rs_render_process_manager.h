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

#ifndef RENDER_SERVICE_MAIN_RENDER_SERVER_RS_RENDER_PROCESS_MANAGER_H
#define RENDER_SERVICE_MAIN_RENDER_SERVER_RS_RENDER_PROCESS_MANAGER_H

#include <vector>

#include "screen_manager/rs_screen_manager.h"
#include "screen_manager/screen_types.h"
#include "rs_render_mode_config.h"
#include "vsync_distributor.h"
#include "vsync_iconnection_token.h"
#include "vsync_receiver.h"
#include "platform/ohos/transaction/zidl/rs_iconnect_to_render_process.h"
#include "render_process/transaction/zidl/rs_iservice_to_render_connection.h"
#include "irs_composer_to_render_connection.h"
#include "render_server/transaction/zidl/rs_irender_to_service_connection.h"

namespace OHOS {
namespace Rosen {
class RSRenderService;
class RSRenderProcessManager : public RSIScreenManagerListener {
public:
    static sptr<RSRenderProcessManager> Create(RSRenderService& renderService);

    explicit RSRenderProcessManager(RSRenderService& renderService) : renderService_(renderService) {}
    virtual ~RSRenderProcessManager() noexcept = default;

    virtual sptr<IRemoteObject> OnScreenConnected(ScreenId id, const ScreenEventData& data, const sptr<RSScreenProperty>& property);
    virtual void OnScreenDisconnected(ScreenId id) = 0;
    virtual void OnScreenPropertyChanged(ScreenId id, const sptr<RSScreenProperty>& property,
        std::optional<ScreenId> associatedScreenId) = 0;
    virtual void OnFrameRefresh() = 0;
    virtual void OnVBlankIdle(ScreenId id, uint64_t ns) = 0;
    virtual void OnVirtualScreenConnected(ScreenId id, ScreenId associatedScreenId, const sptr<RSScreenProperty>& property) = 0;
    virtual void OnVirtualScreenDisconnected(ScreenId id) = 0;
    void OnActiveScreenIdChanged(ScreenId activeScreenId);

    virtual sptr<RSIServiceToRenderConnection> GetServiceToRenderConn(ScreenId screenId) = 0;
    virtual std::vector<sptr<RSIServiceToRenderConnection>> GetServiceToRenderConns() = 0;
    virtual sptr<RSIConnectToRenderProcess> GetConnectToRenderConnection(ScreenId screenId) = 0;
    void OnHwcEvent(uint32_t deviceId, uint32_t eventId, const std::vector<int32_t>& eventData);

    virtual bool RegisterTypeface(uint64_t globalUniqueId, std::shared_ptr<Drawing::Typeface>& typeface) = 0;
    virtual bool UnRegisterTypeface(uint64_t globalUniqueId) = 0;

    void HandleHwcPackageEvent(uint32_t listSize, const std::vector<std::string>& packageList);
    void HgmForceUpdateTask(bool flag, const std::string& fromWhom);

protected:
    RSRenderService& renderService_;
};
} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_MAIN_RENDER_SERVER_RS_RENDER_PROCESS_MANAGER_H
