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

void RSServiceToRenderConnection::DoDump(std::unordered_set<std::u16string> &argSets)
{
    renderPipelineAgent_->DoDump(argSets);
}

int32_t RSServiceToRenderConnection::GetPidGpuMemoryInMB(pid_t pid, float &gpuMemInMB)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("%{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    int32_t errCode = renderPipelineAgent_->GetPidGpuMemoryInMB(pid, gpuMemInMB);
    return errCode;
}

ErrCode RSServiceToRenderConnection::RepaintEverything()
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("%{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    ErrCode errCode = renderPipelineAgent_->RepaintEverything();
    RS_LOGI("%{public}s call renderPipelineAgent_ errCode: %{public}d", __func__, errCode);
    return errCode;
}

ErrCode RSServiceToRenderConnection::SetLayerTop(const std::string &nodeIdStr, bool isTop)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("%{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    ErrCode errCode = renderPipelineAgent_->SetLayerTop(nodeIdStr, isTop);
    return errCode;
}

ErrCode RSServiceToRenderConnection::GetTotalAppMemSize(float& cpuMemSize, float& gpuMemSize)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("%{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->GetTotalAppMemSize(cpuMemSize, gpuMemSize);
}

int32_t RSServiceToRenderConnection::RegisterOcclusionChangeCallback(pid_t pid, sptr<RSIOcclusionChangeCallback> callback)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("%{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->RegisterOcclusionChangeCallback(pid, callback);
}

int32_t RSServiceToRenderConnection::RegisterSurfaceOcclusionChangeCallback(
    NodeId id, pid_t pid, sptr<RSISurfaceOcclusionChangeCallback> callback, std::vector<float>& partitionPoints)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("%{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->RegisterSurfaceOcclusionChangeCallback(id, pid, callback, partitionPoints);
}

int32_t RSServiceToRenderConnection::UnRegisterSurfaceOcclusionChangeCallback(NodeId id)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("%{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
  return renderPipelineAgent_->UnRegisterSurfaceOcclusionChangeCallback(id);
}

ErrCode RSServiceToRenderConnection::GetMemoryGraphics(std::vector<MemoryGraphic>& memoryGraphics)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("%{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->GetMemoryGraphics(memoryGraphics);
}

void RSServiceToRenderConnection::SetVmaCacheStatus(bool flag)
{
    renderPipelineAgent_->SetVmaCacheStatus(flag);
}

ErrCode RSServiceToRenderConnection::GetPixelMapByProcessId(std::vector<PixelMapInfo>& pixelMapInfoVector, pid_t pid, int32_t& repCode)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("%{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->GetPixelMapByProcessId(pixelMapInfoVector, pid, repCode);
}

ErrCode RSServiceToRenderConnection::SetWatermark(pid_t callingPid, const std::string& name, std::shared_ptr<Media::PixelMap> watermark, bool& success)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("%{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->SetWatermark(callingPid, name, watermark, success);
}

void RSServiceToRenderConnection::ShowWatermark(const std::shared_ptr<Media::PixelMap> &watermarkImg, bool isShow)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("%{public}s renderPipelineAgent_ is nullptr", __func__);
        return;
    }
    renderPipelineAgent_->ShowWatermark(watermarkImg, isShow);
}

void RSServiceToRenderConnection::HandleHwcPackageEvent(uint32_t listSize, const std::vector<std::string>& packageList)
{
    renderPipelineAgent_->HandleHwcPackageEvent(listSize, packageList);
}

#ifdef RS_ENABLE_OVERLAY_DISPLAY
ErrCode RSServiceToRenderConnection::SetOverlayDisplayMode(int32_t mode)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("dmulti_process RSServiceToRenderConnection renderPipelineAgent is nullptr");
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->SetOverlayDisplayMode(mode);
}
#endif

ErrCode RSServiceToRenderConnection::SetForceRefresh(const std::string &nodeIdStr, bool isForceRefresh)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("%{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->SetForceRefresh(nodeIdStr, isForceRefresh);
}

ErrCode RSServiceToRenderConnection::SetBehindWindowFilterEnabled(bool enabled)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("dmulti_process %{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    renderPipelineAgent_->SetBehindWindowFilterEnabled(enabled);
    return ERR_OK;
}

ErrCode RSServiceToRenderConnection::GetBehindWindowFilterEnabled(bool& enabled)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("dmulti_process %{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    enabled = renderPipelineAgent_->GetBehindWindowFilterEnabled();
    return ERR_OK;
}

int32_t RSServiceToRenderConnection::RegisterUIExtensionCallback(pid_t pid, uint64_t userId,
    sptr<RSIUIExtensionCallback> callback, bool unobscured)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("dmulti_process %{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }

    return renderPipelineAgent_->RegisterUIExtensionCallback(pid, userId, callback, unobscured);
}

