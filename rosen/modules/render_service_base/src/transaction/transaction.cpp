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

#include <iostream> // 调试输出
#include "platform/common/rs_log.h"
#include <rs_trace.h>
#include "surface_buffer_impl.h"
#include "surface_utils.h"
#include "buffer_utils.h"
#include <sync_fence.h>

namespace OHOS {
namespace Rosen {


RSTransactionManager::RSTransactionManager(uint64_t uniqueId, std::string name, uint32_t maxQueueSize,
                         sptr<RSITransactionCallback> transactionCallback,
                         sptr<IBufferConsumerListener> transactionListener)
    :uniqueId_(uniqueId), name_(name), maxQueueSize_(maxQueueSize), transactionCallback_(transactionCallback),
    transactionListener_(transactionListener)
{
    if (transactionCallback == nullptr) {
        throw std::invalid_argument("transactionCallback cannot be nullptr");
    }
    pendingTransactionQueue_.reserve(maxQueueSize_ - 1);
}

/**
 * RSTransactionManager 析构函数
 */
RSTransactionManager::~RSTransactionManager()
{   
}

uint32_t RSTransactionManager::GetTransactionQueueSize()
{
    std::lock_guard<std::mutex> lock(mutex_);
    return pendingTransactionQueue_.size();
}

int32_t RSTransactionManager::CleanCache(bool isCleanAll)
{
    if (transactionCallback_ == nullptr) {
        return GSERROR_INTERNAL;
    }
    CleanCacheRet cleanCacheRet = {
        .queueId = GetUniqueId(),
        .isCleanAll = isCleanAll,
    };
    return transactionCallback_->CleanCache(cleanCacheRet);
}

int32_t RSTransactionManager::GoBackground()
{
    if (transactionCallback_ == nullptr) {
        return GSERROR_INTERNAL;
    }
    return transactionCallback_->GoBackground(GetUniqueId());
}

/**
 * 将Transaction添加到队列
 */
void RSTransactionManager::QueueTransaction(sptr<Transaction>& transaction)
{
    std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全

    if (pendingTransactionQueue_.size() + 1 >= maxQueueSize_) { //要确保
        // 超过最大队列大小，移除最早的Transaction
        sptr<Transaction> transaction = DequeueTransactionLocked();
        OnCompleted(transaction->GetBufferSeqNum());
    }
    pendingTransactionQueue_.push_back(transaction);

    transactionListener_->OnBufferAvailable();
}

/**
 * 从队列中取出一个Transaction
 */
sptr<Transaction> RSTransactionManager::DequeueTransaction() {
    std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全
    return DequeueTransactionLocked();
}

GSError RSTransactionManager::DequeueTransaction(sptr<SurfaceBuffer>& buffer, sptr<SyncFence>& fence,
                                                 int64_t &timestamp, std::vector<Rect>& damages)
{
    sptr<Transaction> rsTransaction = nullptr;
    {
        std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全
        rsTransaction = DequeueTransactionLocked();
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
sptr<Transaction> RSTransactionManager::DequeueTransactionLocked()
{
    if (pendingTransactionQueue_.empty()) {
        return nullptr;
    }

    sptr<Transaction> transaction = pendingTransactionQueue_.front();
    pendingTransactionQueue_.erase(pendingTransactionQueue_.begin());
    return transaction;
}

/**
 * 查找特定序列号的Transaction
 */
sptr<Transaction> RSTransactionManager::FindTransaction(uint32_t bufferSeqNum) {
    std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全

    for (const auto& transaction : pendingTransactionQueue_) {
        if (transaction->GetBufferSeqNum() == bufferSeqNum) { 
            return transaction;
        }
    }

    return nullptr;
}

/**
 * 清空Transaction队列
 * 方案一：cleanCache + clear()
 * 方案二：遍历执行onComplete
 */
void RSTransactionManager::ClearTransactionQueue() {
    std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全
    pendingTransactionQueue_.clear();
    CleanCache(true);
}

/**
 * 删除特定序列号的Transaction
 */
void RSTransactionManager::RemoveTransaction(uint32_t bufferSeqNum) {
    std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全

    auto it = std::remove_if(pendingTransactionQueue_.begin(), pendingTransactionQueue_.end(),
                             [bufferSeqNum](const sptr<Transaction>& transaction) {
                                 return transaction->GetBufferSeqNum() == bufferSeqNum;
                             });
    if (it != pendingTransactionQueue_.end()) {
        pendingTransactionQueue_.erase(it, pendingTransactionQueue_.end());
    }
}

/**
 * Transaction完成时的回调触发逻辑
 */
int32_t RSTransactionManager::OnCompleted(uint32_t bufferSeqNum, const sptr<SyncFence>& releaseFence)
{
    std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全

    if (transactionCallback_) {
        OnCompletedRet onCompletedRet = {
            .queueId = GetUniqueId(),
            .bufferSeqNum = bufferSeqNum,
            .releaseFence = releaseFence,
        };
        return transactionCallback_->OnCompleted(onCompletedRet); // 调用回调函数
    } else {
        std::cerr << "RSTransactionManager::OnCompleted no transaction callback function set!" << std::endl;
        return 1;
    }
}


int32_t RSTransactionManager::OnCompleted(sptr<Transaction>& transaction, const sptr<SyncFence>& releaseFence)
{
   return OnCompleted(transaction->GetBuffer()->GetSeqNum(), releaseFence);
}

int32_t RSTransactionManager::OnCompleted(sptr<SurfaceBuffer>& buffer, const sptr<SyncFence>& releaseFence)
{
    return OnCompleted(buffer->GetSeqNum(), releaseFence);
}

int32_t RSTransactionManager::OnCompleted(uint32_t bufferSeqNum)
{
    return OnCompleted(bufferSeqNum, SyncFence::InvalidFence());
}
GSError RSTransactionManager::GetLastTransaction(sptr<Transaction>& transaction, float matrix[BUFFER_MATRIX_SIZE],
    uint32_t matrixSize, bool isUseNewMatrix)
{
    if (matrixSize != BUFFER_MATRIX_SIZE) {
        return GSERROR_INVALID_ARGUMENTS;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    transaction = lastTransaction_;
    sptr<SurfaceBuffer> buffer = lastTransaction_->GetBuffer();
    GetLastTransactionLocked(buffer, matrix, matrixSize, isUseNewMatrix);
    if (transaction == nullptr) {
        RS_LOGE("There is currently no buffer in the pending transaction queue.");
        return GSERROR_NO_BUFFER;
    }
    return GSERROR_OK;
}

void RSTransactionManager::GetLastTransactionLocked(sptr<SurfaceBuffer>& buffer, float matrix[BUFFER_MATRIX_SIZE],
    uint32_t matrixSize, bool isUseNewMatrix)
{
    auto utils = SurfaceUtils::GetInstance();
    Rect damage = {};
    damage.w = buffer->GetWidth();
    damage.h = buffer->GetHeight();
    GraphicTransformType transform = buffer->GetSurfaceBufferTransform(); 
    if (isUseNewMatrix) {
        utils->ComputeTransformMatrixV2(matrix, matrixSize, buffer, transform, damage);
    } else {
        utils->ComputeTransformMatrix(matrix, matrixSize, buffer, transform, damage); 
    }
}

GSError RSTransactionManager::AcquireLastTransaction(sptr<Transaction>& transaction,
    float matrix[BUFFER_MATRIX_SIZE], uint32_t matrixSize, bool isUseNewMatrix)
{
    if (matrixSize != BUFFER_MATRIX_SIZE) {
        RS_LOGE("The parameter matrixSize(%{public}u) is invalid and should be %{public}u.",
            matrixSize, BUFFER_MATRIX_SIZE);
        return GSERROR_INVALID_ARGUMENTS;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    if (acquireLastTransaction_ != nullptr) {
        RS_LOGE("Last flushed buffer(%{public}d) is using, uniqueId: %{public}" PRIu64 ".",
            acquireLastTransaction_->GetBufferSeqNum(), uniqueId_);
        return GSERROR_BUFFER_STATE_INVALID;
    }
    transaction = lastTransaction_;
    sptr<SurfaceBuffer> buffer = lastTransaction_->GetBuffer();
    GetLastTransactionLocked(buffer, matrix, matrixSize, isUseNewMatrix);
    if (transaction == nullptr) {
        RS_LOGE("There is currently no buffer in the pending transaction queue.");
        return GSERROR_NO_BUFFER;
    }
    acquireLastTransaction_ = transaction;
    RS_TRACE_NAME_FMT("AcquireLastTransaction name: %s queueId: %" PRIu64 " seq: %u", name_.c_str(), uniqueId_,
        acquireLastTransaction_->GetBufferSeqNum());
    return GSERROR_OK;
}

GSError RSTransactionManager::ReleaseLastTransaction(sptr<Transaction> transaction)
{
    return ReleaseLastTransaction(transaction->GetBufferSeqNum());
}

GSError RSTransactionManager::ReleaseLastTransaction(uint32_t bufferSeqNum)
{
    RS_TRACE_NAME_FMT("ReleaseLastTransaction name: %s queueId: %" PRIu64 " seq: %u", name_.c_str(), uniqueId_,
        bufferSeqNum);
    std::lock_guard<std::mutex> lock(mutex_);
    if (acquireLastTransaction_ == nullptr || acquireLastTransaction_->GetBufferSeqNum() != bufferSeqNum) {
        RS_LOGE("ReleaseLastTransaction acquireLastTransaction:%{public}d, input transaction:%{public}d, uniqueId: "
            "%{public}" PRIu64 ".", acquireLastTransaction_->GetBufferSeqNum(), bufferSeqNum, uniqueId_);
        return GSERROR_BUFFER_STATE_INVALID;
    }
    acquireLastTransaction_ = nullptr;
    return GSERROR_OK;
}

GSError Transaction::WriteToMessageParcel(MessageParcel& parcel)
{
    if (buffer_ == nullptr || fence_ == nullptr) {
        return GSERROR_INTERNAL;
    }
    uint32_t size = damages_.size();
    if (size > SURFACE_PARCEL_SIZE_LIMIT) {
        RS_LOGE("WriteToMessageParcel more than limit");
        return GSERROR_INVALID_ARGUMENTS;
    }
    if (!parcel.WriteUint32(size)) {
        return GSERROR_BINDER;
    }
    for (const auto& rect : damages_) {
        if (!parcel.WriteInt32(rect.x) || !parcel.WriteInt32(rect.y)
            || !parcel.WriteInt32(rect.w) || !parcel.WriteInt32(rect.h)) {
            return GSERROR_BINDER;
        }
    }
    GSError ret = WriteSurfaceBufferImpl(parcel, buffer_->GetSeqNum(), buffer_);
    if (ret != GSERROR_OK) {
        return ret;
    }
    if (!fence_->WriteToMessageParcel(parcel) || !parcel.WriteInt64(uiTimestamp_)) {
        return GSERROR_BINDER;
    }
    return GSERROR_OK;
}

sptr<Transaction> Transaction::ReadFromMessageParcel(MessageParcel& parcel)
{
    uint32_t size = parcel.ReadUint32();
    if (size == 0) {
        RS_LOGE("Read rsTransaction damages size is 0");
        return nullptr;
    }
    if (size > SURFACE_PARCEL_SIZE_LIMIT) {
        RS_LOGE("Read rsTransaction damages size more than limit");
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
        return nullptr;
    }
    sptr<SyncFence> fence = SyncFence::ReadFromMessageParcel(parcel);
    auto uiTimestamp = parcel.ReadInt64();
    return sptr<Transaction>(new Transaction(buffer, fence, damages, uiTimestamp));
}

GSError Transaction::ReadSurfaceBufferImpl(MessageParcel &parcel, uint32_t &sequence, sptr<SurfaceBuffer> &buffer,
    std::function<int(MessageParcel &parcel, std::function<int(Parcel &)>readFdDefaultFunc)> readSafeFdFunc)
{
    GSError ret = GSERROR_OK;
    sequence = parcel.ReadUint32();
    if (parcel.ReadBool()) {
        buffer = new SurfaceBufferImpl(sequence);
        ret = buffer->ReadFromMessageParcel(parcel, readSafeFdFunc);
    }
    return ret;
}

GSError Transaction::WriteSurfaceBufferImpl(MessageParcel &parcel,
    uint32_t sequence, const sptr<SurfaceBuffer> &buffer)
{
    if (!parcel.WriteUint32(sequence)) {
        return GSERROR_BINDER;
    }
    if (!parcel.WriteBool(buffer != nullptr)) {
        return GSERROR_BINDER;
    }
    if (buffer != nullptr) {
        return buffer->WriteToMessageParcel(parcel);
    }
    return GSERROR_OK;
}
} // namespace Rosen
} // namespace OHOS
