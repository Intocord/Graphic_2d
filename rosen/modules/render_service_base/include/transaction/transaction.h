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
#include <sync_fence.h>
#include "ibuffer_consumer_listener.h"
#include "surface_buffer.h"
#include "external_window.h"
#include <surface_tunnel_handle.h>
#include <iconsumer_surface.h>
#include <sstream>

namespace OHOS {
namespace Rosen {

struct RSTransactionInfo {
    RSBufferInfo bufferInfo;
    std::vector<Rect> damages;
    sptr<SyncFence> fence;
    int64_t uiTimestamp = 0;
    int64_t desiredPresentTimestamp = 0;
    bool isAutoTimestamp = false;
    HDRMetaDataType hdrMetaDataType = HDRMetaDataType::HDR_NOT_USED;
    std::vector<GraphicHDRMetaData> metaData{};
    GraphicHDRMetadataKey metaDataKey = GraphicHDRMetadataKey::GRAPHIC_MATAKEY_RED_PRIMARY_X;
    std::vector<uint8_t> metaDataSet{};
};
class RSB_EXPORT Transaction : public RefBase {
public:
    Transaction() = delete;

    class Builder {
    public:
        Builder(sptr<SurfaceBuffer>& buffer, sptr<SyncFence>& fence, const std::vector<OHOS::Rect>& damages,
            int64_t uiTimestamp, int64_t desiredPresentTimestamp, bool isAutoTimestamp)
            : buffer_(buffer),
              bufferSeqNum_(buffer->GetSeqNum()),
              fence_(fence),
              damages_(damages),
              uiTimestamp_(uiTimestamp),
              desiredPresentTimestamp_(desiredPresentTimestamp),
              isAutoTimestamp_(isAutoTimestamp)
        {}

        Builder &SetHdrMetaDataType(HDRMetaDataType type)
        {
            hdrMetaDataType_ = type;
            return *this;
        }

        Builder &SetMetaData(const std::vector<GraphicHDRMetaData> &metaData)
        {
            metaData_ = metaData;
            return *this;
        }

        Builder &SetMetaDataKey(GraphicHDRMetadataKey key)
        {
            metaDataKey_ = key;
            return *this;
        }

        Builder& SetMetaDataSet(const std::vector<uint8_t> &metaDataSet)
        {
            metaDataSet_ = metaDataSet;
            return *this;
        }

        Builder &SetlastAcquireTime(int64_t lastAcquireTime)
        {
            lastAcquireTime_ = lastAcquireTime;
            return *this;
        }

        sptr<Transaction> Build()
        {
            return new Transaction(*this);
        }

    private:
        friend class Transaction;

        sptr<SurfaceBuffer> buffer_ = nullptr;
        uint32_t bufferSeqNum_ = 0;
        sptr<SyncFence> fence_ = nullptr;
        std::vector<OHOS::Rect> damages_;
        int64_t uiTimestamp_ = 0;
        int64_t desiredPresentTimestamp_ = 0;
        bool isAutoTimestamp_ = false;
        HDRMetaDataType hdrMetaDataType_ = HDRMetaDataType::HDR_NOT_USED;
        std::vector<GraphicHDRMetaData> metaData_{};
        GraphicHDRMetadataKey metaDataKey_ = GraphicHDRMetadataKey::GRAPHIC_MATAKEY_RED_PRIMARY_X;
        std::vector<uint8_t> metaDataSet_{};
        int64_t lastAcquireTime_;
    };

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
    void SetFence(sptr<SyncFence> fence)
    {
        fence_ = fence;
    }
    const std::vector<OHOS::Rect> &GetDamages() const
    {
        return damages_;
    }
    void SetDamges(std::vector<OHOS::Rect>& damages)
    {
        damages_ = damages;
    }
    int64_t GetUiTimestamp() const
    {
        return uiTimestamp_;
    }
    int64_t GetDesiredPresentTimestamp() const
    {
        return desiredPresentTimestamp_;
    }
    void SetDesiredPresentTimestamp(int64_t desiredPresentTimestamp)
    {
        desiredPresentTimestamp_ = desiredPresentTimestamp;
    }
    bool GetAutoTimestamp() const
    {
        return isAutoTimestamp_;
    }
    void SetAutoTimestamp(bool isAutoTimestamp)
    {
        isAutoTimestamp_ = isAutoTimestamp;
    }
    HDRMetaDataType GetHdrMetaDataType() const
    {
        return hdrMetaDataType_;
    }
    const std::vector<GraphicHDRMetaData> &GetMetaData() const
    {
        return metaData_;
    }
    const std::vector<uint8_t> &GetMetaDataSet() const
    {
        return metaDataSet_;
    }
    GraphicHDRMetadataKey GetMetaDataKey() const
    {
        return metaDataKey_;
    }
    void SetlastAcquireTime(int64_t lastAcquireTime)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        lastAcquireTime_ = lastAcquireTime;
    }
    int64_t GetLastAcquireTime()
    {
        std::lock_guard<std::mutex> lock(mutex_);
        return lastAcquireTime_;
    }

