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
#include "ipc_callbacks/rs_transaction_callback.h"
#include <surface.h>

namespace OHOS {
namespace Rosen {
namespace{
    constexpr uint32_t BUFFER_MATRIX_SIZE = 16;
}

class RSB_EXPORT Transaction : public RefBase {
public:
    Transaction() = default;

    Transaction(sptr<SurfaceBuffer>& buffer, sptr<SyncFence>& fence, const std::vector<Rect>& damages, int64_t uiTimestamp)
        : buffer_(buffer), bufferSeqNum_(buffer->GetSeqNum()), fence_(fence), damages_(damages),
        uiTimestamp_(uiTimestamp) {}

    ~Transaction() = default;
    sptr<SurfaceBuffer> GetBuffer() const
    {
        return buffer_;
    }

    uint32_t GetBufferSeqNum() const
    {
        return bufferSeqNum_;
    }

    sptr<SyncFence> GetFence() const
    {
        return fence_;
    }

    const std::vector<Rect>& GetDamages() const
    {
        return damages_;
    }

    int64_t GetUiTimestamp() const
    {
        return uiTimestamp_;
    }
    GSError WriteToMessageParcel(MessageParcel& parcel);
    static sptr<Transaction> ReadFromMessageParcel(MessageParcel& parcel);
private:
    static GSError ReadSurfaceBufferImpl(MessageParcel &parcel, uint32_t &sequence, sptr<SurfaceBuffer> &buffer,
    std::function<int(MessageParcel &parcel, std::function<int(Parcel &)>readFdDefaultFunc)> readSafeFdFunc = nullptr);
    GSError WriteSurfaceBufferImpl(MessageParcel &parcel, uint32_t sequence, const sptr<SurfaceBuffer> &buffer);

    sptr<SurfaceBuffer> buffer_ = nullptr;
    uint32_t bufferSeqNum_ = 0;
    sptr<SyncFence> fence_ = nullptr;
    std::vector<Rect> damages_;
    int64_t uiTimestamp_ = 0;
};

class RSB_EXPORT RSTransactionManager : public RefBase {
public:
    RSTransactionManager(uint64_t uniqueId, std::string name, uint32_t maxQueueSize,
                         sptr<RSITransactionCallback> transactionCallback,
                         sptr<IBufferConsumerListener> transactionListener);
    ~RSTransactionManager() override;
    void QueueTransaction(sptr<Transaction>& transaction);
    sptr<Transaction> DequeueTransaction();
    GSError DequeueTransaction(sptr<SurfaceBuffer>& buffer, sptr<SyncFence>& fence,
                                           int64_t &timestamp, std::vector<Rect> &damages);
    sptr<Transaction> FindTransaction(uint32_t bufferSeqNum);
    void ClearTransactionQueue();
    void RemoveTransaction(uint32_t bufferSeqNum);
    int32_t OnCompleted(uint32_t bufferSeqNum);
    int32_t OnCompleted(sptr<SurfaceBuffer>& buffer, const sptr<SyncFence>& releaseFence);
    int32_t OnCompleted(sptr<Transaction>& transaction, const sptr<SyncFence>& releaseFence);
    uint32_t GetTransactionQueueSize();
    int32_t CleanCache(bool isCleanAll);
    int32_t GoBackground();
    GSError GetLastTransaction(sptr<Transaction>& transaction, float matrix[BUFFER_MATRIX_SIZE],
                               uint32_t matrixSize = 16, bool isUseNewMatrix = false);
    GSError AcquireLastTransaction(sptr<Transaction>& transaction, float matrix[BUFFER_MATRIX_SIZE],
                                   uint32_t matrixSize, bool isUseNewMatrix);
    GSError ReleaseLastTransaction(sptr<Transaction> transaction);
    GSError ReleaseLastTransaction(uint32_t bufferSeqNum);
    OHSurfaceSource GetSurfaceSourceType()
    {
        // TODO
        return OHSurfaceSource::OH_SURFACE_SOURCE_DEFAULT;
    }

    int64_t GetUniqueId() const
    {
        return uniqueId_;
    }

    uint32_t GetMaxQueueSize() const
    {
        return maxQueueSize_;
    }

    uint32_t GetTransactionQueueSize() const
    {
        return pendingTransactionQueue_.size();
    }

    const std::string& GetName() const
    {
        return name_;
    }

    void Dump(std::string &result) const
    {
        // TODO
        return;
    }
    int32_t SetDefaultWidthAndHeight(int32_t width, int32_t height)
    {
        // TODO
        return 0;
    }
private:
    int32_t OnCompleted(uint32_t bufferSeqNum, const sptr<SyncFence>& releaseFence);
    void GetLastTransactionLocked(sptr<SurfaceBuffer>& buffer, float matrix[BUFFER_MATRIX_SIZE],
                                                uint32_t matrixSize, bool isUseNewMatrix);
    sptr<Transaction> DequeueTransactionLocked();

    std::mutex mutex_;
    int64_t uniqueId_ = 0;
    std::string name_ = "";
    uint32_t maxQueueSize_ = 5;
    std::vector<sptr<Transaction>> pendingTransactionQueue_;
    sptr<RSITransactionCallback> transactionCallback_ = nullptr;
    sptr<IBufferConsumerListener> transactionListener_ = nullptr;
    sptr<Transaction> acquireLastTransaction_ = nullptr;
    sptr<Transaction> lastTransaction_ = nullptr;

    

};
} // namespace Rosen
} // namespace OHOS

#endif // ROSEN_RENDER_SERVICE_BASE_RS_TRANSACTION_H
