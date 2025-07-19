/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#include "rs_composer_connection_stub.h"
#include <unistd.h>
#include "graphic_common.h"
#include "accesstoken_kit.h"
#include "ipc_skeleton.h"


namespace OHOS {
namespace Rosen {


int32_t RSComposerConnectionStub::OnRemoteRequest(uint32_t code, MessageParcel &data,
    MessageParcel &reply, MessageOption &option)
{
    auto remoteDescriptor = data.ReadInterfaceToken();
    if (GetDescriptor() != remoteDescriptor) {
        return ERR_INVALID_STATE;
    }

    switch (code) {
        case ICOMPOSITOR_CONNECTION_RSLAYER_CREATE: {
            RSLayerCreate();
            break;
        }
        case ICOMPOSITOR_CONNECTION_RSLAYER_DESTROY: {
            RSLayerDestroy();
            break;
        }
        case ICOMPOSITOR_CONNECTION_RSLAYER_UPDATE: {
            RSLayerUpdate();
            break;
        }
        default: {
            // check add log
            return IPCObjectStub::OnRemoteRequest(code, data, reply, option);
        }
    }
    return 0;
}


} // namespace Rosen
} // namespace OHOS