    GSError WriteToMessageParcel(MessageParcel &parcel, bool hasBuffer);
    static sptr<Transaction> ReadFromMessageParcel(MessageParcel &parcel);
    GSError ReadFromTransactionInfo(const RSTransactionInfo &info);
    static GSError ReadTransactionInfoFromMessageParcel(MessageParcel &parcel, RSTransactionInfo &info);
    static GSError ReadBufferInfoFromMessageParcel(MessageParcel &parcel, RSBufferInfo &info);
    std::string toString() const
    {
        std::ostringstream oss;
        oss << "RSTransactionManager [buffer_=" << buffer_ << ", hdrMetaDataType_=" <<
            hdrMetaDataType_ << "]";
        return oss.str();
    }

private:
    explicit Transaction(const Builder &builder)
        : buffer_(builder.buffer_),
          bufferSeqNum_(builder.bufferSeqNum_),
          fence_(builder.fence_),
          damages_(builder.damages_),
          uiTimestamp_(builder.uiTimestamp_),
          desiredPresentTimestamp_(builder.desiredPresentTimestamp_),
          isAutoTimestamp_(builder.isAutoTimestamp_),
          hdrMetaDataType_(builder.hdrMetaDataType_),
          metaData_(builder.metaData_),
          metaDataKey_(builder.metaDataKey_),
          metaDataSet_(builder.metaDataSet_)
    {}

    static GSError ReadSurfaceBufferImpl(MessageParcel &parcel, uint32_t &sequence, sptr<SurfaceBuffer> &buffer,
        std::function<int(MessageParcel &parcel, std::function<int(Parcel &)> readFdDefaultFunc)> readSafeFdFunc =
                                             nullptr);
    GSError WriteSurfaceBufferImpl(MessageParcel &parcel, uint32_t sequence, const sptr<SurfaceBuffer> &buffer,
        bool hasBuffer);
    static GSError ReadMetaDataFromMessageParcel(MessageParcel &parcel, HDRMetaDataType &hdrMetaDataType,
        std::vector<GraphicHDRMetaData> &metaData, GraphicHDRMetadataKey &key, std::vector<uint8_t> &metaDataSet);
    GSError WriteMetaDataToMessageParcel(MessageParcel &parcel, HDRMetaDataType hdrMetaDataType,
        const std::vector<GraphicHDRMetaData> &metaData, const GraphicHDRMetadataKey key,
        const std::vector<uint8_t> &metaDataSet);

