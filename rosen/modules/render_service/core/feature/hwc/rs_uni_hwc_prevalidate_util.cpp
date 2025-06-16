/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "rs_uni_hwc_prevalidate_util.h"

#include <dlfcn.h>
#include <functional>
#include <string>

#include "pipeline/render_thread/rs_base_render_util.h"
#include "pipeline/render_thread/rs_uni_render_util.h"
#include "pipeline/rs_pointer_window_manager.h"
#include "feature/hwc/rs_uni_hwc_compute_util.h"

#include "common/rs_common_hook.h"
#include "common/rs_obj_abs_geometry.h"
#include "drawable/rs_display_render_node_drawable.h"
#include "feature_cfg/graphic_feature_param_manager.h"
#include "feature/round_corner_display/rs_rcd_surface_render_node_drawable.h"
#include "pipeline/rs_surface_render_node.h"
#include "platform/common/rs_log.h"

#undef LOG_TAG
#define LOG_TAG "RSUniHwcPrevalidateUtil"

namespace OHOS {
namespace Rosen {
namespace {
constexpr uint32_t ROTATION_360 = 360;
constexpr uint64_t USAGE_HARDWARE_CURSOR = 1ULL << 61;
constexpr uint64_t USAGE_UNI_LAYER = 1ULL << 60;
}
RSUniHwcPrevalidateUtil& RSUniHwcPrevalidateUtil::GetInstance()
{
    static RSUniHwcPrevalidateUtil instance;
    return instance;
}

RSUniHwcPrevalidateUtil::RSUniHwcPrevalidateUtil()
{
    preValidateHandle_ = dlopen("libdss_enhance.z.so", RTLD_LAZY);
    if (preValidateHandle_ == nullptr) {
        RS_LOGW("[%{public}s_%{public}d]:load library failed, reason: %{public}s", __func__, __LINE__, dlerror());
        return;
    }
    preValidateFunc_ = reinterpret_cast<PreValidateFunc>(dlsym(preValidateHandle_, "RequestLayerStrategy"));
    if (preValidateFunc_ == nullptr) {
        RS_LOGW("[%{public}s_%{public}d]:load func failed, reason: %{public}s", __func__, __LINE__, dlerror());
        dlclose(preValidateHandle_);
        preValidateHandle_ = nullptr;
        return;
    }

    mdcHandle = dlopen(mdcLib, RTLD_NOW);
    if (mdcHandle == nullptr) {
        RS_LOGW("[%{public}s_%{public}d]:load library failed, reason: %{public}s", __func__, __LINE__, dlerror());
        return;
    }
    *reinterpret_cast<void **>(&_GetMdcDevice) = dlsym(mdcHandle, "GetMdcDevice");
    mdcDev = _GetMdcDevice();
    if (mdcDev == nullptr) {
        RS_LOGE("mdcDev is nullptr");
        return;
    }

    RS_LOGI("[%{public}s_%{public}d]:load success", __func__, __LINE__);
    loadSuccess_ = true;
    isPrevalidateHwcNodeEnable_ = PrevalidateParam::IsPrevalidateEnable();
    arsrPreEnabled_ = RSSystemParameters::GetArsrPreEnabled();
    isCopybitSupported_ = RSSystemParameters::GetIsCopybitSupported();
}

RSUniHwcPrevalidateUtil::~RSUniHwcPrevalidateUtil()
{
    if (preValidateHandle_) {
        dlclose(preValidateHandle_);
        preValidateHandle_ = nullptr;
    }

    if (mdcHandle) {
        dlclose(mdcHandle);
        mdcDev = nullptr;
    }
}

#define DVFS_LEVEL_MIDDLE 3
#define DVFS_LEVEL_HIGH 4
void RSUniHwcPrevalidateUtil::ProcessHdrByCopybit(void** taskPtr, uint32_t* taskId, mdc_rect_t &srcRect, mdc_rect_t &dstRect, int transform, BufferHandle* srcHandle, BufferHandle* dstHandle,
                        int32_t acquireFenceFd, int32_t releaseFenceFd, float displayNits)
{
    std::unique_lock<std::mutex> lock(mdcMtx_);
    if (mdcDev->requestChannelByCap == nullptr ||
        mdcDev->requestChannelByCap(mdcDev, MDC_CAP_HEBCE | MDC_CAP_HDR | MDC_CAP_ROT | MDC_CAP_SCALE) < 0) {
        RS_LOGE("request mediacomm channel fail");
        return;
    }

    mdcContent.src_rect = srcRect;
    mdcContent.dst_rect = dstRect;
    mdcContent.perfLev = DVFS_LEVEL_HIGH;

    mdcContent.transform = transform;
    mdcContent.srcHandle = srcHandle;
    mdcContent.dstHandle = dstHandle;
    mdcContent.acquireFenceFd = acquireFenceFd;
    mdcContent.releaseFenceFd = releaseFenceFd;
    // mdcContent.nit = displayNits;
    mdcContent.isAsyncTask = false;
    mdcContent.taskId = taskId;
    mdcContent.task_ptr = taskPtr;

    int ret = mdcDev->copybit(mdcDev, 0, &mdcContent);
    if (ret != 0) {
        RS_LOGE("do mdc copybit fail");
        mdcDev->releaseChannel(mdcDev, 0);
        return;
    }
    mdcDev->releaseChannel(mdcDev, 0);
}

bool RSUniHwcPrevalidateUtil::RequestHWChannel()
{
    int channelStatus = mdcDev->requestChannelByCap(mdcDev, MDC_CAP_HEBCE | MDC_CAP_HDR | MDC_CAP_ROT | MDC_CAP_SCALE);
    if (channelStatus < 0) {
        RS_LOGE("request mediacomm channel fail");
        return false;
    }
    return true;
}

void RSUniHwcPrevalidateUtil::ReleaseHWChannel()
{
    mdcDev->releaseChannel(mdcDev, 0);
}

int32_t RSUniHwcPrevalidateUtil::BuildAAEHdrTask(void** taskPtr, uint32_t* taskId, mdc_rect_t &srcRect, mdc_rect_t &dstRect, int transform, BufferHandle* srcHandle,
    BufferHandle* dstHandle, int32_t acquireFenceFd, int32_t releaseFenceFd, float displaySDRNits, float displayHDRNits)
{
    if (dstRect.right == 0 || dstRect.bottom == 0) {
        *taskPtr = nullptr;
        RS_LOGE("dstRect is invalid");
        return -1;
    }

    if (mdcDev->requestChannelByCap == nullptr) {
        RS_LOGE("requestChannelByCap is null");
        return -1;
    }
    int channelStatus = mdcDev->requestChannelByCap(mdcDev, MDC_CAP_HEBCE | MDC_CAP_HDR | MDC_CAP_ROT | MDC_CAP_SCALE);
    if (channelStatus < 0) {
        RS_LOGE("request mediacomm channel fail");
        return channelStatus;
    }
    mdcContent.src_rect = srcRect;
    mdcContent.dst_rect = dstRect;
    mdcContent.perfLev = DVFS_LEVEL_HIGH;

    mdcContent.transform = transform;
    mdcContent.srcHandle = srcHandle;
    mdcContent.dstHandle = dstHandle;
    mdcContent.acquireFenceFd = acquireFenceFd;
    mdcContent.releaseFenceFd = releaseFenceFd;
    mdcContent.displaySdrNit = displaySDRNits;
    mdcContent.displayHdrNit = displayHDRNits;
    mdcContent.isAsyncTask = true;
    mdcContent.taskId = taskId;
    mdcContent.task_ptr = taskPtr;

    int ret = mdcDev->copybit(mdcDev, 0, &mdcContent);
    RS_LOGE("jmm compose ret:%{public}d copybit taskId:%{public}d taskPtr:%{public}p", ret, *taskId, taskPtr);
    if (ret != 0) {
        mdcStatus_.store(false);
        RS_LOGE("do mdc copybit fail");
        mdcDev->releaseChannel(mdcDev, 0);
        *taskPtr = nullptr;
        return -1;
    }
    mdcStatus_.store(true);
    return 0;
}

void RSUniHwcPrevalidateUtil::DestroyAAEHdrTask(uint32_t taskId)
{
    if (mdcStatus_.load()) {
        mdcDev->destroyTask(taskId);
        mdcDev->releaseChannel(mdcDev, 0);
        mdcStatus_.store(true);
    }
}

bool RSUniHwcPrevalidateUtil::IsPrevalidateEnable()
{
    return loadSuccess_ && isPrevalidateHwcNodeEnable_;
}

bool RSUniHwcPrevalidateUtil::PreValidate(
    ScreenId id, std::vector<RequestLayerInfo> infos, std::map<uint64_t, RequestCompositionType> &strategy)
{
    if (!preValidateFunc_) {
        RS_LOGI_IF(DEBUG_PREVALIDATE, "PreValidate preValidateFunc is null");
        return false;
    }
    int32_t ret = preValidateFunc_(id, infos, strategy);
    return ret == 0;
}

bool RSUniHwcPrevalidateUtil::CreateSurfaceNodeLayerInfo(uint32_t zorder,
    RSSurfaceRenderNode::SharedPtr node, GraphicTransformType transform, uint32_t fps, RequestLayerInfo &info)
{
    if (!node || !node->GetRSSurfaceHandler()->GetConsumer() || !node->GetRSSurfaceHandler()->GetBuffer()) {
        return false;
    }
    info.id = node->GetId();
    auto src = node->GetSrcRect();
    auto dst = node->GetDstRect();
    Rect crop{0, 0, 0, 0};
    auto buffer = node->GetRSSurfaceHandler()->GetBuffer();
    if (buffer->GetCropMetadata(crop)) {
        float scaleX = static_cast<float>(crop.w) / buffer->GetWidth();
        float scaleY = static_cast<float>(crop.h) / buffer->GetHeight();
        info.srcRect = {
            static_cast<uint32_t>(std::ceil(src.left_ * scaleX)),
            static_cast<uint32_t>(std::ceil(src.top_ * scaleY)),
            static_cast<uint32_t>(std::floor(src.width_ * scaleX)),
            static_cast<uint32_t>(std::floor(src.height_ * scaleY))
        };
    } else {
        info.srcRect = {src.left_, src.top_, src.width_, src.height_};
    }
    info.dstRect = {dst.left_, dst.top_, dst.width_, dst.height_};
    info.zOrder = zorder;
    info.bufferUsage = node->GetRSSurfaceHandler()->GetBuffer()->GetUsage();
    info.layerUsage = node->IsHardwareEnabledTopSurface() &&
        RSPointerWindowManager::Instance().CheckHardCursorSupport(node->GetScreenId()) ?
        info.layerUsage | USAGE_HARDWARE_CURSOR : info.layerUsage;
    info.format = node->GetRSSurfaceHandler()->GetBuffer()->GetFormat();
    info.fps = fps;
    info.transform = static_cast<int>(transform);
    info.bufferHandle = buffer->GetBufferHandle();

    if (RsCommonHook::Instance().GetVideoSurfaceFlag() && IsYUVBufferFormat(node)) {
        info.perFrameParameters["SourceCropTuning"] = std::vector<int8_t> {1};
    } else {
        info.perFrameParameters["SourceCropTuning"] = std::vector<int8_t> {0};
    }

    if (arsrPreEnabled_ && CheckIfDoArsrPre(node)) {
        info.perFrameParameters["ArsrDoEnhance"] = std::vector<int8_t> {1};
        node->SetArsrTag(true);
    }
    CheckIfDoCopybit(node, transform, info);
    RS_LOGD_IF(DEBUG_PREVALIDATE, "CreateSurfaceNodeLayerInfo %{public}s,"
        " %{public}" PRIu64 ", src: %{public}s, dst: %{public}s, z: %{public}" PRIu32 ","
        " bufferUsage: %{public}" PRIu64 ", layerUsage: %{public}" PRIu64 ","
        " format: %{public}d, transform: %{public}d, fps: %{public}d",
        node->GetName().c_str(), node->GetId(),
        node->GetSrcRect().ToString().c_str(), node->GetDstRect().ToString().c_str(),
        zorder, info.bufferUsage, info.layerUsage, info.format, info.transform, fps);
    return true;
}

bool RSUniHwcPrevalidateUtil::IsYUVBufferFormat(RSSurfaceRenderNode::SharedPtr node) const
{
    if (node->GetRSSurfaceHandler()->GetBuffer() == nullptr) {
        return false;
    }
    auto format = node->GetRSSurfaceHandler()->GetBuffer()->GetFormat();
    if (format < GRAPHIC_PIXEL_FMT_YUV_422_I || format == GRAPHIC_PIXEL_FMT_RGBA_1010102 ||
        format > GRAPHIC_PIXEL_FMT_YCRCB_P010) {
        return false;
    }
    return true;
}

bool RSUniHwcPrevalidateUtil::IsNeedDssRotate(GraphicTransformType transform) const
{
    if (transform > GRAPHIC_ROTATE_270) {
        transform = RSBaseRenderUtil::GetRotateTransform(transform);
    }
    if (transform == GRAPHIC_ROTATE_90 || transform == GRAPHIC_ROTATE_270) {
        return true;
    }
    return false;
}

bool RSUniHwcPrevalidateUtil::CreateDisplayNodeLayerInfo(uint32_t zorder,
    RSDisplayRenderNode::SharedPtr node, const ScreenInfo &screenInfo, uint32_t fps, RequestLayerInfo &info)
{
    if (!node) {
        return false;
    }
    auto drawable = node->GetRenderDrawable();
    if (!drawable) {
        return false;
    }
    auto displayDrawable = std::static_pointer_cast<DrawableV2::RSDisplayRenderNodeDrawable>(drawable);
    auto surfaceHandler = displayDrawable->GetRSSurfaceHandlerOnDraw();
    if (!surfaceHandler->GetConsumer() || !surfaceHandler->GetBuffer()) {
        return false;
    }
    auto buffer = surfaceHandler->GetBuffer();
    info.id = node->GetId();
    info.srcRect = {0, 0, buffer->GetSurfaceBufferWidth(), buffer->GetSurfaceBufferHeight()};
    info.dstRect = {0, 0, screenInfo.GetRotatedPhyWidth(), screenInfo.GetRotatedPhyHeight()};
    info.zOrder = zorder;
    info.bufferUsage = buffer->GetUsage();
    info.layerUsage = info.layerUsage | USAGE_UNI_LAYER;
    info.format = buffer->GetFormat();
    info.fps = fps;
    LayerRotate(info, surfaceHandler->GetConsumer(), screenInfo);
    RS_LOGD_IF(DEBUG_PREVALIDATE, "CreateDisplayNodeLayerInfo %{public}" PRIu64 ","
        " src: %{public}d,%{public}d,%{public}d,%{public}d"
        " dst: %{public}d,%{public}d,%{public}d,%{public}d, z: %{public}" PRIu32 ","
        " bufferUsage: %{public}" PRIu64 ", layerUsage: %{public}" PRIu64 ","
        " format: %{public}d, transform: %{public}d, fps: %{public}d",
        node->GetId(), info.srcRect.x, info.srcRect.y, info.srcRect.w, info.srcRect.h,
        info.dstRect.x, info.dstRect.y, info.dstRect.w, info.dstRect.h,
        zorder, info.bufferUsage, info.layerUsage, info.format, info.transform, fps);
    return true;
}

bool RSUniHwcPrevalidateUtil::CreateRCDLayerInfo(
    RSRcdSurfaceRenderNode::SharedPtr node, const ScreenInfo &screenInfo, uint32_t fps, RequestLayerInfo &info)
{
    if (!node || !node->GetRSSurfaceHandler() || !node->GetRSSurfaceHandler()->GetConsumer() ||
        !node->GetRSSurfaceHandler()->GetBuffer()) {
        return false;
    }

    auto surfaceHandler = node->GetRSSurfaceHandler();
    info.id = node->GetId();
    auto src = node->GetSrcRect();
    info.srcRect = {src.left_, src.top_, src.width_, src.height_};
    auto dst = node->GetDstRect();
    info.dstRect.x = static_cast<uint32_t>(static_cast<float>(dst.left_) * screenInfo.GetRogWidthRatio());
    info.dstRect.y = static_cast<uint32_t>(static_cast<float>(dst.top_) * screenInfo.GetRogHeightRatio());
    info.dstRect.w = static_cast<uint32_t>(static_cast<float>(dst.width_) * screenInfo.GetRogWidthRatio());
    info.dstRect.h = static_cast<uint32_t>(static_cast<float>(dst.height_) * screenInfo.GetRogHeightRatio());
    info.zOrder = static_cast<uint32_t>(surfaceHandler->GetGlobalZOrder());
    info.bufferUsage = surfaceHandler->GetBuffer()->GetUsage();
    info.format = surfaceHandler->GetBuffer()->GetFormat();
    info.fps = fps;
    CopyCldInfo(node->GetCldInfo(), info);
    LayerRotate(info, surfaceHandler->GetConsumer(), screenInfo);
    RS_LOGD_IF(DEBUG_PREVALIDATE, "CreateRCDLayerInfo %{public}" PRIu64 ","
        " src: %{public}d,%{public}d,%{public}d,%{public}d"
        " dst: %{public}d,%{public}d,%{public}d,%{public}d, z: %{public}" PRIu32 ","
        " bufferUsage: %{public}" PRIu64 ", layerUsage: %{public}" PRIu64 ","
        " format: %{public}d, transform: %{public}d, fps: %{public}d",
        node->GetId(),
        info.srcRect.x, info.srcRect.y, info.srcRect.w, info.srcRect.h,
        info.dstRect.x, info.dstRect.y, info.dstRect.w, info.dstRect.h,
        info.zOrder, info.bufferUsage, info.layerUsage, info.format, info.transform, fps);
    return true;
}

void RSUniHwcPrevalidateUtil::CollectSurfaceNodeLayerInfo(
    std::vector<RequestLayerInfo>& prevalidLayers, std::vector<RSBaseRenderNode::SharedPtr>& surfaceNodes,
    uint32_t curFps, uint32_t &zOrder, const ScreenInfo& screenInfo)
{
    std::shared_ptr<RSSurfaceRenderNode> pointerWindow = nullptr;
    for (auto it = surfaceNodes.rbegin(); it != surfaceNodes.rend(); it++) {
        auto surfaceNode = RSBaseRenderNode::ReinterpretCast<RSSurfaceRenderNode>(*it);
        if (!surfaceNode) {
            continue;
        }
        const auto& hwcNodes = surfaceNode->GetChildHardwareEnabledNodes();
        if (hwcNodes.empty()) {
            continue;
        }
        for (auto& hwcNode : hwcNodes) {
            auto hwcNodePtr = hwcNode.lock();
            if (!RSUniHwcPrevalidateUtil::CheckHwcNodeAndGetPointerWindow(hwcNodePtr, pointerWindow)) {
                continue;
            }
            RSUniHwcPrevalidateUtil::EmplaceSurfaceNodeLayer(prevalidLayers, hwcNodePtr, curFps, zOrder, screenInfo);
        }
    }
    if (pointerWindow && pointerWindow->ShouldPaint()) {
        RSUniHwcPrevalidateUtil::EmplaceSurfaceNodeLayer(prevalidLayers, pointerWindow, curFps, zOrder, screenInfo);
    }
}

void RSUniHwcPrevalidateUtil::EmplaceSurfaceNodeLayer(
    std::vector<RequestLayerInfo>& prevalidLayers, RSSurfaceRenderNode::SharedPtr node,
    uint32_t curFps, uint32_t& zOrder, const ScreenInfo& screenInfo)
{
    auto transform = RSUniHwcComputeUtil::GetLayerTransform(*node, screenInfo);
    RequestLayerInfo surfaceLayer;
    if (RSUniHwcPrevalidateUtil::GetInstance().CreateSurfaceNodeLayerInfo(
        zOrder++, node, transform, curFps, surfaceLayer)) {
        prevalidLayers.emplace_back(surfaceLayer);
    }
}

bool RSUniHwcPrevalidateUtil::CheckHwcNodeAndGetPointerWindow(
    const RSSurfaceRenderNode::SharedPtr& node, RSSurfaceRenderNode::SharedPtr& pointerWindow)
{
    if (!node || !node->IsOnTheTree()) {
        return false;
    }
    if (node->IsHardwareEnabledTopSurface()) {
        pointerWindow = node;
        return false;
    }
    if (node->IsHardwareForcedDisabled() || node->GetAncoForceDoDirect()) {
        return false;
    }
    return true;
}

void RSUniHwcPrevalidateUtil::LayerRotate(
    RequestLayerInfo& info, const sptr<IConsumerSurface>& surface, const ScreenInfo &screenInfo)
{
    if (!surface) {
        return;
    }
    const auto screenWidth = static_cast<int32_t>(screenInfo.width);
    const auto screenHeight = static_cast<int32_t>(screenInfo.height);
    const auto screenRotation = screenInfo.rotation;
    const auto rect = info.dstRect;
    switch (screenRotation) {
        case ScreenRotation::ROTATION_90: {
            info.dstRect = {rect.y, screenHeight - rect.x - rect.w, rect.h, rect.w};
            break;
        }
        case ScreenRotation::ROTATION_180: {
            info.dstRect = {screenWidth - rect.x - rect.w, screenHeight - rect.y - rect.h, rect.w, rect.h};
            break;
        }
        case ScreenRotation::ROTATION_270: {
            info.dstRect = {screenWidth - rect.y - rect.h, rect.x, rect.h, rect.w};
            break;
        }
        default: {
            break;
        }
    }
    int totalRotation = (RSBaseRenderUtil::RotateEnumToInt(screenRotation) + RSBaseRenderUtil::RotateEnumToInt(
        RSBaseRenderUtil::GetRotateTransform(surface->GetTransform()))) % ROTATION_360;
    GraphicTransformType rotateEnum = RSBaseRenderUtil::RotateEnumToInt(totalRotation,
        RSBaseRenderUtil::GetFlipTransform(surface->GetTransform()));
    info.transform = rotateEnum;
}

void RSUniHwcPrevalidateUtil::CopyCldInfo(const CldInfo& src, RequestLayerInfo& info)
{
    info.cldInfo.cldDataOffset = src.cldDataOffset;
    info.cldInfo.cldSize = src.cldSize;
    info.cldInfo.cldWidth = src.cldWidth;
    info.cldInfo.cldHeight = src.cldHeight;
    info.cldInfo.cldStride = src.cldStride;
    info.cldInfo.exWidth = src.exWidth;
    info.cldInfo.exHeight = src.exHeight;
    info.cldInfo.baseColor = src.baseColor;
}

bool RSUniHwcPrevalidateUtil::CheckIfDoArsrPre(const RSSurfaceRenderNode::SharedPtr node)
{
    if (node->GetRSSurfaceHandler()->GetBuffer() == nullptr) {
        return false;
    }
    static const std::unordered_set<std::string> videoLayers {
        "xcomponentIdSurface",
        "componentIdSurface",
    };
    if (IsYUVBufferFormat(node) || (videoLayers.count(node->GetName()) > 0)) {
        return true;
    }
    return false;
}

void RSUniHwcPrevalidateUtil::CheckIfDoCopybit(const RSSurfaceRenderNode::SharedPtr node,
    GraphicTransformType transform, RequestLayerInfo& info)
{
    if (!isCopybitSupported_ || node->GetRSSurfaceHandler()->GetBuffer() == nullptr) {
        return;
    }
    if (IsYUVBufferFormat(node) && IsNeedDssRotate(transform)) {
        info.perFrameParameters["TryToDoCopybit"] = std::vector<int8_t> {1};
        node->SetCopybitTag(true);
        return;
    }
    return;
}
} //Rosen
} //OHOS