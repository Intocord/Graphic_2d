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
  
#include "transaction/transaction.h"
#include "platform/common/rs_log.h"
#include <rs_trace.h>
#include "surface_buffer_impl.h"  
#include "surface_utils.h"
#include "buffer_utils.h"
#include "sandbox_utils.h"
#include "platform/common/rs_system_properties.h"

namespace OHOS {
namespace Rosen {

RSTransactionManager::RSTransactionManager(uint64_t uniqueId, std::string name, uint32_t maxQueueSize,
    sptr<RSITransactionCallback> transactionCallback, sptr<IBufferConsumerListener> transactionListener)
    : mutex_(), uniqueId_(uniqueId), name_(name), maxQueueSize_(maxQueueSize),
      transactionCallback_(transactionCallback), transactionListener_(transactionListener)
{
    pendingTransactionQueue_.reserve(maxQueueSize_);
}

RSTransactionManager::~RSTransactionManager()
{
    RS_LOGD("~RSTransactionManager dtor, uniqueId: %{public}" PRIu64 ".", uniqueId_);
    for (auto &[id, _] : transactionQueueCache_) {
        OnBufferDeleteForRS(id);
    }
}

uint32_t RSTransactionManager::GetTransactionQueueSize()
{
    std::lock_guard<std::mutex> lock(mutex_);
    return pendingTransactionQueue_.size();
}

GSError RSTransactionManager::GoBackground()
{
    if (transactionCallback_ == nullptr) {
        return GSERROR_INTERNAL;
    }
    transactionCallback_->GoBackground(GetUniqueId());
    return GSERROR_OK;
}

void RSTransactionManager::QueueTransaction(const RSTransactionConfig &config)
{
    sptr<Transaction> transaction = nullptr;
    if (config.hasBuffer) {
        transaction = config.transaction;
    } else {
        auto iter = transactionQueueCache_.find(config.transactionInfo.bufferInfo.sequence);
        if (iter != transactionQueueCache_.end()) {
            iter->second->ReadFromTransactionInfo(config.transactionInfo);
            transaction = iter->second;
        }
    }

    if (transaction == nullptr) {
        RS_LOGE(
            "RSTransactionManager::QueueTransaction transaction is nullptr.hasBuffer:%{public}d, seq:%{public}u",
            config.hasBuffer, config.transactionInfo.bufferInfo.sequence);
        return;
    }
    RS_TRACE_NAME_FMT("RSTransactionManager::QueueTransaction sequence: %u, fence:%d, queueId:%" PRId64
        ",queueSize:%" PRIu64 ".",
        transaction->GetBufferSeqNum(), transaction->GetFence()->Get(), uniqueId_, pendingTransactionQueue_.size());
    sptr<IBufferConsumerListener> listener;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        transactionQueueCache_[transaction->GetBufferSeqNum()] = transaction;
        for (auto &bufferSeqNum : config.delList) {
            transactionQueueCache_.erase(bufferSeqNum);
        }

        if (pendingTransactionQueue_.size() + 1 >= maxQueueSize_) {
            sptr<Transaction> frontTransaction = AcquireBufferLocked();
            ReleaseBufferLocked(frontTransaction->GetBufferSeqNum(), SyncFence::InvalidFence());
        }
        pendingTransactionQueue_.push_back(transaction);
        listener = transactionListener_;
    }
    
    if (listener) {
        listener->OnBufferAvailable();
    }
    // if you need dump SurfaceBuffer to file, you should execute hdc shell param set persist.dumpbuffer.enabled 1
    // and reboot your device
    static bool dumpBufferEnabled = RSSystemProperties::GetDumpBuffer();
    if (dumpBufferEnabled) {
        // Wait for the status of the fence to change to SIGNALED.
        transaction->GetFence()->Wait(-1);
        sptr<SurfaceBuffer> buffer = transaction->GetBuffer();
        DumpToFileAsync(GetRealPid(), name_, buffer);
        // RS_LOGW("dumpBufferEnabled RSTransactionManager::QueueTransaction end QueueSize:%{public}" PRIu64
        //     ", Transaction:%{public}s, and %{public}s, queueId:%{public}" PRIu64 " name: %{public}s",
        //     pendingTransactionQueue_.size(), transaction->GetBuffer()->toString().c_str(),
        //     transaction->toString().c_str(), uniqueId_, name_.c_str());
    }
}

sptr<Transaction> RSTransactionManager::AcquireBuffer()
{
    std::lock_guard<std::mutex> lock(mutex_);
    return AcquireBufferLocked();
}

GSError RSTransactionManager::AcquireBuffer(sptr<SurfaceBuffer> &buffer, sptr<SyncFence> &fence, int64_t &timestamp,
    std::vector<OHOS::Rect> &damages)
{
    sptr<Transaction> rsTransaction = nullptr;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        rsTransaction = AcquireBufferLocked();
    }

