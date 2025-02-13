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

struct OnCompletedRet {
    uint64_t queueId;
    uint32_t bufferSeqNum;
#ifdef ROSEN_OHOS
    sptr<SyncFence> releaseFence;
#endif
};

struct CleanCacheRet {
    uint64_t queueId;
    bool isCleanAll;
};


class RSITransactionCallback : public IRemoteBroker {
public:
    DECLARE_INTERFACE_DESCRIPTOR(u"ohos.rosen.TransactionCallback");

    RSITransactionCallback() = default;
    virtual ~RSITransactionCallback() noexcept = default;

    virtual int32_t OnCompleted(const OnCompletedRet& ret) = 0;
    virtual int32_t CleanCache(const CleanCacheRet& ret) = 0;
    virtual int32_t GoBackground(uint64_t queueId) = 0;
};

using OnCompletedCallback = std::function<int32_t(uint32_t bufferSeqNum, sptr<SyncFence> releaseFence)>;
using CleanCacheCallback = std::function<int32_t(bool isCleanAll)>;
using GoBackgroundCallback = std::function<int32_t()>;

struct TransactionCallbackFuncs {
    OnCompletedCallback onCompleted;
    CleanCacheCallback cleanCache;
    GoBackgroundCallback goBackground;
};

class RSB_EXPORT RSDefaultTransactionCallback : public RSITransactionCallback {
public:
    RSDefaultTransactionCallback(TransactionCallbackFuncs funcs);
    ~RSDefaultTransactionCallback() noexcept override = default;

    int32_t OnCompleted(const OnCompletedRet& ret) override;
    int32_t CleanCache(const CleanCacheRet& ret) override;
    int32_t GoBackground(uint64_t queueId) override;
    sptr<IRemoteObject> AsObject() override;
private:
    std::function<int32_t(uint32_t bufferSeqNum, sptr<SyncFence> releaseFence)> onCompletedCallback_;
    std::function<int32_t(bool isCleanAll)> cleanCacheCallback_;
    std::function<int32_t()> goBackgroundCallback_;
};
} // namespace Rosen
} // namespace OHOS

#endif // ROSEN_RENDER_SERVICE_BASE_ITRANSACTION_CALLBACK_H
