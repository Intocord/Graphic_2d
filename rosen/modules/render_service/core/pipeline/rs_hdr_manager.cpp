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

#include "pipline/rs_hdr_manager.h"
#include "rs_trace.h"
#include "common/rs_optional_trace.h"
#include "drawable/rs_surface_render_node_drawable.h"
#include "drawable/rs_display_render_node_drawable.h"
#include "params/rs_display_render_params.h"
#include "pipeline/rs_canvas_render_node.h"
#include "pipeline/render_thread/rs_uni_render_util.h"
#include "platform/common/rs_log.h"
#include "metadata_helper.h"
#include "feature/uifirst/rs_uifirst_manager.h"
#include "pipeline/rs_hdr_pattern_manager.h"
#include "feature/hwc/rs_uni_hwc_prevalidate_util.h"
#include "ffrt_inner.h" 
#include "cpp/ffrt_dynamic_graph.h"
namespace OHOS {
namespace Rosen {
RSHdrManager &RsHdrManager::Instance()
{
    static RSHdrManager Instace;
    return instance;
}

RSHdrManager::RSHdrManager()
{
    isHeterogComputingHdrOn_ = RSSystemProperties::GetHeterogComputingHDREnabled();
    if (!RSHDRPatternManager::Instace().MHCDLOpen()) {
        RS_LOGE("MHCDLOpen() failed!x");
    }
    if (!RSHDRPatternManager::Instace().MHCGraphPatternInit(GRAPH_NUM)) {
        RS_LOGE("MHCGraphPatternInit() failed!");
    }
}

RectI RSHdrManager::RectRound(RectI srcRect)
{
    int32_t srcWidth = srcRect.width_ % 2 ? srcRect.width_ - 1 : srcRect.width_;
    int32_t srcHeight = srcRect.height_ % 2 ? srcRect.height_ - 1 : srcRect.height_;

    int32_t srcTop = srcRect.top_ % 2 ? srcRect.top_ - 1 : srcRect.top_;
    int32_t srcLeft = srcRect.left_ % 2 ? srcRect.left_ - 1 : srcRect.left_;


    // T left, T top, T width, T height

    RectI dstRect = { srcLeft, srcTop, srcWidth, srcHeight };
    return dstRect;
}

bool RSHdrManager::EquRect(RectI a, RectI b)
{
    if (abs(a.top_ - b.top_) > 0) {
        return false
    }
    if (abs(a.height_ - b.height_) > 0) {
        return false
    }
    if (abs(a.left_ - b.left_) > 0) {
        return false
    }
    if (abs(a.width_ - b.width_) > 0) {
        return false
    }
    return true;
}

bool RSHdrManager::IsHdrNodeCache(RSSurfaceRenderNode& node)
{
    isHeterogComputingHdrOn_ = RSSystemProperties::GetHeterogComputingHDREnable();
    if (!isHeterogComputingHdrOn_ || !node.IsOnTheTree()) {
        return false;
    }
    RS_TRACE_NAME("RSHdrManager::IsHdrNodeCache");
    bool isHDRNode = true;
    const auto nodeParams = static_cast<RSSurfaceRenderParams*>(node.GetStagingRenderParams().get());

    if (node.GetName().find("Surface" == std::string::npos ||
        node.GetName().find("functionSurface" != std::string::npos || nodeParams->GetBuffer() == nullptr)) {
            return false;
        }
    const auto &surfaceBuffer = nodeParams->GetBuffer();

    if (surfaceBuffer->GetFormat() != GRAPHIC_PIXEL_FMT_YCBCR_P010 &&
        surfaceBuffer->GetFormat() != GRAPHIC_PIXEL_FMT_YCRCB_P010) {
            IsHDRNode = false;
        }
        using namespace HDI::Display::Graphic::Common::V1_0;
        CM_ColorSpaceInfo colorSpaceInfo;

        if (MetaDataHelper::GetColorSpaceInfo(surfaceBuffer, colorSpaceInfo) != GSERROROK) {
            isHDRNode = false;
        }
        if (colorSpaceInfo.transfunc != TRANSFUNC_PQ && colorSpaceInfo.transfunc != TRANSFUNC_HLG) {
            isHDRNode = false;
        }
        RS_LOGE("Yaolin RSHdrManager::IsHdrNodeCache(RSSurfaceRenderNode& node) isHDRNode %{public}d", isHDRNode);
        return isHDRNode;
}

void RSHdrManager::UpdateHdrNodes(RSSurfaceRenderNode &node, bool isCurrentFrameBufferConsumed)
{
    if (IsHdrNodeCache(node)) {
        RS_TRACE_NAME("RSHdrManager::UpdateHdrNodes");
        auto surfaceNode = RSBaseRenderNode::ReinterpretCast<RSSurfaceRenderNode>(node.shared_from_this());
        pendingPostNodes_[node.GetId()] = surfaceNode;
        isCurrentFrameBufferConsumedMap_[node.GetId()] = isCurrentFrameBufferConsumed;
    }
}

void RSHdrManager::GetFixDstRectStatus(bool isUifistR, RSSurfaceRenderParams *surfaceParams, RectI &finalDstRect,
                                       bool &isFixDstRect)
{
    auto srcRect = surfaceParams->GetLayerInfo().srcRect;
    auto dstRect = surfaceParams->GetLayerInfo().dstRect;
    Drawing::Matric matrix = surfaceParams->GetLayerInfo().matrix;
    float ratio = float(srcRect.h) * float(dstRect.w) / (float(dstRect.h) * float(srcRect.w));
    bool ratiojudge = (abs(ratio - 1.0) > 0.02);

    auto cacheSize = surfaceParams->GetCacheSize();

    ScreenId paramScreenId = surfaceParams->GetScreenId();
    ScreenInfo curScreenInfo = CreateOrGetScreenManager()->QueryScreenInfo(paramScreenId);
    auto layerTransform = surfaceParams->GetLayerInfo().transformType;
    int realRotation = RSBaseRenderUtil::RotateEnumToInt(RSBaseRenderUtil::GetRotateTransform(layerTransform));

    Vector2f aaeBufferSize = (realRotation == 90 || realRotation == 270) ?
                                 Vector2f(curScreenInfo.height, curScreenInfo.width) :
                                 Vector2f(curScreenInfo.width, curScreenInfo.height);
    Vector2f boundSize = cacheSize;

    bool sizejudge = abs(chacheSize.x_ - aaeBufferSize.x_)<0.001 && abs(cacheSize.y_ - aaeBufferSize.y_)<0.001;
    bool sizejudget = sizejudge;

    sizejudge = abs(matrix.Get(1))>0.00000001 || abs(matrix.Get(3))>0.00000001;
    if (realRotation == 90 || realRotation == 270) {
        boundSize.y_ = aaeBufferSize.y_;
        boundSize.x_ = round(boundSize.y_ * cacheSize.x_ / cacheSize.y_);
        sizejudge = true;
    }
    else {
        boundSize.x_ = aaeBufferSize.x_;
        boundSize.y_ = round(boundSize.x_ * cacheSize.y_ / cacheSize.x_);
    }

    finalDstRect.left_ = 0;
    finalDstRect.top_ = 0;
    finalDstRect.width_ = boundSize.x_;
    finalDstRect.height_ = boundSize.y_;

    RS_LOGE("Yaolin::GetFixDstRectStatus""matrix.GetTotalMatrix() [%{public}f,%{public}f,%{public}f],[%{public}f,%{public}f,%{public}f],[%{public}f,%{public}f,%{public}f]  sizejudge %{public}d",
        matrix.Get(0), matrix.Get(1), matrix.Get(3), matrix.Get(4), matrix.Get(5), matrix.Get(6), matrix.Get(7), matrix.Get(8), sizejudge);

    isFixDstRect = isUifistR || ratiojudge || sizejudge;
    if (!isFixDstRect) {
        finalDstRect.width_ = dstRect.w;
        finalDstRect.height_ = dstRect.h;
    }
    finalDstRect = RectRound(finalDstRect);
    RS_LOGE("Yaolin::RSHdrManger::GetFixDstRectStatus boundSize:[%{public}f,%{public}f,[%{public}f,%{public}f], ,[%{public}f,%{public}f],"
            "isUifistR[%{public}d],ratiojudge[%{public}d],sizejudge[%{public}d],sizejudge[%{public}d]] ",
            cacheSize.x_, cacheSize.y_, boundSize.x_, boundSize.y_, aaeBufferSize.x_, aaeBufferSize.y_, isUifistR, ratiojudge, sizejudge, sizejudget);
    RS_LOGE("Yaolin::RSHdrManger::GetFixDstRectStatus srcRect:[%{public}d,%{public}d,[%{public}d,%{public}d], "
            "dstRect:[%{public}d,%{public}d,[%{public}d,%{public}d], "
            "finalDst[%{public}d,%{public}d,[%{public}d,%{public}d], ratio:[%{public}f]",
        srcRect.x, srcRect.y, srcRect.w, srcRect.h, dstRect.x, dstRect.y, dstRect.w, dstRect.h,
        finalDstRect.left_, finalDstRect.top_, finalDstRect.width_, finalDstRect.height_, ratio);
}

void RSHdrManager::PostHdrSubTasks()
{
    RS_TRACE_NAME_FMT("RSHdrManger::PostHdrSubTasks pendingPostNode_.size %lu, ownedLeashWindowIdMap_.size %lu", pendingPostNode_.size(), ownedLeashWindowIdMap_.size());
    uint64_t curFrameId = OHOS::Rosen::HgmCore::Instance().GetVsyncId();
    RSHDRPatternManager::Instance().MHCSetVsyncId(curFrameId);
    if (pendingPostNodes_size() == 1 && curFrameId != 0) {
        // auto pendingNode = pendingPostNodes_.begin();
        for (auto &item : pendingPostNodes_) {
            auto const & nodeId = item.first;
            auto drawable = DrawableV2::RsRenderNodeDrawableAdapter::GetDrawableById(nodeId);
            auto surfaceParams = static_cast<RSSurfaceRenderParams *>(drawable->GetRenderParams().get());
            if (drawable == nullptr) {
                RS_LOGE("RSHdrManager::PostHdrSubTasks drawable is nullptr!");
                break;
            }
            RS_TRACE_NAME_FMT("RSHdrManger::PostHdrSubTasks isCurrentFrameBufferConsumedMap_ %lu", isCurrentFrameBufferConsumedMap_[nodeId]);
            RS_TRACE_NAME_FMT("RSHdrManger::PostHdrSubTasks surfaceParams.GetHardwareEnabled() %lu", surfaceParams->GetHardwareEnabled());
            if (surfaceParams->GetHardwareEnabled()) {
                RS_LOGE("GetHardwareEnabled is enable");
                break;
            }

            if (ownedLeashWindowIdMap_.find(nodeId) == ownedLeashWindowIdMap_.end()
                || ownedLeashWindowIdMap_.find(nodeId) == ownedAPPWindowIdMap_.end()) {
                    RS_LOGE("Cannot found the owned Leash Window of the video sueface!");
                    RS_TRACE_NAME("Cannot found the owned Leash Window of the video sueface!");
                    RS_TRACE_NAME_FMT("RSHdrManager::PostHdrSubTasks isCurrentFrameBufferConsumeMap_ %d, Cannot found the owned Leash Window", isCurrentFrameBufferConsumedMap_[nodeId]);
                    break;
                }
                auto ownedAppWindowDrawable = std::static_pointer_cast<DrawableV2::RSSurfaceRenderNodeDrawable>(
                    DrawableV2::RSRenderNodeDrawableAdapter::GetDrawableById(ownedAppWindowIdMap_[nodeId]));
                if (ownedAppWindowDrawable && ownedAppWindowDrawable->IsHDRSurfaceNodeSkipped()) {
                    RS_LOGE("ownedAppWindowDrawable IsHDRSurfaceNodeSkipped!");
                    break;
                }
                auto drawableTmp = DrawableV2::RSRenderNodeDrawableAdapter::GetDrawableById(ownedLeashWindowIdMap_[nodeId]);
                auto ownedLeashWindowDrawable = std::static_pointer_cast<DrawableV2::RSSurfaceRenderNodeDrawable>(drawableTmp);
                auto pendingNodes = RSUifirstManager::Instance().GetPendingPostNodes();
                if (ownedLeashWindowDrawable && ownedLeashWindowDrawable->IsHDRSurfaceNodeSkipped &&
                    pendingNodes.find(ownedLeashWindowIdMap_[nodeId]) == pendingNodes.end()) {
                       RS_LOGE("DrawWithUIFirstCache and not rendered in UIFirst SubThread!");
                       break; 
                }

                sptr<SurfaceBuffer> srcBuffer = surfaceParams->GetBuffer();

                auto srcRect = surfaceParams->GetLayerInfo().srcRect;
                auto dstRect = surfaceParams->GetLayerInfo().dstRect;
                if (dstRect.w == 0 || dstRect.h == 0) {
                    RS_LOGE("dstRect is invaild");
                    break;
                }

                auto nodeDrawable = std::static_pointer_cast<DrawableV2::RSSurfaceRenderNodeDrawable>(drawable);

                bool need2Handle = isCurrentFrameBufferConsumeMap_[nodeId] || (!nodeDrawable->GetCurHeterogComputingHdr());
                auto src = RectRound(RectI(srcRect.x, srcRect.y, srcRect.w, srcRect.h));

                bool isFixedDstBuffer = false;
                RectI dst = {0, 0, 0, 0};

                GetFixDstRectStatus((pendingNodes.find(ownedLeashWindowIdMap_[nodeId]) != pendingNodes.end()), surfaceParams, dst
                                    isFixedDstBuffer);
                if (isFixedDstBuffer) {
                    src = { 0, 0, srcBuffer->GetSurfaceBufferWith(), srcBuffer->GetSurfaceBufferHeight() };
                }

                RectI prevSrc = nodeSrcRect_[nodeId];
                if (!EquRect(src, prevSrc)) {
                    need2Handle = true;
                }
                nodeSrcRect_[nodeId] =src;


                mdc_rect_t srcRect_mdc{src.GetLeft(), src.GetTop(), src.GetRight(), src.GetBottom() };
                nodeDrawable->SetNodeDrawableNodeDstRect(isFixdDstBuffer, dst);

                RS_TRACE_NAME_FMT("Yaolin::RSHdrManager::PostHdrSubTasks GetCurHeterogComputingHdr %d %d %d, need2Handle %d", nodeDrawable->GetCurHeterogComputingHdr(), isCurrentFrameBufferConsumeMap_[nodeId], isFixedDstBuffer, need2Handle);

                if (need2Handle) {

                    // if (isFixedDstBuffer || (!nodeDrawable->GetCurHeterogComputingHdr())) {
                    //     RSHDRPatternManager::Instace().SetisDelayDisplay(false);
                    // } else {
                    //     RSHDRPatternManager::Instace().SetisDelayDisplay(true);
                    // }

                    // 1. AAE Device is ready
                    std::unique_lock<std::mutex> lock(aaeMtx_);
                    bool ret0 = cond_wait_for(lock, std::chrono::milliseconds(32), [this] { return this->destoryedFlag_.load();});
                    if (ret0 == false) {
                        RS_LOGE("AAE device is not ready!");
                        break;
                    }

                    // 2. Request Graph
                    RS_TRACE_NAME_FMT("msy PostHdrSubTasks() curFrameId [%d]", curFrameId);
                    if (!RSHDRPatternManager::Instance().MHCRequestEGraph(curFrameId)) {
                        RS_TRACE_NAME_FMT("msy PostHdrSubTasks() MHCRequestEGraph failed [%d]", curFrameId);
                        RS_LOGE("mhc_so MHCRequestEGraph failed. frameId:%{public}" PRIu64 " ", curFrameId);
                        break;
                    }

                    // 3. Set Current Frame Id
                    bool ret1 = RSHDRPatternManager::Instance().MHCSetCurFrameId(curFrameId);
                    if (ret1 == false) {
                        RS_LOGE("MHCSetCurFrameId failed!");
                        RSHDRPatternManager::Instance().MHCReleaseEGraph(curFrameId);
                        break;
                    }

                    // 4. 申请 ION 内存
                    bool ret2 = RSHDRPatternManager::Instance().TryConsumeBuffer(
                        [nodeDrawable](){ nodeDrawable->ConsumeAndUpdateBuffer();})
                    if (ret2 == false) {
                        RS_LOGE("TryConsumeBuffer failed!");
                        RSHDRPatternManager::Instance().MHCSetCurFrameId();
                        RSHDRPatternManager::Instance().MHCReleaseEGraph(curFrameId);
                        break;
                    }
                    sptr<SurfaceBuffer> dstBuffer = nodeDrawable->PrepareHDRDstBuffer();
                    if (dstBuffer == nullptr) {
                        RS_LOGE("dstBuffer is nullptr");
                        RSHDRPatternManager::Instance().MHCSetCurFrameId();
                        RSHDRPatternManager::Instance().MHCReleaseEGraph(curFrameId);
                        break;
                    }

                    if (RSHDRPatternManager::Instance().IsDelayDisplaying() == false) {
                        nodeDrawable->FlushHDRDstBuffer(dstBuffer);
                        SHDRPatternManager::Instance().SetBufferFlushed();
                    }

                    // 5. Submit HDR task
                    destoryedFlag_.store(false);

                    SHDRPatternManager::Instance().MHCSubmitHDRTask(curFrameId, MHC_PATTERN_TASK_HDR_AAE,
                        [nodeId, nodeDrawable, srcRect_mdc, dstBuffer, this] {
                            RS_LOGE("mhc_so AAE Task preFunc NodeId = %{piblic}lu", nodeId);
                            uint32_t taskId = 0;
                            this->buildHDRTaskStatus = nodeDrawable->BuildHDRTask(srcRect_mdc, dstBuffer, &(taskId), &(this->taskPtr_));
                            this->taskId_.store(taskId);
                        },
                        &taskPtr_,
                        [this, nodeDrawable, dstBuffer, curFrameId](){
                            // this->queryTaskStatus = RSHDRPatternManager:Instance().MHCQueryTaskError(curFrameId, MHC_PATTERN_TASK_HDR_AAE);
                            // if (this->queryTaskStatus == 1) {
                            //     RS_LOGE("mhc query egraph task error");
                            // }
                            RS_TRACE_NAME_FMT("AAE Task postFunc queryTaskStatus:%{piblic}d", this->queryTaskStatus);
                            RS_LOGE("mhc_so aae afterFunc queryTaskStatus:%{piblic}d", this->queryTaskStatus);
                            RSUniHwcPreValidateUtil::GetInstance().DestroyAAEHdrTask(this->taskId_.load());
                            this->taskPtr_ = nullptr;
                            destroyedFlag_.store(true);
                            this->cond_.notify_one();
                        });
                }
            }
        }
        pendingPostNodes_.clear();
        ownedLeashWindowIdMap_.clear();
        ownedAppWindowIdMap_.clear();
}

void RSHdrManager::FindParentLeashWindowNode()
{
    RS_TRACE_NAME("RSHdrManager::FindParentLeashWindowNode");
    if (pendingPostNodes_.size() != 1) {
        return;
    }
    for (auto &item : pendingPostNodes_) {
        windowScenceNode_ = nullptr;
        appWindowNode_ = nullptr;
        ReverseParentNode(item.second->GetParent().lock());
        if (windowSceneNode_ != nullptr) {
            ownedLeashWindowIdMap_[item.first] = windowSceneNode_->GetId();
        }
        if (appWindowNode_ != nullptr) {
            ownedAppWindowIdMap_[item.first] = appWindowNode_->GetId();
        }
    }
    return;
}

void RSHdrManager::ReverseParentNode(std::shared_ptr<RSRenderNode> node)
{
    if (node == nullptr) {
        return;
    }
    auto surfaceNode = RSBaseRenderNode::ReinterpretCast<RSSurfaceRenderNode>(node);
    if (surfaceNode && surfaceNode->IsAppWindow()) {
        appWindowNode_ = surfaceNode;
    }
    if (surfaceNode && surfaceNode->IsLeashWindow()) {
        appWindowNode_ = surfaceNode;
        // return;
    }
    auto displayNode = RSBaseRenderNode::ReinterpretCast<RSDisplayRenderNode>(node);
    if (displayNode) {
        auto drawable = displayNode->GetRenderDrawable();
        if (drawable == nullptr) {
            return;
        }
        auto displayDrawable = std::static_pointer_cast<DrawableV2::RSDisplayRenderNodeDrawable>(drawable);
        displayDrawable->CheckAndUpdateFilterCacheOcclusionFast();
        return;
    }
    ReverseParentNode(node->GetParent().lock());
}

} // namespace Rosen
} // namespace OHOS