    if (rsTransaction == nullptr) {
        return GSERROR_NO_BUFFER;
    }
    buffer = rsTransaction->GetBuffer();
    fence = rsTransaction->GetFence();
    timestamp = rsTransaction->GetUiTimestamp();
    damages = rsTransaction->GetDamages();

    return GSERROR_OK;
}

void RSTransactionManager::LogAndTraceAllBufferInBufferQueueCache()
{
    for (auto &ele : pendingTransactionQueue_) {
        RS_TRACE_NAME_FMT("acquire buffer id: %d desiredPresentTimestamp: %" PRId64
            " isAotuTimestamp: %d", ele->GetBufferSeqNum(), ele->GetDesiredPresentTimestamp(),
            ele->GetAutoTimestamp());
    }
}

GSError RSTransactionManager::AcquireBuffer(sptr<Transaction> &transaction, int64_t expectPresentTimestamp,
    bool isUsingAutoTimestamp)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (expectPresentTimestamp <= 0) {
        transaction = AcquireBufferLocked();
        if (transaction == nullptr) {
            return GSERROR_NO_BUFFER;
        }
        return GSERROR_OK;
    }

    std::vector<uint32_t> dropBuffers;
    {
        auto iterTransaction = pendingTransactionQueue_.begin();
        if (iterTransaction == pendingTransactionQueue_.end()) {
            LogAndTraceAllBufferInBufferQueueCache();
            return GSERROR_NO_BUFFER;
        }
        int64_t frontDesiredPresentTimestamp = (*iterTransaction)->GetDesiredPresentTimestamp();
        bool frontIsAutoTimestamp = (*iterTransaction)->GetAutoTimestamp();
        if (!frontIsAutoTimestamp && frontDesiredPresentTimestamp > expectPresentTimestamp &&
            frontDesiredPresentTimestamp - ONE_SECOND_TIMESTAMP <= expectPresentTimestamp) {
            LogAndTraceAllBufferInBufferQueueCache();
            return GSERROR_NO_BUFFER_READY;
        }
        while (!(frontIsAutoTimestamp && !isUsingAutoTimestamp) &&
            frontDesiredPresentTimestamp <= expectPresentTimestamp) {
            sptr<Transaction> frontTransaction = *iterTransaction;
            if (++iterTransaction == pendingTransactionQueue_.end()) {
                RS_LOGD("Buffer seq(%{public}d) is the last buffer, do acquire.", frontTransaction->GetBufferSeqNum());
                break;
            }
            int64_t curDesiredPresentTimestamp = (*iterTransaction)->GetDesiredPresentTimestamp();
            if (((*iterTransaction)->GetAutoTimestamp() && !isUsingAutoTimestamp) ||
                curDesiredPresentTimestamp > expectPresentTimestamp) {
                RS_LOGD("Next dirty buffer desiredPresentTimestamp: %{public}" PRId64
                    " not match expectPresentTimestamp"
                    ": %{public}" PRId64 ".",
                    frontDesiredPresentTimestamp, expectPresentTimestamp);
                break;
            }
            RS_TRACE_NAME_FMT("DropBuffer name: %s queueId: %" PRIu64 " ,buffer seq: %u , buffer "
                "desiredPresentTimestamp: %" PRId64 " acquire expectPresentTimestamp: %" PRId64,
                name_.c_str(), uniqueId_, (*iterTransaction)->GetBufferSeqNum(), frontDesiredPresentTimestamp,
                expectPresentTimestamp);
            dropBuffers.emplace_back(frontTransaction->GetBufferSeqNum());
            pendingTransactionQueue_.erase(pendingTransactionQueue_.begin());
            iterTransaction--;
            frontDesiredPresentTimestamp = curDesiredPresentTimestamp;
            frontIsAutoTimestamp = (*iterTransaction)->GetAutoTimestamp();
        }
        if (!frontIsAutoTimestamp && !IsPresentTimestampReady(frontDesiredPresentTimestamp, expectPresentTimestamp)) {
            LogAndTraceAllBufferInBufferQueueCache();
            return GSERROR_NO_BUFFER_READY;
        }
    }
    ReleaseDropBuffers(dropBuffers);
    transaction = AcquireBufferLocked();
    if (transaction == nullptr) {
        return GSERROR_NO_BUFFER;
    }
    return GSERROR_OK;
}

