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

namespace OHOS {
namespace Rosen {
RSTransactionCallbackProxy::RSSurfaceBufferCallbackProxy(const sptr<IRemoteObject>& impl)
    : IRemoteProxy<RSITransactionCallback>(impl)
{
}

GSError RSTransactionCallbackProxy::OnCompleted(uint32_t bufferSeqNum, sptr<SyncFence> releaseFence)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSISurfaceBufferCallback::GetDescriptor())) {
        ROSEN_LOGE("RSTransactionCallbackProxy::OnCompleted data.WriteInterfaceToken error");
        return GSERROR_BINDER;
    }
    if (!data.WriteInt32Vector(bufferSeqNum)) {
        ROSEN_LOGE("RSTransactionCallbackProxy::OnCompleted write bufferSeqNum error");
        return GSERROR_BINDER;
    }
    if (!releaseFence->WriteToMessageParcel(data)) {
        ROSEN_LOGE("RSTransactionCallbackProxy::OnCompleted write releaseFence error");
        return GSERROR_BINDER;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSISurfaceBufferCallbackInterfaceCode::OnCompleted);
    int32_t error = Remote()->SendRequest(code, data, reply, option);
    if (error != NO_ERROR) {
        ROSEN_LOGE("RSTransactionCallbackProxy::OnCompleted Remote()->SendRequest() error");
        return error;
    }
    return GSERROR_OK;
}

GSError RSTransactionCallbackProxy::CleanCache(bool isCleanAll)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSISurfaceBufferCallback::GetDescriptor())) {
        ROSEN_LOGE("RSTransactionCallbackProxy::CleanCache data.WriteInterfaceToken error");
        return GSERROR_BINDER;
    }
    if (!data.WriteInt32Vector(isCleanAll)) {
        ROSEN_LOGE("RSTransactionCallbackProxy::CleanCache write bufferSeqNum error");
        return GSERROR_BINDER;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSISurfaceBufferCallbackInterfaceCode::CLEAN_CACHE);
    int32_t error = Remote()->SendRequest(code, data, reply, option);
    if (error != NO_ERROR) {
        ROSEN_LOGE("RSTransactionCallbackProxy::CleanCache Remote()->SendRequest() error");
        return error;
    }
    return GSERROR_OK;
}

GSError RSTransactionCallbackProxy::GoBackground()
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSISurfaceBufferCallback::GetDescriptor())) {
        ROSEN_LOGE("RSTransactionCallbackProxy::GoBackground data.WriteInterfaceToken error");
        return GSERROR_BINDER;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSISurfaceBufferCallbackInterfaceCode::GO_BACKGROUND);
    int32_t error = Remote()->SendRequest(code, data, reply, option);
    if (error != NO_ERROR) {
        ROSEN_LOGE("RSTransactionCallbackProxy::GoBackground Remote()->SendRequest() error");
        return error;
    }
    return GSERROR_OK;
}
} // namespace Rosen
} // namespace OHOS
