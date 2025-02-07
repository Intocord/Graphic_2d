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

#ifndef ROSEN_RENDER_SERVICE_BASE_ITRANSACTION_CALLBACK_H
#define ROSEN_RENDER_SERVICE_BASE_ITRANSACTION_CALLBACK_H

#include <vector>
#include <iremote_broker.h>

#ifdef ROSEN_OHOS
#include "sync_fence.h"
#endif
#include "common/rs_common_def.h"

namespace OHOS {
namespace Rosen {

class RSITransactionCallback : public IRemoteBroker {
public:
    DECLARE_INTERFACE_DESCRIPTOR(u"ohos.rosen.TransactionCallback");

    RSISurfaceBufferCallback() = default;
    virtual ~RSISurfaceBufferCallback() noexcept = default;

    virtual GSError OnCompleted(uint32_t bufferSeqNum, sptr<SyncFence> releaseFence) = 0;
    virtual GSError CleanCache(bool isCleanAll) = 0;
    virtual GSError GoBackground() = 0;
};

using OnCompletedCallback = std::function<GSError(uint32_t bufferSeqNum, sptr<SyncFence> releaseFence)>;
using CleanCacheCallback = std::function<GSError(bool isCleanAll)>;
using GoBackgroundCallback = std::function<GSError()>;
using RegisterTransactionListenerCallback = std::function<GSError(sptr<IBufferConsumerListener> transactionListener)>;
struct TransactionCallbackFuncs {
    OnCompletedCallback;
    CleanCacheCallback;
    GoBackgroundCallback;
    RegisterTransactionListenerCallback;
}

class RSB_EXPORT RSDefaultTransactionCallback : public RSITransactionCallback {
public:
    RSDefaultTransactionCallback(TransactionCallbackFuncs funcs);
    ~RSDefaultTransactionCallback() noexcept override = default;

    GSError OnCompleted(uint32_t bufferSeqNum, sptr<SyncFence> releaseFence) override;
    GSError CleanCache(bool isCleanAll) override;
    GSError GoBackground() override;
    sptr<IRemoteObject> AsObject() override;
private:
    OnCompletedCallback onCompletedCallback_;
    CleanCacheCallback cleanCacheCallback_;
    GoBackgroundCallback goBackgroundCallback_;
    RegisterTransactionListenerCallback registerTransactionListenerCallback_;
};
} // namespace Rosen
} // namespace OHOS

#endif // ROSEN_RENDER_SERVICE_BASE_ITRANSACTION_CALLBACK_H