void RSTransactionManager::ReleaseDropBuffers(std::vector<uint32_t> &dropBuffers)
{
    if (dropBuffers.size() == 0) {
        return;
    }

    OnDropBuffersRet onDropBuffersRet;
    onDropBuffersRet.queueId = GetUniqueId();
    onDropBuffersRet.bufferSeqNums = dropBuffers;
    GSError ret = transactionCallback_->OnDropBuffers(onDropBuffersRet);
    if (ret != GSERROR_OK) {
        RS_LOGE("RSTransactionManager::ReleaseDropBuffers failed, ret:%{public}d", ret);
    }
}

GSError RSTransactionManager::SetDefaultWidthAndHeight(int32_t width, int32_t height)
{
    OnSetDefaultWidthAndHeightRet onSetDefaultWidthAndHeightRet;
    onSetDefaultWidthAndHeightRet.queueId = GetUniqueId();
    onSetDefaultWidthAndHeightRet.width = width;
    onSetDefaultWidthAndHeightRet.height = height;
    GSError ret = transactionCallback_->SetDefaultWidthAndHeight(onSetDefaultWidthAndHeightRet);
    if (ret != GSERROR_OK) {
        RS_LOGE("RSTransactionManager::SetDefaultWidthAndHeight failed, ret:%{public}d", ret);
    }
    return ret;
}

void RSTransactionManager::Dump(std::string &result) const
{
    RS_TRACE_NAME_FMT("RSTransactionManager::Dump");
    std::lock_guard<std::mutex> lock(mutex_);
    result += toString();
    for (auto &[id, transaction] : transactionQueueCache_) {
        result += transaction->toString();
        result += "\n";
    }

    OnSurfaceDumpRet onSurfaceDumpRet;
    onSurfaceDumpRet.queueId = GetUniqueId();
    GSError ret = transactionCallback_->OnSurfaceDump(onSurfaceDumpRet);
    if (ret != GSERROR_OK) {
        RS_LOGE("RSTransactionManager::SetDefaultWidthAndHeight failed, ret:%{public}d", ret);
    }
    result += onSurfaceDumpRet.dumpString;
}

bool RSTransactionManager::IsPresentTimestampReady(int64_t desiredPresentTimestamp, int64_t expectPresentTimestamp)
{
    return isBufferUtilPresentTimestampReady(desiredPresentTimestamp, expectPresentTimestamp);
}

sptr<Transaction> RSTransactionManager::AcquireBufferLocked()
{
    if (pendingTransactionQueue_.empty()) {
        return nullptr;
    }

    sptr<Transaction> transaction = pendingTransactionQueue_.front();
    pendingTransactionQueue_.erase(pendingTransactionQueue_.begin());
    RS_TRACE_NAME_FMT("RSTransactionManager::AcquireBufferLocked success sequence:%u, queueId:%" PRId64
        ", QueueSize:%" PRIu64 ", name: %s. isAutoTimestamp: %d",
        transaction->GetBufferSeqNum(), uniqueId_, pendingTransactionQueue_.size(), name_.c_str(),
        transaction->GetAutoTimestamp());
    return transaction;
}

