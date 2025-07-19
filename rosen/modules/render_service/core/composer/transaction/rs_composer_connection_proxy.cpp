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

#include "rs_composer_connection_proxy.h"
#include "graphic_common.h"


constexpr int MAX_RETRY = 3;
constexpr int RETRY_INTERVAL = 1000; // 1000us = 1ms
namespace OHOS {
namespace Rosen {
RSComposerConnectionProxy::RSComposerConnectionProxy(const sptr<IRemoteObject>& impl)
    : IRemoteProxy<IRSComposerConnection>(impl)
{
}


CompositorError RSComposerConnectionProxy::RSLayerCreate()
{
    MessageOption opt(MessageOption::TF_ASYNC);
    MessageParcel arg;
    MessageParcel ret;

    if (!arg.WriteInterfaceToken(GetDescriptor())) {
        VLOGE("Failed to write interface token");
        return COMPOSITOR_ERROR_API_FAILED;
    }
    auto remote = Remote();
    if (remote == nullptr) {
        VLOGE("remote is null");
        return COMPOSITOR_ERROR_API_FAILED;
    }

    int sendCount = 0;
    int res = NO_ERROR;
    do {
        res = remote->SendRequest(ICOMPOSITOR_CONNECTION_RSLAYER_CREATE, arg, ret, opt);
        if (res != NO_ERROR && sendCount < MAX_RETRY) {
            sendCount++;
            VLOGE("ipc send fail, error:%{public}d, try again, times:%{public}d", res, sendCount);
            usleep(RETRY_INTERVAL * sendCount);
        } else if (res != NO_ERROR) {
            return COMPOSITOR_ERROR_BINDER_ERROR;
        }
    } while (res != NO_ERROR);
    return COMPOSITOR_ERROR_OK;
}

CompositorError RSComposerConnectionProxy::RSLayerDestroy()
{
    return COMPOSITOR_ERROR_OK;
}

CompositorError RSComposerConnectionProxy::RSLayerUpdate()
{
    return COMPOSITOR_ERROR_OK;
}


} // namespace Vsync
} // namespace OHOS
