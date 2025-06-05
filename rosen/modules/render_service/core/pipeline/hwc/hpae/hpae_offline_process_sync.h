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

#ifndef RS_HPAE_OFFLINE_PROCESS_SYNC_H
#define RS_HPAE_OFFLINE_PROCESS_SYNC_H

#include "pipeline/hwc/hpae/hpae_offline_processor.h"

namespace OHOS::Rosen {
class RSB_EXPORT HpaeOfflineProcessSync final {
public:
    static HpaeOfflineProcessSync& Instance();
    HpaeOfflineProcessSync(const HpaeOfflineProcessSync&) = delete;
    HpaeOfflineProcessSync(const HpaeOfflineProcessSync&&) = delete;
    HpaeOfflineProcessSync& operator=(const HpaeOfflineProcessSync&) = delete;
    HpaeOfflineProcessSync& operator=(const HpaeOfflineProcessSync&&) = delete;

    std::weak_ptr<HpaeOfflineProcessor::ProcessOfflineStatus> RegisterPostedTask(void* ptr);
    static void markTaskDoneAndSetResult(std::weak_ptr<HpaeOfflineProcessor::ProcessOfflineStatus> statusWeakPtr,
        const HpaeOfflineProcessor::ProcessOfflineResult& processOfflineResult);
    bool WaitForTaskAndGetResult(void* ptr, HpaeOfflineProcessor::ProcessOfflineResult& processOfflineResult,
        std::chrono::milliseconds timeout = std::chrono::milliseconds::max());

    int getPoolSize();

private:
    HpaeOfflineProcessSync() {};
    std::unordered_map<void *, std::shared_ptr<HpaeOfflineProcessor::ProcessOfflineStatus> > taskPool_;
    std::mutex poolMtx_;
};
}
#endif // RS_HPAE_OFFLINE_SYNC_H