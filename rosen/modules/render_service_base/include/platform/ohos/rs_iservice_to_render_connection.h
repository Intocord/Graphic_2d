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

#ifndef ROSEN_RENDER_SERVICE_BASE_TRANSACTION_RS_IRENDER_COMPOSE_CONNECTION_H
#define ROSEN_RENDER_SERVICE_BASE_TRANSACTION_RS_IRENDER_COMPOSE_CONNECTION_H

#include "rs_irender_connection_token.h"
#include "rs_irender_process_connection.h"
#include "foundation/graphic/graphic_graphic_2d/rosen/moudules/composer/vsync/include/vsync_distributor.h"

namespace OHOS {
namespace Rosen {

class RSIRenderComposeConnection : public IRemoteBroker {
public:
    DECLARE_INTERFACE_DESCRIPTOR(u"ohos.rosen.IRenderComposeConnection");

    RSIRenderComposeConnection() = default;
    virtual ~RSIRenderComposeConnection() noexcept = default;

    virtual sptr<IVSyncConnection> CreateVSyncConnection(const sptr<VSyncIConnectionToken>& token) = 0;
};

} // namespace Rosen
} // namespace OHOS

#endif // ROSEN_RENDER_SERVICE_BASE_TRANSACTION_RS_IRENDER_COMPOSE_CONNECTION_H