/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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

#include "pipeline/rs_colorpallete_process.h"
#include "pipeline/rs_context.h"
#include "pipeline/main_thread/rs_main_thread.h"
#include "sandbox_utils.h"
#include <atomic>
#include "animation/rs_render_curve_animation.h"
#include "animation/rs_cubic_bezier_interpolator.h"
#include "animation/rs_animation_timing_protocol.h"
#include "command/rs_animation_command.h"
#include "modifier/rs_render_property.h"
#include "command/rs_node_command.h"
#include "rs_trace.h"

namespace OHOS {
namespace Rosen {
constexpr int ANIMATION_DURATION = 400;
constexpr int ANIMATION_STARTDELAY = 0;
constexpr int ANIMATION_REPEATCOUNT = 1;
constexpr float ANIMATION_SPEED = 1.0f;
constexpr float BEZIER_CTRLX1 = 0.2f;
constexpr float BEZIER_CTRLY1 = 0.0f;
constexpr float BEZIER_CTRLX2 = 0.2f;
constexpr float BEZIER_CTRLY2 = 1.0f;

void RSColorpalleteProcess::SwitchColorByColorpallete(uint32_t type)
{
    RSMainThread::Instance()->PostTask([type]() {
        RS_TRACE_NAME_FMT("SwitchColorByColorpallete [type: %u]", type);
        const std::unordered_map<NodeId, std::set<RSModifierType>>& colorpalleteMap =
            RSMainThread::Instance()->GetContext().GetColorpalleteNodeMap();
        for (auto it = colorpalleteMap.begin(); it != colorpalleteMap.end(); ++it) {
            auto node = RSMainThread::Instance()->GetContext().GetNodeMap().GetRenderNode<RSRenderNode>(it->first);
            if (node == nullptr) {
                continue;
            }

            if (node->IsOnTheTree()) {
                SwitchSingleNodeColorpalleteByAnimation(type, it->first, it->second);
            } else {
                SwitchSingleNodeColorpalleteNoAnimation(type, it->first, it->second);
            }
        }

        RSMainThread::Instance()->RequestNextVSync();
    });
}

void RSColorpalleteProcess::SwitchSingleNodeColorpalleteNoAnimation(uint32_t type, NodeId id,
    const std::set<RSModifierType>& typeSet)
{
    RS_TRACE_NAME_FMT("SwitchSingleNodeColorpalleteNoAnimation [type: %u, nodeid: %llu]", type, id);
    auto node = RSMainThread::Instance()->GetContext().GetNodeMap().GetRenderNode<RSRenderNode>(id);
    if (node == nullptr) {
        return;
    }

    const std::map<PropertyId, std::shared_ptr<RSRenderModifier>>& modifes = node->GetModifiers();

    for (auto it = typeSet.begin(); it != typeSet.end(); ++it) {
        for (auto& [propertyId, modifier] : modifes) {
            if (modifier && modifier->GetType() == *it) {
                UpdateModifier(type, id, propertyId, modifier->GetType());
            }
        }
    }
}

void RSColorpalleteProcess::UpdateBackgroundColorModifier(uint32_t type, NodeId nodeId,
    PropertyId propertyId, RSProperties& properties)
{
    auto& colorpallete = properties.GetBackgroundColorpallete();
    auto it = colorpallete.find(type);
    if (it == colorpallete.end()) {
        return;
    }

    RSNodeCommandHelper::UpdateModifier<Color>(RSMainThread::Instance()->GetContext(),
        nodeId, it->second, propertyId, PropertyUpdateType::UPDATE_TYPE_OVERWRITE);
}

void RSColorpalleteProcess::UpdateForegroundColorModifier(uint32_t type, NodeId nodeId,
    PropertyId propertyId, RSProperties& properties)
{
    auto& colorpallete = properties.GetForegroundColorpallete();
    auto it = colorpallete.find(type);
    if (it == colorpallete.end()) {
        return;
    }

    RSNodeCommandHelper::UpdateModifier<Color>(RSMainThread::Instance()->GetContext(),
        nodeId, it->second, propertyId, PropertyUpdateType::UPDATE_TYPE_OVERWRITE);
}

void RSColorpalleteProcess::UpdateBorderColorModifier(uint32_t type, NodeId nodeId,
    PropertyId propertyId, RSProperties& properties)
{
    auto& colorpallete = properties.GetBorderColorpallete();
    auto it = colorpallete.find(type);
    if (it == colorpallete.end()) {
        return;
    }

    RSNodeCommandHelper::UpdateModifier<Vector4<Color>>(RSMainThread::Instance()->GetContext(),
        nodeId, it->second, propertyId, PropertyUpdateType::UPDATE_TYPE_OVERWRITE);
}

void RSColorpalleteProcess::UpdateOutlineColorModifier(uint32_t type, NodeId nodeId,
    PropertyId propertyId, RSProperties& properties)
{
    auto& colorpallete = properties.GetOutlineColorpallete();
    auto it = colorpallete.find(type);
    if (it == colorpallete.end()) {
        return;
    }

    RSNodeCommandHelper::UpdateModifier<Vector4<Color>>(RSMainThread::Instance()->GetContext(),
        nodeId, it->second, propertyId, PropertyUpdateType::UPDATE_TYPE_OVERWRITE);
}

void RSColorpalleteProcess::UpdateShadowColorModifier(uint32_t type, NodeId nodeId,
    PropertyId propertyId, RSProperties& properties)
{
    auto& colorpallete = properties.GetShadowColorpallete();
    auto it = colorpallete.find(type);
    if (it == colorpallete.end()) {
        return;
    }

    RSNodeCommandHelper::UpdateModifier<Color>(RSMainThread::Instance()->GetContext(),
        nodeId, it->second, propertyId, PropertyUpdateType::UPDATE_TYPE_OVERWRITE);
}

void RSColorpalleteProcess::UpdateLightColorModifier(uint32_t type, NodeId nodeId,
    PropertyId propertyId, RSProperties& properties)
{
    auto& colorpallete = properties.GetLightColorpallete();
    auto it = colorpallete.find(type);
    if (it == colorpallete.end()) {
        return;
    }

    RSNodeCommandHelper::UpdateModifier<Color>(RSMainThread::Instance()->GetContext(),
        nodeId, it->second, propertyId, PropertyUpdateType::UPDATE_TYPE_OVERWRITE);
}

void RSColorpalleteProcess::UpdateModifier(uint32_t type, NodeId nodeId,
    PropertyId propertyId, RSModifierType modifierType)
{
    RSContext& context = RSMainThread::Instance()->GetContext();
    auto node = context.GetNodeMap().GetRenderNode<RSRenderNode>(nodeId);
    if (node == nullptr) {
        return;
    }
    auto& properties = node->GetMutableRenderProperties();

    switch (modifierType) {
        case RSModifierType::BACKGROUND_COLOR:
            UpdateBackgroundColorModifier(type, nodeId, propertyId, properties);
            break;
        case RSModifierType::FOREGROUND_COLOR:
            UpdateForegroundColorModifier(type, nodeId, propertyId, properties);
            break;
        case RSModifierType::BORDER_COLOR:
            UpdateBorderColorModifier(type, nodeId, propertyId, properties);
            break;
        case RSModifierType::OUTLINE_COLOR:
            UpdateOutlineColorModifier(type, nodeId, propertyId, properties);
            break;
        case RSModifierType::SHADOW_COLOR:
            UpdateShadowColorModifier(type, nodeId, propertyId, properties);
            break;
        case RSModifierType::LIGHT_COLOR:
            UpdateLightColorModifier(type, nodeId, propertyId, properties);
            break;
        default:
            break;
    }
}

void RSColorpalleteProcess::SwitchSingleNodeColorpalleteByAnimation(uint32_t type, NodeId id,
    const std::set<RSModifierType>& typeSet)
{
    RS_TRACE_NAME_FMT("SwitchSingleNodeColorpalleteByAnimation [type: %u, nodeid: %llu]", type, id);
    auto node = RSMainThread::Instance()->GetContext().GetNodeMap().GetRenderNode<RSRenderNode>(id);
    if (node == nullptr) {
        return;
    }

    const std::map<PropertyId, std::shared_ptr<RSRenderModifier>>& modifes = node->GetModifiers();

    for (auto it = typeSet.begin(); it != typeSet.end(); ++it) {
        for (auto& [propertyId, modifier] : modifes) {
            if (modifier && modifier->GetType() == *it) {
                CreateSwitchColorpalleteAnimation(type, id, propertyId, modifier);
            }
        }
    }
}

void RSColorpalleteProcess::CreateSwitchColorpalleteAnimation(uint32_t type, NodeId nodeId,
    PropertyId propertyId, std::shared_ptr<RSRenderModifier> modifier)
{
    if (modifier == nullptr) {
        return;
    }
    std::shared_ptr<RSRenderPropertyBase> originValue = modifier->GetProperty();
    std::shared_ptr<RSRenderPropertyBase> startValue = originValue->Clone();
    std::shared_ptr<RSRenderPropertyBase> endValue = CreateEndRenderProperty(type,
        nodeId, originValue, modifier->GetType());

    if (originValue == nullptr || startValue == nullptr || endValue == nullptr) {
        return;
    }

    AnimationId animationId = GenerateId();
    auto animation = std::make_shared<RSRenderCurveAnimation>(animationId, propertyId,
        originValue, startValue, endValue);

    auto interpolator = std::make_shared<RSCubicBezierInterpolator>(BEZIER_CTRLX1,
        BEZIER_CTRLY1, BEZIER_CTRLX2, BEZIER_CTRLY2);

    animation->SetInterpolator(interpolator);
    animation->SetAdditive(true);
    animation->SetDuration(ANIMATION_DURATION);
    animation->SetStartDelay(ANIMATION_STARTDELAY);
    animation->SetRepeatCount(ANIMATION_REPEATCOUNT);
    animation->SetAutoReverse(false);
    animation->SetSpeed(ANIMATION_SPEED);
    animation->SetDirection(true);
    animation->SetFillMode(FillMode::FORWARDS);

    std::string startStr;
    startValue->Dump(startStr);
    std::string endStr;
    endValue->Dump(endStr);

    RS_TRACE_NAME_FMT("CreateSwitchColorpalleteAnimation node[%llu] pro[%llu] animate[%llu], "
        "propertyType %d, startValue[%s], endValue[%s], delay %d, dur %d, repeat %d",
        nodeId, propertyId, animationId, originValue->GetPropertyType(), startStr.c_str(),
        endStr.c_str(), ANIMATION_STARTDELAY, ANIMATION_DURATION, ANIMATION_REPEATCOUNT);
    RSMainThread::Instance()->AddColorpalleteAnimations(nodeId, animation);
}

std::shared_ptr<RSRenderPropertyBase> RSColorpalleteProcess::CreateBackgroundColorEndRenderProperty(uint32_t type,
    std::shared_ptr<RSRenderPropertyBase> originValue, RSProperties& properties)
{
    auto& colorpallete = properties.GetBackgroundColorpallete();
    auto it = colorpallete.find(type);
    if (it == colorpallete.end()) {
        return nullptr;
    }
    return std::make_shared<RSRenderAnimatableProperty<Color>>(
        it->second, originValue->GetId(), originValue->GetPropertyType(), originValue->GetPropertyUnit());
}

std::shared_ptr<RSRenderPropertyBase> RSColorpalleteProcess::CreateForegroundColorEndRenderProperty(uint32_t type,
    std::shared_ptr<RSRenderPropertyBase> originValue, RSProperties& properties)
{
    auto& colorpallete = properties.GetForegroundColorpallete();
    auto it = colorpallete.find(type);
    if (it == colorpallete.end()) {
        return nullptr;
    }
    return std::make_shared<RSRenderAnimatableProperty<Color>>(
        it->second, originValue->GetId(), originValue->GetPropertyType(), originValue->GetPropertyUnit());
}

std::shared_ptr<RSRenderPropertyBase> RSColorpalleteProcess::CreateBorderColorEndRenderProperty(uint32_t type,
    std::shared_ptr<RSRenderPropertyBase> originValue, RSProperties& properties)
{
    auto& colorpallete = properties.GetBorderColorpallete();
    auto it = colorpallete.find(type);
    if (it == colorpallete.end()) {
        return nullptr;
    }
    return std::make_shared<RSRenderAnimatableProperty<Vector4<Color>>>(
        it->second, originValue->GetId(), originValue->GetPropertyType(), originValue->GetPropertyUnit());
}

std::shared_ptr<RSRenderPropertyBase> RSColorpalleteProcess::CreateOutlineColorEndRenderProperty(uint32_t type,
    std::shared_ptr<RSRenderPropertyBase> originValue, RSProperties& properties)
{
    auto& colorpallete = properties.GetOutlineColorpallete();
    auto it = colorpallete.find(type);
    if (it == colorpallete.end()) {
        return nullptr;
    }
    return std::make_shared<RSRenderAnimatableProperty<Vector4<Color>>>(
        it->second, originValue->GetId(), originValue->GetPropertyType(), originValue->GetPropertyUnit());
}

std::shared_ptr<RSRenderPropertyBase> RSColorpalleteProcess::CreateShadowColorEndRenderProperty(uint32_t type,
    std::shared_ptr<RSRenderPropertyBase> originValue, RSProperties& properties)
{
    auto& colorpallete = properties.GetShadowColorpallete();
    auto it = colorpallete.find(type);
    if (it == colorpallete.end()) {
        return nullptr;
    }
    return std::make_shared<RSRenderAnimatableProperty<Color>>(
        it->second, originValue->GetId(), originValue->GetPropertyType(), originValue->GetPropertyUnit());
}

std::shared_ptr<RSRenderPropertyBase> RSColorpalleteProcess::CreateLightColorEndRenderProperty(uint32_t type,
    std::shared_ptr<RSRenderPropertyBase> originValue, RSProperties& properties)
{
    auto& colorpallete = properties.GetLightColorpallete();
    auto it = colorpallete.find(type);
    if (it == colorpallete.end()) {
        return nullptr;
    }
    return std::make_shared<RSRenderAnimatableProperty<Color>>(
        it->second, originValue->GetId(), originValue->GetPropertyType(), originValue->GetPropertyUnit());
}

std::shared_ptr<RSRenderPropertyBase> RSColorpalleteProcess::CreateEndRenderProperty(uint32_t type, NodeId nodeId,
    std::shared_ptr<RSRenderPropertyBase> originValue, RSModifierType modifierType)
{
    auto node = RSMainThread::Instance()->GetContext().GetNodeMap().GetRenderNode<RSRenderNode>(nodeId);
    if (node == nullptr) {
        return nullptr;
    }
    auto& properties = node->GetMutableRenderProperties();

    switch (modifierType) {
        case RSModifierType::BACKGROUND_COLOR:
            return CreateBackgroundColorEndRenderProperty(type, originValue, properties);
        case RSModifierType::FOREGROUND_COLOR:
            return CreateForegroundColorEndRenderProperty(type, originValue, properties);
        case RSModifierType::BORDER_COLOR:
            return CreateBorderColorEndRenderProperty(type, originValue, properties);
        case RSModifierType::OUTLINE_COLOR:
            return CreateOutlineColorEndRenderProperty(type, originValue, properties);
        case RSModifierType::SHADOW_COLOR:
            return CreateShadowColorEndRenderProperty(type, originValue, properties);
        case RSModifierType::LIGHT_COLOR:
            return CreateLightColorEndRenderProperty(type, originValue, properties);
        default:
            break;
    }

    return nullptr;
}

AnimationId RSColorpalleteProcess::GenerateId()
{
    static pid_t pid_ = GetRealPid();
    static std::atomic<uint32_t> currentId_ = 0;

    auto currentId = currentId_.fetch_add(1, std::memory_order_relaxed);
    if (currentId == UINT32_MAX) {
        RS_LOGE("Animation Id overflow");
    }

    // concat two 32-bit numbers to one 64-bit number
    return ((AnimationId)pid_ << 32) | (currentId);
}

} // namespace Rosen
} // namespace OHOS