GSError RSTransactionManager::ReleaseBufferLocked(uint32_t bufferSeqNum, const sptr<SyncFence> &releaseFence)
{
    RS_TRACE_NAME_FMT("RSTransactionManager::ReleaseBufferLocked sequence:%u, uniqueId:%" PRId64 ".",
        bufferSeqNum, uniqueId_);
    if (!transactionCallback_) {
        RS_LOGE("RSTransactionManager::ReleaseBufferLocked no transaction callback function set!");
        return GSERROR_INTERNAL;
    }
    OnCompleteRet OnCompleteRet = {
        .queueId = GetUniqueId(),
        .bufferSeqNum = bufferSeqNum,
        .releaseFence = releaseFence,
    };
    GSError ret = transactionCallback_->OnCompleted(OnCompleteRet);
    if (ret != GSERROR_OK) {
        // RS_LOGE("RSTransactionManager::ReleaseBufferLocked failed, ret:%{public}d, sequence:%{public}u,"
        //     "uniqueId:%{public}" PRIu64 ".", ret, bufferSeqNum, uniqueId_);
    }
    return ret;
}

int32_t RSTransactionManager::OnCompleted(sptr<Transaction> &transaction, const sptr<SyncFence> &releaseFence)
{
    {
        std::lock_guard<std::mutex> lock(mutex_);
        auto ret = ReleaseBufferLocked(transaction->GetBuffer()->GetSeqNum(), releaseFence);
        if (ret != GSERROR_OK) {
            return ret;
        }
    }
    OnDeleteBuffer(transaction->GetBuffer()->GetSeqNum(), true);
    return GSERROR_OK;
}

GSError RSTransactionManager::ReleaseBuffer(sptr<SurfaceBuffer> &buffer, const sptr<SyncFence> &releaseFence)
{
    {
        std::lock_guard<std::mutex> lock(mutex_);
        auto ret = ReleaseBufferLocked(buffer->GetSeqNum(), releaseFence);
        if (ret != GSERROR_OK) {
            return ret;
        }
    }
    OnDeleteBuffer(buffer->GetSeqNum(), true);
    return GSERROR_OK;
}

bool RSTransactionManager::QueryIfBufferAvailable()
{
    return !pendingTransactionQueue_.empty();
}

int32_t RSTransactionManager::OnTunnelHandleChange(const sptr<SurfaceTunnelHandle> &handle)
{
    sptr<IBufferConsumerListener> listener;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        bool tunnelHandleChange = false;
        if (tunnelHandle_ == nullptr) {
            if (handle == nullptr) {
                RS_LOGW("tunnel handle is nullptr, uniqueId: %{public}" PRIu64 ".", uniqueId_);
                return GSERROR_INVALID_ARGUMENTS;
            }
            tunnelHandleChange = true;
        } else {
            tunnelHandleChange = tunnelHandle_->Different(handle);
        }
        if (!tunnelHandleChange) {
            RS_LOGW("same tunnel handle, uniqueId: %{public}" PRIu64 ".", uniqueId_);
            return GSERROR_NO_ENTRY;
        }
        tunnelHandle_ = handle;
        listener = transactionListener_;
    }
    if (listener != nullptr) {
        RS_TRACE_NAME_FMT("OnTunnelHandleChange");
        listener->OnTunnelHandleChange();
    } else {
        return GSERROR_INVALID_ARGUMENTS;
    }
    return GSERROR_OK;
}

void RSTransactionManager::OnGoBackground()
{
    {
        std::lock_guard<std::mutex> lock(mutex_);
        pendingTransactionQueue_.clear();
    }
    if (transactionListener_ == nullptr) {
        return;
    }
    sptr<IBufferConsumerListener> listener;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        listener = transactionListener_;
    }
    if (listener != nullptr) {
        listener->OnGoBackground();
    }
}

void RSTransactionManager::OnCleanCache()
{
    if (transactionListener_ == nullptr) {
        return;
    }
    sptr<IBufferConsumerListener> listener;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        listener = transactionListener_;
    }
    if (listener != nullptr) {
        listener->OnCleanCache();
    }
}

void RSTransactionManager::OnTransformChange()
{
    if (transactionListener_ == nullptr) {
        return;
    }
    sptr<IBufferConsumerListener> listener;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        listener = transactionListener_;
    }
    if (listener != nullptr) {
        listener->OnTransformChange();
    }
}

void RSTransactionManager::OnDeleteBuffer(uint32_t sequence, bool isForUniRedraw )
{
    OnDeleteBufferFunc onDeleteBufferFunc = nullptr;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (isForUniRedraw) {
            onDeleteBufferFunc = onBufferDeleteForRSHardwareThread_;
        } else {
            onDeleteBufferFunc = onBufferDeleteForRSMainThread_;
        }
    }
    if (onDeleteBufferFunc == nullptr) {
        return;
    }
    onDeleteBufferFunc(sequence);
}

