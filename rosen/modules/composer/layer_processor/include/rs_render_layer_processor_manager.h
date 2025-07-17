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

#ifndef RS_RENDER_LAYER_PROCESSOR_MANAGER_H
#define RS_RENDER_LAYER_PROCESSOR_MANAGER_H

#include "rs_render_layer_processor.h"

namespace OHOS::Rosen {
class RSRenderLayerProcessorManager {
public:
    static RSRenderLayerProcessorManager& GetInstance();

    void Start();
    void CreateRenderLayerProcessor(std::shared_ptr<HdiOutput>& output);
    void DestroyRenderLayerProcessor(std::shared_ptr<HdiOutput>& output);
    template<typename Task, typename Return = std::invoke_result_t<Task>>
    std::future<Return> ScheduleTask(Task&& task)
    {
        auto [scheduledTask, taskFuture] = Detail::ScheduledTask<Task>::Create(std::forward<Task&&>(task));
        PostTask([t(std::move(scheduledTask))]() { t->Run(); });
        return std::move(taskFuture);
    }
    void PostTask(const std::function<void()>& task);
    void PostSyncTask(const std::function<void()>& task);
    void PostDelayTask(const std::function<void()>& task, int64_t delayTime);
    void PostLayerProcessorTask(const std::function<void()>& task, ScreenId screenId, bool isSyncTask);
    void PostLayerProcessorDelayTask(const std::function<void()>& task, ScreenId screenId, int64_t delayTime);
    void DumpInfo(DfxString& log);

private:
    RSRenderLayerProcessorManager() = default;
    ~RSRenderLayerProcessorManager() = default;
    RSRenderLayerProcessorManager(const RSRenderLayerProcessorManager &) = delete;
    RSRenderLayerProcessorManager(const RSRenderLayerProcessorManager &&) = delete;
    RSRenderLayerProcessorManager &operator = (const RSRenderLayerProcessorManager &) = delete;
    RSRenderLayerProcessorManager &operator = (const RSRenderLayerProcessorManager &&) = delete;
    std::shared_ptr<RSRenderLayerProcessor> GetRenderLayerProcessor(ScreenId screenId);

    std::unordered_map<ScreenId, std::shared_ptr<RSRenderLayerProcessor>> layerProcessorMap_;
    std::shared_ptr<AppExecFwk::EventRunner> runner_ = nullptr;
    std::shared_ptr<AppExecFwk::EventHandler> handler_ = nullptr;
    std::mutex mutex_;
    int32_t tid_;
}
} // namespace OHOS
#endif // RS_RENDER_LAYER_PROCESSOR_MANAGER_H