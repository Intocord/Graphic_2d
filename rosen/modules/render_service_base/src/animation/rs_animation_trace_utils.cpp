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

#include "animation/rs_animation_trace_utils.h"

#include <iomanip>
#include <sstream>

#include "common/rs_obj_abs_geometry.h"
#include "pipeline/rs_render_node.h"
#include "platform/common/rs_log.h"
#include "platform/common/rs_system_properties.h"
#include "rs_trace.h"

namespace OHOS {
namespace Rosen {
namespace {
constexpr const char* ANIMATION_TRACE_ENABLE_NAME = "persist.rosen.animationtrace.enabled";
}
bool RSAnimationTraceUtils::isDebugOpen_ = false;

RSAnimationTraceUtils::RSAnimationTraceUtils()
{
    isDebugOpen_ = RSSystemProperties::GetAnimationTraceEnabled();
    RSSystemProperties::WatchSystemProperty(
        ANIMATION_TRACE_ENABLE_NAME, OnAnimationTraceEnabledChangedCallback, nullptr);
}

void RSAnimationTraceUtils::OnAnimationTraceEnabledChangedCallback(const char* key, const char* value, void* context)
{
    if (strcmp(key, ANIMATION_TRACE_ENABLE_NAME) != 0) {
        return;
    }
    isDebugOpen_ = (strcmp(value, "true") == 0);
}

std::string RSAnimationTraceUtils::GetColorString(const Color& value) const
{
    static constexpr int numberRightAdjustment = 2;
    int16_t red = value.GetRed();
    int16_t green = value.GetGreen();
    int16_t blue = value.GetBlue();
    int16_t alpha = value.GetAlpha();
    std::stringstream stringStream;
    // Use std::setw(2) and std::setfill('0') to ensure that each color component is always represented as a two-digit
    // hexadecimal number.
    stringStream << "Color:RGBA:0x" << std::hex << std::uppercase << std::setw(numberRightAdjustment)
                 << std::setfill('0') << static_cast<uint16_t>(red) << std::setw(numberRightAdjustment)
                 << std::setfill('0') << static_cast<uint16_t>(green) << std::setw(numberRightAdjustment)
                 << std::setfill('0') << static_cast<uint16_t>(blue) << std::setw(numberRightAdjustment)
                 << std::setfill('0') << static_cast<uint16_t>(alpha);
    return stringStream.str();
}

std::string RSAnimationTraceUtils::ParseRenderPropertyVauleInner(
    const std::shared_ptr<RSRenderPropertyBase>& value, const RSRenderPropertyType type) const
{
    std::string str;
    auto propertyType = value->GetPropertyType() == RSRenderPropertyType::INVALID ? type : value->GetPropertyType();
    switch (propertyType) {
        case RSRenderPropertyType::PROPERTY_FLOAT: {
            auto property = std::static_pointer_cast<RSRenderAnimatableProperty<float>>(value);
            if (property) {
                str = "float:" + std::to_string(property->Get());
            }
            break;
        }
        case RSRenderPropertyType::PROPERTY_COLOR: {
            auto property = std::static_pointer_cast<RSRenderAnimatableProperty<Color>>(value);
            if (property) {
                str = GetColorString(property->Get());
            }
            break;
        }
        case RSRenderPropertyType::PROPERTY_MATRIX3F: {
            str = "Matrix3f";
            break;
        }
        case RSRenderPropertyType::PROPERTY_QUATERNION: {
            auto property = std::static_pointer_cast<RSRenderAnimatableProperty<Quaternion>>(value);
            if (property) {
                str = "Quaternion:x:" + std::to_string(property->Get().x_) + "," +
                      "y:" + std::to_string(property->Get().y_) + "," +
                      "z:" + std::to_string(property->Get().z_) + "," +
                      "w:" + std::to_string(property->Get().w_);
            }
            break;
        }
        case RSRenderPropertyType::PROPERTY_FILTER: {
            auto property = std::static_pointer_cast<RSRenderAnimatableProperty<std::shared_ptr<RSFilter>>>(value);
            if (property && property->Get()) {
                str = property->Get()->GetDescription();
            } else {
                str = "FILTER";
            }
            break;
        }
        case RSRenderPropertyType::PROPERTY_VECTOR2F: {
            auto property = std::static_pointer_cast<RSRenderAnimatableProperty<Vector2f>>(value);
            if (property) {
                str = "Vector2f:x:" + std::to_string(property->Get().x_) + "," +
                      "y:" + std::to_string(property->Get().y_);
            }
            break;
        }
        case RSRenderPropertyType::PROPERTY_VECTOR4F: {
            auto property = std::static_pointer_cast<RSRenderAnimatableProperty<Vector4f>>(value);
            if (property) {
                str = "Vector4f:x:" + std::to_string(property->Get().x_) + "," +
                      "y:" + std::to_string(property->Get().y_) + "," +
                      "z:" + std::to_string(property->Get().z_) + "," +
                      "w:" + std::to_string(property->Get().w_);
            }
            break;
        }
        case RSRenderPropertyType::PROPERTY_VECTOR4_COLOR: {
            auto property = std::static_pointer_cast<RSRenderAnimatableProperty<Vector4<Color>>>(value);
            if (property) {
                str = "Vector4<Color>:x:" + GetColorString(property->Get().x_) + "," +
                      "y:" + GetColorString(property->Get().y_) + "," + "z:" + GetColorString(property->Get().z_) +
                      "," + "w:" + GetColorString(property->Get().w_);
            }
            break;
        }
        case RSRenderPropertyType::PROPERTY_RRECT: {
            auto property = std::static_pointer_cast<RSRenderAnimatableProperty<RRect>>(value);
            if (property) {
                str = "RRECT " + property->Get().ToString();
            }
            break;
        }
        default: {
            str = "None";
            break;
        }
    }
    return str;
}

std::string RSAnimationTraceUtils::ParseRenderPropertyVaule(
    const std::shared_ptr<RSRenderPropertyBase>& value, const RSRenderPropertyType type) const
{
    if (value == nullptr) {
        return std::string();
    }
    // Cyclomatic complexity exceeds 20
    return ParseRenderPropertyVauleInner(value, type);
}

void RSAnimationTraceUtils::AddAnimationNameTrace(const std::string str) const
{
    if (isDebugOpen_) {
        RS_TRACE_NAME(str.c_str());
    }
}

void RSAnimationTraceUtils::AddAnimationCancelTrace(const uint64_t propertyId) const
{
    if (isDebugOpen_) {
        RS_TRACE_NAME_FMT("CancelAnimationByProperty pro[%llu]", propertyId);
    }
}

void RSAnimationTraceUtils::AddChangeAnimationValueTrace(
    const uint64_t propertyId, const std::shared_ptr<RSRenderPropertyBase>& endValue) const
{
    if (isDebugOpen_) {
        auto endStr = ParseRenderPropertyVaule(endValue);
        RS_TRACE_NAME_FMT("animation value be changed pro[%llu] endValue[%s]", propertyId, endStr.c_str());
    }
}

void RSAnimationTraceUtils::AddAnimationFinishTrace(
    const std::string info, const uint64_t nodeId, const uint64_t animationId, bool isAddLogInfo) const
{
    if (isDebugOpen_ || OHOS::Rosen::RSSystemProperties::GetDebugFmtTraceEnabled()) {
        RS_TRACE_NAME_FMT("%s node[%llu] animate[%llu]", info.c_str(), nodeId, animationId);
        if (isAddLogInfo) {
            ROSEN_LOGI("%{public}s node[%{public}" PRIu64 "] animate[%{public}" PRIu64 "]",
                info.c_str(), nodeId, animationId);
        }
    }
}

std::string RSAnimationTraceUtils::GetModifierTypeString(RSModifierType type) const
{
    auto modifierTypeString = std::make_shared<RSModifierTypeString>();
    return modifierTypeString->GetModifierTypeString(type);
}

std::string RSAnimationTraceUtils::GetAnimationTypeString(ImplicitAnimationParamType type) const
{
    switch (type) {
        case ImplicitAnimationParamType::INVALID:
            return "Invalid";
        case ImplicitAnimationParamType::CURVE:
            return "Curve";
        case ImplicitAnimationParamType::KEYFRAME:
            return "Keyframe";
        case ImplicitAnimationParamType::PATH:
            return "Path";
        case ImplicitAnimationParamType::SPRING:
            return "Spring";
        case ImplicitAnimationParamType::INTERPOLATING_SPRING:
            return "InterpolatingSpring";
        case ImplicitAnimationParamType::TRANSITION:
            return "Transition";
        case ImplicitAnimationParamType::CANCEL:
            return "Cancel";
        default:
            return "Invalid";
    }
}

std::string RSAnimationTraceUtils::GetNodeTypeString(RSUINodeType type) const
{
    switch (type) {
        case RSUINodeType::UNKNOW:
            return "UNKNOW";
        case RSUINodeType::DISPLAY_NODE:
            return "DisplayNode";
        case RSUINodeType::RS_NODE:
            return "RsNode";
        case RSUINodeType::SURFACE_NODE:
            return "SurfaceNode";
        case RSUINodeType::PROXY_NODE:
            return "ProxyNode";
        case RSUINodeType::CANVAS_NODE:
            return "CanvasNode";
        case RSUINodeType::ROOT_NODE:
            return "RootNode";
        case RSUINodeType::EFFECT_NODE:
            return "EffectNode";
        case RSUINodeType::CANVAS_DRAWING_NODE:
            return "CanvasDrawingNode";
        default:
            return "UNKNOW";
    }
}

void RSAnimationTraceUtils::AddAnimationCallFinishTrace(
    const uint64_t nodeId, const uint64_t animationId, RSModifierType type, bool isAddLogInfo) const
{
    if (isDebugOpen_ || OHOS::Rosen::RSSystemProperties::GetDebugFmtTraceEnabled()) {
        RS_TRACE_NAME_FMT("Animation Call FinishCallback node[%llu] animate[%llu] propertyType[%s]", nodeId,
            animationId, GetModifierTypeString(type).c_str());
        if (isAddLogInfo) {
            ROSEN_LOGI("Animation Call FinishCallback node[%{public}" PRIu64 "] animate[%{public}" PRIu64"]"
                "propertyType[%{public}s]", nodeId, animationId, GetModifierTypeString(type).c_str());
        }
    }
}

void RSAnimationTraceUtils::AddAnimationCreateTrace(const uint64_t nodeId, const std::string& nodeName,
    const uint64_t propertyId, const uint64_t animationId, const ImplicitAnimationParamType animationType,
    const RSModifierType propertyType, const std::shared_ptr<RSRenderPropertyBase>& startValue,
    const std::shared_ptr<RSRenderPropertyBase>& endValue, const int animationDelay, const int animationDur,
    const int repeat, const std::string interfaceName, const int32_t frameNodeId, const std::string frameNodeTag,
    RSUINodeType nodeType) const
{
    if (isDebugOpen_) {
        auto startStr = ParseRenderPropertyVaule(startValue);
        auto endStr = ParseRenderPropertyVaule(endValue);

        std::ostringstream oss;
        oss << "CreateImplicitAnimation node[" << nodeId << "]";

        if (!nodeName.empty()) {
            oss << " name[" << nodeName << "]";
        }

        oss << " pro[" << propertyId << "] animate[" << animationId << "], animateType "
            << GetAnimationTypeString(animationType) << ", propertyType " << GetModifierTypeString(propertyType)
            << ", startValue[" << startStr << "], endValue[" << endStr << "], dur " << animationDur;

        if (animationDelay != 0) {
            oss << ", delay " << animationDelay;
        }

        if (repeat != 1) {
            oss << ", repeat " << repeat;
        }
        oss << ", interfaceName[ " << interfaceName << "]";
        oss << ", frameNodeId[ " << frameNodeId << "]";
        oss << ", frameNodeTag[ " << frameNodeTag << "]";
        oss << ", nodeType[ " << GetNodeTypeString(nodeType) << "]";

        RS_TRACE_NAME_FMT("%s", oss.str().c_str());
    }
}

void RSAnimationTraceUtils::AddAnimationFrameTrace(const RSRenderNode* target, const uint64_t animationId,
    const uint64_t propertyId, const float fraction, const std::shared_ptr<RSRenderPropertyBase>& value,
    const int64_t time, const int dur, const int repeat) const
{
    if (isDebugOpen_ || OHOS::Rosen::RSSystemProperties::GetDebugFmtTraceEnabled()) {
        auto propertyValue = ParseRenderPropertyVaule(value);
        uint64_t nodeId = 0;
        std::string nodeName = "";
        bool isOnTheTree = false;
        if (target != nullptr) {
            nodeId = target->GetId();
            nodeName = target->GetNodeName();
            isOnTheTree = target->IsOnTheTree();
        }
        RS_TRACE_NAME_FMT(
            "frame animation node[%llu] name[%s] onTree[%d] pro[%llu] animate[%llu], fraction %f, value[%s], "
            "time[%lld], dur[%d], repeat[%d]",
            nodeId, nodeName.c_str(), isOnTheTree, propertyId, animationId, fraction, propertyValue.c_str(), time, dur,
            repeat);
    }
}

void RSAnimationTraceUtils::AddSpringInitialVelocityTrace(const uint64_t propertyId, const uint64_t animationId,
    const std::shared_ptr<RSRenderPropertyBase>& initialVelocity,
    const std::shared_ptr<RSRenderPropertyBase>& value) const
{
    if (isDebugOpen_) {
        auto type = (value == nullptr) ? RSRenderPropertyType::INVALID : value->GetPropertyType();
        auto propertyValue = ParseRenderPropertyVaule(initialVelocity, type);
        RS_TRACE_NAME_FMT("spring pro[%llu] animate[%llu], initialVelocity[%s]",
            propertyId, animationId, propertyValue.c_str());
    }
}

} // namespace Rosen
} // namespace OHOS