bool RSServiceToRenderConnection::RegisterTypeface(uint64_t globalUniqueId,
    std::shared_ptr<Drawing::Typeface>& typeface)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("dmulti_process %{public}s renderPipelineAgent_ is nullptr", __func__);
        return false;
    }
    return renderPipelineAgent_->RegisterTypeface(globalUniqueId, typeface);
}

bool RSServiceToRenderConnection::UnRegisterTypeface(uint64_t globalUniqueId)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("dmulti_process %{public}s renderPipelineAgent_ is nullptr", __func__);
        return false;
    }
    return renderPipelineAgent_->UnRegisterTypeface(globalUniqueId);
}

void RSServiceToRenderConnection::HgmForceUpdateTask(bool flag, const std::string& fromWhom)
{
    RS_LOGI("dmulti_process RSServiceToRenderConnection::HgmForceUpdateTask start");
    renderPipelineAgent_->HgmForceUpdateTask(flag, fromWhom);
}

void RSServiceToRenderConnection::HandleHwcEvent(uint32_t deviceId, uint32_t eventId, const std::vector<int32_t>& eventData)
{
    if (renderProcessAgent_ == nullptr) {
        RS_LOGE("dmulti_process %{public}s renderProcessAgent_ is nullptr", __func__);
        return;
    }
    renderProcessAgent_->NotifyHwcEventToRender(deviceId, eventId, eventData);
}

void RSServiceToRenderConnection::SetFreeMultiWindowStatus(bool enable)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("dmulti_process %{public}s renderPipelineAgent_ is nullptr", __func__);
        return;
    }
    return renderPipelineAgent_->SetFreeMultiWindowStatus(enable);
}

int32_t RSServiceToRenderConnection::RegisterSelfDrawingNodeRectChangeCallback(
    pid_t remotePid, const RectConstraint& constraint, sptr<RSISelfDrawingNodeRectChangeCallback> callback)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("%{public}s renderPipelineAgent_ is nullptr", __func__);
        return StatusCode::INVALID_ARGUMENTS;
    }
    return renderPipelineAgent_->RegisterSelfDrawingNodeRectChangeCallback(remotePid, constraint, callback);
}

int32_t RSServiceToRenderConnection::UnRegisterSelfDrawingNodeRectChangeCallback(pid_t remotePid)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("%{public}s renderPipelineAgent_ is nullptr", __func__);
        return StatusCode::INVALID_ARGUMENTS;
    }
    return renderPipelineAgent_->UnRegisterSelfDrawingNodeRectChangeCallback(remotePid);
}

uint32_t RSServiceToRenderConnection::GetRealtimeRefreshRate(ScreenId screenId)
{
    return renderPipelineAgent_->GetRealtimeRefreshRate(screenId);
}

void RSServiceToRenderConnection::SetShowRefreshRateEnabled(bool enabled, int32_t type)
{
    renderPipelineAgent_->SetShowRefreshRateEnabled(enabled, type);
}

void RSServiceToRenderConnection::GetShowRefreshRateEnabled(bool& enable)
{
    renderPipelineAgent_->GetShowRefreshRateEnabled(enable);
}

ErrCode RSServiceToRenderConnection::SetGpuCrcDirtyEnabledPidList(const std::vector<int32_t>& pidList)
{
    if (renderPipelineAgent_ == nullptr) {
        RS_LOGE("%{public}s renderPipelineAgent_ is nullptr", __func__);
        return ERR_INVALID_VALUE;
    }
    return renderPipelineAgent_->SetGpuCrcDirtyEnabledPidList(pidList);
}

std::vector<ActiveDirtyRegionInfo> RSServiceToRenderConnection::GetActiveDirtyRegionInfo()
{
    return renderPipelineAgent_->GetActiveDirtyRegionInfo();
}

GlobalDirtyRegionInfo RSServiceToRenderConnection::GetGlobalDirtyRegionInfo()
{
    return renderPipelineAgent_->GetGlobalDirtyRegionInfo();
}

LayerComposeInfo RSServiceToRenderConnection::GetLayerComposeInfo()
{
    return renderPipelineAgent_->GetLayerComposeInfo();
}

HwcDisabledReasonInfos RSServiceToRenderConnection::GetHwcDisabledReasonInfo()
{
    return renderPipelineAgent_->GetHwcDisabledReasonInfo();
}

ErrCode RSServiceToRenderConnection::GetHdrOnDuration(int64_t& hdrOnDuration)
{
    return renderPipelineAgent_->GetHdrOnDuration(hdrOnDuration);
}
} // namespace Rosen
} // namespace OHOS