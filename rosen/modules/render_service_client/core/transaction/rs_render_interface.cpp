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

#include "rs_render_interface.h"

#include <iremote_stub.h>

#ifdef USE_VIDEO_PROCESSING_ENGINE
#include "display_engine/rs_vpe_manager.h"
#endif
#include "feature/ui_capture/rs_divided_ui_capture.h"
#include "ipc_callbacks/rs_surface_buffer_callback.h"
#include "offscreen_render/rs_offscreen_render_thread.h"
#include "pipeline/rs_render_thread.h"
#include "pipeline/rs_surface_buffer_callback_manager.h"
#include "platform/ohos/transaction/zidl/rs_iconnect_to_render_process.h"
#include "platform/common/rs_log.h"
#include "rs_trace.h"

#include "ipc_callbacks/buffer_available_callback_stub.h"
#include "ipc_callbacks/buffer_clear_callback_stub.h"
#include "platform/common/rs_system_properties.h"
#include "platform/ohos/backend/rs_surface_ohos_gl.h"
#include "platform/ohos/backend/rs_surface_ohos_raster.h"
#ifdef RS_ENABLE_VK
#include "platform/ohos/backend/rs_surface_ohos_vulkan.h
#endif

namespace OHOS {
namespace Rosen {

RSRenderInterface::RSRenderInterface(sptr<IRemoteObject>& connectToRenderRemote)
{
    ROSEN_LOGE("ccc: RSRenderInterface::%{public}s, %{public}p", __func__, connectToRenderRemote.GetRefPtr());
    auto conn = iface_cast<RSIConnectToRenderProcess>(connectToRenderRemote);
    if (!conn) {
        ROSEN_LOGE("ccc: RSRenderInterface::%{public}s, iface_cast fail", __func__);
        return;
    }
    sptr<RSIConnectionToken> token = new IRemoteStub<RSIConnectionToken>();
    ROSEN_LOGE("ccc: RSRenderInterface::%{public}s,  tokenObj %{public}p", __func__, token.GetRefPtr());
    clientToRenderConnection_ = conn->CreateRenderConnection(token);
    ROSEN_LOGI("ccc RSRenderInterface::%{public}s, renderSession_ is %{public}d renderSession_ %{public}p", __func__,
        !!clientToRenderConnection_, clientToRenderConnection_.GetRefPtr());
    renderServiceClient_ = std::make_unique<RSRenderServiceClient>(clientToRenderConnection_);
}

bool RSRenderInterface::TakeSurfaceCaptureForUIWithoutUni(NodeId id,
    std::shared_ptr<SurfaceCaptureCallback> callback, float scaleX, float scaleY)
{
    std::function<void()> offscreenRenderTask = [scaleX, scaleY, callback, id, this]() -> void {
        ROSEN_LOGD(
            "RSRenderInterface::TakeSurfaceCaptureForUIWithoutUni callback->OnOffscreenRender nodeId:"
            "[%{public}" PRIu64 "]", id);
        ROSEN_TRACE_BEGIN(HITRACE_TAG_GRAPHIC_AGP, "RSRenderThread::TakeSurfaceCaptureForUIWithoutUni");
        std::shared_ptr<RSDividedUICapture> rsDividedUICapture =
            std::make_shared<RSDividedUICapture>(id, scaleX, scaleY);
        std::shared_ptr<Media::PixelMap> pixelmap = rsDividedUICapture->TakeLocalCapture();
        ROSEN_TRACE_END(HITRACE_TAG_GRAPHIC_AGP);
        callback->OnSurfaceCapture(pixelmap);
    };
    RSRenderThread::Instance().PostTask(offscreenRenderTask);
    return true;
}

bool RSRenderInterface::TakeSurfaceCapture(std::shared_ptr<RSSurfaceNode> node,
    std::shared_ptr<SurfaceCaptureCallback> callback, RSSurfaceCaptureConfig captureConfig)
{
    if (!node) {
        ROSEN_LOGE("%{public}s node is nullptr", __func__);
        return false;
    }
    return renderServiceClient_->TakeSurfaceCapture(node->GetId(), callback, captureConfig);
}

bool RSRenderInterface::TakeSurfaceCaptureWithBlur(std::shared_ptr<RSSurfaceNode> node,
    std::shared_ptr<SurfaceCaptureCallback> callback, RSSurfaceCaptureConfig captureConfig, float blurRadius)
{
    if (blurRadius < 1) {
        ROSEN_LOGW("%{public}s no blur effect", __func__);
        return TakeSurfaceCapture(node, callback, captureConfig);
    }
    if (!node) {
        ROSEN_LOGE("%{public}s node is nullptr", __func__);
        return false;
    }
    RSSurfaceCaptureBlurParam blurParam;
    blurParam.isNeedBlur = true;
    blurParam.blurRadius = blurRadius;
    return renderServiceClient_->TakeSurfaceCapture(node->GetId(), callback, captureConfig, blurParam);
}

bool RSRenderInterface::TakeSelfSurfaceCapture(std::shared_ptr<RSSurfaceNode> node,
    std::shared_ptr<SurfaceCaptureCallback> callback, RSSurfaceCaptureConfig captureConfig)
{
    if (!node) {
        ROSEN_LOGE("%{public}s node is nullptr", __func__);
        return false;
    }
    return renderServiceClient_->TakeSelfSurfaceCapture(node->GetId(), callback, captureConfig);
}

bool RSRenderInterface::TakeSurfaceCaptureWithAllWindows(std::shared_ptr<RSDisplayNode> node,
    std::shared_ptr<SurfaceCaptureCallback> callback, RSSurfaceCaptureConfig captureConfig,
    bool checkDrmAndSurfaceLock)
{
    if (!node) {
        ROSEN_LOGE("%{public}s node is nullptr", __func__);
        return false;
    }
    return renderServiceClient_->TakeSurfaceCaptureWithAllWindows(
        node->GetId(), callback, captureConfig, checkDrmAndSurfaceLock);
}

bool RSRenderInterface::FreezeScreen(std::shared_ptr<RSDisplayNode> node, bool isFreeze)
{
    if (!node) {
        ROSEN_LOGE("%{public}s node is nullptr", __func__);
        return false;
    }
    return renderServiceClient_->FreezeScreen(node->GetId(), isFreeze);
}

bool RSRenderInterface::TakeSurfaceCapture(std::shared_ptr<RSDisplayNode> node,
    std::shared_ptr<SurfaceCaptureCallback> callback, RSSurfaceCaptureConfig captureConfig)
{
    if (!node) {
        ROSEN_LOGE("%{public}s node is nullptr", __func__);
        return false;
    }
    return renderServiceClient_->TakeSurfaceCapture(node->GetId(), callback, captureConfig);
}

bool RSRenderInterface::TakeSurfaceCapture(NodeId id,
    std::shared_ptr<SurfaceCaptureCallback> callback, RSSurfaceCaptureConfig captureConfig)
{
    return renderServiceClient_->TakeSurfaceCapture(id, callback, captureConfig);
}

bool RSRenderInterface::TakeSurfaceCaptureForUI(std::shared_ptr<RSNode> node,
    std::shared_ptr<SurfaceCaptureCallback> callback, float scaleX, float scaleY,
    bool isSync, const Drawing::Rect& specifiedAreaRect)
{
    if (!node) {
        ROSEN_LOGW("RSRenderInterface::TakeSurfaceCaptureForUI rsnode is nullpter return");
        return false;
    }
    // textureExportNode process cmds in renderThread of application, isSync is unnecessary.
    if (node->IsTextureExportNode()) {
        ROSEN_LOGD("RSRenderInterface::TakeSurfaceCaptureForUI rsNode [%{public}" PRIu64
            "] is textureExportNode, set isSync false", node->GetId());
        isSync = false;
    }
    if (!((node->GetType() == RSUINodeType::ROOT_NODE) ||
          (node->GetType() == RSUINodeType::CANVAS_NODE) ||
          (node->GetType() == RSUINodeType::CANVAS_DRAWING_NODE) ||
          (node->GetType() == RSUINodeType::SURFACE_NODE))) {
        ROSEN_LOGE("RSRenderInterface::TakeSurfaceCaptureForUI unsupported node type return");
        return false;
    }
    RSSurfaceCaptureConfig captureConfig;
    captureConfig.scaleX = scaleX;
    captureConfig.scaleY = scaleY;
    captureConfig.captureType = SurfaceCaptureType::UICAPTURE;
    captureConfig.isSync = isSync;
    captureConfig.specifiedAreaRect = specifiedAreaRect;
    if (RSSystemProperties::GetUniRenderEnabled()) {
        if (isSync) {
            node->SetTakeSurfaceForUIFlag();
        }
        return renderServiceClient_->TakeSurfaceCapture(node->GetId(), callback, captureConfig, {}, specifiedAreaRect);
    } else {
        return TakeSurfaceCaptureForUIWithoutUni(node->GetId(), callback, scaleX, scaleY);
    }
}

std::vector<std::pair<NodeId, std::shared_ptr<Media::PixelMap>>>
    RSRenderInterface::TakeSurfaceCaptureSoloNodeList(std::shared_ptr<RSNode> node)
{
    std::vector<std::pair<NodeId, std::shared_ptr<Media::PixelMap>>> pixelMapIdPairVector;
    if (!node) {
        ROSEN_LOGW("RSRenderInterface::TakeSurfaceCaptureSoloNodeList rsnode is nullpter return");
        return pixelMapIdPairVector;
    }
    if (!((node->GetType() == RSUINodeType::ROOT_NODE) ||
          (node->GetType() == RSUINodeType::CANVAS_NODE) ||
          (node->GetType() == RSUINodeType::CANVAS_DRAWING_NODE) ||
          (node->GetType() == RSUINodeType::SURFACE_NODE))) {
        ROSEN_LOGE("RSRenderInterface::TakeSurfaceCaptureSoloNodeList unsupported node type return");
        return pixelMapIdPairVector;
    }
    RSSurfaceCaptureConfig captureConfig;
    captureConfig.isSoloNodeUiCapture = true;
    if (RSSystemProperties::GetUniRenderEnabled()) {
        pixelMapIdPairVector = renderServiceClient_->TakeSurfaceCaptureSoloNode(node->GetId(), captureConfig);
        return pixelMapIdPairVector;
    } else {
        ROSEN_LOGE("RSRenderInterface::TakeSurfaceCaptureSoloNodeList UniRender is not enabled return");
        return pixelMapIdPairVector;
    }
}

bool RSRenderInterface::TakeUICaptureInRange(std::shared_ptr<RSNode> beginNode, std::shared_ptr<RSNode> endNode,
    bool useBeginNodeSize, std::shared_ptr<SurfaceCaptureCallback> callback, float scaleX, float scaleY, bool isSync)
{
    if (!beginNode) {
        ROSEN_LOGW("RSRenderInterface::TakeUICaptureInRange beginNode is nullpter return");
        return false;
    }
    if (!endNode) {
        return TakeSurfaceCaptureForUI(beginNode, callback, scaleX, scaleY, isSync);
    }
    // textureExportNode process cmds in renderThread of application, isSync is unnecessary.
    if (beginNode->IsTextureExportNode()) {
        ROSEN_LOGD("RSRenderInterface::TakeUICaptureInRange beginNode [%{public}" PRIu64
            "] is textureExportNode, set isSync false", beginNode->GetId());
        isSync = false;
    }
    if (!((beginNode->GetType() == RSUINodeType::ROOT_NODE) ||
          (beginNode->GetType() == RSUINodeType::CANVAS_NODE) ||
          (beginNode->GetType() == RSUINodeType::CANVAS_DRAWING_NODE) ||
          (beginNode->GetType() == RSUINodeType::SURFACE_NODE))) {
        ROSEN_LOGE("RSRenderInterface::TakeUICaptureInRange unsupported node type return");
        return false;
    }
    RSSurfaceCaptureConfig captureConfig;
    captureConfig.scaleX = scaleX;
    captureConfig.scaleY = scaleY;
    captureConfig.captureType = SurfaceCaptureType::UICAPTURE;
    captureConfig.isSync = isSync;
    captureConfig.uiCaptureInRangeParam.endNodeId = endNode->GetId();
    captureConfig.uiCaptureInRangeParam.useBeginNodeSize = useBeginNodeSize;
    if (RSSystemProperties::GetUniRenderEnabled()) {
        if (isSync) {
            beginNode->SetTakeSurfaceForUIFlag();
        }
        return renderServiceClient_->TakeUICaptureInRange(beginNode->GetId(), callback, captureConfig);
    } else {
        return TakeSurfaceCaptureForUIWithoutUni(beginNode->GetId(), callback, scaleX, scaleY);
    }
}

bool RSRenderInterface::CreateNode(const RSDisplayNodeConfig& displayNodeConfig, NodeId nodeId)
{
    if (clientToRenderConnection_ == nullptr) {
        ROSEN_LOGE("RSRenderInterface::CreateNode clientToRenderConnection_ nullptr");
        return false;
    }
    bool success;
    clientToRenderConnection_->CreateNode(displayNodeConfig, nodeId, success);
    return success;
}

bool RSRenderInterface::CreateNode(const RSSurfaceRenderNodeConfig& config)
{
    if (clientToRenderConnection_ == nullptr) {
        ROSEN_LOGE("RSRenderInterface::CreateNode clientToRenderConnection_ nullptr");
        return false;
    }
    bool success;
    clientToRenderConnection_->CreateNode(config, success);
    return success;
}

bool RSRenderInterface::RegisterSurfaceBufferCallback(pid_t pid, uint64_t uid,
    std::shared_ptr<SurfaceBufferCallback> callback)
{
    if (callback == nullptr) {
        ROSEN_LOGE("RSRenderInterface::RegisterSurfaceBufferCallback callback == nullptr.");
        return false;
    }
    RSSurfaceBufferCallbackManager::Instance().RegisterSurfaceBufferCallback(pid, uid,
        new (std::nothrow) RSDefaultSurfaceBufferCallback ({
            .OnFinish = [callback](const FinishCallbackRet& ret) {
                callback->OnFinish(ret);
            },
            .OnAfterAcquireBuffer = [callback](const AfterAcquireBufferRet& ret) {
                callback->OnAfterAcquireBuffer(ret);
            },
        })
    );
    return renderServiceClient_->RegisterSurfaceBufferCallback(pid, uid, callback);
}

bool RSRenderInterface::UnregisterSurfaceBufferCallback(pid_t pid, uint64_t uid)
{
    RSSurfaceBufferCallbackManager::Instance().UnregisterSurfaceBufferCallback(pid, uid);
    return renderServiceClient_->UnregisterSurfaceBufferCallback(pid, uid);
}

bool RSRenderInterface::RegisterTransactionDataCallback(
    uint64_t token, uint64_t timeStamp, std::function<void()> callback)
{
    RS_LOGD("RSRenderInterface::RegisterTransactionDataCallback, timeStamp: %{public}"
        PRIu64 " token: %{public}" PRIu64, timeStamp, token);
    return renderServiceClient_->RegisterTransactionDataCallback(token, timeStamp, callback);
}

std::shared_ptr<RSSurface> RSRenderInterface::CreateNodeAndSurface(const RSSurfaceRenderNodeConfig& config,
    bool unobscured)
{
    if (clientToRenderConnection_ == nullptr) {
        ROSEN_LOGE("RSRenderInterface::CreateNodeAndSurface clientToRenderConnection_ nullptr");
        return nullptr;
    }

    sptr<Surface> surface = nullptr;
    ErrCode err = clientToRenderConnection_->CreateNodeAndSurface(config, surface, unobscured);
    if ((err != ERR_OK) || (surface == nullptr)) {
        ROSEN_LOGE("RSRenderInterface::CreateNodeAndSurface surface is nullptr.");
        return nullptr;
    }
#ifdef USE_VIDEO_PROCESSING_ENGINE
    surface = RSVpeManager::GetInstance().CheckAndGetSurface(surface, config);
    if (surface == nullptr) {
        ROSEN_LOGE("RSRenderInterface::CheckAndGetSurface surface is nullptr.");
        return nullptr;
    }
#endif
    return CreateRSSurface(surface);
}

void RSRenderInterface::ClearUifirstCache(NodeId id)
{
    if (clientToRenderConnection_ == nullptr) {
        ROSEN_LOGE("RSRenderInterface::ClearUifirstCache nullptr");
        return;
    }
    clientToRenderConnection_->ClearUifirstCache(id);
}

RSInterfaceErrorCode RSRenderInterface::SetHidePrivacyContent(NodeId id, bool needHidePrivacyContent)
{
    if (clientToRenderConnection_) {
        uint32_t resCode;
        clientToRenderConnection_->SetHidePrivacyContent(id, needHidePrivacyContent, resCode);
        return static_cast<RSInterfaceErrorCode>(resCode);
    } else {
        ROSEN_LOGE("RSRenderInterface::SetHidePrivacyContent clientToRenderConnection_ nullptr");
    }
    return RSInterfaceErrorCode::UNKNOWN_ERROR;
}

void RSRenderInterface::SetHardwareEnabled(
    NodeId id, bool isEnabled, SelfDrawingNodeType selfDrawingType, bool dynamicHardwareEnable)
{
    if (clientToRenderConnection_) {
        clientToRenderConnection_->SetHardwareEnabled(id, isEnabled, selfDrawingType, dynamicHardwareEnable);
    } else {
        ROSEN_LOGE("RSRenderInterface::SetHardwareEnabled clientToRenderConnection_ nullptr");
    }
}

bool RSRenderInterface::GetPixelmap(NodeId id, std::shared_ptr<Media::PixelMap> pixelmap,
    const Drawing::Rect* rect, std::shared_ptr<Drawing::DrawCmdList> drawCmdList)
{
    if (clientToRenderConnection_ == nullptr) {
        ROSEN_LOGE("RSRenderServiceClient::GetPixelmap: clientToRenderConnection_ is nullptr");
        return false;
    }
    bool success;
    clientToRenderConnection_->GetPixelmap(id, pixelmap, rect, drawCmdList, success);
    return success;
}

bool RSRenderInterface::GetBitmap(NodeId id, Drawing::Bitmap& bitmap)
{
    if (clientToRenderConnection_ == nullptr) {
        ROSEN_LOGE("RSRenderServiceClient::GetBitmap clientToRenderConnection_ == nullptr!");
        return false;
    }
    bool success;
    clientToRenderConnection_->GetBitmap(id, bitmap, success);
    return success;
}

std::shared_ptr<RSSurface> RSRenderInterface::CreateRSSurface(const sptr<Surface> &surface)
{
#if defined (RS_ENABLE_VK)
    if (RSSystemProperties::IsUseVulkan()) {
        return std::make_shared<RSSurfaceOhosVulkan>(surface); // GPU render
    }
#endif

#if defined (RS_ENABLE_GL)
    if (RSSystemProperties::GetGpuApiType() == Rosen::GpuApiType::OPENGL) {
        return std::make_shared<RSSurfaceOhosGl>(surface); // GPU render
    }
#endif
    return std::make_shared<RSSurfaceOhosRaster>(surface); // CPU render
}

void RSRenderInterface::SetLayerTopForHWC(NodeId nodeId, bool isTop, uint32_t zOrder)
{
    if (clientToRenderConnection_ == nullptr) {
        ROSEN_LOGE("RSRenderInterface::SetLayerTopForHWC nullptr");
        return;
    }
    clientToRenderConnection_->SetLayerTopForHWC(nodeId, isTop, zOrder);
}

void RSRenderInterface::SetFocusAppInfo(const FocusAppInfo& info)
{
    if (clientToRenderConnection_ == nullptr) {
        ROSEN_LOGE("RSRenderInterface::SetFocusAppInfo nullptr");
        return;
    }
    int repCode;
    clientToRenderConnection_->SetFocusAppInfo(info, repCode);
}

bool RSRenderInterface::SetAncoForceDoDirect(bool direct)
{
    if (clientToRenderConnection_ == nullptr) {
        ROSEN_LOGE("RSRenderInterface::SetAncoForceDoDirect nullptr");
        return false;
    }
    bool res = false;
    clientToRenderConnection_->SetAncoForceDoDirect(direct, res);
    return true;
}


class CustomBufferAvailableCallback : public RSBufferAvailableCallbackStub
{
public:
    explicit CustomBufferAvailableCallback(const BufferAvailableCallback &callback) : cb_(callback) {}
    ~CustomBufferAvailableCallback() override {};

