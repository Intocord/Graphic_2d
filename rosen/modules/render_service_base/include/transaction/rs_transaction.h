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

    RSTransaction(const sptr<SurfaceBuffer>& buffer, int32_t bufferSeqNum, int32_t fence, int32_t scaleMode,
                  int32_t colorSpace, const Rect& damage, int64_t presentTimestamp, int64_t uiTimestamp)
        : buffer_(buffer), bufferSeqNum_(bufferSeqNum), fence_(fence), scaleMode_(scaleMode), colorSpace_(colorSpace),
          damage_(damage), presentTimestamp_(presentTimestamp), uiTimestamp_(uiTimestamp) {}

    ~RSTransaction() = default;

    sptr<SurfaceBuffer> GetBuffer() const
    {
        return buffer_;
    }

    void SetBuffer(const sptr<SurfaceBuffer>& buffer)
    {
        buffer_ = buffer;
    }

    int32_t GetBufferSeqNum() const
    {
        return bufferSeqNum_;
    }

    void SetBufferSeqNum(int32_t seqNum)
    {
        bufferSeqNum_ = seqNum;
    }

    int32_t GetFence() const
    {
        return fence_;
    }

    void SetFence(int32_t fence)
    {
        fence_ = fence;
    }

    int32_t GetScaleMode() const
    { 
        return scaleMode_;
    }

    void SetScaleMode(int32_t mode)
    {
        scaleMode_ = mode;
    }

    int32_t GetColorSpace() const
    {
        return colorSpace_;
    }

    void SetColorSpace(int32_t colorSpace)
    {
        colorSpace_ = colorSpace;
    }

    const std::vector<Rect>& GetDamage() const
    {
        return damage_;
    }

    void SetDamages(std::vector<Rect> damages)
    {
        damages_ = std::move(damages);
    }

    void SetDamages(std::initializer_list<Rect> damages)
    {
        damages_ = damages;
    }

    int64_t GetPresentTimestamp() const
    {
        return presentTimestamp_;
    }

    void SetPresentTimestamp(int64_t timestamp)
    {
        presentTimestamp_ = timestamp;
    }

    int64_t GetUiTimestamp() const
    {
        return uiTimestamp_;
    }

    void SetUiTimestamp(int64_t timestamp)
    {
        uiTimestamp_ = timestamp;
    }

private:
    sptr<SurfaceBuffer> buffer_ = nullptr;
    int32_t bufferSeqNum_ = 0;
    int32_t fence_ = -1;
    int32_t scaleMode_ = 0;
    int32_t colorSpace_ = 0;
    std::vector<Rect> damages_;
    int64_t presentTimestamp_ = 0;
    int64_t uiTimestamp_ = 0;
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
    GSError RegisterTransactionListener(sptr<IBufferConsumerListener> transactionListener);
    uint32_t GetTransactionQueueSize();
    GSError CleanCache(bool isCleanAll);
    GSError GoBackground();

    int64_t GetUniqueId() const
    {
        return uniqueId_;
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
};
} // namespace Rosen
} // namespace OHOS

#endif // ROSEN_RENDER_SERVICE_BASE_RS_TRANSACTION_H
