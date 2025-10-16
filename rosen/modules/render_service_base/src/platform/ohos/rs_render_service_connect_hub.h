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

#ifndef ROSEN_RENDER_SERVICE_BASE_TRANSACTION_RS_RENDER_SERVICE_CONNECT_HUB_H
#define ROSEN_RENDER_SERVICE_BASE_TRANSACTION_RS_RENDER_SERVICE_CONNECT_HUB_H

#include <mutex>

#include "platform/common/rs_log.h"
#include "platform/ohos/transaction/rs_irender_connection_token.h"
#include "platform/ohos/transaction/zidl/rs_iclient_to_render_connection.h"
#include "platform/ohos/transaction/zidl/rs_irender_service.h"

namespace OHOS {
namespace Rosen {
using OnConnectCallback = std::function<void(sptr<RSIClientToRenderConnection>&)>;
class RSRenderServiceConnectHub : public RefBase {
public:
    static std::pair<sptr<RSIClientToServiceConnection>, sptr<RSIClientToRenderConnection>> GetRenderService();
    static void SetOnConnectCallback(OnConnectCallback cb)
    {
        onConnectCallback_ = cb;
        // if already connected, call the callback immediately
        if (instance_ && onConnectCallback_) {
            for (auto& [_, conn] : instance_->renderConns_) {
                RS_LOGE("ccc: RSRenderServiceConnectHub::SetOnConnectCallback");
                onConnectCallback_(conn);
            }
        }
    }

    static std::map<ScreenId, sptr<RSIClientToRenderConnection>> GetAllClientToRenderConnection();

    static sptr<RSRenderServiceConnectHub> GetConnectHubInstance()
    {
        return instance_;
    }

    RSIConnectionToken* GetTokenPtrAndClear()
    {
        RSIConnectionToken* ret = token_.GetRefPtr();
        token_ = nullptr;
        return ret;
    }

private:
    static sptr<RSRenderServiceConnectHub> GetInstance();
    static void Init();
    static void Destroy();

    RSRenderServiceConnectHub();
    ~RSRenderServiceConnectHub() noexcept;

    class RenderServiceDeathRecipient final : public IRemoteObject::DeathRecipient {
    public:
        explicit RenderServiceDeathRecipient(wptr<RSRenderServiceConnectHub> rsConnHub)
            : rsConnHub_(rsConnHub) {}
        ~RenderServiceDeathRecipient() noexcept final = default;

        DISALLOW_COPY_AND_MOVE(RenderServiceDeathRecipient);

        void OnRemoteDied(const wptr<IRemoteObject> &remote) final override;

    private:
        wptr<RSRenderServiceConnectHub> rsConnHub_;
    };

    std::pair<sptr<RSIClientToServiceConnection>, sptr<RSIClientToRenderConnection>> GetRenderServiceConnection();
    sptr<IRemoteObject> ForkClientToRenderConnection(sptr<IRemoteObject> obj);
    bool Connect();
    void ConnectDied();

    mutable std::mutex mutex_;
    sptr<RSIRenderService> renderService_;
    sptr<RSIConnectionToken> token_;
    sptr<RSIClientToServiceConnection> conn_;
    sptr<IRemoteObject::DeathRecipient> deathRecipient_;
    sptr<RSIClientToRenderConnection> renderConn_;
    std::map<ScreenId, sptr<RSIClientToRenderConnection>> renderConns_;

    static std::once_flag flag_;
    static sptr<RSRenderServiceConnectHub> instance_;
    static OnConnectCallback onConnectCallback_;
};
} // namespace Rosen
} // namespace OHOS

#endif // ROSEN_RENDER_SERVICE_BASE_TRANSACTION_RS_RENDER_SERVICE_CONNECT_HUB_H
