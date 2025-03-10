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

#ifndef RENDER_SERVICE_CORE_PIPELINE_HARDWARE_THREAD_RS_HARDWARE_THREAD_MANAGER_H
#define RENDER_SERVICE_CORE_PIPELINE_HARDWARE_THREAD_RS_HARDWARE_THREAD_MANAGER_H

#include <mutex>
#include <unordered_map>
#include <memory>

#include "rs_hardware_thread.h"
#include "common/rs_singleton.h"
#include "screen_manager/screen_types.h"
#include "hdi_backend.h"
#include "transaction/hdi_layer_info.h"

namespace OHOS {
namespace Rosen {

// 硬件线程管理类，负责管理多个硬件线程实例
class RSHardwareThreadManager {
public:
    static RSHardwareThreadManager& Instance();
    
    // 根据屏幕ID获取对应的硬件线程实例
    RSHardwareThread& GetHardwareThread(ScreenId screenId);
    
    // 移除指定屏幕ID的硬件线程实例
    void RemoveHardwareThread(ScreenId screenId);
    
    // 获取所有硬件线程的屏幕ID列表
    std::vector<ScreenId> GetAllScreenIds() const;
    
    // 清理所有硬件线程
    void ClearAllHardwareThreads();

    void CommitAndReleaseLayers(ScreenId screenId, OutputPtr output, const std::vector<LayerInfoPtr>& layers);
private:
    RSHardwareThreadManager() = default;
    ~RSHardwareThreadManager() = default;

    mutable std::mutex mutex_;
    std::unordered_map<ScreenId, std::shared_ptr<RSHardwareThread>> hardwareThreadMap_;
};

} // namespace Rosen
} // namespace OHOS

#endif // RENDER_SERVICE_CORE_PIPELINE_HARDWARE_THREAD_RS_HARDWARE_THREAD_MANAGER_H 