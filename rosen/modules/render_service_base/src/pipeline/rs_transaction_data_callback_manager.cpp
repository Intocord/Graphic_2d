/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "ipc_callbacks/rs_transaction_data_callback.h"
#include "pipeline/rs_transaction_data_callback_manager.h"
#include "platform/common/rs_log.h"

namespace OHOS {
namespace Rosen {
RSTransactionDataCallbackManager& RSTransactionDataCallbackManager::Instance()
{
    static RSTransactionDataCallbackManager mgr;
    return mgr;
}

void RSTransactionDataCallbackManager::RegisterTransactionDataCallback(
    uint64_t timeStamp, sptr<RSITransactionDataCallback> callback)
{
    if(!PushTransactionDataCallback(timeStamp, callback)) {
        RS_LOGE("RegisterTransactionDataCallback register callback err");
    }
}

void RSTransactionDataCallbackManager::TriggerTransactionDataCallback(uint64_t timeStamp)
{
    if (auto callback = PopTransactionDataCallback(timeStamp)) {
        callback->OnAfterProcess(timeStamp);
    } else {
        RS_LOGE("RegisterTransactionDataCallback trigger callback err");
    }
}

bool RSTransactionDataCallbackManager::PushTransactionDataCallback(
    uint64_t timeStamp, sptr<RSITransactionDataCallback> callback)
{
    std::lock_guard<std::mutex> lock { transactionDataCbMutex_ };
    if (transactionDataCallbacks_.find(timeStamp) == std::end(transactionDataCallbacks_)) {
        transactionDataCallbacks_.emplace(timeStamp, callback);
        return true;
    }
    return false;
}

sptr<RSITransactionDataCallback> RSTransactionDataCallbackManager::PopTransactionDataCallback(
    uint64_t timeStamp)
{
    std::lock_guard<std::mutex> lock { transactionDataCbMutex_ };
    if (auto iter = transactionDataCallbacks_.find(timeStamp); iter != std::end(transactionDataCallbacks_)) {
        auto callback = iter->second;
        transactionDataCallbacks_.erase(iter);
        return callback;
    }
    return nullptr;
}
} // namespace Rosen
} // namespace OHOS