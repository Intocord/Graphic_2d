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

#ifndef RENDER_SERVICE_MAIN_RENDER_SERVER_TRANSACTION_ZIDL_RS_ISERVICE_TO_RENDER_CONNECTION_H
#define RENDER_SERVICE_MAIN_RENDER_SERVER_TRANSACTION_ZIDL_RS_ISERVICE_TO_RENDER_CONNECTION_H

#include <screen_manager/rs_screen_property.h>
#include "irs_render_to_composer_connection.h"
#include <sync_fence.h>

#include "platform/ohos/transaction/rs_irender_connection_token.h"

namespace OHOS {
namespace Rosen {

class RSIServiceToRenderConnection : public IRemoteBroker {
public:
    DECLARE_INTERFACE_DESCRIPTOR(u"ohos.rosen.ServiceToRenderConnection");

    RSIServiceToRenderConnection() = default;
    virtual ~RSIServiceToRenderConnection() noexcept = default;

    virtual int32_t NotifyScreenConnectInfoToRender(const sptr<RSScreenProperty>& screenProperty, sptr<IRSRenderToComposerConnection> composerConn) = 0;
    virtual int32_t NotifyScreenDisconnectInfoToRender(ScreenId screenId) = 0;
    virtual int32_t NotifyScreenPropertyChangedInfoToRender(const sptr<RSScreenProperty>& screenProeprty) = 0;

    virtual ErrCode GetMemoryGraphic(int pid, MemoryGraphic& memoryGraphic) = 0;
    virtual void HandleHwcPackageEvent(uint32_t listSize, const std::vector<std::string>& packageList) = 0;
};

} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_MAIN_RENDER_SERVER_TRANSACTION_ZIDL_RS_ISERVICE_TO_RENDER_CONNECTION_H