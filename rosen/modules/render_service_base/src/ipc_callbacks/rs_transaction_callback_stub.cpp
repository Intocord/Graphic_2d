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

#include "rs_transaction_callback_stub.h"
#include "platform/common/rs_log.h"

namespace OHOS {
namespace Rosen {
int RSTransactionCallbackStub::OnRemoteRequest(uint32_t code, MessageParcel& data, MessageParcel& reply,
                                               MessageOption& option)
{
    auto token = data.ReadInterfaceToken();
    if (token != RSITransactionCallback::GetDescriptor()) {
        ROSEN_LOGE("RSTransactionCallbackStub: token ERR_INVALID_STATE");
        return ERR_INVALID_STATE;
    }
    int ret = ERR_NONE;
    switch (code) {
        case static_cast<uint32_t>(RSITransactionCallbackInterfaceCode::ON_COMPLETED): {
            int32_t bufferSeqNum;
            int32_t syncFence;
            auto readRet = data.ReadInt32(bufferSeqNum);
            readRet = readRet && data.ReadInt32(syncFence);
            readRet = readRet && data.ReadUInt8Vector(&ret.isRenderedFlags);
            readRet = readRet && data.ReadBool(ret.isUniRender);
            uint64_t releaseFenceVecSize = {};
            constexpr uint64_t MAX_RELEASE_FENCE_VEC_SIZE = 32;
            readRet = readRet && data.ReadUint64(releaseFenceVecSize);
            if (releaseFenceVecSize > MAX_RELEASE_FENCE_VEC_SIZE) {
                ROSEN_LOGE("RSTransactionCallbackStub releaseFenceVecSize exceeds limits");
                return ERR_INVALID_DATA;
            }
            ret.releaseFences.reserve(releaseFenceVecSize);
            for (uint64_t idx = 0; idx < releaseFenceVecSize; ++idx) {
                auto fence = SyncFence::ReadFromMessageParcel(data);
                ret.releaseFences.emplace_back(fence);
                readRet = readRet && (!!fence);
            }
            if (!readRet) {
                ROSEN_LOGE("RSTransactionCallbackStub Read Remote Data ERROR");
            }
            GSError ret = OnCompleted(ret);
            reply.WriteInt32(ret);
            break;
        }
        case static_cast<uint32_t>(RSITransactionCallbackInterfaceCode::CLEAN_CACHE) : {
            bool isCleanAll;
            auto readRet = data.ReadBool(isCleanAll);
            if (!readRet) {
                ROSEN_LOGE("RSTransactionCallbackStub Read Remote Data ERROR");
            }
            GSError ret = CleanCache(isCleanAll);
            reply.WriteInt32(ret);
            break;
        }
        case static_cast<uint32_t>(RSITransactionCallbackInterfaceCode::GO_BACKGROUND) : {
            GSError ret = GoBackground();
            reply.WriteInt32(ret);
            break;
        }
        case static_cast<uint32_t>(RSITransactionCallbackInterfaceCode::REGISTER_TRANSACTION_LISTENER) : {
            auto remoteObject = data.ReadRemoteObject();
            if (remoteObject == nullptr) {
                ret = ERR_NULL_OBJECT;
                RS_LOGE("RSTransactionCallbackStub transactionListenerCallback == nullptr");
                break;
            }
            sptr<RSITransactionListenerCallback> transactionListenerCallback =
                iface_cast<RSITransactionListenerCallback>(remoteObject);
            if (transactionListenerCallback == nullptr) {
                ret = ERR_NULL_OBJECT;
                RS_LOGE("RSTransactionCallbackStub transactionListenerCallback cast error");
                break;
            }
            RegisterSurfaceBufferCallback(pid, uid, callback);
            GSError ret = RegisterTransactionListener();
            
            reply.WriteInt32(ret);
            break;
        }
        default: {
            ROSEN_LOGE("RSTransactionCallbackStub: Unhandled enumeration value");
            ret = IPCObjectStub::OnRemoteRequest(code, data, reply, option);
            break;
        }
    }

    return ret;
}
} // namespace Rosen
} // namespace OHOS
