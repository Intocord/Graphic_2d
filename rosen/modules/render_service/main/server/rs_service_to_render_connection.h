/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#ifndef RS_RENDER_SERVICE_MAIN_SERVER_RS_SERVICE_TO_RENDER_CONNECTION_H
#define RS_RENDER_SERVICE_MAIN_SERVER_RS_SERVICE_TO_RENDER_CONNECTION_H

#include <mutex>

#include "rs_render_service.h"
#include "transaction/rs_render_compose_connection_stub.h"

namespace OHOS {
namespace Rosen {
class RSServiceToRenderConnection : public RSServiceToRenderConnectionStub {
public:
    RSServiceToRenderConnection(RSRenderService& renderComposeService, sptr<VSyncDistributor> rsVSyncDistributor);
    virtual ~RSServiceToRenderConnection() noexcept = default

    sptr<IVSyncConnection> CreateVSyncConnection(const sptr<VSyncIConnectionToken>& token) override;

private:
    RSRenderService& renderComposeService_;
    sptr<VSyncDistributor> rsVSyncDistributor_;
};

} // namespace Rosen
} // namespace OHOS

#endif // RS_RENDER_SERVICE_MAIN_SERVER_RS_SERVICE_TO_RENDER_CONNECTION_H