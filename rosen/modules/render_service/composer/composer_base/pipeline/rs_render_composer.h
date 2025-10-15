/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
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

#ifndef RENDER_SERVICE_COMPOSER_BASE_PIPELINE_RS_RENDER_COMPOSER_H
#define RENDER_SERVICE_COMPOSER_BASE_PIPELINE_RS_RENDER_COMPOSER_H

#include <mutex>
#include "event_handler.h"
#include "feature/hyper_graphic_manager/hgm_hardware_utils.h"
#include "feature/lpp/render_server/lpp_layer_collector.h"
#include "hgm_core.h"
// todo : rs_main_thread.h remove
#include "pipeline/main_thread/rs_main_thread.h"
#include "irs_composer_to_render_connection.h"
#include "rs_render_composer_context.h"
#ifdef RES_SCHED_ENABLE
#include "vsync_system_ability_listener.h"
#endif

namespace OHOS::Rosen {
using UniFallbackCallback = std::function<void(const sptr<Surface>& surface, const std::vector<std::shared_ptr<RSLayer>>& layers)>;
using UpdateParamFromHGMCallback = std::function<const RefreshRateParam&(uint32_t&, uint32_t, uint64_t, uint64_t)>;
using SwitchRefreshRateCallback = std::function<void(const std::shared_ptr<HdiOutput>)>;
// class ScheduledTask;

class RSRenderComposer {
public:
    RSRenderComposer(const std::shared_ptr<HdiOutput>& output, const sptr<RSScreenProperty>& property);
    ~RSRenderComposer() = default;
protected:
    void ComposerPrepare(RefreshRateParam& param, uint32_t& currentRate, bool& hasGameScene, int64_t& delayTime,
        const PipelineParam& pipelineParam);
    void ComposerProcess(RefreshRateParam param, uint32_t currentRate, bool hasGameScene,
        std::shared_ptr<RSLayerTransactionData> transactionData);
    void SetComposerToRenderConnection(sptr<RSIComposerToRenderConnection> conn);
    void PostTask(const std::function<void()>& task);
    void PostSyncTask(const std::function<void()>& task);
    void PostDelayTask(const std::function<void()>& task, int64_t delayTime);
    void OnScreenConnected(const std::shared_ptr<HdiOutput>& output, const sptr<RSScreenProperty>& property);
    void OnScreenDisconnected();
    void CleanLayerBufferBySurfaceId(uint64_t surfaceId);
    
private:
    void CreateAndInitComposer(const std::shared_ptr<HdiOutput>& output, const sptr<RSScreenProperty>& property);
#ifdef USE_VIDEO_PROCESSING_ENGINE
    static GraphicColorGamut ComputeTargetColorGamut(const std::vector<std::shared_ptr<RSLayer>>& layers);
    static bool IsAllRedraw(const std::vector<std::shared_ptr<RSLayer>>& layers);
    static GraphicPixelFormat ComputeTargetPixelFormat(const std::vector<std::shared_ptr<RSLayer>>& layers);
    static bool ConvertColorGamutToSpaceType(const GraphicColorGamut& colorGamut,
        HDI::Display::Graphic::Common::V1_0::CM_ColorSpaceType& colorSpaceType);
#endif
    std::shared_ptr<RSSurfaceOhos> CreateFrameBufferSurfaceOhos(const sptr<Surface>& surface);
    void RedrawScreenRCD(RSPaintFilterCanvas& canvas, const std::vector<std::shared_ptr<RSLayer>>& layers);
    void Redraw(const sptr<Surface>& surface, const std::vector<std::shared_ptr<RSLayer>>& layers);
    void OnPrepareComplete(sptr<Surface>& surface, const PrepareCompleteParam& param, void* data);
    void ContextRegisterPostTask();
#ifdef RES_SCHED_ENABLE
    void SubScribeSystemAbility();
    sptr<VSyncSystemAbilityListener> saStatusChangeListener_ = nullptr;
#endif
    int32_t GetThreadTid() const;
    int32_t AdaptiveModeStatus();
    bool IsDelayRequired(OHOS::Rosen::HgmCore& hgmCore, bool hasGameScene);
    int64_t CalculateDelayTime(OHOS::Rosen::HgmCore& hgmCore, uint32_t currentRate, int64_t currTime);
    int64_t UpdateDelayTime(OHOS::Rosen::HgmCore& hgmCore, uint32_t currentRate, bool hasGameScene);
    void EndCheck(RSTimer timer);
    void AddComposerLayer(std::shared_ptr<RSLayerParcel> rsLayerParcel);
    void DestroyComposerLayer(std::shared_ptr<RSLayerParcel> rsLayerParcel);
    void UpdateComposerLayer(std::shared_ptr<RSLayerParcel> rsLayerParcel);
    void UpdateTransactionData(std::shared_ptr<RSLayerTransactionData> transactionData);
    int64_t GetCurTimeCount();
    std::string GetSurfaceNameInLayers(const std::vector<std::shared_ptr<RSLayer>>& layers);
    std::string GetSurfaceNameInLayersForTrace(const std::vector<std::shared_ptr<RSLayer>>& layers);
    void ChangeLayersForActiveRectOutside(std::vector<std::shared_ptr<RSLayer>>& layers);
    bool IsDropDirtyFrame(const std::vector<std::shared_ptr<RSLayer>>& layers);
    void RecordTimestamp(const std::vector<std::shared_ptr<RSLayer>>& layers);
    void ProcessComposerFrame(RefreshRateParam param, uint32_t currentRate, bool hasGameScene);
    template<typename Task, typename Return = std::invoke_result_t<Task>>
    std::future<Return> ScheduleTask(Task&& task)
    {
        auto [scheduledTask, taskFuture] = Detail::ScheduledTask<Task>::Create(std::forward<Task&&>(task));
#ifdef RS_ENABLE_GPU
        PostTask([t(std::move(scheduledTask))]() { t->Run(); });
#endif
        return std::move(taskFuture);
    }
    GSError ClearFrameBuffers();
    void OnScreenVBlankIdleCallback(ScreenId screenId, uint64_t timestamp);
    std::shared_ptr<AppExecFwk::EventRunner> runner_ = nullptr;
    std::shared_ptr<AppExecFwk::EventHandler> handler_ = nullptr;
    std::shared_ptr<HdiOutput> hdiOutput_;
    int32_t threadTid_ = -1;
    ScreenId screenId_;
    std::shared_ptr<RSRenderComposerContext> rsRenderComposerContext_;
    std::shared_ptr<RSBaseRenderEngine> uniRenderEngine_;
    std::shared_ptr<HgmHardwareUtils> hgmHardwareUtils_;
    UpdateParamFromHGMCallback updateParamFromHgmCb_;
    SwitchRefreshRateCallback switchRefreshRateCb_;
    LppLayerColletor lppLayerColletor_;
    UniFallbackCallback redrawCb_;
    std::mutex preAllocMutex_;
    std::mutex frameBufferSurfaceOhosMapMutex_;
    std::mutex surfaceMutex_;
    int64_t lastCommitTime_ = 0;
    int64_t intervalTimePoints_ = 0;
    int64_t lastActualTime_ = 0;
    std::map<uint32_t, uint64_t> refreshRateCounts_;
    std::unordered_map<uint64_t,std::shared_ptr<RSSurfaceOhos>> frameBufferSurfaceOhosMap_;
    int exceptionCnt_ = 0;
    ExceptionCheck exceptionCheck_;
    sptr<RSIComposerToRenderConnection> composerToRenderConnection_;
    ScreenInfo screenInfo_;
    PipelineParam pipelineParam_;
    friend class RSRenderComposerAgent;
};
} // namespace OHOS::Rosen

#endif // RENDER_SERVICE_COMPOSER_BASE_PIPELINE_RS_RENDER_COMPOSER_H