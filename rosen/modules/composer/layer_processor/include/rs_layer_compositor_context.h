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

#ifndef RS_LAYER_COMPOSITOR_CONTEXT_H
#define RS_LAYER_COMPOSITOR_CONTEXT_H

#include <atomic>
#include "hdi_backend.h"
#include "feature/hyper_graphic_manager/hgm_hardware_utils.h"
#include "rs_render_layer.h"

namespace OHOS::Rosen {
using OutputPtr = std::shared_ptr<HdiOutput>;
class RSLayerCompositorContext {
public:
    RSLayerCompositorContext(OutputPtr output);
    ~RSLayerCompositorContext() = default;
    
    // 维护layer
    void AddRenderLayer(NodeId layerId);
    void UpdateRenderLayer(NodeId layerId);
    void DeleteRenderLayer(NodeId layerId);

    std::unordered_map<NodeId layerId, std::shared_ptr<RSRenderLayer>> GetLayersMap();
    HdiBackend* GetHdiBackend();
    OutputPtr GetOutput();
    std::shared_ptr<HgmHardwareUtils> GetHgmHardwareUtils();
    int32_t GetThreadId();
    int64_t GetDelayTime();
    void SetDelayTime(int64_t delayTime);
    RSTimer& GetRSTime();
    void SetRSTime(RSTimer& rsTimer);
    std::shared_ptr<RSBaseRenderEngine> GetUniRenderEngine();
    ScreenId GetScreenId();
    uint32_t GetCurrentRate();
    void SetCurrentRate();
    bool GetHasGameScene();
    void SetHasGameScene(bool hasGameScene);
    uint32_t GetUnExecuteTaskNum();
    void IncUnExecuteTaskNum();
    void SubUnExecuteTaskNum();
    int64_t GetLastCommitTime();
    void SetLastCommitTime(int64_t lastCommitTime);
    void SetHgmCore(HgmCore& hgmCore);
    HgmCore& GetHgmCore();

private:
    std::unordered_map<NodeId layerId, std::shared_ptr<RSRenderLayer>> layersMap_;
    HdiBackend* hdiBackend_ = nullptr;
    OutputPtr hdiOutput_;
    std::shared_ptr<RSBaseRenderEngine> uniRenderEngine_;
    std::shared_ptr<HgmHardwareUtils> hgmHardwareUtils_;
    ScreenId screenId_;
    int64_t delayTime_ = 0;
    int32_t threadTid_ = -1;
    RSTimer rsTimer_;
    HgmCore& hgmCore_;
    uint32_t currentRate_ = 0;
    bool hasGameScene_;
    std::atomic<uint32_t> unExecuteTaskNum_ = 0;
    int64_t lastCommitTime_ = 0;
}
} // namespace OHOS
#endif // RS_LAYER_COMPOSITOR_CONTEXT_H