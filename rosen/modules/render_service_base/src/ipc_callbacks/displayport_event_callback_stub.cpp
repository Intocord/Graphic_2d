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

#include "displayport_event_callback_stub.h"

namespace OHOS {
namespace Rosen {
int RSDisplayportEventCallbackStub::OnRemoteRequest(
    uint32_t code, MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    auto token = data.ReadInterfaceToken();
    if (token != RSIDisplayportEventCallback::GetDescriptor()) {
        ROSEN_LOGE("RSDisplayportEventCallbackStub::OnRemoteRequest WriteInterfaceToken failed");
        return ERR_INVALID_STATE;
    }

    int ret = ERR_NONE;
    switch (code) {
        case static_cast<uint32_t>(RSIDisplayportEventCallbackInterfaceCode::ON_DP_EVENT): {
            ScreenId id{0};
            uint32_t event{0};
            std::vector<int32_t> eventData;
            if (!data.ReadUint64(id) || !data.ReadUint32(event) || !data.ReadInt32Vector(&eventData)) {
                RS_LOGE("RSIDisplayportEventCallback::ON_DP_EVENT read parcel failed!");
                ret = ERR_INVALID_DATA;
                break;
            }
            OnDpEventNotify(id, event, eventData);
            break;
        }
        default: {
            ROSEN_LOGI("RSDisplayportEventCallbackStub::OnRemoteRequest code error");
            ret = IPCObjectStub::OnRemoteRequest(code, data, reply, option);
            break;
        }
    }

    return ret;
}
} // namespace Rosen
} // namespace OHOS