    void OnBufferAvailable() override
    {
        if (cb_ != nullptr) {
            cb_();
        }
    }

private:
    BufferAvailableCallback cb_;
};

class CustomBufferClearCallback : public RSBufferClearCallbackStub
{
public:
    explicit CustomBufferClearCallback(const BufferClearCallback &callback) : cb_(callback) {}
    ~CustomBufferClearCallback() override {};

    void OnBufferClear() override
    {
        if (cb_ != nullptr) {
            cb_();
        }
    }

private:
    BufferClearCallback cb_;
};

bool RSRenderInterface::RegisterBufferAvailableListener(
    NodeId id, const BufferAvailableCallback &callback, bool isFromRenderThread)
{
    if (clientToRenderConnection_ == nullptr) {
        RS_TRACE_NAME_FMT("RSRenderInterface::RegisterBufferAvailableListener nullptr id is %lu", id);
        return false;
    }
    std::lock_guard<std::mutex> lock(mapMutex_);
    auto iter = isFromRenderThread ? bufferAvailableCbRTMap_.find(id) : bufferAvailableCbUIMap_.find(id);
    if (isFromRenderThread && iter != bufferAvailableCbRTMap_.end()) {
        HILOG_COMM_WARN("RSRenderInterface::RegisterBufferAvailableListener "
                   "Node %{public}" PRIu64 " already, bufferAvailableCbRTMap_", iter->first);
    }

    if (!isFromRenderThread && iter != bufferAvailableCbUIMap_.end()) {
        HILOG_COMM_WARN("RSRenderInterface::RegisterBufferAvailableListener "
                   "Node %{public}" PRIu64 " already, bufferAvailableCbUIMap_", iter->first);
        bufferAvailableCbUIMap_.erase(iter);
    }

    sptr<RSIBufferAvailableCallback> bufferAvailableCb = new CustomBufferAvailableCallback(callback);
    clientToRenderConnection_->RegisterBufferAvailableListener(id, bufferAvailableCb, isFromRenderThread);
    if (isFromRenderThread) {
        bufferAvailableCbRTMap_.emplace(id, bufferAvailableCb);
    } else {
        bufferAvailableCbUIMap_.emplace(id, bufferAvailableCb);
    }
    return true;
}

bool RSRenderInterface::RegisterBufferClearListener(NodeId id, const BufferClearCallback& callback)
{
    if (clientToRenderConnection_ == nullptr) {
        return false;
    }
    sptr<RSIBufferClearCallback> bufferClearCb = new CustomBufferClearCallback(callback);
    clientToRenderConnection_->RegisterBufferClearListener(id, bufferClearCb);
    return true;
}


bool RSRenderInterface::UnregisterBufferAvailableListener(NodeId id)
{
    std::lock_guard<std::mutex> lock(mapMutex_);
    auto iter = bufferAvailableCbRTMap_.find(id);
    if (iter != bufferAvailableCbRTMap_.end()) {
        bufferAvailableCbRTMap_.erase(iter);
    } else {
        ROSEN_LOGD("RSRenderInterface::UnregisterBufferAvailableListener "
                   "Node %{public}" PRIu64 " has not registered RT callback", id);
    }
    iter = bufferAvailableCbUIMap_.find(id);
    if (iter != bufferAvailableCbUIMap_.end()) {
        bufferAvailableCbUIMap_.erase(iter);
    } else {
        ROSEN_LOGD("RSRenderInterface::UnregisterBufferAvailableListener "
                   "Node %{public}" PRIu64 " has not registered UI callback", id);
    }
    return true;
}

bool RSRenderInterface::SetHwcNodeBounds(int64_t rsNodeId, float positionX, float positionY,
    float positionZ, float positionW)
{
    if (clientToRenderConnection_ == nullptr) {
        RS_LOGE("RSRenderInterface::SetHwcNodeBounds clientToRenderConnection_ is null!");
        return false;
    }
    clientToRenderConnection_->SetHwcNodeBounds(rsNodeId, positionX, positionY, positionZ, positionW);
    return true;
}

bool RSRenderInterface::SetWindowFreezeImmediately(std::shared_ptr<RSSurfaceNode> node, bool isFreeze,
    std::shared_ptr<SurfaceCaptureCallback> callback, RSSurfaceCaptureConfig captureConfig, float blurRadius)
{
    if (!node) {
        ROSEN_LOGE("%{public}s node is nullptr", __func__);
        return false;
    }
    RSSurfaceCaptureBlurParam blurParam;
    if (ROSEN_GE(blurRadius, 1.f)) {
        blurParam.isNeedBlur = true;
        blurParam.blurRadius = blurRadius;
    }
    return renderServiceClient_->SetWindowFreezeImmediately(
        node->GetId(), isFreeze, callback, captureConfig, blurParam);
}

void RSRenderInterface::ForceRefreshOneFrameWithNextVSync()
{
    renderServiceClient_->ForceRefreshOneFrameWithNextVSync();
}

void RSRenderInterface::SetWindowContainer(NodeId nodeId, bool value)
{
    renderServiceClient_->SetWindowContainer(nodeId, value);
}

bool RSRenderInterface::SetSystemAnimatedScenes(SystemAnimatedScenes systemAnimatedScenes, bool isRegularAnimation)
{
    if (clientToRenderConnection_ == nullptr) {
        RS_LOGE("RSRenderInterface::SetSystemAnimatedScenes clientToRenderConnection_ is null!");
        return false;
    }
    bool ret = true;
    clientToRenderConnection_->SetSystemAnimatedScenes(systemAnimatedScenes, isRegularAnimation, ret);
    return ret;
}

}
}