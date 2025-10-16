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

#ifndef RS_RENDER_PIPELINE_AGENT_H
#define RS_RENDER_PIPELINE_AGENT_H

#include "rs_render_pipeline.h"
 #include "ipc_callbacks/rs_iocclusion_change_callback.h"

namespace OHOS {
namespace Rosen {
class RSRenderPipelineAgent : public RefBase {
public:
    RSRenderPipelineAgent(sptr<RSRenderPipeline> rsRenderPipeline);
    ~RSRenderPipelineAgent() = default;

    void ReleaseLayerBuffers(uint64_t screenId,
        std::vector<std::tuple<RSLayerId, bool, GraphicPresentTimestamp>>& timestampVec,
        std::vector<std::pair<uint64_t, sptr<SyncFence>>>& releaseBufferFenceVec);

private:
    // TODO: maybe do not use reference of a std::shared pointer
    std::shared_ptr<RSRenderPipeline>& rsRenderPipeline_;
};

} // namespace Rosen
} // namespace OHOS

#endif // RS_RENDER_PIPELINE_AGENT_H