GSError RSTransactionManager::RegisterConsumerListener(sptr<IBufferConsumerListener> &listener)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (listener == nullptr) {
        return GSERROR_INTERNAL;
    }
    transactionListener_ = listener;
    return GSERROR_OK;
}

GSError RSTransactionManager::RegisterDeleteBufferListener(OnDeleteBufferFunc func, bool isForUniRedraw)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (isForUniRedraw) {
        if (onBufferDeleteForRSHardwareThread_ != nullptr) {
            return GSERROR_OK;
        }
        onBufferDeleteForRSHardwareThread_ = func;
    } else {
        if (onBufferDeleteForRSMainThread_ != nullptr) {
            return GSERROR_OK;
        }
        onBufferDeleteForRSMainThread_ = func;
    }
    return GSERROR_OK;
}

GSError RSTransactionManager::QueryMetaDataType(uint32_t sequence, HDRMetaDataType &type) const
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto mapIter = transactionQueueCache_.find(sequence);
    if (mapIter != transactionQueueCache_.end()) {
        return GSERROR_NO_ENTRY;
    }
    type = mapIter->second->GetHdrMetaDataType();
    return GSERROR_OK;
}

GSError RSTransactionManager::GetMetaData(uint32_t sequence, std::vector<GraphicHDRMetaData> &metaData) const
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto mapIter = transactionQueueCache_.find(sequence);
    if (mapIter != transactionQueueCache_.end()) {
        return GSERROR_NO_ENTRY;
    }
    metaData.clear();
    metaData = mapIter->second->GetMetaData();
    return GSERROR_OK;
}

GSError RSTransactionManager::GetMetaDataSet(uint32_t sequence, GraphicHDRMetadataKey &key,
    std::vector<uint8_t> &metaDataSet) const
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto mapIter = transactionQueueCache_.find(sequence);
    if (mapIter != transactionQueueCache_.end()) {
        return GSERROR_NO_ENTRY;
    }
    metaDataSet.clear();
    key = mapIter->second->GetMetaDataKey();
    metaDataSet = mapIter->second->GetMetaDataSet();
    return GSERROR_OK;
}

sptr<SurfaceTunnelHandle> RSTransactionManager::GetTunnelHandle()
{
    std::lock_guard<std::mutex> lock(mutex_);
    return tunnelHandle_;
}

int32_t RSTransactionManager::UpdateTransactionConfig(const RSTransactionManagerConfig &config)
{
    std::lock_guard<std::mutex> lock(mutex_);
    maxQueueSize_ = config.bufferQueueSize;
    transform_ = config.transform;
    isBufferHold_ = config.isBufferHold;
    sourceType_ = config.sourceType;
    lastFlushedDesiredPresentTimeStamp_ = config.lastFlushedDesiredPresentTimeStamp;
    bufferSupportFastCompose_ = config.bufferSupportFastCompose;
    rotatingBufferNumber_ = config.rotatingBufferNumber;
    return GSERROR_OK;
}

GSError RSTransactionManager::GetLastFlushedDesiredPresentTimeStamp(int64_t &lastFlushedDesiredPresentTimeStamp) const
{
    std::lock_guard<std::mutex> lock(mutex_);
    lastFlushedDesiredPresentTimeStamp = lastFlushedDesiredPresentTimeStamp_;
    return GSERROR_OK;
}

GSError RSTransactionManager::GetBufferSupportFastCompose(bool &bufferSupportFastCompose)
{
    std::lock_guard<std::mutex> lock(mutex_);
    bufferSupportFastCompose = bufferSupportFastCompose_;
    return GSERROR_OK;
}

GSError RSTransactionManager::GetCycleBuffersNumber(uint32_t &cycleBuffersNumber)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (rotatingBufferNumber_ == 0) {
        cycleBuffersNumber = maxQueueSize_;
    } else {
        cycleBuffersNumber = rotatingBufferNumber_;
    }
    return GSERROR_OK;
}

