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

#ifndef RENDER_SERVICE_MAIN_RENDER_PROCESS_TRANSACTION_ZIDL_RS_SERVICE_TO_RENDER_CONNECTION_PROXY_H
#define RENDER_SERVICE_MAIN_RENDER_PROCESS_TRANSACTION_ZIDL_RS_SERVICE_TO_RENDER_CONNECTION_PROXY_H

#include <iremote_proxy.h>
#include <memory>

#include "rs_iservice_to_render_connection.h"
#include "rs_iservice_to_render_connection_ipc_interface_code.h"

#include "command/rs_node_showing_command.h"

namespace OHOS {
namespace Rosen {
class RSServiceToRenderConnectionProxy : public IRemoteProxy<RSIServiceToRenderConnection> {
public:
    explicit RSServiceToRenderConnectionProxy(const sptr<IRemoteObject>& impl);
    virtual ~RSServiceToRenderConnectionProxy() noexcept = default;

    int32_t ReleaseLayerBuffers(uint64_t screenId,
        std::vector<std::tuple<RSLayerId, bool, GraphicPresentTimestamp>>& timestampVec,
        std::vector<std::pair<uint64_t, sptr<SyncFence>>>& releaseBufferFenceVec) override;
    int32_t NotifyScreenConnectInfoToRender(const sptr<RSScreenProperty>& screenProperty, sptr<IRSComposerConnection> composerConn) override;
    int32_t NotifyScreenDisconnectInfoToRender(ScreenId screenId) override;
    int32_t NotifyScreenPropertyChangedInfoToRender(const sptr<RSScreenProperty>& screenProeprty) override;

    ErrCode GetMemoryGraphic(int pid, MemoryGraphic& memoryGraphic) override;
    void HandleHwcPackageEvent(uint32_t listSize, const std::vector<std::string>& packageList);

private:
    static inline BrokerDelegator<RSServiceToRenderConnectionProxy> delegator_;
    void ReportDataBaseRs(MessageParcel& data, MessageParcel& reply, MessageOption& option, DataBaseRs info);
    void WriteAppInfo(MessageParcel& data, MessageParcel& reply, MessageOption& option, AppInfo info);
    ErrCode SetGpuCrcDirtyEnabledPidList(const std::vector<int32_t>& pidList) override;
};
} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_MAIN_RENDER_PROCESS_TRANSACTION_ZIDL_RS_SERVICE_TO_RENDER_CONNECTION_STUB_H