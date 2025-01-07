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

/**
 * RSTransaction 析构函数
 */
RSTransaction::~RSTransaction() {
    // 资源释放逻辑（如有需要）
}

/**
 * RSTransactionManager 析构函数
 */
RSTransactionManager::~RSTransactionManager() {
    // 清理回调或队列资源（如有需要）
}

uint32_t GetTransactionQueueSize()
{
    std::lock_guard<std::mutex> lock(mutex_);
    return mPendingTransactionQueue_.size();
}

/**
 * 将Transaction添加到队列
 */
void RSTransactionManager::queueTransaction(const RSTransaction& transaction)
{
    std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全

    if (mPendingTransactionQueue_.size() + 1 >= maxQueueSize_) { //要确保
        // 超过最大队列大小，移除最早的Transaction
        sptr<RSTransaction> transaction = dequeueTransactionLocked();
        OnCompleted(transaction->bufferSeqNum_);
    }
    mPendingTransactionQueue_.push_back(transaction);

    transactionListener_->OnBufferAvailable();
}

/**
 * 从队列中取出一个Transaction
 */
sptr<RSTransaction> RSTransactionManager::dequeueTransaction() {
    std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全
    return dequeueTransactionLocked();
}

sptr<RSTransaction> RSTransactionManager::dequeueTransactionLocked()
{
    if (mPendingTransactionQueue_.empty()) {
        return nullptr;
    }

    sptr<RSTransaction> transaction = mPendingTransactionQueue_.front();
    mPendingTransactionQueue_.erase(mPendingTransactionQueue_.begin());
    return transaction;
}

/**
 * 查找特定序列号的Transaction
 */
sptr<RSTransaction> RSTransactionManager::findTransaction(int32_t bufferSeqNum) {
    std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全

    for (const auto& transaction : mPendingTransactionQueue_) {
        if (transaction->bufferSeqNum_ == bufferSeqNum) { // 假设存在公开的 bufferSeqNum_ 获取方式
            return transaction;
        }
    }

    return nullptr;
}

/**
 * 清空Transaction队列
 */
void RSTransactionManager::clearTransactionQueue() {
    std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全
    mPendingTransactionQueue_.clear();
}

/**
 * 删除特定序列号的Transaction
 */
void RSTransactionManager::removeTransaction(int32_t bufferSeqNum) {
    std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全

    auto it = std::remove_if(mPendingTransactionQueue_.begin(), mPendingTransactionQueue_.end(),
                             [bufferSeqNum](const RSTransaction& transaction) {
                                 return transaction.bufferSeqNum_ == bufferSeqNum;
                             });
    if (it != mPendingTransactionQueue_.end()) {
        mPendingTransactionQueue_.erase(it, mPendingTransactionQueue_.end());
    }
}

/**
 * Transaction完成时的回调触发逻辑
 */
void RSTransactionManager::OnCompleted(int32_t bufferSeqNum) {
    std::lock_guard<std::mutex> lock(mutex_); // 加锁确保线程安全

    if (OnCompletedCallbackfunc_) {
        OnCompletedCallbackfunc_(bufferSeqNum); // 调用回调函数
    } else {
        std::cerr << "No OnCompleted callback function set!" << std::endl;
    }
}

} // namespace Rosen
} // namespace OHOS