GSError Transaction::WriteToMessageParcel(MessageParcel &parcel, bool hasBuffer)
{
    if (buffer_ == nullptr || fence_ == nullptr) {
        RS_LOGE("Transaction::WriteToMessageParcel buffer_ == nullptr:%{public}d, fence_ == nullptr:%{public}d",
            buffer_ == nullptr, fence_ == nullptr);
        return GSERROR_INTERNAL;
    }
    uint32_t size = damages_.size();
    if (size > SURFACE_PARCEL_SIZE_LIMIT) {
        RS_LOGE("Transaction::WriteToMessageParcel more than limit");
        return GSERROR_INVALID_ARGUMENTS;
    }

    if (!parcel.WriteUint32(size)) {
        RS_LOGE("Transaction::WriteToMessageParcel !parcel.Write size");
        return GSERROR_BINDER;
    }
    for (const auto &rect : damages_) {
        if (!parcel.WriteInt32(rect.x) || !parcel.WriteInt32(rect.y) || !parcel.WriteInt32(rect.w) ||
            !parcel.WriteInt32(rect.h)) {
            RS_LOGE("Transaction::WriteToMessageParcel !parcel.Write damages_");
            return GSERROR_BINDER;
        }
    }
    GSError ret = WriteSurfaceBufferImpl(parcel, buffer_->GetSeqNum(), buffer_, hasBuffer);
    if (ret != GSERROR_OK) {
        RS_LOGE("Transaction WriteToMessageParcel ret:%{public}d", ret);
        return ret;
    }
    if (!fence_->WriteToMessageParcel(parcel) || !parcel.WriteInt64(uiTimestamp_) ||
        !parcel.WriteInt64(desiredPresentTimestamp_) || !parcel.WriteBool(isAutoTimestamp_)) {
        RS_LOGE("Transaction !fence_->WriteToMessageParcel || !parcel.Write timestamp");
        return GSERROR_BINDER;
    }
    ret = WriteMetaDataToMessageParcel(parcel, hdrMetaDataType_, metaData_, metaDataKey_, metaDataSet_);
    if (ret != GSERROR_OK) {
        RS_LOGE("Transaction WriteMetaDataToMessageParcel ret:%{public}d", ret);
        return ret;
    }
    return GSERROR_OK;
}

GSError Transaction::ReadFromTransactionInfo(const RSTransactionInfo &info)
{
    buffer_->ReadFromBufferInfo(info.bufferInfo);
    damages_ = info.damages;
    fence_ = info.fence;
    uiTimestamp_ = info.uiTimestamp;
    desiredPresentTimestamp_ = info.desiredPresentTimestamp;
    isAutoTimestamp_ = info.isAutoTimestamp;
    hdrMetaDataType_ = info.hdrMetaDataType;
    metaData_ = info.metaData;
    metaDataKey_ = info.metaDataKey;
    metaDataSet_ = info.metaDataSet;
    return GSERROR_OK;
}

GSError Transaction::ReadTransactionInfoFromMessageParcel(MessageParcel &parcel, RSTransactionInfo &info)
{
    uint32_t size = parcel.ReadUint32();
    if (size > SURFACE_PARCEL_SIZE_LIMIT) {
        RS_LOGE("Transaction::ReadTransactionInfoFromMessageParcel more than limit");
        return GSERROR_INVALID_ARGUMENTS;
    }
    info.damages.reserve(size);
    for (uint32_t i = 0; i < size; i++) {
        Rect rect = {
            .x = parcel.ReadInt32(),
            .y = parcel.ReadInt32(),
            .w = parcel.ReadInt32(),
            .h = parcel.ReadInt32(),
        };
        info.damages.emplace_back(rect);
    }
    auto ret = ReadBufferInfoFromMessageParcel(parcel, info.bufferInfo);
    if (ret != GSERROR_OK) {
        RS_LOGE("Transaction ReadBufferInfoFromMessageParcel ret:%{public}d", ret);
        return ret;
    }
    info.fence = SyncFence::ReadFromMessageParcel(parcel);
    info.uiTimestamp = parcel.ReadInt64();
    info.desiredPresentTimestamp = parcel.ReadInt64();
    info.isAutoTimestamp = parcel.ReadBool();
    ret =
        ReadMetaDataFromMessageParcel(parcel, info.hdrMetaDataType, info.metaData, info.metaDataKey, info.metaDataSet);
    if (ret != GSERROR_OK) {
        RS_LOGE("Transaction ReadMetaDataFromMessageParcel ret:%{public}d", ret);
    }
    return ret;
}

