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
#include "rs_layer_conpositor_context.h"

namespace OHOS {
namespace Rosen {
RSLayerCompositorContext::RSLayerCompositorContext(OutputPtr output) : hdiOutput_(output)
{
    screenId_ = output->GetScreenId();
    hdiBackend_ = HdiBackend::GetInstance();
    uniRenderEngine_ = std::make_shared<RSUniRenderEngine>();
    hgmHardwareUtils_ = std::make_shared<HgmHardwareUtils>();
    threadTid_ = gettid();
}

void RSLayerCompositorContext::AddRenderLayer(NodeId layerId)
{

}

void RSLayerCompositorContext::UpdateRenderLayer(NodeId layerId)
{

}

void RSLayerCompositorContext::DeleteRenderLayer(NodeId layerId)
{
    
}

std::unordered_map<NodeId layerId, std::shared_ptr<RSRenderLayer>> RSLayerCompositorContext::GetLayersMap()
{
    return layersMap_;
}

HdiBackend* RSLayerCompositorContext::GetHdiBackend()
{
    return hdiBackend_;
}

OutputPtr RSLayerCompositorContext::GetOutput()
{
    return hdiOutput_;
}

std::shared_ptr<HgmHardwareUtils> RSLayerCompositorContext::GetHgmHardwareUtils()
{
    return hgmHardwareUtils_;
}

int32_t RSLayerCompositorContext::GetThreadId()
{
    return threadTid_;
}

int64_t RSLayerCompositorContext::GetDelayTime()
{
    return delayTime_;
}

void RSLayerCompositorContext::SetDelayTime(int64_t delayTime)
{
    delayTime_ = delayTime;
}

RSTimer& RSLayerCompositorContext::GetRSTime()
{
    return rsTimer_;
}

void RSLayerCompositorContext::SetRSTime(RSTimer& rsTimer)
{
    rsTimer_ = rsTimer;
}

std::shared_ptr<RSBaseRenderEngine> RSLayerCompositorContext::GetUniRenderEngine()
{
    return uniRenderEngine_;
}

ScreenId RSLayerCompositorContext::GetScreenId()
{
    return screenId_;
}

uint32_t RSLayerCompositorContext::GetCurrentRate()
{
    return currentRate_;
}

void RSLayerCompositorContext::SetCurrentRate(uint32_t currentRate)
{
    currentRate_ = currentRate;
}

bool RSLayerCompositorContext::GetHasGameScene()
{
    return hasGameScene_;
}

void RSLayerCompositorContext::SetHasGameScene(bool hasGameScene)
{
    hasGameScene_ = hasGameScene;
}

uint32_t RSLayerCompositorContext::GetUnExecuteTaskNum()
{
    return unExecuteTaskNum_.load();
}

void RSLayerCompositorContext::IncUnExecuteTaskNum()
{
    unExecuteTaskNum_.fetch_add(1);
}

void RSLayerCompositorContext::SubUnExecuteTaskNum()
{
    unExecuteTaskNum_.fetch_sub(1);
}

int64_t RSLayerCompositorContext::GetLastCommitTime()
{
    return lastCommitTime_;
}

void RSLayerCompositorContext::SetLastCommitTime(int64_t lastCommitTime)
{
    lastCommitTime_ = lastCommitTime;
}

void RSLayerCompositorContext::SetHgmCore(HgmCore& hgmCore)
{
    hgmCore_ = hgmCore;
}

HgmCore& RSLayerCompositorContext::GetHgmCore()
{
    return hgmCore_;
}
} // namespace Rosen
} // namespace OHOSl