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

#ifndef RS_RENDER_LAYER_COMPOSER_H
#define RS_RENDER_LAYER_COMPOSER_H

#include <mutex>
#include "event_handler.h"
#include "rs_layer_composer.h"

namespace OHOS::Rosen {
enum ComposerLayerTaskType {
    ADD_COMPOSER_LAYER,
    UPDATE_COMPOSER_LAYER,
    DELETE_COMPOSER_LAYER,
};
class RSRenderLayerComposer {
public:
    RSRenderLayerComposer(std::shared_ptr<HdiOutput>& output);
    ~RSRenderLayerComposer() = default;

    void PostTask(const std::function<void()>& task);
    void PostSyncTask(const std::function<void()>& task);
    void PostDelayTask(const std::function<void()>& task, int64_t delayTime);

    void HandleComposerLayer(NodeId layerId, ComposerLayerTaskType eventType);
    void ComposerFrame();

private:
    std::future<Return> ScheduleTask(Task&& task)
    {
        auto [scheduledTask, taskFuture] = Detail::ScheduledTask<Task>::Create(std::forward<Task&&>(task));
#ifdef RS_ENABLE_GPU
        PostTask([t(std::move(scheduledTask))]() { t->Run(); });
#endif
        return std::move(taskFuture);
    }
    std::shared_ptr<AppExecFwk::EventRunner> runner_ = nullptr;
    std::shared_ptr<AppExecFwk::EventHandler> handler_ = nullptr;
    std::shared_ptr<RSLayerComposer> layerComposer_;
}
} // namespace OHOS
#endif // RS_RENDER_LAYER_PROCESSOR_H