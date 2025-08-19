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

void RSLayerCompositor::UpdateDelayTime(int64_t& delayTime)
{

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