    mutable std::mutex mutex_;
    sptr<SurfaceBuffer> buffer_ = nullptr;
    uint32_t bufferSeqNum_ = 0;
    sptr<SyncFence> fence_ = nullptr;
    std::vector<OHOS::Rect> damages_;
    int64_t uiTimestamp_ = 0;
    int64_t desiredPresentTimestamp_ = 0;
    bool isAutoTimestamp_ = false;
    HDRMetaDataType hdrMetaDataType_ = HDRMetaDataType::HDR_NOT_USED;
    std::vector<GraphicHDRMetaData> metaData_{};
    GraphicHDRMetadataKey metaDataKey_ = GraphicHDRMetadataKey::GRAPHIC_MATAKEY_RED_PRIMARY_X;
    std::vector<uint8_t> metaDataSet_{};
    /**
     * lastAcquireTime is the time when this buffer was acquired last time through AcquireBuffer interface.
     */
    int64_t lastAcquireTime_;
};

struct RSTransactionManagerConfig {
    uint32_t bufferQueueSize = SURFACE_DEFAULT_QUEUE_SIZE;
    GraphicTransformType transform = GraphicTransformType::GRAPHIC_ROTATE_NONE;
    bool isBufferHold = false;
    OHSurfaceSource sourceType = OHSurfaceSource::OH_SURFACE_SOURCE_DEFAULT;
    int64_t lastFlushedDesiredPresentTimeStamp = 0;
    bool bufferSupportFastCompose = false;
    uint32_t rotatingBufferNumber = 0;
};

struct RSTransactionConfig {
    sptr<Transaction> transaction = nullptr;
    bool hasBuffer = false;
    std::vector<uint32_t> delList;
    uint32_t bufferSeqNum = 0;
    RSTransactionInfo transactionInfo;
    int64_t requestTimeNs = 0;
    int64_t flushTimeNs = 0;
    pid_t pid = 0;
};

using BufferAndFence = std::pair<sptr<SurfaceBuffer>, sptr<SyncFence>>;

class RSB_EXPORT RSTransactionManager : public IConsumerSurface {
public:
    static constexpr uint32_t BUFFER_MATRIX_SIZE = 16;
    static constexpr uint32_t ONE_SECOND_TIMESTAMP = 1e9;
    RSTransactionManager(uint64_t uniqueId, std::string name, uint32_t maxQueueSize,
        sptr<RSITransactionCallback> transactionCallback, sptr<IBufferConsumerListener> transactionListener);
    ~RSTransactionManager();
    void QueueTransaction(const RSTransactionConfig &config);
    using IConsumerSurface::AcquireBuffer;
    sptr<Transaction> AcquireBuffer();
    GSError AcquireBuffer(sptr<SurfaceBuffer> &buffer, sptr<SyncFence> &fence, int64_t &timestamp,
        std::vector<OHOS::Rect> &damages_) override;
    GSError AcquireBuffer(sptr<Transaction> &transaction, int64_t expectPresentTimestamp,
        bool isUsingAutoTimestamp);
    int32_t OnCompleted(uint32_t bufferSeqNum);
    GSError ReleaseBuffer(sptr<SurfaceBuffer> &buffer, const sptr<SyncFence> &releaseFence) override;
    int32_t OnCompleted(sptr<Transaction> &transaction, const sptr<SyncFence> &releaseFence);
    uint32_t GetTransactionQueueSize();
    GSError GoBackground() override;
    bool QueryIfBufferAvailable() override;
    void LogAndTraceAllBufferInBufferQueueCache();
    OHSurfaceSource GetSurfaceSourceType() const override
    {
        return sourceType_;
    }

    GSError SetSurfaceSourceType(OHSurfaceSource sourceType) override
    {
        sourceType_ = sourceType;
        return GSERROR_OK;
    }

    uint64_t GetUniqueId() const override
    {
        return uniqueId_;
    }

    uint32_t GetQueueSize() override
    {
        return maxQueueSize_;
    }

    uint32_t GetTransactionQueueSize() const
    {
        return pendingTransactionQueue_.size();
    }

    const std::string &GetName() override
    {
        return name_;
    }

    sptr<SurfaceTunnelHandle> GetTunnelHandle() const override
    {
        return tunnelHandle_;
    }

    GraphicTransformType GetTransform() const override
    {
        return transform_;
    }

    bool IsBufferHold() override
    {
        return isBufferHold_;
    }

