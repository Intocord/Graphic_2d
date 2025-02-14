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

#include "rs_transaction_callback_proxy.h"
#include <message_option.h>
#include <message_parcel.h>
#include "platform/common/rs_log.h"
#include "graphic_common_c.h"

namespace OHOS {
namespace Rosen {
RSTransactionCallbackProxy::RSTransactionCallbackProxy(const sptr<IRemoteObject>& impl)
    : IRemoteProxy<RSITransactionCallback>(impl)
{
}

int32_t RSTransactionCallbackProxy::OnCompleted(const OnCompletedRet& ret)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSITransactionCallback::GetDescriptor())) {
        ROSEN_LOGE("RSTransactionCallbackProxy::OnCompleted data.WriteInterfaceToken error");
        return 1;
    }
    if (!data.WriteUint64(ret.queueId)) {
        ROSEN_LOGE("RSTransactionCallbackProxy::OnCompleted write queueId error");
        return 1;
    }
    if (!data.WriteUint32(ret.bufferSeqNum)) {
        ROSEN_LOGE("RSTransactionCallbackProxy::OnCompleted write bufferSeqNum error");
        return 1;
    }
    if (!ret.releaseFence->WriteToMessageParcel(data)) {
        ROSEN_LOGE("RSTransactionCallbackProxy::OnCompleted write releaseFence error");
        return 1;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSITransactionCallbackInterfaceCode::ON_COMPLETED);
    int32_t error = Remote()->SendRequest(code, data, reply, option);
    if (error != NO_ERROR) {
        ROSEN_LOGE("RSTransactionCallbackProxy::OnCompleted Remote()->SendRequest() error");
        return error;
    }
    return 0;
}

int32_t RSTransactionCallbackProxy::CleanCache(const CleanCacheRet& ret)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSITransactionCallback::GetDescriptor())) {
        ROSEN_LOGE("RSTransactionCallbackProxy::CleanCache data.WriteInterfaceToken error");
        return 1;
    }
    if (!data.WriteUint64(ret.queueId)) {
        ROSEN_LOGE("RSTransactionCallbackProxy::CleanCache write queueId error");
        return 1;
    }
    if (!data.WriteBool(ret.isCleanAll)) {
        ROSEN_LOGE("RSTransactionCallbackProxy::CleanCache write isCleanAll error");
        return 1;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSITransactionCallbackInterfaceCode::CLEAN_CACHE);
    int32_t error = Remote()->SendRequest(code, data, reply, option);
    if (error != NO_ERROR) {
        ROSEN_LOGE("RSTransactionCallbackProxy::CleanCache Remote()->SendRequest() error");
        return error;
    }
    return 0;
}

int32_t RSTransactionCallbackProxy::GoBackground(uint64_t queueId)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSITransactionCallback::GetDescriptor())) {
        ROSEN_LOGE("RSTransactionCallbackProxy::GoBackground data.WriteInterfaceToken error");
        return 1;
    }
    if (!data.WriteUint64(queueId)) {
        ROSEN_LOGE("RSTransactionCallbackProxy::CleanCache write queueId error");
        return 1;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSITransactionCallbackInterfaceCode::GO_BACKGROUND);
    int32_t error = Remote()->SendRequest(code, data, reply, option);
    if (error != NO_ERROR) {
        ROSEN_LOGE("RSTransactionCallbackProxy::GoBackground Remote()->SendRequest() error");
        return error;
    }
    return 0;
}
} // namespace Rosen
} // namespace OHOS
