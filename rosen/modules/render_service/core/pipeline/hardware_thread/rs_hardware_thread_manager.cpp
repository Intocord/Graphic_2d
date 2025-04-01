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

#include "rs_hardware_thread_manager.h"
#include "platform/common/rs_log.h"
#include "screen_manager/rs_screen_manager.h"

namespace OHOS {
namespace Rosen {

RSHardwareThreadManager& RSHardwareThreadManager::Instance()
{
    static RSHardwareThreadManager instance;
    return instance;
}

void RSHardwareThreadManager::CreateHardwareThread(ScreenId screenId)
{
    std::shared_ptr<RSHardwareThread> thread;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        auto iter = hardwareThreadMap_.find(screenId);
        if (iter != hardwareThreadMap_.end()) {
            RS_LOGE("RSHardwareThreadManager::GetHardwareThread repeat create screenid: %{public}" PRIu64, screenId);
            return;
        }

        thread = std::make_shared<RSHardwareThread>(screenId);
        hardwareThreadMap_[screenId] = thread;
    }
    thread->Start();
    RS_LOGI("RSHardwareThreadManager::GetHardwareThread created new thread for screenId: %{public}" PRIu64, screenId);
    return;
}

std::shared_ptr<RSHardwareThread> RSHardwareThreadManager::GetHardwareThread(ScreenId screenId)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto iter = hardwareThreadMap_.find(screenId);
    if (iter != hardwareThreadMap_.end()) {
        return iter->second;
    } else {
        RS_LOGE("RSHardwareThreadManager::GetHardwareThread not find screenId: %{public}" PRIu64, screenId);
        return nullptr;
    }
}

void RSHardwareThreadManager::RemoveHardwareThread(ScreenId screenId)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto iter = hardwareThreadMap_.find(screenId);
    if (iter != hardwareThreadMap_.end()) {
        RS_LOGI("RSHardwareThreadManager::RemoveHardwareThread removing thread for screenId: %{public}" PRIu64 "", screenId);
        hardwareThreadMap_.erase(iter);
    }
}

std::vector<ScreenId> RSHardwareThreadManager::GetAllScreenIds() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<ScreenId> screenIds;
    screenIds.reserve(hardwareThreadMap_.size());
    
    for (const auto& pair : hardwareThreadMap_) {
        screenIds.push_back(pair.first);
    }
    
    return screenIds;
}

void RSHardwareThreadManager::ClearAllHardwareThreads()
{
    std::lock_guard<std::mutex> lock(mutex_);
    RS_LOGI("RSHardwareThreadManager::ClearAllHardwareThreads clearing all hardware threads");
    hardwareThreadMap_.clear();
}

bool RSHardwareThreadManager::IsPhysicalScreen(ScreenId screenId)
{
    auto screenManager = CreateOrGetScreenManager();
    if (screenManager == nullptr) {
        RS_LOGE("RSHardwareThreadManager::ScheduleTask CreateOrGetScreenManager fail");
        return;
    }
    return screenManager->IsPhysicalScreen(screenId);
}
} // namespace Rosen
} // namespace OHOS 