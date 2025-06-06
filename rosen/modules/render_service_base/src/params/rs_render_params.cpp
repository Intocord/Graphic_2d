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

#include "params/rs_render_params.h"

#include <string>

#include "params/rs_surface_render_params.h"
#include "pipeline/rs_render_node.h"
#include "property/rs_properties.h"
#include "property/rs_properties_painter.h"
#include "screen_manager/rs_screen_info.h"
namespace OHOS::Rosen {
namespace {
thread_local Drawing::Matrix parentSurfaceMatrix_;
}
void RSRenderParams::SetDirtyType(RSRenderParamsDirtyType dirtyType)
{
    dirtyType_.set(dirtyType);
}

void RSRenderParams::SetAlpha(float alpha)
{
    if (baseInfo_.alpha_ == alpha) {
        return;
    }
    baseInfo_.alpha_ = alpha;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}
float RSRenderParams::GetAlpha() const
{
    return baseInfo_.alpha_;
}

void RSRenderParams::SetAlphaOffScreen(bool alphaOffScreen)
{
    if (baseInfo_.alphaOffScreen_ == alphaOffScreen) {
        return;
    }
    baseInfo_.alphaOffScreen_ = alphaOffScreen;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

bool RSRenderParams::GetAlphaOffScreen() const
{
    return baseInfo_.alphaOffScreen_;
}

void RSRenderParams::SetMatrix(const Drawing::Matrix& matrix)
{
    matrix_ = matrix;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::MATRIX_DIRTY);
}

const Drawing::Matrix& RSRenderParams::GetMatrix() const
{
    return matrix_;
}

bool RSRenderParams::HasUnobscuredUEC() const
{
    return activeInfo_.hasUnobscuredUEC_;
}

void RSRenderParams::SetHasUnobscuredUEC(bool flag)
{
    activeInfo_.hasUnobscuredUEC_ = flag;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::ACTIVE_INFO_DIRTY);
}

void RSRenderParams::ApplyAlphaAndMatrixToCanvas(RSPaintFilterCanvas& canvas, bool applyMatrix) const
{
    if (UNLIKELY(HasSandBox())) {
        if (applyMatrix) {
            canvas.SetMatrix(parentSurfaceMatrix_);
            canvas.ConcatMatrix(matrix_);
        }
        canvas.SetAlpha(baseInfo_.alpha_);
    } else {
        if (applyMatrix) {
            canvas.ConcatMatrix(matrix_);
        }
        if (baseInfo_.alpha_ < 1.0f && (drawingCacheType_ == RSDrawingCacheType::FORCED_CACHE || baseInfo_.alphaOffScreen_)) {
            auto rect = RSPropertiesPainter::Rect2DrawingRect(GetLocalDrawRect());
            Drawing::Brush brush;
            brush.SetAlpha(static_cast<uint32_t>(std::clamp(baseInfo_.alpha_, 0.f, 1.f) * UINT8_MAX));
            Drawing::SaveLayerOps slr(&rect, &brush);
            canvas.SaveLayer(slr);
        } else {
            canvas.MultiplyAlpha(baseInfo_.alpha_);
        }
    }
}

void RSRenderParams::SetBoundsRect(const Drawing::RectF& boundsRect)
{
    if (geometryInfo_.boundsRect_ == boundsRect) {
        return;
    }
    geometryInfo_.boundsRect_ = boundsRect;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY);
}

const Drawing::Rect& RSRenderParams::GetBounds() const
{
    return geometryInfo_.boundsRect_;
}

void RSRenderParams::SetFrameRect(const Drawing::RectF& frameRect)
{
    if (geometryInfo_.frameRect_ == frameRect) {
        return;
    }

    geometryInfo_.frameRect_ = frameRect;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY);
}

const Drawing::Rect& RSRenderParams::GetFrameRect() const
{
    return geometryInfo_.frameRect_;
}

bool RSRenderParams::SetLocalDrawRect(const RectF& localDrawRect)
{
    if (geometryInfo_.localDrawRect_.IsNearEqual(localDrawRect)) {
        return false;
    }
    geometryInfo_.localDrawRect_ = localDrawRect;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY);
    return true;
}

