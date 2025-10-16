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

#include "rs_render_service_proxy.h"

#include <message_option.h>
#include <message_parcel.h>
#include <platform/common/rs_log.h>

#undef LOG_TAG
#define LOG_TAG "RSRenderServiceProxy"

namespace OHOS {
namespace Rosen {
RSRenderServiceProxy::RSRenderServiceProxy(const sptr<IRemoteObject>& impl) : IRemoteProxy<RSIRenderService>(impl) {}

std::pair<sptr<RSIClientToServiceConnection>, sptr<RSIClientToRenderConnection>> RSRenderServiceProxy::CreateConnection(const sptr<RSIConnectionToken>& token)
{
    if (token == nullptr) {
        ROSEN_LOGE("dmulti_process RSRenderServiceProxy::CreateConnection(): token is null.");
        return std::make_pair(nullptr, nullptr);
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteInterfaceToken(RSIRenderService::GetDescriptor())) {
        ROSEN_LOGE("dmulti_process RSRenderServiceProxy::CreateConnection(): WriteInterfaceToken failed.");
        return std::make_pair(nullptr, nullptr);
    }
    if (!data.WriteRemoteObject(token->AsObject())) {
        ROSEN_LOGE("dmulti_process RSRenderServiceProxy::CreateConnection(): WriteRemoteObject failed.");
        return std::make_pair(nullptr, nullptr);
    }

    uint32_t code = static_cast<uint32_t>(RSIRenderServiceInterfaceCode::CREATE_CONNECTION);
    // chenke fix: error: use of undeclared identifier 'SendRequestRemote'
    int32_t err = SendRequestRemote::SendRequest(Remote(), code, data, reply, option);
    if (err != NO_ERROR) {
        ROSEN_LOGE("dmulti_process RSRenderServiceProxy::CreateConnection(): SendRequest failed, err is %{public}d.", err);
        return std::make_pair(nullptr, nullptr);
    }
    bool isReadRemoteObj{0};
    if (!reply.ReadBool(isReadRemoteObj)) {
        ROSEN_LOGE("dmulti_process RSRenderServiceProxy::CreateConnection Read isReadRemoteObj failed, connection is nullptr.");
        return std::make_pair(nullptr, nullptr);
    }
    if (!isReadRemoteObj) {
        ROSEN_LOGE("dmulti_process RSRenderServiceProxy::CreateConnection(): ReadBool failed, connection is nullptr.");
        return std::make_pair(nullptr, nullptr);
    }
    auto remoteObj1 = reply.ReadRemoteObject();
    if (remoteObj1 == nullptr || !remoteObj1->IsProxyObject()) {
        ROSEN_LOGE("dmulti_process RSRenderServiceProxy::CreateConnection(): Reply is not valid.");
        return std::make_pair(nullptr, nullptr);
    }
    auto conn = iface_cast<RSIClientToServiceConnection>(remoteObj1);

    auto remoteObj2 = reply.ReadRemoteObject();
    auto renderConn = iface_cast<RSIClientToRenderConnection>(remoteObj2);

    return std::make_pair(conn, renderConn);
}

sptr<ReplyToRenderInfo> RSRenderServiceProxy::RegisterRenderProcessConnection(const sptr<ConnectToServiceInfo>& connectToServiceInfo)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteInterfaceToken(RSIRenderService::GetDescriptor())) {
        RS_LOGE("dmulti_process %{public}s: WriteInterfaceToken failed", __func__);
        return nullptr;
    }
    if (!data.WriteParcelable(connectToServiceInfo.GetRefPtr())) {
        RS_LOGE("dmulti_process %{public}s: WriteParcelable failed", __func__);
        return nullptr;
    }
    RS_LOGI("dmulti_process conn write in remoteObj successfully");
    uint32_t code = static_cast<uint32_t>(RSIRenderServiceInterfaceCode::REGISTER_RENDER_PROCESS_CONNECTION);
    int32_t err = Remote()->SendRequest(code, data, reply, option);
    if (err != NO_ERROR) {
        RS_LOGE("dmulti_process %{public}s: SendRequest failed, err is %{public}d", __func__, err);
        return nullptr;
    }
    auto replyToRenderInfo = sptr<ReplyToRenderInfo>(reply.ReadParcelable<ReplyToRenderInfo>());
    RS_LOGI("dmulti_process rsRenderServiceProxy read reply successfully");
    return replyToRenderInfo;
}

bool RSRenderServiceProxy::RemoveConnection(const sptr<RSIConnectionToken>& token)
{
    if (token == nullptr) {
        ROSEN_LOGE("RemoveConnection(): token is null.");
        return false;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteInterfaceToken(RSIRenderService::GetDescriptor())) {
        ROSEN_LOGE("RemoveConnection(): WriteInterfaceToken failed.");
        return false;
    }
    if (!data.WriteRemoteObject(token->AsObject())) {
        ROSEN_LOGE("RemoveConnection(): WriteRemoteObject failed.");
        return false;
    }

    uint32_t code = static_cast<uint32_t>(RSIRenderServiceInterfaceCode::REMOVE_CONNECTION);
    int32_t err = SendRequestRemote::SendRequest(Remote(), code, data, reply, option);
    if (err != NO_ERROR) {
        ROSEN_LOGE("RemoveConnection(): SendRequest failed, err is %{public}d.", err);
        return false;
    }

    return reply.ReadBool();
}
} // namespace Rosen
} // namespace OHOS
