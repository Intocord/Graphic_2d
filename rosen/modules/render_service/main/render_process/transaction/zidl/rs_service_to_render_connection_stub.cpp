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

#include "rs_service_to_render_connection_stub.h"
#include "rs_iservice_to_render_connection_ipc_interface_code.h"
#include "rs_profiler.h"

#include "common/rs_xcollie.h"
#include "platform/common/rs_log.h"

#undef LOG_TAG
#define LOG_TAG "RSServiceToRenderConnectionStub"

namespace OHOS {
namespace Rosen {
constexpr uint32_t MAX_PID_SIZE_NUMBER = 100000;
static void TypefaceXcollieCallback(void* arg)
{
    if (arg) {
        bool* isTrigger = static_cast<bool*>(arg);
        *isTrigger = true;
    }
}

int RSServiceToRenderConnectionStub::OnRemoteRequest(
    uint32_t code, MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int ret = ERR_NONE;
    switch (code) {
        case static_cast<uint32_t>(RSIServiceToRenderConnectionInterfaceCode::NOTIFY_SCREEN_CONNECT_INFO_TO_RENDER): {
            auto interfaceToken = data.ReadInterfaceToken();
            if (interfaceToken != RSIServiceToRenderConnection::GetDescriptor()) {
                RS_LOGE("RSRenderServiceStub::CREATE_CONNECTION Read interfaceToken failed!");
                ret = ERR_INVALID_DATA;
                break;
            }
            auto screenProperty = sptr<RSScreenProperty>(data.ReadParcelable<RSScreenProperty>());
            bool hasComposerConn = data.ReadBool();
            sptr<IRSRenderToComposerConnection> composerConn = nullptr;
            if (hasComposerConn) {
                auto remoteObj = data.ReadRemoteObject();
                composerConn = iface_cast<IRSRenderToComposerConnection>(remoteObj);
            }
            auto replyMessage = NotifyScreenConnectInfoToRender(screenProperty, composerConn);
            reply.WriteInt32(replyMessage);
            break;
        }
        case static_cast<uint32_t>(RSIServiceToRenderConnectionInterfaceCode::NOTIFY_SCREEN_DISCONNECT_INFO_TO_RENDER): {
            auto interfaceToken = data.ReadInterfaceToken();
            if (interfaceToken != RSIServiceToRenderConnection::GetDescriptor()) {
                RS_LOGE("RSRenderServiceStub::CREATE_CONNECTION Read interfaceToken failed!");
                ret = ERR_INVALID_DATA;
                break;
            }
            auto screenId = data.ReadUint64();
            auto replyMessage = NotifyScreenDisconnectInfoToRender(screenId);
            reply.WriteInt32(replyMessage);
            break;
        }
        case static_cast<uint32_t>(RSIServiceToRenderConnectionInterfaceCode::NOTIFY_SCREEN_PROPERTY_CHANGED_INFO_TO_RENDER): {
            auto interfaceToken = data.ReadInterfaceToken();
            if (interfaceToken != RSIServiceToRenderConnection::GetDescriptor()) {
                RS_LOGE("RSRenderServiceStub::CREATE_CONNECTION Read interfaceToken failed!");
                ret = ERR_INVALID_DATA;
                break;
            }
            auto screenProperty = sptr<RSScreenProperty>(data.ReadParcelable<RSScreenProperty>());
            auto replyMessage = NotifyScreenPropertyChangedInfoToRender(screenProperty);
            reply.WriteInt32(replyMessage);
            break;
        }
        case static_cast<uint32_t>(RSIServiceToRenderConnectionInterfaceCode::DFX_DUMP): {
            std::vector<std::u16string> args;
            if (!data.ReadString16Vector(&args)) {
                RS_LOGE("RSRenderServiceStub::DFX_DUMP Read args failed!");
                ret = ERR_INVALID_DATA;
            }

            std::unordered_set<std::u16string> argSets;
            for (decltype(args.size()) index = 0; index < args.size(); ++index) {
                argSets.insert(args[index]);
            }
            break;
        }
        case static_cast<uint32_t>(RSIServiceToRenderConnectionInterfaceCode::HANDLE_HWC_PACKAGE_EVENT) : {
            auto interfaceToken = data.ReadInterfaceToken();
            if (interfaceToken != RSIServiceToRenderConnection::GetDescriptor()) {
                ret = ERR_INVALID_STATE;
                break;
            }
            uint32_t listSize{0};
            if (!data.ReadUint32(listSize)) {
                RS_LOGE("RSClientToServiceConnectionStub::NOTIFY_PACKAGE_EVENT Read listSize failed!");
                ret = ERR_INVALID_DATA;
                break;
            }
            const uint32_t MAX_LIST_SIZE = 50;
            if (listSize > MAX_LIST_SIZE) {
                ret = ERR_INVALID_STATE;
                break;
            }
            std::vector<std::string> packageList;
            bool errFlag{false};
            for (uint32_t i = 0; i < listSize; i++) {
                std::string package;
                if (!data.ReadString(package)) {
                    RS_LOGE("RSClientToServiceConnectionStub::NOTIFY_PACKAGE_EVENT Read package failed!");
                    errFlag = true;
                    break;
                }
                packageList.push_back(package);
            }
            if (errFlag) {
                ret = ERR_INVALID_DATA;
                break;
            }
            HandleHwcPackageEvent(listSize, packageList);
            break;
        }
        default:
            return IPCObjectStub::OnRemoteRequest(code, data, reply, option);
    }
    return ret;
}

bool RSServiceToRenderConnectionStub::ReadDataBaseRs(DataBaseRs& info, MessageParcel& data)
{
    if (!data.ReadInt32(info.appPid) || !data.ReadInt32(info.eventType) ||
        !data.ReadInt32(info.versionCode) || !data.ReadInt64(info.uniqueId) ||
        !data.ReadInt64(info.inputTime) || !data.ReadInt64(info.beginVsyncTime) ||
        !data.ReadInt64(info.endVsyncTime) || !data.ReadBool(info.isDisplayAnimator) ||
        !data.ReadString(info.sceneId) || !data.ReadString(info.versionName) ||
        !data.ReadString(info.bundleName) || !data.ReadString(info.processName) ||
        !data.ReadString(info.abilityName) ||!data.ReadString(info.pageUrl) ||
        !data.ReadString(info.sourceType) || !data.ReadString(info.note)) {
        RS_LOGE("RSServiceToRenderConnectionStub::ReadDataBaseRs Read parcel failed!");
        return false;
    }
    return true;
}

bool RSServiceToRenderConnectionStub::ReadAppInfo(AppInfo& info, MessageParcel& data)
{
    if (!data.ReadInt64(info.startTime)) {
        RS_LOGE("RSServiceToRenderConnectionStub::ReadAppInfo Read startTime failed!");
        return false;
    }
    if (!data.ReadInt64(info.endTime)) {
        RS_LOGE("RSServiceToRenderConnectionStub::ReadAppInfo Read endTime failed!");
        return false;
    }
    if (!data.ReadInt32(info.pid)) {
        RS_LOGE("RSServiceToRenderConnectionStub::ReadAppInfo Read pid failed!");
        return false;
    }
    if (!data.ReadString(info.versionName)) {
        RS_LOGE("RSServiceToRenderConnectionStub::ReadAppInfo Read versionName failed!");
        return false;
    }
    if (!data.ReadInt32(info.versionCode)) {
        RS_LOGE("RSServiceToRenderConnectionStub::ReadAppInfo Read versionCode failed!");
        return false;
    }
    if (!data.ReadString(info.bundleName)) {
        RS_LOGE("RSServiceToRenderConnectionStub::ReadAppInfo Read bundleName failed!");
        return false;
    }
    if (!data.ReadString(info.processName)) {
        RS_LOGE("RSServiceToRenderConnectionStub::ReadAppInfo Read processName failed!");
        return false;
    }
    return true;
}
} // namespace Rosen
} // namespace OHOS