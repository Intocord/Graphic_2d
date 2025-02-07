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

    RSTransaction(const sptr<SurfaceBuffer>& buffer, sptr<SyncFence> fence, const Rect& damage, int64_t uiTimestamp)
        : buffer_(buffer), bufferSeqNum_(buffer->GetSeqNum()), fence_(fence), damage_(damage),
        uiTimestamp_(uiTimestamp) {}

    ~RSTransaction() = default;
    sptr<SurfaceBuffer> GetBuffer() const
    {
        return buffer_;
    }

    int32_t GetBufferSeqNum() const
    {
        return bufferSeqNum_;
    }

    int32_t GetFence() const
    {
        return fence_;
    }

    int32_t GetScaleMode() const
    { 
        return scaleMode_;
    }

    int32_t GetColorSpace() const
    {
        return colorSpace_;
    }

    const std::vector<Rect>& GetDamage() const
    {
        return damage_;
    }

    int64_t GetUiTimestamp() const
    {
        return uiTimestamp_;
    }
    GSError WriteToMessageParcel(MessageParcel& parcel);
    static sptr<RSTransaction> ReadFromMessageParcel(MessageParcel& parcel);
private:
    sptr<SurfaceBuffer> buffer_ = nullptr;
    int32_t bufferSeqNum_ = 0;
    sptr<syncFence> fence_ = nullptr;
    std::vector<Rect> damages_;
    int64_t uiTimestamp_ = 0;
    GSError ReadSurfaceBufferImpl(MessageParcel &parcel, uint32_t &sequence, sptr<SurfaceBuffer> &buffer,
    std::function<int(MessageParcel &parcel, std::function<int(Parcel &)>readFdDefaultFunc)> readSafeFdFunc = nullptr);
    GSError WriteSurfaceBufferImpl(MessageParcel &parcel, uint32_t sequence, const sptr<SurfaceBuffer> &buffer);
};

class RSB_EXPORT RSTransactionManager : public Parcelable {
public:
    RSTransactionManager(sprt<RSITransactionCallback> transactionCallback_);
    ~RSTransactionManager() override;
    void QueueTransaction(sptr<RSTransaction> transaction);
    sptr<RSTransaction> DequeueTransaction();
    sptr<RSTransaction> DequeueTransaction(sptr<SurfaceBuffer>& buffer, sptr<SyncFence>& fence,
                                           int64_t &timestamp, std::vector<Rect> &damages);
    sptr<RSTransaction> FindTransaction(int32_t bufferSeqNum);
    void ClearTransactionQueue();
    void RemoveTransaction(int32_t bufferSeqNum);
    GSError OnCompleted(int32_t bufferSeqNum);
    GSError OnCompleted(sptr<SurfaceBuffer> buffer, sptr<SyncFence> releaseFence);
    GSError OnCompleted(sptr<RSTransaction> transaction, sptr<SyncFence> releaseFence);
    GSError RegisterTransactionListener(sptr<IBufferConsumerListener> transactionListener);
    uint32_t GetTransactionQueueSize();
    GSError CleanCache(bool isCleanAll);
    GSError GoBackground();
    GSError GetLastTransaction(sptr<RSTransaction>& transaction, float matrix[BUFFER_MATRIX_SIZE],
                               uint32_t matrixSize, bool isUseNewMatrix);
    GSError AcquireLastTransaction(sptr<RSTransaction>& transaction, float matrix[BUFFER_MATRIX_SIZE],
                                   uint32_t matrixSize, bool isUseNewMatrix);
    GSError ReleaseLastTransaction(sptr<RSTransaction> transaction);
    GSError ReleaseLastTransaction(uint32_t sequence);
    int64_t GetUniqueId() const
    {
        return uniqueId_;
    }

    uint32_t GetQueueSize() const
    {
        return maxQueueSize_;
    }

    std::string& GetName() const
    {
        return name_;
    }

private:
    std::mutex mutex_;
    int64_t uniqueId_ = 0;
    std::string name_ = "";
    uint32_t maxQueueSize_ = 5;
    sptr<IBufferConsumerListener> transactionListener_ = nullptr;
    std::vector<sptr<RSTransaction>> pendingTransactionQueue_;
    sptr<RSITransactionCallback> transactionCallback_ = nullptr;
    sptr<RSTransaction> acquireLastTransaction_ = nullptr;
    sptr<RSTransaction> lastTransaction_ = nullptr;

    sptr<RSTransaction>& GetLastTransactionLocked(float matrix[BUFFER_MATRIX_SIZE], uint32_t matrixSize,
                                                  bool isUseNewMatrix);
};
} // namespace Rosen
} // namespace OHOS

#endif // ROSEN_RENDER_SERVICE_BASE_RS_TRANSACTION_H
