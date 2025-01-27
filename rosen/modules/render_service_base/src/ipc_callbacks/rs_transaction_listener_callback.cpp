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

#include "ipc_callbacks/rs_transaction_listener_callback.h"
#include "platform/common/rs_log.h"

namespace OHOS {
namespace Rosen {
RSDefaultTransactionListenerCallback::RSDefaultTransactionCallback(sptr<IBufferConsumerListener> transactionListener)
    :transactionListener_(transactionListener)
    // 方案二
    // :onBufferAvailabledCallbackFunc_(funcs.OnBufferAvailabledCallbackFunc),
    // onTunnelHandleChangeCallbackFunc_(funcs.OnTunnelHandleChangeCallbackFunc),
    // onGoBackgroundCallbackFunc_(funcs.OnGoBackgroundCallbackFunc),
    // onCleanCacheCallbackFunc_(funcs.OnCleanCacheCallbackFunc),
    // onTransformChangeCallbackFunc_(funcs.OnTransformChangeCallbackFunc)
{
}

void RSDefaultTransactionListenerCallback::OnBufferAvailable()
{
    if (transactionListener_) {
        std::invoke(transactionListener_->OnBufferAvailable());
    }
    
}

void RSDefaultTransactionListenerCallback::OnTunnelHandleChange()
{
    if (transactionListener_) {
        std::invoke(transactionListener_->OnTunnelHandleChange());
    }
}

void RSDefaultTransactionListenerCallback::OnGoBackground()
{
    if (transactionListener_) {
        return std::invoke(transactionListener_->OnGoBackground());
    }
}

void RSDefaultTransactionListenerCallback::OnCleanCache()
{
    if (transactionListener_) {
        return std::invoke(transactionListener_->OnCleanCache());
    }
    return GSERROR_OK;
}

void RSDefaultTransactionListenerCallback::OnTransformChange()
{
    if (transactionListener_) {
        return std::invoke(transactionListener_->OnTransformChange());
    }
    return GSERROR_OK;
}

sptr<IRemoteObject> RSDefaultTransactionListenerCallback::AsObject()
{
    return nullptr;
}
} // namespace Rosen
} // namespace OHOS
