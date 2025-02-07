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

#include "ipc_callbacks/rs_transaction_callback.h"
#include "platform/common/rs_log.h"

namespace OHOS {
namespace Rosen {
RSDefaultTransactionCallback::RSDefaultTransactionCallback(TransactionCallbackFuncs funcs)
    :onCompletedCallback_(funcs.OnCompletedCallback),
    cleanCacheCallback_(funcs.CleanCacheCallback),
    goBackgroundCallback_(funcs.GoBackgroundCallback),
    registerTransactionListenerCallback_(RegisterTransactionListenerCallbackFunc)
{
}

GSError RSDefaultTransactionCallback::OnCompleted(int32_t bufferSeqNum, sptr<SyncFence> syncFence)
{
    if (onCompletedCallback_) {
        return std::invoke(onCompletedCallback_, bufferSeqNum, syncFence);
    }
    return GSERROR_OK;
}

GSError RSDefaultTransactionCallback::CleanCache(bool isCleanAll)
{
    if (afterAcquireBufferCallback_) {
        return std::invoke(afterAcquireBufferCallback_, isCleanAll);
    }
    return GSERROR_OK;
}

GSError RSDefaultTransactionCallback::GoBackground()
{
    if (afterAcquireBufferCallback_) {
        return std::invoke(afterAcquireBufferCallback_, isCleanAll);
    }
    return GSERROR_OK;
}

GSError RSDefaultTransactionCallback::RegisterTransactionListener(
    sptr<IBufferConsumerListener> transactionListener)
{
    if (afterAcquireBufferCallback_) {
        return std::invoke(afterAcquireBufferCallback_, isCleanAll);
    }
    return GSERROR_OK;
}

sptr<IRemoteObject> RSDefaultTransactionCallback::AsObject()
{
    return nullptr;
}
} // namespace Rosen
} // namespace OHOS
