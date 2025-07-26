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

#include "rs_render_compose_connection.h"

namespace OHOS {
namespace Rosen {
RSRenderComposeConnection::RSRenderComposeConnection(RSRenderService& renderComposeService, sptr<VSyncDistributor> rsVSyncDistributor) :
    renderComposeService_(renderComposeService),
    rsVsyncDistributor_(rsVSyncDistributor)
{
}

sptr<IVSyncConnection> RSRenderComposeConnection::CreateVSyncConnection(const sptr<VSyncIConnectionToken>& token)
{
    if (!token) {
        return nullptr;
    }
    auto tokenObj = token->AsObject();

    sptr<VsyncConnection> newConn(new VSyncConnection(rsVsyncDistributor_, "rs", tokenObj));
    rsVsyncDistributor_->AddConnection(newConn);

    return newConn;
}
}
}