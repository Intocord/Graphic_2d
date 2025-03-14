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

#include "modifier_ng/rs_render_modifier_ng_content.h"
#include "pipeline/rs_canvas_drawing_render_node.h"

namespace OHOS::Rosen::ModifierNG {
// void RSChildrenDrawable::onApply(RSModifierContext& context)
// {
//     auto node = target_.lock();

//     childrenHasSharedTransition_ = false;
//     auto children = node->GetSortedChildren();
//     // Regenerate children drawables
//     needSync_ = true;
//     stagingChildrenDrawableVec_.clear();

//     if (LIKELY(!node->GetRenderProperties().GetUseShadowBatching())) {
//         // Non-ShadowBatching mode (default), draw all children in order
//         for (const auto& child : *children) {
//             if (UNLIKELY(child->GetSharedTransitionParam()) && OnSharedTransition(child)) {
//                 continue;
//             }
//             auto childDrawable = RSRenderNodeDrawableAdapter::OnGenerate(child);
//             if (!childDrawable) {
//                 continue;
//             }
//             if (childDrawable->GetSkipType() == SkipType::SKIP_SHADOW) {
//                 childDrawable->SetSkip(SkipType::NONE);
//             }
//             stagingChildrenDrawableVec_.push_back(std::move(childDrawable));
//         }
//     } else {
//         // ShadowBatching mode, draw all shadows, then draw all children
//         decltype(stagingChildrenDrawableVec_) pendingChildren;
//         for (const auto& child : *children) {
//             if (UNLIKELY(child->GetSharedTransitionParam()) && OnSharedTransition(child)) {
//                 continue;
//             }
//             auto childDrawable = RSRenderNodeDrawableAdapter::OnGenerate(child);
//             if (!childDrawable) {
//                 continue;
//             }
//             auto shadowDrawable = RSRenderNodeDrawableAdapter::OnGenerateShadowDrawable(child, childDrawable);
//             if (!shadowDrawable) {
//                 continue;
//             }
//             stagingChildrenDrawableVec_.push_back(std::move(shadowDrawable));
//             pendingChildren.push_back(std::move(childDrawable));
//         }
//         // merge two vectors, shadow drawables first, render node drawables second
//         stagingChildrenDrawableVec_.insert(
//             stagingChildrenDrawableVec_.end(), pendingChildren.begin(), pendingChildren.end());
//     }
//     const_cast<RSRenderNode&>(node).SetChildrenHasSharedTransition(childrenHasSharedTransition_);
//     return !stagingChildrenDrawableVec_.empty();
// }

// bool RSChildrenDrawable::OnSharedTransition(const RSRenderNode::SharedPtr& node)
// {
//     auto nodeId = node->GetId();
//     const auto& sharedTransitionParam = node->GetSharedTransitionParam();

//     auto pairedNode = sharedTransitionParam->GetPairedNode(nodeId);
//     if (!pairedNode || !pairedNode->IsOnTheTree()) {
//         sharedTransitionParam->paired_ = false;
//         return false;
//     }

//     childrenHasSharedTransition_ = true;
//     // Skip if the shared transition is not paired (Note: this may cause the lower node to be drawn twice)
//     if (!sharedTransitionParam->paired_) {
//         return false;
//     }

//     // Relation will be set in QuickPrepare
//     if (!sharedTransitionParam->HasRelation()) {
//         sharedTransitionParam->SetNeedGenerateDrawable(true);
//         return true;
//     }

//     // Test if this node is lower in the hierarchy
//     bool isLower = sharedTransitionParam->IsLower(nodeId);
//     if (isLower) {
//         // for lower hierarchy node, we skip it here
//         return true;
//     } else {
//         // for higher hierarchy node, we add paired node (lower in hierarchy) first, then add it
//         if (auto childDrawable = RSRenderNodeDrawableAdapter::OnGenerate(pairedNode)) {
//             stagingChildrenDrawableVec_.push_back(std::move(childDrawable));
//         }
//         sharedTransitionParam->SetNeedGenerateDrawable(false);
//         return false;
//     }
// }

void RSChildrenDrawable::onSync()
{
    if (!needSync_) {
        return;
    }
    std::swap(stagingChildrenDrawableVec_, childrenDrawableVec_);
    stagingChildrenDrawableVec_.clear();
    needSync_ = false;
}

void RSChildrenDrawable::onDraw(RSPaintFilterCanvas& canvas, Drawing::Rect& rect)
{

    for (size_t i = 0; i < childrenDrawableVec_.size(); i++) {
#ifdef RS_ENABLE_PREFETCH
        size_t prefetchIndex = i + 2;
        if (prefetchIndex < childrenDrawableVec_.size()) {
            __builtin_prefetch(&(childrenDrawableVec_[prefetchIndex]), 0, 1);
        }
#endif
        const auto& drawable = childrenDrawableVec_[i];
        drawable->Draw(canvas);
    }
}

void RSChildrenDrawable::onPurge()
{
    stagingChildrenDrawableVec_.clear();
    needSync_ = true;
    onSync();
}

const RSContentStyleRenderModifier::LegacyPropertyApplierMap
    RSContentStyleRenderModifier::LegacyPropertyApplierMap_ = {

    };

void RSContentStyleRenderModifier::onApply(RSModifierContext& context)
{
    auto node = target_.lock();
    if (node->GetType() == RSRenderNodeType::CANVAS_DRAWING_NODE) {
        needClearOp_ = true;
    }
    stagingIsCanvasNode_ = node->IsInstanceOf<RSCanvasRenderNode>() &&
        !node->IsInstanceOf<RSCanvasDrawingRenderNode>();
    stagingGravity_ = context.frameGravity_;
    stagingDrawCmd_ = Getter<Drawing::DrawCmdListPtr>(RSPropertyType::CONTENT_STYLE, nullptr);
    needSync_ = true;
}

const RSForegroundStyleRenderModifier::LegacyPropertyApplierMap
    RSForegroundStyleRenderModifier::LegacyPropertyApplierMap_ = {

    };

void RSForegroundStyleRenderModifier::onApply(RSModifierContext& context)
{
    auto node = target_.lock();
    if (node->GetType() == RSRenderNodeType::CANVAS_DRAWING_NODE) {
        needClearOp_ = true;
    }
    stagingIsCanvasNode_ = node->IsInstanceOf<RSCanvasRenderNode>() &&
        !node->IsInstanceOf<RSCanvasDrawingRenderNode>();
    stagingGravity_ = context.frameGravity_;
    stagingDrawCmd_ = Getter<Drawing::DrawCmdListPtr>(RSPropertyType::FOREGROUND_STYLE, nullptr);
    needSync_ = true;
}

} // namespace OHOS::Rosen::ModifierNG
