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

void RSRenderParams::SetDirtyType(const ParamsDirtyTypeSet& dirtyType)
{
    dirtyType_ = dirtyType;
}

ParamsDirtyTypeSet RSRenderParams::GetDirtyType() const
{
    return dirtyType_;
}

void RSRenderParams::SetAlpha(float alpha)
{
    if (baseInfo_.alpha == alpha) {
        return;
    }
    baseInfo_.alpha = alpha;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}
float RSRenderParams::GetAlpha() const
{
    return baseInfo_.alpha;
}

void RSRenderParams::SetAlphaOffScreen(bool alphaOffScreen)
{
    if (baseInfo_.alphaOffScreen == alphaOffScreen) {
        return;
    }
    baseInfo_.alphaOffScreen = alphaOffScreen;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

bool RSRenderParams::GetAlphaOffScreen() const
{
    return baseInfo_.alphaOffScreen;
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
    return extendedInfo_.hasUnobscuredUEC;
}

void RSRenderParams::SetHasUnobscuredUEC(bool flag)
{
    if (extendedInfo_.hasUnobscuredUEC == flag) {
        return;
    }
    extendedInfo_.hasUnobscuredUEC = flag;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

void RSRenderParams::ApplyAlphaAndMatrixToCanvas(RSPaintFilterCanvas& canvas, bool applyMatrix) const
{
    if (UNLIKELY(HasSandBox())) {
        if (applyMatrix) {
            canvas.SetMatrix(parentSurfaceMatrix_);
            canvas.ConcatMatrix(matrix_);
        }
        canvas.SetAlpha(baseInfo_.alpha);
    } else {
        if (applyMatrix) {
            canvas.ConcatMatrix(matrix_);
        }
        if (baseInfo_.alpha < 1.0f && (drawingCacheType_ == RSDrawingCacheType::FORCED_CACHE || baseInfo_.alphaOffScreen)) {
            auto rect = RSPropertiesPainter::Rect2DrawingRect(GetLocalDrawRect());
            Drawing::Brush brush;
            brush.SetAlpha(static_cast<uint32_t>(std::clamp(baseInfo_.alpha, 0.f, 1.f) * UINT8_MAX));
            Drawing::SaveLayerOps slr(&rect, &brush);
            canvas.SaveLayer(slr);
        } else {
            canvas.MultiplyAlpha(baseInfo_.alpha);
        }
    }
}

void RSRenderParams::SetBoundsRect(const Drawing::RectF& boundsRect)
{
    if (geometryInfo_.boundsRect == boundsRect) {
        return;
    }
    geometryInfo_.boundsRect = boundsRect;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY);
}

const Drawing::Rect& RSRenderParams::GetBounds() const
{
    return geometryInfo_.boundsRect;
}

void RSRenderParams::SetFrameRect(const Drawing::RectF& frameRect)
{
    if (geometryInfo_.frameRect == frameRect) {
        return;
    }

    geometryInfo_.frameRect = frameRect;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY);
}

const Drawing::Rect& RSRenderParams::GetFrameRect() const
{
    return geometryInfo_.frameRect;
}

bool RSRenderParams::SetLocalDrawRect(const RectF& localDrawRect)
{
    if (geometryInfo_.localDrawRect.IsNearEqual(localDrawRect)) {
        return false;
    }
    geometryInfo_.localDrawRect = localDrawRect;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY);
    return true;
}

const RectF& RSRenderParams::GetLocalDrawRect() const
{
    return geometryInfo_.localDrawRect;
}

void RSRenderParams::SetHasSandBox(bool hasSandbox)
{
    if (treeInfo_.hasSandBox == hasSandbox) {
        return;
    }
    treeInfo_.hasSandBox = hasSandbox;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
}

bool RSRenderParams::HasSandBox() const
{
    return treeInfo_.hasSandBox;
}

