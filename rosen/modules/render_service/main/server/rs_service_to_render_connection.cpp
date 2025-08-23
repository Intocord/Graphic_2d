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

#include "rs_service_to_render_connection.h"

#undef LOG_TAG
#define LOG_TAG "RSServiceToRenderConnection"

namespace OHOS {
namespace Rosen {
RSServiceToRenderConnection::RSServiceToRenderConnection(RSRenderService& renderComposeService, sptr<VSyncDistributor> rsVSyncDistributor) :
    renderComposeService_(renderComposeService),
    rsVsyncDistributor_(rsVSyncDistributor)
{
    if (rsVSyncDistributor == nullptr) {
        RS_LOGE("dmulti_process rsVSyncDistributor is nullptr");
    } else {
        RS_LOGI("dmulti_process rsVSyncDistributor set successfully");
    }
}

sptr<IVSyncConnection> RSServiceToRenderConnection::CreateVSyncConnection(const sptr<VSyncIConnectionToken>& token)
{
    if (!token) {
        return nullptr;
    }
    auto tokenObj = token->AsObject();

    sptr<VsyncConnection> newConn(new VSyncConnection(rsVsyncDistributor_, "rs", tokenObj));
    rsVsyncDistributor_->AddConnection(newConn);

    return newConn;
}

} // namespace Rosen
} // namespace OHOS