const RectF& RSRenderParams::GetLocalDrawRect() const
{
    return geometryInfo_.localDrawRect_;
}

void RSRenderParams::SetHasSandBox(bool hasSandbox)
{
    if (treeInfo_.hasSandBox_ == hasSandbox) {
        return;
    }
    treeInfo_.hasSandBox_ = hasSandbox;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
}

bool RSRenderParams::HasSandBox() const
{
    return treeInfo_.hasSandBox_;
}

void RSRenderParams::SetShouldPaint(bool shouldPaint)
{
    if (baseInfo_.shouldPaint_ == shouldPaint) {
        return;
    }
    baseInfo_.shouldPaint_ = shouldPaint;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

void RSRenderParams::SetContentEmpty(bool empty)
{
    if (baseInfo_.contentEmpty_ == empty) {
        return;
    }
    baseInfo_.contentEmpty_ = empty;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

bool RSRenderParams::GetShouldPaint() const
{
    return baseInfo_.shouldPaint_ && !baseInfo_.contentEmpty_;
}

void RSRenderParams::SetChildHasVisibleFilter(bool val)
{
    if (treeInfo_.childHasVisibleFilter_ == val) {
        return;
    }
    treeInfo_.childHasVisibleFilter_ = val;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
}

bool RSRenderParams::ChildHasVisibleFilter() const
{
    return treeInfo_.childHasVisibleFilter_;
}

void RSRenderParams::SetChildHasVisibleEffect(bool val)
{
    if (treeInfo_.childHasVisibleEffect_ == val) {
        return;
    }
    treeInfo_.childHasVisibleEffect_ = val;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
}

bool RSRenderParams::ChildHasVisibleEffect() const
{
    return treeInfo_.childHasVisibleEffect_;
}

void RSRenderParams::SetCacheSize(Vector2f size)
{
    if (baseInfo_.cacheSize_ == size) {
        return;
    }
    baseInfo_.cacheSize_ = size;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

void RSRenderParams::SetDrawingCacheChanged(bool isChanged, bool lastFrameSynced)
{
    if (lastFrameSynced) {
        if (extendedInfo_.isDrawingCacheChanged_) { // force sync if cache changed
            needSync_ = true;
        }
        if (extendedInfo_.isDrawingCacheChanged_ == isChanged) {
            return;
        }
        extendedInfo_.isDrawingCacheChanged_ = isChanged;
        needSync_ = true;
    } else {
        needSync_ = needSync_ || (extendedInfo_.isDrawingCacheChanged_ || (extendedInfo_.isDrawingCacheChanged_ != isChanged));
        extendedInfo_.isDrawingCacheChanged_ = extendedInfo_.isDrawingCacheChanged_ || isChanged;
    }
    if (needSync_) {
        dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
    }
}

bool RSRenderParams::GetDrawingCacheChanged() const
{
    return extendedInfo_.isDrawingCacheChanged_;
}

void RSRenderParams::SetNeedUpdateCache(bool needUpdateCache)
{
    privateInfo_.isNeedUpdateCache_ = needUpdateCache;
}

bool RSRenderParams::GetNeedUpdateCache() const
{
    return privateInfo_.isNeedUpdateCache_;
}

void RSRenderParams::SetDrawingCacheType(RSDrawingCacheType cacheType)
{
    if (drawingCacheType_ == cacheType) {
        return;
    }
    dirtyType_.set(RSRenderParamsDirtyType::DRAWING_CACHE_TYPE_DIRTY);
    drawingCacheType_ = cacheType;
    needSync_ = true;
}

RSDrawingCacheType RSRenderParams::GetDrawingCacheType() const
{
    return drawingCacheType_;
}

void RSRenderParams::SetDrawingCacheIncludeProperty(bool includeProperty)
{
    if (extendedInfo_.drawingCacheIncludeProperty_ == includeProperty) {
        return;
    }
    extendedInfo_.drawingCacheIncludeProperty_ = includeProperty;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

bool RSRenderParams::GetDrawingCacheIncludeProperty() const
{
    return extendedInfo_.drawingCacheIncludeProperty_;
}

void RSRenderParams::SetRSFreezeFlag(bool freezeFlag)
{
    if (baseInfo_.freezeFlag_ == freezeFlag) {
        return;
    }
    baseInfo_.freezeFlag_ = freezeFlag;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

bool RSRenderParams::GetRSFreezeFlag() const
{
    return baseInfo_.freezeFlag_;
}

void RSRenderParams::OpincSetIsSuggest(bool isSuggest)
{
    if (extendedInfo_.isOpincSuggestFlag_ == isSuggest) {
        return;
    }
    extendedInfo_.isOpincSuggestFlag_ = isSuggest;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

bool RSRenderParams::OpincIsSuggest() const
{
    return extendedInfo_.isOpincSuggestFlag_;
}

void RSRenderParams::OpincUpdateSupportFlag(bool supportFlag)
{
    if (extendedInfo_.isOpincSupportFlag_ == supportFlag) {
        return;
    }
    extendedInfo_.isOpincSupportFlag_ = supportFlag;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

bool RSRenderParams::OpincGetSupportFlag() const
{
    return extendedInfo_.isOpincSupportFlag_;
}

void RSRenderParams::OpincUpdateRootFlag(bool suggestFlag)
{
    if (extendedInfo_.isOpincRootFlag_ == suggestFlag) {
        return;
    }
    extendedInfo_.isOpincRootFlag_ = suggestFlag;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

bool RSRenderParams::OpincGetRootFlag() const
{
    return extendedInfo_.isOpincRootFlag_;
}

void RSRenderParams::OpincSetCacheChangeFlag(bool state, bool lastFrameSynced)
{
    if (lastFrameSynced) {
        extendedInfo_.isOpincStateChanged_ = state;
        needSync_ = true;
    } else {
        needSync_ = needSync_ || (extendedInfo_.isOpincStateChanged_ || (extendedInfo_.isOpincStateChanged_ != state));
        extendedInfo_.isOpincStateChanged_ = extendedInfo_.isOpincStateChanged_ || state;
    }
    if (needSync_) {
        dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
    }
}

bool RSRenderParams::OpincGetCacheChangeState()
{
    bool state = extendedInfo_.isOpincStateChanged_;
    extendedInfo_.isOpincStateChanged_ = false;
    return state;
}

void RSRenderParams::SetShadowRect(Drawing::Rect rect)
{
    if (geometryInfo_.shadowRect_ == rect) {
        return;
    }
    geometryInfo_.shadowRect_ = rect;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY);
}

Drawing::Rect RSRenderParams::GetShadowRect() const
{
    return geometryInfo_.shadowRect_;
}

void RSRenderParams::SetNeedSync(bool needSync)
{
    needSync_ = needSync;
}

void RSRenderParams::SetFrameGravity(Gravity gravity)
{
    if (geometryInfo_.frameGravity_ == gravity) {
        return;
    }
    geometryInfo_.frameGravity_ = gravity;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY);
}

void RSRenderParams::SetHDRBrightness(float hdrBrightness)
{
    if (ROSEN_EQ(extendedInfo_.hdrBrightness_, hdrBrightness)) {
        return;
    }
    extendedInfo_.hdrBrightness_ = hdrBrightness;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

void RSRenderParams::SetNeedFilter(bool needFilter)
{
    if (baseInfo_.needFilter_ == needFilter) {
        return;
    }
    baseInfo_.needFilter_ = needFilter;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

void RSRenderParams::SetNodeType(RSRenderNodeType type)
{
    if (baseInfo_.renderNodeType_ == type) {
        return;
    }
    baseInfo_.renderNodeType_ = type;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

void RSRenderParams::SetEffectNodeShouldPaint(bool effectNodeShouldPaint)
{
    if (baseInfo_.effectNodeShouldPaint_ == effectNodeShouldPaint) {
        return;
    }
    baseInfo_.effectNodeShouldPaint_ = effectNodeShouldPaint;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

void RSRenderParams::SetHasGlobalCorner(bool hasGlobalCorner)
{
    if (treeInfo_.hasGlobalCorner_ == hasGlobalCorner) {
        return;
    }
    treeInfo_.hasGlobalCorner_ = hasGlobalCorner;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
}

void RSRenderParams::SetHasBlurFilter(bool hasBlurFilter)
{
    if (treeInfo_.hasBlurFilter_ == hasBlurFilter) {
        return;
    }
    treeInfo_.hasBlurFilter_ = hasBlurFilter;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
}

void RSRenderParams::SetGlobalAlpha(float alpha)
{
    if (ROSEN_EQ(baseInfo_.globalAlpha_, alpha)) {
        return;
    }
    baseInfo_.globalAlpha_ = alpha;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

bool RSRenderParams::NeedSync() const
{
    return needSync_;
}

void RSRenderParams::OnCanvasDrawingSurfaceChange(const std::unique_ptr<RSRenderParams>& target)
{
    if (!extendedInfo_.canvasDrawingNodeSurfaceChanged_) {
        return;
    }
    target->extendedInfo_.canvasDrawingNodeSurfaceChanged_ = true;
    target->extendedInfo_.surfaceParams_.width = extendedInfo_.surfaceParams_.width;
    target->extendedInfo_.surfaceParams_.height = extendedInfo_.surfaceParams_.height;
    if (GetParamsType() == RSRenderParamsType::RS_PARAM_OWNED_BY_DRAWABLE) {
        return;
    }
    extendedInfo_.canvasDrawingNodeSurfaceChanged_ = false;
}

bool RSRenderParams::GetCanvasDrawingSurfaceChanged() const
{
    return extendedInfo_.canvasDrawingNodeSurfaceChanged_;
}

void RSRenderParams::SetCanvasDrawingSurfaceChanged(bool changeFlag)
{
    if (changeFlag) {
        needSync_ = true;
        dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
    }
    extendedInfo_.canvasDrawingNodeSurfaceChanged_ = changeFlag;
}

bool RSRenderParams::IsRepaintBoundary() const
{
    return extendedInfo_.isRepaintBoundary_;
}

void RSRenderParams::MarkRepaintBoundary(bool isRepaintBoundary)
{
    extendedInfo_.isRepaintBoundary_ = isRepaintBoundary;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

const std::shared_ptr<RSFilter>& RSRenderParams::GetForegroundFilterCache() const
{
    return extendedInfo_.foregroundFilterCache_;
}

void RSRenderParams::SetForegroundFilterCache(const std::shared_ptr<RSFilter>& foregroundFilterCache)
{
    if (extendedInfo_.foregroundFilterCache_ == foregroundFilterCache) {
        return;
    }
    extendedInfo_.foregroundFilterCache_ = foregroundFilterCache;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

SurfaceParam RSRenderParams::GetCanvasDrawingSurfaceParams()
{
    return extendedInfo_.surfaceParams_;
}

void RSRenderParams::SetCanvasDrawingSurfaceParams(int width, int height)
{
    extendedInfo_.surfaceParams_.width = width;
    extendedInfo_.surfaceParams_.height = height;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

void RSRenderParams::OnSync(const std::unique_ptr<RSRenderParams>& target)
{
    if (dirtyType_.test(RSRenderParamsDirtyType::MATRIX_DIRTY)) {
        target->matrix_.Swap(matrix_);
        dirtyType_.reset(RSRenderParamsDirtyType::MATRIX_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::DRAWING_CACHE_TYPE_DIRTY)) {
        target->drawingCacheType_ = drawingCacheType_;
        dirtyType_.reset(RSRenderParamsDirtyType::DRAWING_CACHE_TYPE_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::BASE_INFO_DIRTY)) {
        target->baseInfo_ = baseInfo_;
        dirtyType_.reset(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::ACTIVE_INFO_DIRTY)) {
        target->activeInfo_ = activeInfo_;
        dirtyType_.reset(RSRenderParamsDirtyType::ACTIVE_INFO_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::TREE_INFO_DIRTY)) {
        target->treeInfo_ = treeInfo_;
        dirtyType_.reset(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY)) {
        target->geometryInfo_ = geometryInfo_;
        dirtyType_.reset(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY)) {
        target->extendedInfo_.hdrBrightness_ = extendedInfo_.hdrBrightness_;
        target->extendedInfo_.isDrawingCacheChanged_ = target->extendedInfo_.isDrawingCacheChanged_ || extendedInfo_.isDrawingCacheChanged_;
        target->extendedInfo_.drawingCacheIncludeProperty_ = extendedInfo_.drawingCacheIncludeProperty_;
        OnCanvasDrawingSurfaceChange(target);
        target->extendedInfo_.foregroundFilterCache_ = extendedInfo_.foregroundFilterCache_;
        target->extendedInfo_.isOpincSuggestFlag_ = extendedInfo_.isOpincSuggestFlag_;
        target->extendedInfo_.isOpincSupportFlag_ = extendedInfo_.isOpincSupportFlag_;
        target->extendedInfo_.isOpincRootFlag_ = extendedInfo_.isOpincRootFlag_;
        target->extendedInfo_.isOpincStateChanged_ = target->extendedInfo_.isOpincStateChanged_ || extendedInfo_.isOpincStateChanged_;
        target->extendedInfo_.startingWindowFlag_ = extendedInfo_.startingWindowFlag_;
        target->extendedInfo_.isFirstLevelCrossNode_ = extendedInfo_.isFirstLevelCrossNode_;
        target->extendedInfo_.linkedRootNodeDrawable_ = extendedInfo_.linkedRootNodeDrawable_;
        // [Attention] Only used in PC window resize scene now
        target->extendedInfo_.windowKeyframeEnabled_ = extendedInfo_.windowKeyframeEnabled_;
        target->extendedInfo_.isRepaintBoundary_ = extendedInfo_.isRepaintBoundary_;
        target->extendedInfo_.needSwapBuffer_ = extendedInfo_.needSwapBuffer_;
        dirtyType_.reset(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
    }
    needSync_ = false;
}

std::string RSRenderParams::ToString() const
{
    std::string ret = "RSRenderParams:";
    ret += RENDER_BASIC_PARAM_TO_STRING(baseInfo_.id_);
    if (baseInfo_.alpha_ != 1.0f) {
        ret += RENDER_BASIC_PARAM_TO_STRING(baseInfo_.alpha_);
    }
    if (treeInfo_.hasSandBox_) {
        ret += RENDER_BASIC_PARAM_TO_STRING(treeInfo_.hasSandBox_);
    }
    ret += RENDER_RECT_PARAM_TO_STRING(geometryInfo_.localDrawRect_);
    ret += RENDER_BASIC_PARAM_TO_STRING(baseInfo_.shouldPaint_);
    ret += RENDER_BASIC_PARAM_TO_STRING(int(geometryInfo_.frameGravity_));
    if (extendedInfo_.foregroundFilterCache_ != nullptr) {
        ret += extendedInfo_.foregroundFilterCache_->GetDescription();
    }
    return ret;
}

void RSRenderParams::SetParentSurfaceMatrix(const Drawing::Matrix& parentSurfaceMatrix)
{
    parentSurfaceMatrix_ = parentSurfaceMatrix;
}
const Drawing::Matrix& RSRenderParams::GetParentSurfaceMatrix()
{
    return parentSurfaceMatrix_;
}

bool RSRenderParams::SetFirstLevelNode(NodeId firstLevelNodeId)
{
    if (treeInfo_.firstLevelNodeId_ == firstLevelNodeId) {
        return false;
    }
    treeInfo_.firstLevelNodeId_ = firstLevelNodeId;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
    return true;
}

NodeId RSRenderParams::GetFirstLevelNodeId() const
{
    return treeInfo_.firstLevelNodeId_;
}

bool RSRenderParams::SetUiFirstRootNode(NodeId uifirstRootNodeId)
{
    if (treeInfo_.uifirstRootNodeId_ == uifirstRootNodeId) {
        return false;
    }
    treeInfo_.uifirstRootNodeId_ = uifirstRootNodeId;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
    return true;
}

NodeId RSRenderParams::GetUifirstRootNodeId() const
{
    return treeInfo_.uifirstRootNodeId_;
}

// overrided surface params
const RSLayerInfo& RSRenderParams::GetLayerInfo() const
{
    static const RSLayerInfo defaultLayerInfo = {};
    return defaultLayerInfo;
}

// overrided by displayNode
const ScreenInfo& RSRenderParams::GetScreenInfo() const
{
    static ScreenInfo defalutScreenInfo;
    return defalutScreenInfo;
}

const Drawing::Matrix& RSRenderParams::GetTotalMatrix()
{
    static const Drawing::Matrix defaultMatrix;
    return defaultMatrix;
}
// virtual display params
DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr RSRenderParams::GetMirrorSourceDrawable()
{
    static DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr defaultPtr;
    return defaultPtr;
}

DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr RSRenderParams::GetCloneSourceDrawable() const
{
    return baseInfo_.cloneSourceDrawable_;
}

void RSRenderParams::SetCloneSourceDrawable(DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr drawable)
{
    baseInfo_.cloneSourceDrawable_ = drawable;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

// [Attention] Only used in PC window resize scene now
void RSRenderParams::EnableWindowKeyFrame(bool enable)
{
    if (extendedInfo_.windowKeyframeEnabled_ == enable) {
        return;
    }

    extendedInfo_.windowKeyframeEnabled_ = enable;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

// [Attention] Only used in PC window resize scene now
bool RSRenderParams::IsWindowKeyFrameEnabled() const
{
    return extendedInfo_.windowKeyframeEnabled_;
}

// [Attention] Only used in PC window resize scene now
void RSRenderParams::SetLinkedRootNodeDrawable(DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr drawable)
{
    extendedInfo_.linkedRootNodeDrawable_ = drawable;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

// [Attention] Only used in PC window resize scene now
DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr RSRenderParams::GetLinkedRootNodeDrawable()
{
    return extendedInfo_.linkedRootNodeDrawable_;
}

// [Attention] Only used in PC window resize scene now
void RSRenderParams::SetNeedSwapBuffer(bool needSwapBuffer)
{
    if (extendedInfo_.needSwapBuffer_ == needSwapBuffer) {
        return;
    }
    extendedInfo_.needSwapBuffer_ = needSwapBuffer;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

// [Attention] Only used in PC window resize scene now
bool RSRenderParams::GetNeedSwapBuffer() const
{
    return extendedInfo_.needSwapBuffer_;
}

// [Attention] Only used in PC window resize scene now
void RSRenderParams::SetCacheNodeFrameRect(const Drawing::RectF& cacheNodeFrameRect)
{
    if (geometryInfo_.cacheNodeFrameRect_ == cacheNodeFrameRect) {
        return;
    }
    geometryInfo_.cacheNodeFrameRect_ = cacheNodeFrameRect;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY);
}

// [Attention] Only used in PC window resize scene now
const Drawing::RectF& RSRenderParams::GetCacheNodeFrameRect() const
{
    return geometryInfo_.cacheNodeFrameRect_;
}

// used for DFX
void RSRenderParams::SetIsOnTheTree(bool isOnTheTree)
{
    if (baseInfo_.isOnTheTree_ != isOnTheTree) {
        return;
    }
    baseInfo_.isOnTheTree_ = isOnTheTree;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

bool RSRenderParams::GetIsOnTheTree() const
{
    return baseInfo_.isOnTheTree_;
}

void RSRenderParams::SetAbsRotation(float degree)
{
    activeInfo_.absRotation_ = degree;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::ACTIVE_INFO_DIRTY);
}

void RSRenderParams::SetCrossNodeOffScreenStatus(CrossNodeOffScreenRenderDebugType isCrossNodeOffScreenOn)
{
    baseInfo_.isCrossNodeOffscreenOn_ = isCrossNodeOffScreenOn;
}

void RSRenderParams::SetAbsDrawRect(RectI& absRect)
{
    activeInfo_.absDrawRect_ = absRect;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::ACTIVE_INFO_DIRTY);
}

void RSRenderParams::SetStartingWindowFlag(bool b)
{
    if (extendedInfo_.startingWindowFlag_ == b) {
        return;
    }
    extendedInfo_.startingWindowFlag_ = b;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

void RSRenderParams::SetInBlackList(bool isInBlackList)
{
    treeInfo_.isInBlackList_ = isInBlackList;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
}
} // namespace OHOS::Rosen
