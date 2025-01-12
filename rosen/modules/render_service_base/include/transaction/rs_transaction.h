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

#ifndef ROSEN_RENDER_SERVICE_BASE_RS_TRANSACTION_H
#define ROSEN_RENDER_SERVICE_BASE_RS_TRANSACTION_H

#include <mutex>
#include <vector>

#include <parcel.h>

namespace OHOS {
namespace Rosen {
class RSB_EXPORT RSTransaction : public Parcelable {
public:
    RSTransaction() = default;
    ~RSTransaction() = default;

private:
    sptr<SurfaceBuffer> buffer_;
    int32_t bufferSeqNum_;
    int32_t fence_;
    int32_t scaleMode_;
    int32_t colorSpace_;
    Rect damage_;
    int64_t presentTimestamp_;
};


class RSB_EXPORT RSTransactionManager : public Parcelable {
public:
    RSTransactionManager(sprt<RSITransactionCallback> transactionCallback_);
    ~RSTransactionManager() override;
    void QueueTransaction(sptr<RSTransaction> transaction);
    sptr<RSTransaction> DequeueTransaction();
    sptr<RSTransaction> FindTransaction(int32_t bufferSeqNum);
    void ClearTransactionQueue();
    void RemoveTransaction(int32_t bufferSeqNum);
    GSError OnCompleted(int32_t bufferSeqNum);
    GSError RegisterTransactionListener(sptr<IBufferConsumerListener> transactionListener);
    uint32_t GetTransactionQueueSize();
    GSError CleanCache(bool isCleanAll);
    GSError GoBackground();
private:
    std::mutex mutex_;
    int64_t uniqueId_ = 0;
    uint32_t maxQueueSize_ = 5;
    sptr<IBufferConsumerListener> transactionListener_ = nullptr;
    std::vector<sptr<RSTransaction>> pendingTransactionQueue_;
    sptr<RSITransactionCallback> transactionCallback_ = nullptr;
};
} // namespace Rosen
} // namespace OHOS

#endif // ROSEN_RENDER_SERVICE_BASE_RS_TRANSACTION_H
