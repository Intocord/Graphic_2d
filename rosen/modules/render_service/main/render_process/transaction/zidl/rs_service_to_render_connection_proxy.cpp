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

#include "rs_service_to_render_connection_proxy.h"

#include <algorithm>
#include <cstdint>
#include <message_option.h>
#include <message_parcel.h>
#include <vector>

#include "rs_trace.h"

#include "platform/common/rs_log.h"
#include "platform/common/rs_system_properties.h"
#include "transaction/rs_ashmem_helper.h"
#include "transaction/rs_marshalling_helper.h"

#undef LOG_TAG
#define LOG_TAG "RSServiceToRenderConnectionProxy"

namespace OHOS {
namespace Rosen {
RSServiceToRenderConnectionProxy::RSServiceToRenderConnectionProxy(const sptr<IRemoteObject>& impl) :
    IRemoteProxy<RSIServiceToRenderConnection>(impl) {}

int32_t RSServiceToRenderConnectionProxy::NotifyScreenConnectInfoToRender(const sptr<RSScreenProperty>& screenProperty, sptr<IRSRenderToComposerConnection> composerConn)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteInterfaceToken(RSIServiceToRenderConnection::GetDescriptor())) {
        ROSEN_LOGE("dmulti_process RSServiceToRenderConnectionProxy::NotifyScreenConnectInfoToRender: WriteInterfaceToken failed");
        return -1;
    }
    if (!data.WriteParcelable(screenProperty.GetRefPtr())) {
        ROSEN_LOGE("dmulti_process RSServiceToRenderConnectionProxy::NotifyScreenConnectInfoToRender: WriteParcelable failed");
        return -1;
    }
    if (!data.WriteRemoteObject(composerConn->AsObject())) {
        ROSEN_LOGE("dmulti_process RSServiceToRenderConnectionProxy::NotifyScreenConnectInfoToRender: WriteObject failed");
        return -1;
    }
    if (composerConn) {
        if (!data.WriteBool(true) || !data.WriteRemoteObject(composerConn->AsObject())) {
            ROSEN_LOGE("dmulti_process RSServiceToRenderConnectionProxy::NotifyScreenConnectInfoToRender: WriteObject failed.");
            return -1;
        }
    } else {
        if (!data.WriteBool(false)) {
            ROSEN_LOGE("dmulti_process RSServiceToRenderConnectionProxy::NotifyScreenConnectInfoToRender: WriteBool failed.");
            return -1;
        }
    }
    RS_LOGI("dmulti_process RSServiceToRenderConnectionProxy::NotifyScreenConnectInfoToRender conn write in remoteObj successfully");
    uint32_t code = static_cast<uint32_t>(RSIServiceToRenderConnectionInterfaceCode::NOTIFY_SCREEN_CONNECT_INFO_TO_RENDER);
    int32_t err = Remote()->SendRequest(code, data, reply, option);
    if (err != NO_ERROR) {
        ROSEN_LOGE("dmulti_process %{public}s: SendRquest failed, err is %{public}d", __func__, err);
        return -1;
    }
    auto replyMessage = reply.ReadInt32();
    RS_LOGI("dmult_process RSServiceToRenderConnectionProxy::NotifyScreenConnectInfoToRender reply received successfully");
    return replyMessage;
}

int32_t RSServiceToRenderConnectionProxy::NotifyScreenDisconnectInfoToRender(ScreenId screenId)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteInterfaceToken(RSIServiceToRenderConnection::GetDescriptor())) {
        ROSEN_LOGE("dmulti_process RSServiceToRenderConnectionProxy::NotifyScreenConnectInfoToRender: WriteInterfaceToken failed");
        return -1;
    }
    if (!data.WriteUint64(screenId)) {
        ROSEN_LOGE("dmulti_process RSServiceToRenderConnectionProxy::NotifyScreenConnectInfoToRender: WriteParcelable failed");
        return -1;
    }
    uint32_t code = static_cast<uint32_t>(RSIServiceToRenderConnectionInterfaceCode::NOTIFY_SCREEN_DISCONNECT_INFO_TO_RENDER);
    int32_t err = Remote()->SendRequest(code, data, reply, option);
    if (err != NO_ERROR) {
        ROSEN_LOGE("dmulti_process %{public}s: SendRquest failed, err is %{public}d", __func__, err);
        return -1;
    }
    auto replyMessage = reply.ReadInt32();
    RS_LOGI("dmult_process RSServiceToRenderConnectionProxy::NotifyScreenConnectInfoToRender reply received successfully");
    return replyMessage;
}