GSError Transaction::ReadBufferInfoFromMessageParcel(MessageParcel &parcel, RSBufferInfo &info)
{
    info.sequence = parcel.ReadUint32();
    if (!parcel.ReadBool()) {
        RS_LOGE("Transaction ReadBufferInfoFromMessageParcel no buffer, sequence:%{public}u", info.sequence);
        return GSERROR_INVALID_ARGUMENTS;
    }
    uint32_t colorGamut = 0;
    uint32_t transform = 0;
    int32_t scalingMode = 0;
    uint32_t configTransform = 0;
    if (!parcel.ReadInt32(info.bufferRequestConfig.width) || !parcel.ReadInt32(info.bufferRequestConfig.height) ||
        !parcel.ReadInt32(info.bufferRequestConfig.strideAlignment) ||
        !parcel.ReadInt32(info.bufferRequestConfig.format) || !parcel.ReadUint64(info.bufferRequestConfig.usage) ||
        !parcel.ReadInt32(info.bufferRequestConfig.timeout) || !parcel.ReadUint32(colorGamut) ||
        !parcel.ReadUint32(configTransform) || !parcel.ReadInt32(scalingMode) || !parcel.ReadUint32(transform)) {
        RS_LOGE("parcel read fail, seq: %{public}u.", info.sequence);
        return GSERROR_INVALID_ARGUMENTS;
    }
    info.surfaceBufferColorGamut = static_cast<GraphicColorGamut>(colorGamut);
    info.transform = static_cast<GraphicTransformType>(transform);
    info.surfaceBufferWidth = info.bufferRequestConfig.width;
    info.surfaceBufferHeight = info.bufferRequestConfig.height;
    info.scalingMode = static_cast<ScalingMode>(scalingMode);
    return GSERROR_OK;
}

sptr<Transaction> Transaction::ReadFromMessageParcel(MessageParcel &parcel)
{
    uint32_t size = parcel.ReadUint32();
    if (size > SURFACE_PARCEL_SIZE_LIMIT) {
        RS_LOGE("Transaction::ReadFromMessageParcel more than limit");
        return nullptr;
    }
    std::vector<Rect> damages;
    damages.reserve(size);
    for (uint32_t i = 0; i < size; i++) {
        Rect rect = {
            .x = parcel.ReadInt32(),
            .y = parcel.ReadInt32(),
            .w = parcel.ReadInt32(),
            .h = parcel.ReadInt32(),
        };
        damages.emplace_back(rect);
    }
    uint32_t sequence = 0;
    sptr<SurfaceBuffer> buffer = nullptr;
    GSError ret = ReadSurfaceBufferImpl(parcel, sequence, buffer);
    if (ret != GSERROR_OK) {
        RS_LOGE("Transaction ReadSurfaceBufferImpl ret:%{public}d", ret);
        return nullptr;
    }
    sptr<SyncFence> fence = SyncFence::ReadFromMessageParcel(parcel);
    auto uiTimestamp = parcel.ReadInt64();
    auto desiredPresentTimestamp = parcel.ReadInt64();
    auto isAutoTimestamp = parcel.ReadBool();
    HDRMetaDataType hdrMetaDataType = HDRMetaDataType::HDR_NOT_USED;
    std::vector<GraphicHDRMetaData> metaData{};
    GraphicHDRMetadataKey metaDataKey = GraphicHDRMetadataKey::GRAPHIC_MATAKEY_RED_PRIMARY_X;
    std::vector<uint8_t> metaDataSet{};
    ret = ReadMetaDataFromMessageParcel(parcel, hdrMetaDataType, metaData, metaDataKey, metaDataSet);
    if (ret != GSERROR_OK) {
        RS_LOGE("Transaction ReadMetaDataFromMessageParcel ret:%{public}d", ret);
    }
    auto transactionBuilder =
        Transaction::Builder(buffer, fence, damages, uiTimestamp, desiredPresentTimestamp, isAutoTimestamp);
    if (hdrMetaDataType == HDRMetaDataType::HDR_NOT_USED) {
        return transactionBuilder.Build();
    }
    return transactionBuilder.SetHdrMetaDataType(hdrMetaDataType)
        .SetMetaData(metaData)
        .SetMetaDataKey(metaDataKey)
        .SetMetaDataSet(metaDataSet)
        .Build();
}