    void SetBufferHold(bool isHold) override
    {
        isBufferHold_ = isHold;
    }

    int32_t OnTunnelHandleChange(const sptr<SurfaceTunnelHandle> &handle);
    sptr<SurfaceTunnelHandle> GetTunnelHandle();
    void OnGoBackground();
    void OnCleanCache();
    void OnTransformChange();
    GSError RegisterConsumerListener(sptr<IBufferConsumerListener> &listener) override;
    GSError RegisterDeleteBufferListener(OnDeleteBufferFunc func, bool isForUniRedraw) override;
    void OnDeleteBuffer(uint32_t sequence, bool isForUniRedraw);
    GSError SetDefaultWidthAndHeight(int32_t width, int32_t height) override;
    int32_t UpdateTransactionConfig(const RSTransactionManagerConfig &config);
    GSError GetLastFlushedDesiredPresentTimeStamp(int64_t &lastFlushedDesiredPresentTimeStamp) const override;
    GSError GetBufferSupportFastCompose(bool &bufferSupportFastCompose) override;
    GSError GetCycleBuffersNumber(uint32_t &cycleBuffersNumber) override;
    GSError QueryMetaDataType(uint32_t sequence, HDRMetaDataType &type) const override;
    GSError GetMetaData(uint32_t sequence, std::vector<GraphicHDRMetaData> &metaData) const override;
    GSError GetMetaDataSet(uint32_t sequence, GraphicHDRMetadataKey &key,
        std::vector<uint8_t> &metaDataSet) const override;
    std::string toString() const
    {
        std::ostringstream oss;
        oss << "RSTransactionManager [uniqueId_=" << uniqueId_ << ", name_=" << name_ << ", maxQueueSize_" <<
            maxQueueSize_ << ", transform_=" << transform_ << ", sourceType_=" << sourceType_ <<
            ", bufferSupportFastCompose_=" << bufferSupportFastCompose_ << ", rotatingBufferNumber_=" <<
            rotatingBufferNumber_ << "]";
        return oss.str();
    }
    bool IsPresentTimestampReady(int64_t desiredPresentTimestamp, int64_t expectPresentTimestamp);
    void ReleaseDropBuffers(std::vector<uint32_t> &dropBuffers);
    void Dump(std::string &result) const override;
private:
    GSError ReleaseBufferLocked(uint32_t bufferSeqNum, const sptr<SyncFence> &releaseFence);
    sptr<Transaction> AcquireBufferLocked();
    void OnBufferDeleteForRS(uint32_t sequence);

    mutable std::mutex mutex_;
    uint64_t uniqueId_ = 0;
    std::string name_ = "";
    uint32_t maxQueueSize_ = SURFACE_DEFAULT_QUEUE_SIZE;
    std::vector<sptr<Transaction>> pendingTransactionQueue_;
    sptr<RSITransactionCallback> transactionCallback_ = nullptr;
    sptr<IBufferConsumerListener> transactionListener_ = nullptr;
    sptr<SurfaceTunnelHandle> tunnelHandle_ = nullptr;
    OnDeleteBufferFunc onBufferDeleteForRSMainThread_ = nullptr;
    OnDeleteBufferFunc onBufferDeleteForRSHardwareThread_ = nullptr;
    GraphicTransformType transform_ = GraphicTransformType::GRAPHIC_ROTATE_NONE;
    bool isBufferHold_ = false;
    OHSurfaceSource sourceType_ = OHSurfaceSource::OH_SURFACE_SOURCE_DEFAULT;
    int64_t lastFlushedDesiredPresentTimeStamp_ = 0;
    bool bufferSupportFastCompose_ = false;
    uint32_t rotatingBufferNumber_ = 0;
    std::map<uint32_t, sptr<Transaction>> transactionQueueCache_;
    int64_t lastConsumeTime = 0;
};
} // namespace Rosen
} // namespace OHOS

#endif // ROSEN_RENDER_SERVICE_BASE_RS_TRANSACTION_H