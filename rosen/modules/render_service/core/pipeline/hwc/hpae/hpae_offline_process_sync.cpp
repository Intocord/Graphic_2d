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
#include "pipeline/hwc/hpae/hpae_offline_process_sync.h"

namespace OHOS {
namespace Rosen {

HpaeOfflineProcessSync& HpaeOfflineProcessSync::Instance()
{
    static HpaeOfflineProcessSync instance;
    return instance;
}

std::weak_ptr<HpaeOfflineProcessor::ProcessOfflineStatus> HpaeOfflineProcessSync::RegisterPostedTask(void* ptr)
{
    RS_LOGE("wybDebug HpaeOfflineProcessSync::RegisterPostedTask");
    auto status = std::make_shared<HpaeOfflineProcessor::ProcessOfflineStatus>();
    std::weak_ptr<HpaeOfflineProcessor::ProcessOfflineStatus> statusWeakPtr = status;
    {
        std::lock_guard<std::mutex> lock(poolMtx_);
        taskPool_[ptr] = status;
    }
    return statusWeakPtr;
}

void HpaeOfflineProcessSync::markTaskDoneAndSetResult(std::weak_ptr<HpaeOfflineProcessor::ProcessOfflineStatus> statusWeakPtr,
    const HpaeOfflineProcessor::ProcessOfflineResult& processOfflineResult)
{
    if (auto status = statusWeakPtr.lock()) {
        RS_LOGE("wybDebug HpaeOfflineProcessSync::markTaskDoneAndSetResult");
        {
            std::lock_guard<std::mutex> lock(status->mtx);
            status->done = true;
            status->result = processOfflineResult;
        }
        status->cv.notify_one();
    }
}

bool HpaeOfflineProcessSync::WaitForTaskAndGetResult(void* ptr, HpaeOfflineProcessor::ProcessOfflineResult& processOfflineResult,
    std::chrono::milliseconds timeout)
{
    std::shared_ptr<HpaeOfflineProcessor::ProcessOfflineStatus> status = nullptr;
    {
        std::lock_guard<std::mutex> lock(poolMtx_);
        if (taskPool_.find(ptr) == taskPool_.end()) {
            RS_LOGE("wybDebug HpaeOfflineProcessSync::WaitForTaskAndGetResult taskPool has not wanted task");
            return false;
        }
        status = std::move(taskPool_[ptr]);
        taskPool_.erase(ptr);
    }

    if (!status) {
        RS_LOGE("wybDebug HpaeOfflineProcessSync::WaitForTaskAndGetResult task is null");
        return false;
    }

    std::unique_lock<std::mutex> lock(status->mtx);
    if (timeout == std::chrono::milliseconds::max()) {
        status->cv.wait(lock, [&] { return status->done; });
    } else {
        if (!status->cv.wait_for(lock, timeout, [&] { return status->done; })) {
            RS_LOGE("wybDebug HpaeOfflineProcessSync::WaitForTaskAndGetResult wait tasl timeout");
            return false;
        }
    }
    processOfflineResult = status->result;
    return true;
}

int HpaeOfflineProcessSync::getPoolSize()
{
    std::lock_guard<std::mutex> lock(poolMtx_);
    return taskPool_.size();
}

} // namespace Rosen
} // namespace OHOS