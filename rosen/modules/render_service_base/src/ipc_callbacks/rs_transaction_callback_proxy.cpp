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

void RSTransactionCallbackProxy::OnCompleted(uint32_t bufferSeqNum, int32_t releaseFence)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSISurfaceBufferCallback::GetDescriptor())) {
        ROSEN_LOGE("RSTransactionCallbackProxy::OnCompleted data.WriteInterfaceToken error");
        return;
    }
    if (!data.WriteInt32Vector(bufferSeqNum)) {
        ROSEN_LOGE("RSTransactionCallbackProxy::OnCompleted write bufferSeqNum error");
        return;
    }
    if (!data.WriteInt32Vector(releaseFence)) {
        ROSEN_LOGE("RSTransactionCallbackProxy::OnCompleted write releaseFence error");
        return;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSISurfaceBufferCallbackInterfaceCode::OnCompleted);
    int32_t err = Remote()->SendRequest(code, data, reply, option);
    if (err != NO_ERROR) {
        ROSEN_LOGE("RSTransactionCallbackProxy::OnCompleted Remote()->SendRequest() error");
    }
}

void RSTransactionCallbackProxy::CleanCache(bool isCleanAll)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSISurfaceBufferCallback::GetDescriptor())) {
        ROSEN_LOGE("RSTransactionCallbackProxy::CleanCache data.WriteInterfaceToken error");
        return;
    }
    if (!data.WriteInt32Vector(isCleanAll)) {
        ROSEN_LOGE("RSTransactionCallbackProxy::CleanCache write bufferSeqNum error");
        return;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSISurfaceBufferCallbackInterfaceCode::CLEAN_CACHE);
    int32_t err = Remote()->SendRequest(code, data, reply, option);
    if (err != NO_ERROR) {
        ROSEN_LOGE("RSTransactionCallbackProxy::CleanCache Remote()->SendRequest() error");
    }
}

void RSTransactionCallbackProxy::GoBackground()
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(RSISurfaceBufferCallback::GetDescriptor())) {
        ROSEN_LOGE("RSTransactionCallbackProxy::GoBackground data.WriteInterfaceToken error");
        return;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSISurfaceBufferCallbackInterfaceCode::GO_BACKGROUND);
    int32_t err = Remote()->SendRequest(code, data, reply, option);
    if (err != NO_ERROR) {
        ROSEN_LOGE("RSTransactionCallbackProxy::GoBackground Remote()->SendRequest() error");
    }
}

void RSTransactionCallbackProxy::RegisterTransactionListener(
        sptr<RSITransactionListenerCallback> transactionListenerCallback)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteRemoteObject(transactionListenerCallback->AsObject())) {
        ROSEN_LOGE("RSTransactionCallbackProxy::RegisterTransactionListener: write RemoteObject val err.");
        return;
    }
    option.SetFlags(MessageOption::TF_ASYNC);
    uint32_t code = static_cast<uint32_t>(RSITransactionCallbackInterfaceCode::REGISTER_TRANSACTION_LISTENER);
    int32_t err = Remote()->SendRequest(code, data, reply, option);
    if (err != NO_ERROR) {
        ROSEN_LOGE("RSTransactionCallbackProxy::RegisterTransactionListener Remote()->SendRequest() error");
    }
}
} // namespace Rosen
} // namespace OHOS
