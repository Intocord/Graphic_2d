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

#include "transaction/rs_service_to_render_connection.h"

#include "rs_render_composer_client.h"
#include "rs_trace.h"

#include "pipeline/main_thread/rs_main_thread.h"
#include "pipeline/render_thread/rs_uni_render_thread.h"
#include "platform/common/rs_log.h"
#include "frame_report.h"

#undef LOG_TAG
#define LOG_TAG "RSServiceToRenderConnection"

namespace OHOS {
namespace Rosen {
int32_t RSServiceToRenderConnection::NotifyScreenConnectInfoToRender(const sptr<RSScreenProperty>& screenProperty, sptr<IRSRenderToComposerConnection> composerConn)
{
    renderProcessAgent_->NotifyScreenConnectInfoToRender(screenProperty, composerConn);
    return 0;
}

int32_t RSServiceToRenderConnection::NotifyScreenDisconnectInfoToRender(ScreenId screenId)
{
    renderProcessAgent_->NotifyScreenDisconnectInfoToRender(screenId);
    return 0;
}

int32_t RSServiceToRenderConnection::NotifyScreenPropertyChangedInfoToRender(const sptr<RSScreenProperty>& screenProperty)
{
    renderProcessAgent_->NotifyScreenPropertyChangedInfoToRender(screenProperty);
    return 0;
}

ErrCode RSServiceToRenderConnection::ReportJankStats()
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("dmulti_process %{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->ReportJankStats();
}

ErrCode RSServiceToRenderConnection::ReportEventResponse(DataBaseRs info)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("dmulti_process %{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->ReportEventResponse(info);
}

ErrCode RSServiceToRenderConnection::ReportEventComplete(DataBaseRs info)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("dmulti_process %{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->ReportEventComplete(info);
}

ErrCode RSServiceToRenderConnection::ReportEventJankFrame(DataBaseRs info)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("dmulti_process %{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->ReportEventJankFrame(info);
}

ErrCode RSServiceToRenderConnection::ReportRsSceneJankStart(AppInfo info)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("dmulti_process %{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->ReportRsSceneJankStart(info);
}

ErrCode RSServiceToRenderConnection::ReportRsSceneJankEnd(AppInfo info)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("dmulti_process %{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->ReportRsSceneJankEnd(info);
}

ErrCode RSServiceToRenderConnection::AvcodecVideoStart(const std::vector<uint64_t>& uniqueIdList,
    const std::vector<std::string>& surfaceNameList, uint32_t fps, uint64_t reportTime)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("dmulti_process %{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->AvcodecVideoStart(uniqueIdList, surfaceNameList, fps, reportTime);
}

ErrCode RSServiceToRenderConnection::AvcodecVideoStop(const std::vector<uint64_t>& uniqueIdList,
    const std::vector<std::string>& surfaceNameList, uint32_t fps)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("dmulti_process %{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->AvcodecVideoStop(uniqueIdList, surfaceNameList, fps);
}

ErrCode RSServiceToRenderConnection::CreatePixelMapFromSurface(sptr<Surface> surface, const Rect &srcRect,
    std::shared_ptr<Media::PixelMap> &pixelMap)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("dmulti_process %{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->CreatePixelMapFromSurface(surface, srcRect, pixelMap);
}

ErrCode RSServiceToRenderConnection::GetMemoryGraphic(int pid, MemoryGraphic& memoryGraphic)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("dmulti_process %{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->GetMemoryGraphic(pid, memoryGraphic);
}

void RSServiceToRenderConnection::HandleHwcPackageEvent(uint32_t listSize, const std::vector<std::string>& packageList)
{
    renderPipelineAgent_->HandleHwcPackageEvent(listSize, packageList);
}
} // namespace Rosen
} // namespace OHOS