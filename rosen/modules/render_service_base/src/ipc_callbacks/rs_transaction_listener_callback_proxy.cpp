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

#include "rs_transaction_listener_callback_proxy.h"
#include <message_option.h>
#include <message_parcel.h>
#include "platform/common/rs_log.h"

namespace OHOS {
namespace Rosen {
RSTransactionListenerCallbackProxy::RSSurfaceBufferCallbackProxy(const sptr<IRemoteObject>& impl)
    : IRemoteProxy<RSITransactionListenerCallback>(impl)
{
}

void RSTransactionListenerCallbackProxy::OnBufferAvailable(uint32_t bufferSeqNum, int32_t releaseFence)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

}

void RSTransactionListenerCallbackProxy::OnTunnelHandleChange()
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

}

void RSTransactionListenerCallbackProxy::OnGoBackground()
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;

}

void RSTransactionListenerCallbackProxy::OnCleanCache()
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
}

void RSTransactionListenerCallbackProxy::OnTransformChange()
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
}
} // namespace Rosen
} // namespace OHOS
