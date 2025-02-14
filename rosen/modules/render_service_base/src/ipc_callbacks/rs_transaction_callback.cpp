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
    :onCompletedCallback_(funcs.onCompleted),
    cleanCacheCallback_(funcs.cleanCache),
    goBackgroundCallback_(funcs.goBackground)
{}

int32_t RSDefaultTransactionCallback::OnCompleted(const OnCompletedRet& ret)
{
    if (onCompletedCallback_) {
        return std::invoke(onCompletedCallback_, ret);
    }
    return 0;
}

int32_t RSDefaultTransactionCallback::CleanCache(const CleanCacheRet& ret)
{
    if (cleanCacheCallback_) {
        return std::invoke(cleanCacheCallback_, ret);
    }
    return 0;
}

int32_t RSDefaultTransactionCallback::GoBackground(uint64_t queueId)
{
    if (goBackgroundCallback_) {
        return std::invoke(goBackgroundCallback_, queueId);
    }
    return 0;
}

sptr<IRemoteObject> RSDefaultTransactionCallback::AsObject()
{
    return nullptr;
}
} // namespace Rosen
} // namespace OHOS
