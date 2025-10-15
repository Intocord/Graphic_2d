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

#include "gfx/dump/rs_dump_manager.h"
#include "rs_render_to_service_connection_stub.h"

#include "rs_irender_to_service_connection_ipc_interface_code.h"
#include "rs_profiler.h"
#include "rs_trace.h"

#include "platform/common/rs_log.h"

#undef LOG_TAG
#define LOG_TAG "RSRenderToServiceConnectionStub"

namespace OHOS {
namespace Rosen {
int RSRenderToServiceConnectionStub::OnRemoteRequest(
    uint32_t code, MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int ret = ERR_NONE;
    switch (code) {
        case static_cast<uint32_t>(RSIRenderToServiceConnectionInterfaceCode::NOTIFY_RENDER_PROCESS_READY): {
            int32_t result = NotifyRenderProcessInitFinished();
            reply.WriteInt32(result);
            break;
        }
        case static_cast<uint32_t>(RSIRenderToServiceConnectionInterfaceCode::REPLY_DUMP_RESULT_TO_SERVICE): {
            int32_t size;
            if (!data.ReadInt32(size)) {
                RS_LOGE("RSIRenderToServiceConnectionInterfaceCode::REPLY_DUMP_RESULT_TO_SERVICE readSize failed.");
                break;
            }
            char *dataPtr = RSDumpManager::GetInstance().ReadAshmemDataFromParcel(data, size);
            std::string dumpString = dataPtr != nullptr ? 
                std::string(static_cast<const char*>(dataPtr), size) : "";
            ReplyDumpResultToService(dumpString);
            break;
        }
        case static_cast<uint32_t>(RSIRenderToServiceConnectionInterfaceCode::NOTIFY_PROCESS_FRAME_RATE): {
            auto timestamp = data.ReadUint64();
            auto vsyncId = data.ReadUint64();
            auto processToServiceInfo = sptr<HgmProcessToServiceInfo>(data.ReadParcelable<HgmProcessToServiceInfo>());
            auto size = data.ReadUint32();
            std::unordered_set<ScreenId> screenIds;
            for (auto i = 0; i < size; ++i) {
                screenIds.insert(data.ReadUint64());
            }
            auto serviceToProcessInfo = NotifyRenderServiceProcessHgmFrameRate(timestamp, vsyncId, screenIds, processToServiceInfo);
            reply.WriteParcelable(serviceToProcessInfo.GetRefPtr());
            break;
        }
        default:
            return IPCObjectStub::OnRemoteRequest(code, data, reply, option);
    }
    return ret;
}

} // namespace Rosen
} // namespace OHOS