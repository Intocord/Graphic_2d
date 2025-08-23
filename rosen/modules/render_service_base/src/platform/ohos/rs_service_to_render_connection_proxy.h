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

#ifndef ROSEN_RENDER_SERVICE_BASE_TRANSACTION_RS_RENDER_COMPOSE_CONNECTION_PROXY_H
#define ROSEN_RENDER_SERVICE_BASE_TRANSACTION_RS_RENDER_COMPOSE_CONNECTION_PROXY_H

#include "command/rs_node_showing_command.h"
#include <iremote_proxy.h>
#include <memory>
#include <platform/ohos/rs_irender_service.h>
#include <platform/ohos/rs_irender_compose_connection_ipc_interface_code.h>

namespace OHOS {
namespace Rosen {
class RSRenderComposeConnectionProxy : public IRemoteProxy<RSIRenderComposeConnection> {
public:
    explicit RSRenderComposeConnectionProxy(const sptr<IRemoteObject>& impl);
    virtual ~RSRenderComposeConnectionProxy() noexcept = default;

    sptr<IVSyncConnection> CreateVSyncConnection(const sptr<VSyncIConnectionToken>& token) override;

private:
    static inline BrokerDelegator<RSRenderComposeConnectionProxy> delegator_;
};

} // namespace Rosen
} // namespace OHOS

#endif // ROSEN_RENDER_SERVICE_BASE_TRANSACTION_RS_RENDER_COMPOSE_CONNECTION_PROXY_H