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
#ifndef RS_RENDER_COMPOSER_H
#define RS_RENDER_COMPOSER_H
#include <atomic>
#include <mutex>

#include "event_handler.h"
#include "feature/hyper_graphic_manager/hgm_hardware_utils.h"
#include "hdi_backend.h"
#include "hgm_core.h"
#include "pipeline/main_thread/rs_main_thread.h"
#include "rs_render_composer_context.h"
#ifdef RES_SCHED_ENABLE
#include "vsync_system_ability_listener.h"
#endif

namespace OHOS::Rosen {
using UniFallbackCallback = std::function<void(const sptr<Surface>& surface, const std::vector<LayerInfoPtr>& layers,
    uint32_t screenId)>;
class ScheduledTask;
class RSRenderComposer {
public:
    RSRenderComposer(const OutputPtr& output);
    ~RSRenderComposer() = default;

    // 维护layer
    void AddComposerLayer();
    void UpdateComposerLayer();
    void DeleteComposerLayer();

    void ComposerFrame();
    int32_t GetHardwareThreadTid() const;
private:
    void PostTask(const std::function<void()>& task);
    void PostSyncTask(const std::function<void()>& task);
    void PostDelayTask(const std::function<void()>& task, int64_t delayTime);

    // 合成
    void PrepareComposeFrame(RefreshRateParam& param, uint32_t& currentRate, bool& hasGameScene,
        ScreenId& curScreenId, int64_t& delayTime);
    void ProcessComposeFrame(RefreshRateParam param, uint32_t currentRate, bool hasGameScene, ScreenId curScreenId);
    void CompleteComposeFrame();

    void init(const OutputPtr& output);
    void Redraw(const sptr<Surface>& surface, const std::vector<LayerInfoPtr>& layers, uint32_t screenId);
    void OnPrepareComplete(sptr<Surface>& surface, const PrepareCompleteParam& param, void* data);
    void UpdateDelayTime(OHOS::Rosen::HgmCore& hgmCore, RefreshRateParam param,
        uint32_t currentRate, bool hasGameScene);
    bool IsDelayRequired(OHOS::Rosen::HgmCore& hgmCore, RefreshRateParam param,
        const OutputPtr& output, bool hasGameScene);
    void CalculateDelayTime(OHOS::Rosen::HgmCore& hgmCore, RefreshRateParam param,
        uint32_t currentRate, int64_t currTime);
    int32_t AdaptiveModeStatus(const OutputPtr& output);
    void EndCheck(RSTimer timer);
    int64_t GetCurTimeCount();
    std::string GetSurfaceNameInLayers(const std::vector<LayerInfoPtr>& layers);
    std::string GetSurfaceNameInLayersForTrace(const std::vector<LayerInfoPtr>& layers);
    void ChangeLayersForActiveRectOutside(std::vector<LayerInfoPtr>& layers, ScreenId screenId);
    void AddRefreshRateCount(const OutputPtr& output);
    void RecordTimestamp(const std::vector<LayerInfoPtr>& layers);
    bool IsDropDirtyFrame(const std::vector<LayerInfoPtr>& layerInfos, uint32_t screenId);
#ifdef USE_VIDEO_PROCESSING_ENGINE
    static GraphicColorGamut ComputeTargetColorGamut(const std::vector<LayerInfoPtr>& layers);
    static GraphicPixelFormat ComputeTargetPixelFormat(const std::vector<LayerInfoPtr>& layers);
    static bool ConvertColorGamutToSpaceType(const GraphicColorGamut& colorGamut,
        HDI::Display::Graphic::Common::V1_0::CM_ColorSpaceType& colorSpaceInfo);
#endif
    void RedrawScreenRCD(RSPaintFilterCanvas& canvas, const std::vector<LayerInfoPtr>& layers);
    void ContextRegisterPostTask();
#ifdef RES_SCHED_ENABLE
    void SubScribeSystemAbility();
    sptr<VSyncSystemAbilityListener> saStatusChangeListener_ = nullptr;
#endif
    std::shared_ptr<RSSurfaceOhos> CreateFrameBufferSurfaceOhos(const sptr<Surface>& surface);
    
    uint32_t GetUnExecuteTaskNum();
    void IncUnExecuteTaskNum();
    void SubUnExecuteTaskNum();

    template<typename Task, typename Return = std::invoke_result_t<Task>>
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
    HdiBackend* hdiBackend_ = nullptr;
    OutputPtr hdiOutput_;
    sptr<SyncFence> releaseFence_ = SyncFence::InvalidFence();
    int32_t threadTid_ = -1;
    ScreenId screenId_;
    std::shared_ptr<RSRenderComposerContext> rsRenderComposerContext_;
    std::shared_ptr<RSBaseRenderEngine> uniRenderEngine_;
    HgmHardwareUtils hgmHardwareUtils_;
    UniFallbackCallback redrawCb_;
    std::mutex preAllocMutex_;
    std::mutex surfaceMutex_;
    std::mutex frameBufferSurfaceOhosMapMutex_;
    std::unordered_map<uint64_t, std::shared_ptr<RSSurfaceOhos>> frameBufferSurfaceOhosMap_;
    int64_t delayTime_ = 0;
    int64_t lastCommitTime_ = 0;
    std::atomic<uint32_t> unExecuteTaskNum_ = 0;
    int hardwareCount_ = 0;
    ExceptionCheck exceptionCheck_;
    std::map<uint32_t, uint64_t> refreshRateCounts_;
    int64_t lastActualTime_ = 0;
    int64_t intervalTimePoints_ = 0;
};
} // namespace OHOS
#endif // RS_RENDER_COMPOSER_H