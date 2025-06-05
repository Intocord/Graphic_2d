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

#include "rs_transaction_callback_stub,h"
#include "platform/common/rs_log.h"

namespace OHOS {
    namespace Rosen {
    int RSTransactionCallbackStub::OnRemoteRequest(
        uint32_t code, MessageParcel& data, MessageParcel& reply, MessageOption& option)
    {
        auto token = data.ReadInterfaceToken();
        if (token != RSITransactionDataCallback::GetDescriptor()) {
            ROSEN_LOGE("    int RSTransactionCallbackStub: token error");
            return ERR_INVALID_STATE;
        }
        int ret = ERR_NONE;
        switch (code) {
            case static_cast<uint32_t>(RSITransactionCallbackInterfaceCode::ON_COMPLETED): {
                OnCompletedRet ret;
                auto readRet = data.ReadUint64(ret.queueId);
                readRet = readRet && data.ReadUint32(ret.bufferSeqNum);
                ret.releaseFence = SyncFence::ReadFromMessageParcel(data);
                ret.isActiveGame = data.ReadBool();
                readRet = readRet && (ret.releaseFence != nullptr);
                if (!readRet) {
                    ROSEN_LOGE("RSTransactionCallbackStub: read remote data error");
                    break;
                }
                int32_t err = OnCompleted(ret);
                reply.WriteInt32(err);
                break;
            }
            case static_cast<uint32_t>(RSITransactionCallbackInterfaceCode::CLEAN_CACHE): {
                CleanCacheRet ret;
                auto readRet = data.ReadBool(ret.isCleanAll);
                if (!readRet) {
                    ROSEN_LOGE("RSTransactionCallbackStub: read remote data error");
                    break;
                }
                int32_t err = CleanCache(ret);
                reply.WriteInt32(err);
                break;
            }
            case static_cast<uint32_t>(RSITransactionCallbackInterfaceCode::ON_BACKGROUND): {
                Uint64_t queueId;
                auto readRet = data.ReadUint64(queueId);
                if (!readRet) {
                    ROSEN_LOGE("RSTransactionDataCallbackStub: read remote data error");
                    break;
                }
                int32_t err = GoBackground(ret);
                reply.WriteInt32(err);
                break;
            }
            case static_cast<uint32_t>(RSITransactionCallbackInterfaceCode::ON_DROPBUFFERS): {
                OnDropBuffersRet ret;
                auto readRet = data.ReadUint64(ret.queueId);
                uint32_t num = 0;
                readRet = readRet && data.ReadUint32(num);
                for (uint32_t i = 0; i < num; ++i) {
                    uint32_t bufferId;
                    readRet = readRet && data.ReadUint32(bufferId);
                    ret.bufferSeqNums.push_back(bufferId);
                }
                int32_t err = OnDropBuffers(ret);
                reply.WriteInt32(err);
                break;
            }
            case static_cast<uint32_t>(RSITransactionCallbackInterfaceCode::SET_DEFAULT_WIDTH_AND_HEIGHT): {
                OnSetDefaultWidthAndHeightRet ret;
                if (!data.ReadUint64(ret.queueId) || !data.ReadInt32(ret.width) || !data.ReadInt32(ret.height)) {
                    ROSEN_LOGW("RSITransactionCallbackInterfaceCode SetDefaultWidthAndHeight Read failed");
                }
                int32_t err = SetDefaultWidthAndHeight(ret);
                reply.WriteInt32(err);
                break;
            }
            case static_cast<uint32_t>(RSITransactionCallbackInterfaceCode::ON_SURFACE_DUMP): {
                OnSurfaceDumpRet ret;
                data.ReadUint64(ret.queueId);
                int32_t err = OnSurfaceDump(ret);
                reply.WriteInt32(err);
                reply.WriteString(ret.dumpString);
                break;
            }
            default: {
                ROSEN_LOGE("RSTransactionCallbackStub: unhandled enumeration value");
                ret = IPCObjectStub::OnRemoteRequest(code, data, reply, option);
                break;
            }
        }
    
        return ret;
    }
    } // namespace Rosen
    } // namespace OHOS
    