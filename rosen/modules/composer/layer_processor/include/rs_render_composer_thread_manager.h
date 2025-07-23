/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * 
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef RS_RENDER_COMPOSER_THREAD_MANAGER_H
#define RS_RENDER_COMPOSER_THREAD_MANAGER_H

#include "rs_render_composer_thread.h"

namespace OHOS::Rosen {
class RSRenderComposerThreadManager {
public:
    RSRenderComposerThreadManager(std::shared_ptr<AppExecFwk::EventHandler>& handler);
    ~RSRenderComposerThreadManager() = default;
    void OnScreenConnect(std::shared_ptr<HdiOutput>& output);
    void OnScreenDisconnect(std::shared_ptr<HdiOutput>& output);
    void OnScreenChange(std::shared_ptr<HdiOutput>& output); 
    
    std::shared_ptr<RSRenderComposerThread> GetRSRenderComposerThread(ScreenId screenId);
    void PostTask(const std::function<void()>& task);
    void PostSyncTask(const std::function<void()>& task);
    void PostDelayTask(const std::function<void()>& task, int64_t delayTime);

private:
    std::unordered_map<ScreenId, std::shared_ptr<RSRenderComposerThread>> rsRenderComposerThreadMap_;
    std::shared_ptr<AppExecFwk::EventHandler> handler_ = nullptr;
    std::mutex mutex_;
}
} // namespace OHOS
#endif // RS_RENDER_COMPOSER_THREAD_MANAGER_H