GSError Transaction::ReadSurfaceBufferImpl(MessageParcel &parcel, uint32_t &sequence, sptr<SurfaceBuffer> &buffer,
    std::function<int(MessageParcel &parcel, std::function<int(Parcel &)> readFdDefaultFunc)> readSafeFdFunc)
{
    GSError ret = GSERROR_OK;
    sequence = parcel.ReadUint32();
    if (!parcel.ReadBool()) {
        RS_LOGE("Transaction ReadSurfaceBufferImpl no buffer, sequence:%{public}u", sequence);
        return GSERROR_INVALID_ARGUMENTS;
    }
    buffer = new SurfaceBufferImpl(sequence);
    ret = buffer->ReadFromMessageParcel(parcel, readSafeFdFunc);
    if (ret != GSERROR_OK) {
        RS_LOGE("Transaction buffer->ReadFromMessageParcel ret:%{public}d, sequence:%{public}u", ret, sequence);
        return ret;
    }
    ret = buffer->ReadBufferRequestConfig(parcel);
    return ret;
}

GSError Transaction::WriteSurfaceBufferImpl(MessageParcel &parcel, uint32_t sequence, const sptr<SurfaceBuffer> &buffer,
    bool hasBuffer)
{
    if (!parcel.WriteUint32(sequence)) {
        return GSERROR_BINDER;
    }
    if (!parcel.WriteBool(buffer != nullptr)) {
        return GSERROR_BINDER;
    }
    if (buffer != nullptr) {
        auto ret = GSERROR_OK;
        if (hasBuffer) {
            buffer->WriteToMessageParcel(parcel);
            if (ret != GSERROR_OK) {
                return ret;
            }
        }
        ret = buffer->WriteBufferRequestConfig(parcel);
        if (ret != GSERROR_OK) {
            return ret;
        }
    }
    return GSERROR_OK;
}

GSError Transaction::ReadMetaDataFromMessageParcel(MessageParcel &parcel, HDRMetaDataType &hdrMetaDataType,
    std::vector<GraphicHDRMetaData> &metaData, GraphicHDRMetadataKey &key, std::vector<uint8_t> &metaDataSet)
{
    hdrMetaDataType = static_cast<HDRMetaDataType>(parcel.ReadUint32());
    if (hdrMetaDataType == HDRMetaDataType::HDR_NOT_USED) {
        return GSERROR_OK;
    }
    if (ReadHDRMetaData(parcel, metaData) != GSERROR_OK) {
        return GSERROR_BINDER;
    }
    key = static_cast<GraphicHDRMetadataKey>(parcel.ReadUint32());
    if (ReadHDRMetaDataSet(parcel, metaDataSet) != GSERROR_OK) {
        return GSERROR_BINDER;
    }
    return GSERROR_OK;
}

GSError Transaction::WriteMetaDataToMessageParcel(MessageParcel &parcel, HDRMetaDataType hdrMetaDataType,
    const std::vector<GraphicHDRMetaData> &metaData, const GraphicHDRMetadataKey key,
    const std::vector<uint8_t> &metaDataSet)
{
    if (!parcel.WriteUint32(static_cast<uint32_t>(hdrMetaDataType))) {
        return GSERROR_BINDER;
    }
    if (hdrMetaDataType == HDRMetaDataType::HDR_NOT_USED) {
        return GSERROR_OK;
    }
    auto ret = WriteHDRMetaData(parcel, metaData);
    if (ret != GSERROR_OK) {
        return ret;
    }
    if (!parcel.WriteUint32(static_cast<uint32_t>(key))) {
        return GSERROR_BINDER;
    }
    ret = WriteHDRMetaDataSet(parcel, metaDataSet);
    if (ret != GSERROR_OK) {
        return ret;
    }
    return GSERROR_OK;
}

void RSTransactionManager::OnBufferDeleteForRS(uint32_t sequence)
{
    if (onBufferDeleteForRSMainThread_ != nullptr) {
        onBufferDeleteForRSMainThread_(sequence);
    }
    if (onBufferDeleteForRSHardwareThread_ != nullptr) {
        onBufferDeleteForRSHardwareThread_(sequence);
    }
}
} // namespace Rosen
} // namespace OHOS