void RSRenderParams::SetShouldPaint(bool shouldPaint)
{
    if (baseInfo_.shouldPaint == shouldPaint) {
        return;
    }
    baseInfo_.shouldPaint = shouldPaint;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

void RSRenderParams::SetContentEmpty(bool empty)
{
    if (baseInfo_.contentEmpty == empty) {
        return;
    }
    baseInfo_.contentEmpty = empty;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

bool RSRenderParams::GetShouldPaint() const
{
    return baseInfo_.shouldPaint && !baseInfo_.contentEmpty;
}

void RSRenderParams::SetChildHasVisibleFilter(bool val)
{
    if (treeInfo_.childHasVisibleFilter == val) {
        return;
    }
    treeInfo_.childHasVisibleFilter = val;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
}

bool RSRenderParams::ChildHasVisibleFilter() const
{
    return treeInfo_.childHasVisibleFilter;
}

void RSRenderParams::SetChildHasVisibleEffect(bool val)
{
    if (treeInfo_.childHasVisibleEffect == val) {
        return;
    }
    treeInfo_.childHasVisibleEffect = val;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
}

bool RSRenderParams::ChildHasVisibleEffect() const
{
    return treeInfo_.childHasVisibleEffect;
}

void RSRenderParams::SetCacheSize(Vector2f size)
{
    if (baseInfo_.cacheSize == size) {
        return;
    }
    baseInfo_.cacheSize = size;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

void RSRenderParams::SetDrawingCacheChanged(bool isChanged, bool lastFrameSynced)
{
    if (lastFrameSynced) {
        if (extendedInfo_.isDrawingCacheChanged) { // force sync if cache changed
            needSync_ = true;
        }
        if (extendedInfo_.isDrawingCacheChanged == isChanged) {
            return;
        }
        extendedInfo_.isDrawingCacheChanged = isChanged;
        needSync_ = true;
    } else {
        needSync_ = needSync_ || (extendedInfo_.isDrawingCacheChanged || (extendedInfo_.isDrawingCacheChanged != isChanged));
        extendedInfo_.isDrawingCacheChanged = extendedInfo_.isDrawingCacheChanged || isChanged;
    }
    if (needSync_) {
        dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
    }
}

bool RSRenderParams::GetDrawingCacheChanged() const
{
    return extendedInfo_.isDrawingCacheChanged;
}

void RSRenderParams::SetNeedUpdateCache(bool needUpdateCache)
{
    privateInfo_.isNeedUpdateCache = needUpdateCache;
}

bool RSRenderParams::GetNeedUpdateCache() const
{
    return privateInfo_.isNeedUpdateCache;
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
    if (extendedInfo_.drawingCacheIncludeProperty == includeProperty) {
        return;
    }
    extendedInfo_.drawingCacheIncludeProperty = includeProperty;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

bool RSRenderParams::GetDrawingCacheIncludeProperty() const
{
    return extendedInfo_.drawingCacheIncludeProperty;
}

void RSRenderParams::SetRSFreezeFlag(bool freezeFlag)
{
    if (baseInfo_.freezeFlag == freezeFlag) {
        return;
    }
    baseInfo_.freezeFlag = freezeFlag;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

bool RSRenderParams::GetRSFreezeFlag() const
{
    return baseInfo_.freezeFlag;
}

void RSRenderParams::OpincSetIsSuggest(bool isSuggest)
{
    if (extendedInfo_.isOpincSuggestFlag == isSuggest) {
        return;
    }
    extendedInfo_.isOpincSuggestFlag = isSuggest;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

bool RSRenderParams::OpincIsSuggest() const
{
    return extendedInfo_.isOpincSuggestFlag;
}

void RSRenderParams::OpincUpdateSupportFlag(bool supportFlag)
{
    if (extendedInfo_.isOpincSupportFlag == supportFlag) {
        return;
    }
    extendedInfo_.isOpincSupportFlag = supportFlag;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

bool RSRenderParams::OpincGetSupportFlag() const
{
    return extendedInfo_.isOpincSupportFlag;
}

void RSRenderParams::OpincUpdateRootFlag(bool suggestFlag)
{
    if (extendedInfo_.isOpincRootFlag == suggestFlag) {
        return;
    }
    extendedInfo_.isOpincRootFlag = suggestFlag;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

bool RSRenderParams::OpincGetRootFlag() const
{
    return extendedInfo_.isOpincRootFlag;
}

void RSRenderParams::OpincSetCacheChangeFlag(bool state, bool lastFrameSynced)
{
    if (lastFrameSynced) {
        extendedInfo_.isOpincStateChanged = state;
        needSync_ = true;
    } else {
        needSync_ = needSync_ ||
            (extendedInfo_.isOpincStateChanged || (extendedInfo_.isOpincStateChanged != state));
        extendedInfo_.isOpincStateChanged = extendedInfo_.isOpincStateChanged || state;
    }
    if (needSync_) {
        dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
    }
}

bool RSRenderParams::OpincGetCacheChangeState()
{
    bool state = extendedInfo_.isOpincStateChanged;
    extendedInfo_.isOpincStateChanged = false;
    return state;
}

void RSRenderParams::SetShadowRect(Drawing::Rect rect)
{
    if (geometryInfo_.shadowRect == rect) {
        return;
    }
    geometryInfo_.shadowRect = rect;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY);
}

Drawing::Rect RSRenderParams::GetShadowRect() const
{
    return geometryInfo_.shadowRect;
}

void RSRenderParams::SetNeedSync(bool needSync)
{
    needSync_ = needSync;
}

void RSRenderParams::SetFrameGravity(Gravity gravity)
{
    if (geometryInfo_.frameGravity == gravity) {
        return;
    }
    geometryInfo_.frameGravity = gravity;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY);
}

void RSRenderParams::SetHDRBrightness(float hdrBrightness)
{
    if (ROSEN_EQ(extendedInfo_.hdrBrightness, hdrBrightness)) {
        return;
    }
    extendedInfo_.hdrBrightness = hdrBrightness;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

void RSRenderParams::SetNeedFilter(bool needFilter)
{
    if (baseInfo_.needFilter == needFilter) {
        return;
    }
    baseInfo_.needFilter = needFilter;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

void RSRenderParams::SetNodeType(RSRenderNodeType type)
{
    if (baseInfo_.renderNodeType == type) {
        return;
    }
    baseInfo_.renderNodeType = type;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

void RSRenderParams::SetEffectNodeShouldPaint(bool effectNodeShouldPaint)
{
    if (baseInfo_.effectNodeShouldPaint == effectNodeShouldPaint) {
        return;
    }
    baseInfo_.effectNodeShouldPaint = effectNodeShouldPaint;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

void RSRenderParams::SetHasGlobalCorner(bool hasGlobalCorner)
{
    if (treeInfo_.hasGlobalCorner == hasGlobalCorner) {
        return;
    }
    treeInfo_.hasGlobalCorner = hasGlobalCorner;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
}

void RSRenderParams::SetHasBlurFilter(bool hasBlurFilter)
{
    if (treeInfo_.hasBlurFilter == hasBlurFilter) {
        return;
    }
    treeInfo_.hasBlurFilter = hasBlurFilter;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
}

void RSRenderParams::SetGlobalAlpha(float alpha)
{
    if (ROSEN_EQ(baseInfo_.globalAlpha, alpha)) {
        return;
    }
    baseInfo_.globalAlpha = alpha;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

bool RSRenderParams::NeedSync() const
{
    return needSync_;
}

void RSRenderParams::OnCanvasDrawingSurfaceChange(const std::unique_ptr<RSRenderParams>& target)
{
    if (!extendedInfo_.canvasDrawingNodeSurfaceChanged) {
        return;
    }
    target->extendedInfo_.canvasDrawingNodeSurfaceChanged = true;
    target->extendedInfo_.surfaceParams.width = extendedInfo_.surfaceParams.width;
    target->extendedInfo_.surfaceParams.height = extendedInfo_.surfaceParams.height;
    target->extendedInfo_.surfaceParams.colorSpace = extendedInfo_.surfaceParams.colorSpace;
    if (GetParamsType() == RSRenderParamsType::RS_PARAM_OWNED_BY_DRAWABLE) {
        return;
    }
    extendedInfo_.canvasDrawingNodeSurfaceChanged = false;
}

bool RSRenderParams::GetCanvasDrawingSurfaceChanged() const
{
    return extendedInfo_.canvasDrawingNodeSurfaceChanged;
}

void RSRenderParams::SetCanvasDrawingSurfaceChanged(bool changeFlag)
{
    if (changeFlag) {
        needSync_ = true;
    }
    extendedInfo_.canvasDrawingNodeSurfaceChanged = changeFlag;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

bool RSRenderParams::IsRepaintBoundary() const
{
    return extendedInfo_.isRepaintBoundary;
}

void RSRenderParams::MarkRepaintBoundary(bool isRepaintBoundary)
{
    extendedInfo_.isRepaintBoundary = isRepaintBoundary;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

const std::shared_ptr<RSFilter>& RSRenderParams::GetForegroundFilterCache() const
{
    return extendedInfo_.foregroundFilterCache;
}

void RSRenderParams::SetForegroundFilterCache(const std::shared_ptr<RSFilter>& foregroundFilterCache)
{
    if (extendedInfo_.foregroundFilterCache == foregroundFilterCache) {
        return;
    }
    extendedInfo_.foregroundFilterCache = foregroundFilterCache;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

SurfaceParam RSRenderParams::GetCanvasDrawingSurfaceParams()
{
    return extendedInfo_.surfaceParams;
}

void RSRenderParams::SetCanvasDrawingSurfaceParams(int width, int height, GraphicColorGamut colorSpace)
{
    extendedInfo_.surfaceParams.width = width;
    extendedInfo_.surfaceParams.height = height;
    extendedInfo_.surfaceParams.colorSpace = colorSpace;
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
    if (dirtyType_.test(RSRenderParamsDirtyType::TREE_INFO_DIRTY)) {
        target->treeInfo_ = treeInfo_;
        dirtyType_.reset(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY)) {
        target->geometryInfo_ = geometryInfo_;
        dirtyType_.reset(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY);
    }
    if (dirtyType_.test(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY)) {
        target->extendedInfo_.hdrBrightness = extendedInfo_.hdrBrightness;
        target->extendedInfo_.isDrawingCacheChanged = target->extendedInfo_.isDrawingCacheChanged || extendedInfo_.isDrawingCacheChanged;
        target->extendedInfo_.drawingCacheIncludeProperty = extendedInfo_.drawingCacheIncludeProperty;
        OnCanvasDrawingSurfaceChange(target);
        target->extendedInfo_.foregroundFilterCache = extendedInfo_.foregroundFilterCache;
        target->extendedInfo_.isOpincSuggestFlag = extendedInfo_.isOpincSuggestFlag;
        target->extendedInfo_.isOpincSupportFlag = extendedInfo_.isOpincSupportFlag;
        target->extendedInfo_.isOpincRootFlag = extendedInfo_.isOpincRootFlag;
        target->extendedInfo_.isOpincStateChanged = target->extendedInfo_.isOpincStateChanged || extendedInfo_.isOpincStateChanged;
        target->extendedInfo_.startingWindowFlag = extendedInfo_.startingWindowFlag;
        target->extendedInfo_.windowKeyframeEnabled = extendedInfo_.windowKeyframeEnabled;
        target->extendedInfo_.isRepaintBoundary = extendedInfo_.isRepaintBoundary;
        target->extendedInfo_.needSwapBuffer = extendedInfo_.needSwapBuffer;
        dirtyType_.reset(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
    }
    needSync_ = false;
}

std::string RSRenderParams::ToString() const
{
    std::string ret = "RSRenderParams:";
    ret += RENDER_BASIC_PARAM_TO_STRING(baseInfo_.id);
    if (baseInfo_.alpha != 1.0f) {
        ret += RENDER_BASIC_PARAM_TO_STRING(baseInfo_.alpha);
    }
    if (treeInfo_.hasSandBox) {
        ret += RENDER_BASIC_PARAM_TO_STRING(treeInfo_.hasSandBox);
    }
    ret += RENDER_RECT_PARAM_TO_STRING(geometryInfo_.localDrawRect);
    ret += RENDER_BASIC_PARAM_TO_STRING(baseInfo_.shouldPaint);
    ret += RENDER_BASIC_PARAM_TO_STRING(int(geometryInfo_.frameGravity));
    if (extendedInfo_.foregroundFilterCache != nullptr) {
        ret += extendedInfo_.foregroundFilterCache->GetDescription();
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
    if (treeInfo_.firstLevelNodeId == firstLevelNodeId) {
        return false;
    }
    treeInfo_.firstLevelNodeId = firstLevelNodeId;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
    return true;
}

NodeId RSRenderParams::GetFirstLevelNodeId() const
{
    return treeInfo_.firstLevelNodeId;
}

bool RSRenderParams::SetUiFirstRootNode(NodeId uifirstRootNodeId)
{
    if (treeInfo_.uifirstRootNodeId == uifirstRootNodeId) {
        return false;
    }
    treeInfo_.uifirstRootNodeId = uifirstRootNodeId;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
    return true;
}

NodeId RSRenderParams::GetUifirstRootNodeId() const
{
    return treeInfo_.uifirstRootNodeId;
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
    return treeInfo_.cloneSourceDrawable;
}

void RSRenderParams::SetCloneSourceDrawable(DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr drawable)
{
    treeInfo_.cloneSourceDrawable = drawable;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
}

// [Attention] Only used in PC window resize scene now
void RSRenderParams::EnableWindowKeyFrame(bool enable)
{
    if (extendedInfo_.windowKeyframeEnabled == enable) {
        return;
    }

    extendedInfo_.windowKeyframeEnabled = enable;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

// [Attention] Only used in PC window resize scene now
bool RSRenderParams::IsWindowKeyFrameEnabled() const
{
    return extendedInfo_.windowKeyframeEnabled;
}

// [Attention] Only used in PC window resize scene now
void RSRenderParams::SetLinkedRootNodeDrawable(DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr drawable)
{
    treeInfo_.linkedRootNodeDrawable = drawable;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
}

// [Attention] Only used in PC window resize scene now
DrawableV2::RSRenderNodeDrawableAdapter::WeakPtr RSRenderParams::GetLinkedRootNodeDrawable()
{
    return treeInfo_.linkedRootNodeDrawable;
}

// [Attention] Only used in PC window resize scene now
void RSRenderParams::SetNeedSwapBuffer(bool needSwapBuffer)
{
    if (extendedInfo_.needSwapBuffer == needSwapBuffer) {
        return;
    }
    extendedInfo_.needSwapBuffer = needSwapBuffer;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

// [Attention] Only used in PC window resize scene now
bool RSRenderParams::GetNeedSwapBuffer() const
{
    return extendedInfo_.needSwapBuffer;
}

// [Attention] Only used in PC window resize scene now
void RSRenderParams::SetCacheNodeFrameRect(const Drawing::RectF& cacheNodeFrameRect)
{
    if (geometryInfo_.cacheNodeFrameRect == cacheNodeFrameRect) {
        return;
    }
    geometryInfo_.cacheNodeFrameRect = cacheNodeFrameRect;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY);
}

// [Attention] Only used in PC window resize scene now
const Drawing::RectF& RSRenderParams::GetCacheNodeFrameRect() const
{
    return geometryInfo_.cacheNodeFrameRect;
}

// used for DFX
void RSRenderParams::SetIsOnTheTree(bool isOnTheTree)
{
    if (baseInfo_.isOnTheTree == isOnTheTree) {
        return;
    }
    baseInfo_.isOnTheTree = isOnTheTree;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::BASE_INFO_DIRTY);
}

bool RSRenderParams::GetIsOnTheTree() const
{
    return baseInfo_.isOnTheTree;
}

void RSRenderParams::SetAbsRotation(float degree)
{
    if (geometryInfo_.absRotation == degree) {
        return;
    }
    geometryInfo_.absRotation = degree;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY);
}

void RSRenderParams::SetFirstLevelCrossNode(bool firstLevelCrossNode)
{
    if (treeInfo_.isFirstLevelCrossNode == firstLevelCrossNode) {
        return;
    }
    treeInfo_.isFirstLevelCrossNode = firstLevelCrossNode;
    needSync_ = true;
    dirtyType_.reset(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
}

void RSRenderParams::SetCrossNodeOffScreenStatus(CrossNodeOffScreenRenderDebugType isCrossNodeOffScreenOn)
{
    if (extendedInfo_.isCrossNodeOffscreenOn == isCrossNodeOffScreenOn) {
        return;
    }
    extendedInfo_.isCrossNodeOffscreenOn = isCrossNodeOffScreenOn;
    needSync_ = true;
    dirtyType_.reset(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

void RSRenderParams::SetAbsDrawRect(RectI& absRect)
{
    if (geometryInfo_.absDrawRect == absRect) {
        return;
    }
    geometryInfo_.absDrawRect = absRect;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::GEOMETRY_INFO_DIRTY);
}

void RSRenderParams::SetStartingWindowFlag(bool b)
{
    if (extendedInfo_.startingWindowFlag == b) {
        return;
    }
    extendedInfo_.startingWindowFlag = b;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::EXTENDED_INFO_DIRTY);
}

void RSRenderParams::SetNodeGroupHasChildInBlackList(bool isInBlackList)
{
    if (treeInfo_.isNodeGroupHasChildInBlackList == isInBlackList) {
        return;
    }
    treeInfo_.isNodeGroupHasChildInBlackList = isInBlackList;
    needSync_ = true;
    dirtyType_.set(RSRenderParamsDirtyType::TREE_INFO_DIRTY);
}
} // namespace OHOS::Rosen
