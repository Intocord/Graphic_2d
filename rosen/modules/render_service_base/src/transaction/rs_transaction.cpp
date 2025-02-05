/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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

#include "rs_transaction.h"
#include <iostream> // 用于调试输出（可选）

namespace OHOS {
namespace Rosen {

RSTransactionManager(int64_t uniqueId, std::string name, uint32_t maxQueueSize,
                     sprt<RSITransactionCallback> transactionCallback)
    :maxQueueSize_(maxQueueSize), uniqueId_(uniqueId), name_(name), transactionCallback_(transactionCallback)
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

GSError RegisterTransactionListener(sptr<IBufferConsumerListener> transactionListener)
{
    GSError ret = transactionCallback->RegisterTransactionListener(transactionListener);
    if (ret != GSERROR_OK) {
        return ret;
    }
    transactionListener_ = transactionListener; //是否有必要？
    return GSERROR_OK;
}

uint32_t RSTransactionManager::GetTransactionQueueSize()
{
    std::lock_guard<std::mutex> lock(mutex_);
    return pendingTransactionQueue_.size();
}

GSError RSTransactionManager::CleanCache(bool isCleanAll)
{
    if (transactionCallback_ == nullptr) {
        return GSERROR_INTERNAL;
    }
    return transactionCallback_->CleanCache();
}

GSError RSTransactionManager::GoBackground()
{
    if (transactionCallback_ == nullptr) {
        return GSERROR_INTERNAL;
    }
    return transactionCallback_->GoBackground();
}

/**
 * 将Transaction添加到队列
 */
void RSTransactionManager::QueueTransaction(const RSTransaction& transaction)
{
    std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全

    if (pendingTransactionQueue_.size() + 1 >= maxQueueSize_) { //要确保
        // 超过最大队列大小，移除最早的Transaction
        sptr<RSTransaction> transaction = DequeueTransactionLocked();
        OnCompleted(transaction->bufferSeqNum_);
    }
    pendingTransactionQueue_.push_back(transaction);

    transactionListener_->OnBufferAvailable();
}

/**
 * 从队列中取出一个Transaction
 */
sptr<RSTransaction> RSTransactionManager::DequeueTransaction() {
    std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全
    return DequeueTransactionLocked();
}

GSError DequeueTransaction(sptr<SurfaceBuffer>& buffer, sptr<SyncFence>& fence,
                                       int64_t &timestamp, std::vector<Rect>& damages)
{
    sptr<RSTransaction> rsTransaction = nullptr;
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
sptr<RSTransaction> RSTransactionManager::DequeueTransactionLocked()
{
    if (pendingTransactionQueue_.empty()) {
        return nullptr;
    }

    sptr<RSTransaction> transaction = pendingTransactionQueue_.front();
    pendingTransactionQueue_.erase(pendingTransactionQueue_.begin());
    return transaction;
}

/**
 * 查找特定序列号的Transaction
 */
sptr<RSTransaction> RSTransactionManager::FindTransaction(int32_t bufferSeqNum) {
    std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全

    for (const auto& transaction : pendingTransactionQueue_) {
        if (transaction->bufferSeqNum_ == bufferSeqNum) { 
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
    CleanCache();
}

/**
 * 删除特定序列号的Transaction
 */
void RSTransactionManager::RemoveTransaction(int32_t bufferSeqNum) {
    std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全

    auto it = std::remove_if(pendingTransactionQueue_.begin(), pendingTransactionQueue_.end(),
                             [bufferSeqNum](const RSTransaction& transaction) {
                                 return transaction.bufferSeqNum_ == bufferSeqNum;
                             });
    if (it != pendingTransactionQueue_.end()) {
        pendingTransactionQueue_.erase(it, pendingTransactionQueue_.end());
    }
}

/**
 * Transaction完成时的回调触发逻辑
 */
GSError RSTransactionManager::OnCompleted(int32_t bufferSeqNum, int32_t syncFence) {
    std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全

    if (transactionCallback_) {
        transactionCallback_->OnCompleted(bufferSeqNum, syncFence); // 调用回调函数
    } else {
        std::cerr << "RSTransactionManager::OnCompleted no transaction callback function set!" << std::endl;
    }
}

} // namespace Rosen
} // namespace OHOS