ErrCode RSServiceToRenderConnectionProxy::SetForceRefresh(const std::string& nodeIdStr, bool isForceRefresh)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    option.SetFlags(MessageOption::TF_ASYNC);
    if (!data.WriteInterfaceToken(RSIServiceToRenderConnection::GetDescriptor())) {
        ROSEN_LOGE("RSServiceToRenderConnectionProxy::SetForceRefresh: write token err.");
        return ERR_INVALID_VALUE;
    }
    if (!data.WriteString(nodeIdStr)) {
        ROSEN_LOGE("RSServiceToRenderConnectionProxy::SetForceRefresh: write nodeIdStr val err.");
        return ERR_INVALID_VALUE;
    }
    if (!data.WriteBool(isForceRefresh)) {
        ROSEN_LOGE("RSServiceToRenderConnectionProxy::SetForceRefresh: write isForceRefresh val err.");
        return ERR_INVALID_VALUE;
    }
    uint32_t code = static_cast<uint32_t>(RSIServiceToRenderConnectionInterfaceCode::SET_FORCE_REFRESH);
    int32_t err = Remote()->SendRequest(code, data, reply, option);
    if (err != NO_ERROR) {
        ROSEN_LOGE("RSServiceToRenderConnectionProxy::SetForceRefresh: Send Request err.");
        return ERR_INVALID_VALUE;
    }
    return ERR_OK;
}

int32_t RSServiceToRenderConnectionProxy::NotifyScreenPropertyChangedInfoToRender(const sptr<RSScreenProperty>& screenProperty)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteInterfaceToken(RSIServiceToRenderConnection::GetDescriptor())) {
        ROSEN_LOGE("dmulti_process RSServiceToRenderConnectionProxy::NotifyScreenConnectInfoToRender: WriteInterfaceToken failed");
        return -1;
    }
    if (!data.WriteParcelable(screenProperty.GetRefPtr())) {
        ROSEN_LOGE("dmulti_process RSServiceToRenderConnectionProxy::NotifyScreenConnectInfoToRender: WriteParcelable failed");
        return -1;
    }
    uint32_t code = static_cast<uint32_t>(RSIServiceToRenderConnectionInterfaceCode::NOTIFY_SCREEN_PROPERTY_CHANGED_INFO_TO_RENDER);
    int32_t err = Remote()->SendRequest(code, data, reply, option);
    if (err != NO_ERROR) {
        ROSEN_LOGE("dmulti_process %{public}s: SendRquest failed, err is %{public}d", __func__, err);
        return -1;
    }
    auto replyMessage = reply.ReadInt32();
    RS_LOGI("dmult_process RSServiceToRenderConnectionProxy::NotifyScreenConnectInfoToRender reply received successfully");
    return replyMessage;
}

void RSServiceToRenderConnectionProxy::DoDump(std::unordered_set<std::u16string> &argSets)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    std::vector<std::u16string> args(argSets.begin(), argSets.end());
    if (!data.WriteString16Vector(args)) {
        ROSEN_LOGE("RSServiceToRenderConnectionProxy::DoDump: WriteString16Vector failed");
        return;
    }

    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSIServiceToRenderConnectionInterfaceCode::DFX_DUMP);
    int32_t err = Remote()->SendRequest(code, data, reply, option);
    if (err != NO_ERROR) {
        ROSEN_LOGE("dmulti_process %{public}s: SendRquest failed, err is %{public}d", __func__, err);
        return;
    }
}

int32_t RSServiceToRenderConnectionProxy::GetPidGpuMemoryInMB(pid_t pid, float& gpuMemInMB)
{
    MessageParcel data;
    if (!data.WriteInterfaceToken(RSIServiceToRenderConnection::GetDescriptor())) {
        return RS_CONNECTION_ERROR;
    }
    if (!data.WriteInt32(pid)) {
        return WRITE_PARCEL_ERR;
    }

    MessageOption option;
    MessageParcel reply;
    option.SetFlags(MessageOption::TF_SYNC);
    uint32_t code = static_cast<uint32_t>(RSIServiceToRenderConnectionInterfaceCode::GET_PID_GPU_MEMORY_IN_MB);
    int32_t err = Remote()->SendRequest(code, data, reply, option);
    if (err != NO_ERROR) {
        return err;
    }
    if (!reply.ReadFloat(gpuMemInMB)) {
        return READ_PARCEL_ERR;
    }

    return err;
}

ErrCode RSServiceToRenderConnectionProxy::RepaintEverything()
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    option.SetFlags(MessageOption::TF_SYNC);
    if (!data.WriteInterfaceToken(RSIServiceToRenderConnection::GetDescriptor())) {
        ROSEN_LOGE("RSServiceToRenderConnectionProxy::RepaintEverything: WriteInterfaceToken failed.");
        return ERR_INVALID_VALUE;
    }

    uint32_t code = static_cast<uint32_t>(RSIServiceToRenderConnectionInterfaceCode::REPAINT_EVERYTHING);
    int32_t err = Remote()->SendRequest(code, data, reply, option);
    if (err != NO_ERROR) {
        ROSEN_LOGE(
            "dmulti_process RSServiceToRenderConnectionProxy::RepaintEverything: SendRequest failed, err is %{public}d.",
            err);
        return ERR_INVALID_VALUE;
    }
    auto replyMessage = reply.ReadInt32();
    RS_LOGI("dmulti_process RSServiceToRenderConnectionProxy::RepaintEverything reply received successfully msg: %{public}d", replyMessage);
    return replyMessage;
}
} // namespace Rosen
} // namespace OHOS