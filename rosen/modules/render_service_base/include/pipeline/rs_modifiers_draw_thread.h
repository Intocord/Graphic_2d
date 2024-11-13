/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#ifndef RS_MODIFIERS_DRAW_THREAD_H
#define RS_MODIFIERS_DRAW_THREAD_H
#include <future>
#include <mutex>
#include <thread>

#include "event_handler.h"
#include "refbase.h"

#include "common/rs_common_def.h"
#include "modifier/rs_modifier_type.h"
#include "recording/draw_cmd_list.h"

namespace OHOS {
namespace Rosen {

namespace Detail {
template<typename Task>
class ScheduledTask : public RefBase {
public:
    static auto Create(Task&& task)
    {
        sptr<ScheduledTask<Task>> t(new ScheduledTask(std::forward<Task&&>(task)));
        return std::make_pair(t, t->task_.get_future());
    }

    void Run()
    {
        task_();
    }

private:
    explicit ScheduledTask(Task&& task) : task_(std::move(task)) {}
    ~ScheduledTask() override = default;

    using Return = std::invoke_result_t<Task>;
    std::packaged_task<Return()> task_;
};
} // namespace Detail

class RSModifiersDrawThread final {
public:
    static RSModifiersDrawThread& Instance();

    typedef std::function<void(std::shared_ptr<Drawing::DrawCmdList>)> DrawCallback;
    void DrawAsync(std::shared_ptr<Drawing::DrawCmdList>& recording, DrawCallback drawCallback, NodeId id);
    std::shared_ptr<Drawing::DrawCmdList> DrawSync(std::shared_ptr<Drawing::DrawCmdList>& recording, NodeId id);

    void DrawAsync(
        std::shared_ptr<Drawing::DrawCmdList>& recording, NodeId nodeId, RSModifierType type, bool isRenderServiceNode);

    void SetCacheDir(std::string path);

    const std::string& GetCacheDir()
    {
        return shaderCacheDir_;
    }

private:
    RSModifiersDrawThread();
    ~RSModifiersDrawThread();

    RSModifiersDrawThread(const RSModifiersDrawThread&) = delete;
    RSModifiersDrawThread(const RSModifiersDrawThread&&) = delete;
    RSModifiersDrawThread& operator=(const RSModifiersDrawThread&) = delete;
    RSModifiersDrawThread& operator=(const RSModifiersDrawThread&&) = delete;
    std::string shaderCacheDir_;

    std::shared_ptr<AppExecFwk::EventRunner> runner_ = nullptr;
    std::shared_ptr<AppExecFwk::EventHandler> handler_ = nullptr;
    std::mutex mutex_;
    bool isStarted_ = false;

    void Start();
    void PostTask(const std::function<void()>&& task);
    template<typename Task, typename Return = std::invoke_result_t<Task>>
    std::future<Return> ScheduleTask(Task&& task)
    {
        auto [scheduledTask, taskFuture] = Detail::ScheduledTask<Task>::Create(std::forward<Task&&>(task));
        PostTask([t(std::move(scheduledTask))]() { t->Run(); });
        return std::move(taskFuture);
    }

    friend class RSTransactionProxy;
};
} // namespace Rosen
} // namespace OHOS
#endif // RS_MODIFIERS_DRAW_THREAD_H