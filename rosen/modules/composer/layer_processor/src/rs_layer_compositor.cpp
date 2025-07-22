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
    {
#if defined (RS_ENABLE_VK)
        // Change vk interface type from UNIRENDER into UNPROTECTED_REDRAW, this is necessary for hardware init.
        if (RSSystemProperties::IsUseVulkan()) {
            RsVulkanContext::GetSingleton().SetIsProtected(false);
        }
#endif
    }
    uniRenderEngine = layerCompositorContext_->GetUniRenderEngine();
    uniRenderEngine->Init();

    // 需适配
    {
        // posttask for multithread safely release surface and image
        ContextRegisterPostTask();
    }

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

void RSLayerCompositor::PrepareComposeFrame()
{
    layerCompositorContext_->SetDelayTime(0);
    std::string threadName = "Hardware_" + std::to_string(layerCompositorContext_->GetScreenId());
    RSTimer rsTimer(threadName.c_str(), HARDWARE_TIMEOUT);
    layerCompositorContext_->SetRSTime(rsTimer);
    // 需适配
    {
        LayerComposeCollection::GetInstance().UpdateUniformOrOfflineComposeFrameNumberForDFX(
            layerCompositorContext_->GetLayersMap()->size());
    }
    hgmHardwareUtils_.UpdateRefreshRateParam();
    RefreshRateParam param = hgmHardwareUtils_.GetRefreshRateParam();
    // 需适配
    {
        auto& hgmCore = OHOS::Rosen::HgmCore::Instance();
        ScreenId curScreenId = hgmCore.GetActiveScreenId();
        uint32_t currentRate = hgmCore.GetScreenCurrentRefreshRate(curScreenId);
        layerCompositorContext_->SetHgmCore(hgmCore);
        layerCompositorContext_->SetCurrentRate(currentRate);
        bool hasGameScene = FrameReport::GetInstance().HasGameScene();
        layerCompositorContext_->SetHasGameScene(hasGameScene);
#ifdef RES_SCHED_ENABLE
        ResschedEventListener::GetInstance()->ReportFrameToRSS();
#endif
    }
}

void RSLayerCompositor::ProcessComposeFrame()
{

}

void RSLayerCompositor::CompleteComposeFrame()
{

}

void RSLayerCompositor::DimensionalInfoCollect()
{
    // 需适配
    {
        RSBaseRenderUtil::IncAcquiredBufferCount();
        layerCompositorContext_->IncUnExecuteTaskNum();
        RSMainThread::Instance()->SetHardwareTaskNum(layerCompositorContext_->GetUnExecuteTaskNum());
    }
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

void RSLayerCompositor::UpdateDelayTime(int64_t& delayTime)
{
    RS_LOGI_IF(DEBUG_COMPOSER, "CommitAndReleaseData hgmCore's LtpoEnabled is %{public}d", hgmCore.GetLtpoEnabled());
    int64_t currTime = SystemTime();
    auto hgmCore = layerCompositorContext_->GetHgmCore();
    auto output = layerCompositorContext_->GetOutput();
    if (IsDelayRequired(hgmCore, param, output, hasGameScene)) {
        CalculateDelayTime(hgmCore, param, currentRate, currTime);
    }

    // We need to ensure the order of composition frames, postTaskTime(n + 1) must > postTaskTime(n),
    // and we give a delta time more between two composition tasks.
    int64_t currCommitTime = currTime + delayTime_ * NS_MS_UNIT_CONVERSION;
    auto lastCommitTime = layerCompositorContext_->GetLastCommitTime();
    auto delayTime;
    if (currCommitTime <= lastCommitTime) {
        delayTime = layerCompositorContext_->GetDelayTime();
        delayTime = delayTime +
            std::round((lastCommitTime - currCommitTime) * 1.0f / NS_MS_UNIT_CONVERSION) +
            COMMIT_DELTA_TIME;
        RS_LOGD("CommitAndReleaseLayers vsyncId: %{public}" PRIu64 ", " \
            "update delayTime: %{public}" PRId64 ", currCommitTime: %{public}" PRId64 ", " \
            "lastCommitTime: %{public}" PRId64, param.vsyncId, delayTime, currCommitTime, lastCommitTime);
        RS_TRACE_NAME_FMT("update delayTime: %" PRId64 ", currCommitTime: %" PRId64 ", lastCommitTime: %" PRId64 "",
            delayTime, currCommitTime, lastCommitTime);
        layerCompositorContext_->SetDelayTime(delayTime);
    }
    delayTime = layerCompositorContext_->GetDelayTime();
    if (delayTime < 0 || delayTime >= MAX_DELAY_TIME) {
        layerCompositorContext_->SetDelayTime(0);
    }
    delayTime = layerCompositorContext_->GetDelayTime();
    layerCompositorContext_->SetLastCommitTime(currTime + delayTime * NS_MS_UNIT_CONVERSION);
}

std::shared_ptr<RSLayerCompositorContext> RSLayerCompositor::GetLayerCompositorContext()
{
    return layerCompositorContext_;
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