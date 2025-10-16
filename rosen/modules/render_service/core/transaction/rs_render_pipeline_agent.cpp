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

#include "rs_render_pipeline_agent.h"
#include "platform/common/rs_log.h"
#include "rs_trace.h"
#include "rs_layer_transaction_data.h"
#include "screen_manager/screen_types.h"

#undef LOG_TAG
#define LOG_TAG "RSRenderPipelineAgent"

namespace OHOS {
namespace Rosen {
RSRenderPipelineAgent::RSRenderPipelineAgent(std::shared_ptr<RSRenderPipeline>& renderPipeline) :
    rsRenderPipeline_(renderPipeline) {}

bool RSRenderPipelineAgent::GetHighContrastTextState()
{
    return rsRenderPipeline_ != nullptr && rsRenderPipeline_->GetHighContrastTextState();
}

ErrCode RSRenderPipelineAgent::SetCurtainScreenUsingStatus(bool isCurtainScreenOn)
{
    if (rsRenderPipeline_ != nullptr) {
        return rsRenderPipeline_->SetCurtainScreenUsingStatus(isCurtainScreenOn);
    }
    return ERR_INVALID_VALUE;
}

ErrCode RSRenderPipelineAgent::GetBitmap(NodeId id, Drawing::Bitmap& bitmap, bool& success)
{
    if (rsRenderPipeline_ != nullptr) {
        return rsRenderPipeline_->GetBitmap(id, bitmap, success);
    }
    return ERR_INVALID_VALUE;
}

ErrCode RSRenderPipelineAgent::ReportJankStats()
{
    if (rsRenderPipeline_ != nullptr) {
        return rsRenderPipeline_->ReportJankStats();
    }
    return ERR_INVALID_VALUE;
}

ErrCode RSRenderPipelineAgent::ReportEventResponse(DataBaseRs info)
{
    if (rsRenderPipeline_ != nullptr) {
        return rsRenderPipeline_->ReportEventResponse(info);
    }
    return ERR_INVALID_VALUE;
}

ErrCode RSRenderPipelineAgent::ReportEventComplete(DataBaseRs info)
{
    if (rsRenderPipeline_ != nullptr) {
        return rsRenderPipeline_->ReportEventComplete(info);
    }
    return ERR_INVALID_VALUE;
}

ErrCode RSRenderPipelineAgent::ReportEventJankFrame(DataBaseRs info)
{
    if (rsRenderPipeline_ != nullptr) {
        return rsRenderPipeline_->ReportEventJankFrame(info);
    }
    return ERR_INVALID_VALUE;
}

ErrCode RSRenderPipelineAgent::ReportRsSceneJankStart(AppInfo info)
{
    if (rsRenderPipeline_ != nullptr) {
        return rsRenderPipeline_->ReportRsSceneJankStart(info);
    }
    return ERR_INVALID_VALUE;
}

ErrCode RSRenderPipelineAgent::ReportRsSceneJankEnd(AppInfo info)
{
    if (rsRenderPipeline_ != nullptr) {
        return rsRenderPipeline_->ReportRsSceneJankEnd(info);
    }
    return ERR_INVALID_VALUE;
}

ErrCode RSRenderPipelineAgent::AvcodecVideoStart(const std::vector<uint64_t>& uniqueIdList,
    const std::vector<std::string>& surfaceNameList, uint32_t fps, uint64_t reportTime)
{
    if (rsRenderPipeline_ != nullptr) {
        return rsRenderPipeline_->AvcodecVideoStart(uniqueIdList, surfaceNameList, fps, reportTime);
    }
    return ERR_INVALID_VALUE;
}

ErrCode RSRenderPipelineAgent::AvcodecVideoStop(const std::vector<uint64_t>& uniqueIdList,
    const std::vector<std::string>& surfaceNameList, uint32_t fps)
{
    if (rsRenderPipeline_ != nullptr) {
        return rsRenderPipeline_->AvcodecVideoStop(uniqueIdList, surfaceNameList, fps);
    }
    return ERR_INVALID_VALUE;
}

ErrCode RSRenderPipelineAgent::CreateNodeAndSurface(const RSSurfaceRenderNodeConfig& config, sptr<Surface>& sfc,
        bool unobscured)
{
    if (rsRenderPipeline_ != nullptr) {
        return rsRenderPipeline_->CreateNodeAndSurface(config, sfc, unobscured);
    }
    return ERR_INVALID_VALUE;
}

ErrCode RSRenderPipelineAgent::CreatePixelMapFromSurface(sptr<Surface> surface, const Rect &srcRect,
    std::shared_ptr<Media::PixelMap> &pixelMap)
{
    if (rsRenderPipeline_ != nullptr) {
        return rsRenderPipeline_->CreatePixelMapFromSurface(surface, srcRect, pixelMap);
    }
    return ERR_INVALID_VALUE;
}

int32_t RSRenderPipelineAgent::RegisterOcclusionChangeCallback(pid_t pid, sptr<RSIOcclusionChangeCallback> callback)
{
    if (!rsRenderPipeline_) {
        return StatusCode::INVALID_ARGUMENTS;
    }
    if (!callback) {
        RS_LOGE("RegisterOcclusionChangeCallback: callback is nullptr");
        return StatusCode::INVALID_ARGUMENTS;
    }
    rsRenderPipeline_->RegisterOcclusionChangeCallback(pid, callback);
    return StatusCode::SUCCESS;
}

int32_t RSRenderPipelineAgent::RegisterSurfaceOcclusionChangeCallback(
    NodeId id, pid_t pid, sptr<RSISurfaceOcclusionChangeCallback> callback, std::vector<float>& partitionPoints)
{
    if (!rsRenderPipeline_) {
        return StatusCode::INVALID_ARGUMENTS;
    }
    if (!callback) {
        RS_LOGE("RegisterSurfaceOcclusionChangeCallback: callback is nullptr");
        return StatusCode::INVALID_ARGUMENTS;
    }
    rsRenderPipeline_->RegisterSurfaceOcclusionChangeCallback(id, pid, callback, partitionPoints);
    return StatusCode::SUCCESS;
}

int32_t RSRenderPipelineAgent::UnRegisterSurfaceOcclusionChangeCallback(NodeId id)
{
    if (!rsRenderPipeline_) {
        return StatusCode::INVALID_ARGUMENTS;
    }
    rsRenderPipeline_->UnRegisterSurfaceOcclusionChangeCallback(id);
    return StatusCode::SUCCESS;
}

ErrCode RSRenderPipelineAgent::GetMemoryGraphic(int pid, MemoryGraphic& memoryGraphic)
{
    if (rsRenderPipeline_ != nullptr) {
        return rsRenderPipeline_->GetMemoryGraphic(pid, memoryGraphic);
    }
    return ERR_INVALID_VALUE;
}

void RSRenderPipelineAgent::HandleHwcPackageEvent(uint32_t listSize, const std::vector<std::string>& packageList)
{
    if (rsRenderPipeline_ != nullptr) {
        RS_LOGI("RSHwcContext RSRenderPipelineAgent::HandleHwcPackageEvent start");
        rsRenderPipeline_->HandleHwcPackageEvent(listSize, packageList);
    }
}
} // namespace Rosen
} // namespace OHOS
