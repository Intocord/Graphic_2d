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
#include "rs_layer_compositor.h"
#include "platform/common/rs_log.h"
#include "rs_trace.h"

namespace OHOS {
namespace Rosen {
namespace {
// Threshold for abnormal time in the hardware pipeline
constexpr int HARDWARE_TIMEOUT = 800;
}

RSLayerCompositor::RSLayerCompositor(OutputPtr output)
{
    init(output);
}

void RSLayerCompositor::init(OutputPtr output)
{
    layerCompositorContext_ = std::make_shared<RSlayerCompositorContext>(output);
    redrawCb_ = [this](const sptr<Surface>& surface, const std::vector<LayerInfoPtr>& layers, uint32_t screenId) {
        return this->Redraw(surface, layers, screenId);
    };

    // 需适配
#if defined (RS_ENABLE_VK)
    // Change vk interface type from UNIRENDER into UNPROTECTED_REDRAW, this is necessary for hardware init.
    if (RSSystemProperties::IsUseVulkan()) {
        RsVulkanContext::GetSingleton().SetIsProtected(false);
    }
#endif

    uniRenderEngine = layerCompositorContext_->GetUniRenderEngine();
    uniRenderEngine->Init();

    // 需适配
    // posttask for multithread safely release surface and image
    ContextRegisterPostTask();

    auto onPrepareCompleteFunc = [this](auto& surface, const auto& param, void* data) {
        OnPrepareComplete(surface, param, data);
    };

    auto hdiBackend = layerCompositorContext_->GetHdiBackend();
    if (hdiBackend != nullptr) {
        hdiBackend->RegPrepareComplete(onPrepareCompleteFunc, this);
    }
    auto hgmHardwareUtils = layerCompositorContext_->GetHgmHardwareUtils();
    hgmHardwareUtils->RegisterChangeDssRefreshRateCb();
}

void RSLayerCompositor::AddRenderLayer(NodeId layerId)
{

}

void RSLayerCompositor::UpdateRenderLayer(NodeId layerId)
{

}

void RSLayerCompositor::DeleteRenderLayer(NodeId layerId)
{

}

uint32_t RSLayerCompositor::GetUnExecuteTaskNum()
{
    return unExecuteTaskNum_.load();
}

void RSLayerCompositor::IncUnExecuteTaskNum()
{
    unExecuteTaskNum_.fetch_add(1);
}

void RSLayerCompositor::SubUnExecuteTaskNum()
{
    unExecuteTaskNum_.fetch_sub(1);
}

void RSLayerCompositor::PrepareComposeFrame(RefreshRateParam& param, uint32_t& currentRate,
    bool& hasGameScene, ScreenId& curScreenId, int64_t& delayTime)
{
    // 需适配
    LayerComposeCollection::GetInstance().UpdateUniformOrOfflineComposeFrameNumberForDFX(
        layerCompositorContext_->GetLayersMap()->size());
    
    hgmHardwareUtils_.UpdateRefreshRateParam();
    RefreshRateParam param = hgmHardwareUtils_.GetRefreshRateParam();
    // 需适配
    auto hgmCore = OHOS::Rosen::HgmCore::Instance();
    curScreenId = hgmCore.GetActiveScreenId();
    currentRate = hgmCore.GetScreenCurrentRefreshRate(curScreenId);
    hasGameScene = FrameReport::GetInstance().HasGameScene();
#ifdef RES_SCHED_ENABLE
    ResschedEventListener::GetInstance()->ReportFrameToRSS();
#endif
    
    // 需适配
    RSBaseRenderUtil::IncAcquiredBufferCount();
    IncUnExecuteTaskNum();
    RSMainThread::Instance()->SetHardwareTaskNum(GetUnExecuteTaskNum());
    
    UpdateDelayTime(hgmCore, param, currentRate, hasGameScene);
    delayTime = delayTime_;
}

void RSLayerCompositor::ProcessComposeFrame(RefreshRateParam param, uint32_t currentRate,
    bool hasGameScene, ScreenId curScreenId)
{
    std::string threadName = "Hardware_" + std::to_string(layerCompositorContext_->GetScreenId());
    RSTimer rsTimer(threadName.c_str(), HARDWARE_TIMEOUT);


    EndCheck(timer);
}

void RSLayerCompositor::CompleteComposeFrame()
{

}

void RSLayerCompositor::CalculateDelayTime(OHOS::Rosen::HgmCore& hgmCore, RefreshRateParam param, uint32_t currentRate,
    int64_t currTime)
{
    int64_t frameOffset = 0;
    int64_t vsyncOffset = 0;
    int64_t idealPipelineOffset = 0;
    int64_t pipelineOffset = 0;
    int64_t expectCommitTime = 0;
    int64_t periodNum = 0;
    int64_t idealPeriod = hgmCore.GetIdealPeriod(currentRate);
    int64_t period  = CreateVSyncSampler()->GetHardwarePeriod();
    uint64_t dvsyncOffset = RSMainThread::Instance()->GetRealTimeOffsetOfDvsync(param.frameTimestamp);
    int64_t compositionTime = period;

    if (!hgmCore.GetLtpoEnabled()) {
        vsyncOffset = UNI_RENDER_VSYNC_OFFSET_DELAY_MODE;
        // 2 period for draw and composition, pipelineOffset = 2 * period
        frameOffset = 2 * period + vsyncOffset - static_cast<int64_t>(param.fastComposeTimeStampDiff);
    } else {
        idealPipelineOffset = hgmCore.GetIdealPipelineOffset();
        pipelineOffset = hgmCore.GetPipelineOffset();
        vsyncOffset = CreateVSyncGenerator()->GetVSyncOffset();
        periodNum = idealPeriod == 0 ? 0 : idealPipelineOffset / idealPeriod;

        if (vsyncOffset >= period) {
            vsyncOffset = 0;
        }
        if (periodNum * idealPeriod + vsyncOffset + IDEAL_PULSE < idealPipelineOffset) {
            periodNum = periodNum + 1;
        }
        frameOffset = periodNum * idealPeriod + vsyncOffset +
            static_cast<int64_t>(dvsyncOffset) - static_cast<int64_t>(param.fastComposeTimeStampDiff);
    }
    expectCommitTime = param.actualTimestamp + frameOffset - compositionTime - RESERVE_TIME;
    int64_t diffTime = expectCommitTime - currTime;
    if (diffTime > 0 && period > 0) {
        delayTime_ = std::round(diffTime * 1.0f / NS_MS_UNIT_CONVERSION);
    }
    RS_TRACE_NAME_FMT("CalculateDelayTime pipelineOffset: %" PRId64 ", actualTimestamp: %" PRId64 ", " \
        "expectCommitTime: %" PRId64 ", currTime: %" PRId64 ", diffTime: %" PRId64 ", delayTime: %" PRId64 ", " \
        "frameOffset: %" PRId64 ", dvsyncOffset: %" PRIu64 ", vsyncOffset: %" PRId64 ", idealPeriod: %" PRId64 ", " \
        "period: %" PRId64 ", idealPipelineOffset: %" PRId64 ", fastComposeTimeStampDiff: %" PRIu64 "",
        pipelineOffset, param.actualTimestamp, expectCommitTime, currTime, diffTime, delayTime_,
        frameOffset, dvsyncOffset, vsyncOffset, idealPeriod, period,
        idealPipelineOffset, param.fastComposeTimeStampDiff);
    RS_LOGD_IF(DEBUG_PIPELINE, "CalculateDelayTime period:%{public}" PRId64 " delayTime:%{public}" PRId64 "", period,
        delayTime_);
}

bool RSLayerCompositor::IsDelayRequired(OHOS::Rosen::HgmCore& hgmCore, RefreshRateParam param,
    const OutputPtr& output, bool hasGameScene)
{
    if (param.isForceRefresh) {
        RS_LOGD("CommitAndReleaseLayers in Force Refresh");
        RS_TRACE_NAME("CommitAndReleaseLayers in Force Refresh");
        return false;
    }

    if (hgmCore.GetLtpoEnabled()) {
        if (AdaptiveModeStatus(output) == SupportASStatus::SUPPORT_AS) {
            RS_LOGD("CommitAndReleaseLayers in Adaptive Mode");
            RS_TRACE_NAME("CommitAndReleaseLayers in Adaptive Mode");
            return false;
        }
        if (hasGameScene && AdaptiveModeStatus(output) == SupportASStatus::GAME_SCENE_SKIP) {
            RS_LOGD("CommitAndReleaseLayers skip delayTime Calculation");
            RS_TRACE_NAME("CommitAndReleaseLayers in Game Scene and skiped delayTime Calculation");
            return false;
        }
    } else {
        if (!hgmCore.IsDelayMode()) {
            return false;
        }
        if (hasGameScene) {
            RS_LOGD("CommitAndReleaseLayers in Game Scene");
            RS_TRACE_NAME("CommitAndReleaseLayers in Game Scene");
            return false;
        }
    }
    return true;
}

void RSLayerCompositor::UpdateDelayTime(OHOS::Rosen::HgmCore& hgmCore, RefreshRateParam param,
    uint32_t currentRate, bool hasGameScene)
{
    delayTime_ = 0;
    RS_LOGI_IF(DEBUG_COMPOSER, "CommitAndReleaseData hgmCore's LtpoEnabled is %{public}d", hgmCore.GetLtpoEnabled());
    int64_t currTime = SystemTime();
    if (IsDelayRequired(hgmCore, param, layerCompositorContext_->GetOutput(), hasGameScene)) {
        CalculateDelayTime(hgmCore, param, currentRate, currTime);
    }

    // We need to ensure the order of composition frames, postTaskTime(n + 1) must > postTaskTime(n),
    // and we give a delta time more between two composition tasks.
    int64_t currCommitTime = currTime + delayTime_ * NS_MS_UNIT_CONVERSION;
    if (currCommitTime <= lastCommitTime_) {
        delayTime_ = delayTime_ +
            std::round((lastCommitTime_ - currCommitTime) * 1.0f / NS_MS_UNIT_CONVERSION) +
            COMMIT_DELTA_TIME;
        RS_LOGD("CommitAndReleaseLayers vsyncId: %{public}" PRIu64 ", " \
            "update delayTime: %{public}" PRId64 ", currCommitTime: %{public}" PRId64 ", " \
            "lastCommitTime: %{public}" PRId64, param.vsyncId, delayTime_, currCommitTime, lastCommitTime_);
        RS_TRACE_NAME_FMT("update delayTime: %" PRId64 ", currCommitTime: %" PRId64 ", lastCommitTime: %" PRId64 "",
            delayTime_, currCommitTime, lastCommitTime_);
    }
    if (delayTime_ < 0 || delayTime_ >= MAX_DELAY_TIME) {
        delayTime_ = 0;
    }
    lastCommitTime_ = currTime + delayTime_ * NS_MS_UNIT_CONVERSION;
}

void RSLayerCompositor::Redraw(const sptr<Surface>& surface, const std::vector<LayerInfoPtr>& layers,
    uint32_t screenId)
{

}

void RSLayerCompositor::OnPrepareComplete(sptr<Surface>& surface, const PrepareCompleteParam& param, void* data)
{
    // unused data.
    (void)(data);

    if (!param.needFlushFramebuffer) {
        return;
    }

    if (redrawCb_ != nullptr) {
        redrawCb_(surface, param.layers, param.screenId);
    }
}
} // namespace Rosen
} // namespace OHOSl