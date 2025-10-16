/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#ifndef RENDER_SERVICE_COMPOSER_CLIENT_PIPELINE_RS_RENDER_COMPOSER_CLIENT_H
#define RENDER_SERVICE_COMPOSER_CLIENT_PIPELINE_RS_RENDER_COMPOSER_CLIENT_H

#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <vector>
#include <map>
#include <functional>

#include "rs_layer_context.h"
#include "irs_render_to_composer_connection.h"

namespace OHOS {
namespace Rosen {
class RSRenderComposerClient {
public:
    RSRenderComposerClient(bool isMultiProcess, const sptr<IRSRenderToComposerConnection>& conn);
    ~RSRenderComposerClient() = default;

    static std::shared_ptr<RSRenderComposerClient> Create(bool isMultiProcess,
        const sptr<IRSRenderToComposerConnection>& conn);
    
    void AddRSLayer(const std::shared_ptr<RSLayer>& rsLayer);
    void RemoveRSLayer(const std::shared_ptr<RSLayer>& rsLayer);
    void ClearAllRSLayer();
    void UpdateLayerProperty(RSLayerId rsLayerId);
    std::shared_ptr<RSLayer> GetRSLayer(RSLayerId rsLayerId);

    void CommitRSLayer(CommitLayerInfo& commitLayerInfo);
    void ReleaseLayerBuffers(uint64_t screenId,
        std::vector<std::tuple<RSLayerId, bool, GraphicPresentTimestamp>>& timestampVec,
        std::vector<std::tuple<RSLayerId, sptr<SurfaceBuffer>, sptr<SyncFence>>>& releaseBufferFenceVec);

    bool RegistOnBufferReleaseFunc(OnBufferReleaseFunc onBufferReleaseFunc);

    std::shared_ptr<RSLayerContext> GetRSLayerContext() const;

    void ClearFrameBufferIfNeed();
    inline bool IsMultiProcess() const
    {
        return isMultiProcess_;
    }
    void CleanLayerBufferBySurfaceId(uint64_t surfaceId);
    void UpdatePipelineParam(PipelineParam& pipelineParam);
    void DumpLayersInfo(std::string &dumpString);
    void DumpCurrentFrameLayers();
private:
    bool WaitComposerThreadTaskExecute(std::unique_lock<std::mutex>& lock);
    void NotifyComposerThreadCanExecuteTask();
    uint32_t GetUnExecuteTaskNum();
    void IncUnExecuteTaskNum();
    void SubUnExecuteTaskNum();
    std::mutex clientMutex_;
    std::shared_ptr<RSLayerContext> rsLayerContext_;
    bool isMultiProcess_;
    std::condition_variable composerThreadTaskCond_;
    std::atomic<uint32_t> unExecuteTaskNum_ = 0;
    PipelineParam pipelineParam_;
};
} // namespace Rosen
} // namespace OHOS
#endif // RENDER_SERVICE_COMPOSER_CLIENT_PIPELINE_RS_RENDER_COMPOSER_CLIENT_H