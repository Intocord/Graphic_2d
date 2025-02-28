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

#ifndef ROSEN_RENDER_SERVICE_BASE_COMMAND_RS_NODE_COMMAND_H
#define ROSEN_RENDER_SERVICE_BASE_COMMAND_RS_NODE_COMMAND_H

#include "command/rs_command_templates.h"
#include "common/rs_macros.h"
#include "modifier_ng/rs_render_modifier_ng_type.h"
#include "pipeline/rs_render_node.h"

namespace OHOS {
namespace Rosen {


enum RSNodeCommandType : uint16_t {
    ADD_MODIFIER,
    REMOVE_MODIFIER,

    UPDATE_MODIFIER_BOOL,
    UPDATE_MODIFIER_FLOAT,
    UPDATE_MODIFIER_INT,
    UPDATE_MODIFIER_COLOR,
    UPDATE_MODIFIER_GRAVITY,
    UPDATE_MODIFIER_MATRIX3F,
    UPDATE_MODIFIER_QUATERNION,
    UPDATE_MODIFIER_FILTER_PTR,
    UPDATE_MODIFIER_IMAGE_PTR,
    UPDATE_MODIFIER_MASK_PTR,
    UPDATE_MODIFIER_PATH_PTR,
    UPDATE_MODIFIER_DYNAMIC_BRIGHTNESS,
    UPDATE_MODIFIER_GRADIENT_BLUR_PTR,
    UPDATE_MODIFIER_EMITTER_UPDATER_PTR,
    UPDATE_MODIFIER_NOISE_FIELD_PTR,
    UPDATE_MODIFIER_SHADER_PTR,
    UPDATE_MODIFIER_VECTOR2F,
    UPDATE_MODIFIER_VECTOR3F,
    UPDATE_MODIFIER_VECTOR4_BORDER_STYLE,
    UPDATE_MODIFIER_VECTOR4_COLOR,
    UPDATE_MODIFIER_VECTOR4F,
    UPDATE_MODIFIER_RRECT,
    UPDATE_MODIFIER_DRAW_CMD_LIST,
    UPDATE_MODIFIER_DRAWING_MATRIX,

    SET_FREEZE,
    SET_DRAW_REGION,
    SET_OUT_OF_PARENT,
    SET_TAKE_SURFACE_CAPTURE_FOR_UI_FLAG,
    SET_UIFIRST_SWITCH,

    REGISTER_GEOMETRY_TRANSITION,
    UNREGISTER_GEOMETRY_TRANSITION,

    MARK_NODE_GROUP,
    MARK_NODE_SINGLE_FRAME_COMPOSER,
    MARK_SUGGEST_OPINC_NODE,

    MARK_UIFIRST_NODE,
    MARK_UIFIRST_NODE_FORCE,

    SET_NODE_NAME,
    UPDATE_MODIFIER_MOTION_BLUR_PTR,
    UPDATE_MODIFIER_MAGNIFIER_PTR,
    UPDATE_MODIFIER_WATER_RIPPLE,
    UPDATE_MODIFIER_FLY_OUT,
    REMOVE_ALL_MODIFIERS,

    DUMP_CLIENT_NODE_TREE,
    COMMIT_DUMP_CLIENT_NODE_TREE,

    ADD_MODIFIER_NG,
    REMOVE_MODIFIER_NG,
    MODIFIER_NG_ATTACH_PROPERTY,
    MODIFIER_NG_DETACH_PROPERTY,
};

namespace ModifierNG {
class RSRenderModifier;
}

class RSB_EXPORT RSNodeCommandHelper {
public:
    static void AddModifier(RSContext& context, NodeId nodeId, const std::shared_ptr<RSRenderModifier>& modifier);
    static void RemoveModifier(RSContext& context, NodeId nodeId, PropertyId propertyId);
    static void RemoveAllModifiers(RSContext& context, NodeId nodeId);

    template<typename T>
    static void UpdateAnimatableProperty(RSContext& context, NodeId nodeId, T value, PropertyId id, PropertyUpdateType type)
    {
        auto& nodeMap = context.GetNodeMap();
        auto node = nodeMap.GetRenderNode<RSRenderNode>(nodeId);
        if (!node) {
            return;
        }
        if (type == UPDATE_TYPE_FORCE_OVERWRITE) {
            node->GetAnimationManager().CancelAnimationByPropertyId(id);
        }
        if (auto modifier = node->GetModifier(id)) {
            // update RSModifier
            std::shared_ptr<RSRenderPropertyBase> prop = std::make_shared<RSRenderProperty<T>>(value, id);
            bool isDelta = (type == UPDATE_TYPE_INCREMENTAL);
            modifier->Update(prop, isDelta);
            return;
        }
        if (auto property = node->GetProperty(id)) {
            // update RSModifierNG
            if (type == UPDATE_TYPE_INCREMENTAL) {
                std::static_pointer_cast<RSRenderAnimatableProperty<T>>(property)->SetIncremental(value);
            } else {
                std::static_pointer_cast<RSRenderProperty<T>>(property)->Set(value);;
            }
        }
    }
    template<typename T>
    static void UpdateProperty(RSContext& context, NodeId nodeId, T value, PropertyId id, PropertyUpdateType type)
    {
        auto& nodeMap = context.GetNodeMap();
        auto node = nodeMap.GetRenderNode<RSRenderNode>(nodeId);
        if (!node) {
            return;
        }
        if (auto modifier = node->GetModifier(id)) {
            // update RSModifier
            std::shared_ptr<RSRenderPropertyBase> prop = std::make_shared<RSRenderProperty<T>>(value, id);
            modifier->Update(prop, false);
            return;
        }
        if (auto property = node->GetProperty(id)) {
            // update RSModifierNG
            std::static_pointer_cast<RSRenderProperty<T>>(property)->Set(value);;
        }
    }
    static void UpdateModifierDrawCmdList(
        RSContext& context, NodeId nodeId, Drawing::DrawCmdListPtr value, PropertyId id, bool isDelta)
    {
        std::shared_ptr<RSRenderPropertyBase> prop =
            std::make_shared<RSRenderProperty<Drawing::DrawCmdListPtr>>(value, id);
        auto& nodeMap = context.GetNodeMap();
        auto node = nodeMap.GetRenderNode<RSRenderNode>(nodeId);
        if (!node) {
            return;
        }
        auto modifier = node->GetModifier(id);
        if (!modifier) {
            return;
        }
        modifier->Update(prop, isDelta);
        if (value) {
            value->UpdateNodeIdToPicture(nodeId);
        }
    }

    static void SetFreeze(RSContext& context, NodeId nodeId, bool isFreeze);
    static void SetNodeName(RSContext& context, NodeId nodeId, std::string& nodeName);
    static void MarkNodeGroup(RSContext& context, NodeId nodeId, bool isNodeGroup, bool isForced,
        bool includeProperty);
    static void MarkNodeSingleFrameComposer(RSContext& context, NodeId nodeId, bool isNodeFasterDraw, pid_t pid);
    static void MarkSuggestOpincNode(RSContext& context, NodeId nodeId, bool isOpincNode, bool isNeedCalculate);

    static void MarkUifirstNode(RSContext& context, NodeId nodeId, bool isUifirstNode);
    static void ForceUifirstNode(RSContext& context, NodeId nodeId, bool isForceFlag, bool isUifirstEnable);
    static void SetUIFirstSwitch(RSContext& context, NodeId nodeId, RSUIFirstSwitch uiFirstSwitch);
    static void SetDrawRegion(RSContext& context, NodeId nodeId, std::shared_ptr<RectF> rect);
    static void SetOutOfParent(RSContext& context, NodeId nodeId, OutOfParentType outOfParent);

    static void RegisterGeometryTransitionPair(RSContext& context, NodeId inNodeId, NodeId outNodeId);
    static void UnregisterGeometryTransitionPair(RSContext& context, NodeId inNodeId, NodeId outNodeId);

    using DumpNodeTreeProcessor = std::function<void(NodeId, pid_t, uint32_t)>;
    static void DumpClientNodeTree(RSContext& context, NodeId nodeId, pid_t pid, uint32_t taskId);
    static RSB_EXPORT void SetDumpNodeTreeProcessor(DumpNodeTreeProcessor processor);

    using CommitDumpNodeTreeProcessor = std::function<void(NodeId, pid_t, uint32_t, const std::string&)>;
    static void CommitDumpClientNodeTree(RSContext& context, NodeId nodeId, pid_t pid, uint32_t taskId,
        const std::string& result);
    static RSB_EXPORT void SetCommitDumpNodeTreeProcessor(CommitDumpNodeTreeProcessor processor);

    static void AddModifierNG(RSContext& context, NodeId nodeId, const std::shared_ptr<ModifierNG::RSRenderModifier>& modifier);
    static void RemoveModifierNG(RSContext& context, NodeId nodeId, ModifierNG::RSModifierType type, ModifierId id);
    static void ModifierNGAttachProperty(RSContext& context, NodeId nodeId, ModifierNG::RSModifierType modifierType,
        ModifierId modifierId, ModifierNG::RSPropertyType propertyType, std::shared_ptr<RSRenderPropertyBase> prop);
    static void ModifierNGDetachProperty(RSContext& context, NodeId nodeId, ModifierNG::RSModifierType modifierType,
        ModifierId modifierId, ModifierNG::RSPropertyType type);
};

ADD_COMMAND(RSAddModifier,
    ARG(PERMISSION_APP, RS_NODE, ADD_MODIFIER,
        RSNodeCommandHelper::AddModifier, NodeId, std::shared_ptr<RSRenderModifier>))
ADD_COMMAND(RSRemoveModifier,
    ARG(PERMISSION_APP, RS_NODE, REMOVE_MODIFIER,
        RSNodeCommandHelper::RemoveModifier, NodeId, PropertyId))

ADD_COMMAND(RSUpdatePropertyBool,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_BOOL,
        RSNodeCommandHelper::UpdateProperty<bool>, NodeId, bool, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyFloat,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_FLOAT,
        RSNodeCommandHelper::UpdateAnimatableProperty<float>, NodeId, float, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyInt,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_INT,
        RSNodeCommandHelper::UpdateAnimatableProperty<int>, NodeId, int, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyColor,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_COLOR,
        RSNodeCommandHelper::UpdateAnimatableProperty<Color>, NodeId, Color, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyGravity,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_GRAVITY,
        RSNodeCommandHelper::UpdateProperty<Gravity>, NodeId, Gravity, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyMatrix3f,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_MATRIX3F,
        RSNodeCommandHelper::UpdateAnimatableProperty<Matrix3f>, NodeId, Matrix3f, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyQuaternion,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_QUATERNION,
        RSNodeCommandHelper::UpdateAnimatableProperty<Quaternion>, NodeId, Quaternion, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyFilter,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_FILTER_PTR,
        RSNodeCommandHelper::UpdateAnimatableProperty<std::shared_ptr<RSFilter>>,
        NodeId, std::shared_ptr<RSFilter>, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyImage,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_IMAGE_PTR,
        RSNodeCommandHelper::UpdateProperty<std::shared_ptr<RSImage>>,
        NodeId, std::shared_ptr<RSImage>, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyMask,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_MASK_PTR,
        RSNodeCommandHelper::UpdateProperty<std::shared_ptr<RSMask>>,
        NodeId, std::shared_ptr<RSMask>, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyPath,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_PATH_PTR,
        RSNodeCommandHelper::UpdateProperty<std::shared_ptr<RSPath>>,
        NodeId, std::shared_ptr<RSPath>, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyDynamicBrightness,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_DYNAMIC_BRIGHTNESS,
        RSNodeCommandHelper::UpdateProperty<RSDynamicBrightnessPara>,
        NodeId, RSDynamicBrightnessPara, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyWaterRipple,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_WATER_RIPPLE,
        RSNodeCommandHelper::UpdateProperty<RSWaterRipplePara>,
        NodeId, RSWaterRipplePara, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyFlyOut,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_FLY_OUT,
        RSNodeCommandHelper::UpdateProperty<RSFlyOutPara>, NodeId, RSFlyOutPara, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyLinearGradientBlurPara,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_GRADIENT_BLUR_PTR,
        RSNodeCommandHelper::UpdateProperty<std::shared_ptr<RSLinearGradientBlurPara>>,
        NodeId, std::shared_ptr<RSLinearGradientBlurPara>, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyMotionBlurPara,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_MOTION_BLUR_PTR,
        RSNodeCommandHelper::UpdateProperty<std::shared_ptr<MotionBlurParam>>,
        NodeId, std::shared_ptr<MotionBlurParam>, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyMagnifierPara,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_MAGNIFIER_PTR,
        RSNodeCommandHelper::UpdateProperty<std::shared_ptr<RSMagnifierParams>>,
        NodeId, std::shared_ptr<RSMagnifierParams>, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyEmitterUpdater,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_EMITTER_UPDATER_PTR,
        RSNodeCommandHelper::UpdateProperty<std::vector<std::shared_ptr<EmitterUpdater>>>,
        NodeId, std::vector<std::shared_ptr<EmitterUpdater>>, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyParticleNoiseFields,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_NOISE_FIELD_PTR,
        RSNodeCommandHelper::UpdateProperty<std::shared_ptr<ParticleNoiseFields>>,
        NodeId, std::shared_ptr<ParticleNoiseFields>, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyShader,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_SHADER_PTR,
        RSNodeCommandHelper::UpdateProperty<std::shared_ptr<RSShader>>,
        NodeId, std::shared_ptr<RSShader>, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyVector2f,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_VECTOR2F,
        RSNodeCommandHelper::UpdateAnimatableProperty<Vector2f>, NodeId, Vector2f, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyVector3f,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_VECTOR3F, RSNodeCommandHelper::UpdateAnimatableProperty<Vector3f>,
        NodeId, Vector3f, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyBorderStyle,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_VECTOR4_BORDER_STYLE,
        RSNodeCommandHelper::UpdateAnimatableProperty<Vector4<uint32_t>>,
        NodeId, Vector4<uint32_t>, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyVector4Color,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_VECTOR4_COLOR,
        RSNodeCommandHelper::UpdateAnimatableProperty<Vector4<Color>>, NodeId, Vector4<Color>, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyVector4f,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_VECTOR4F,
        RSNodeCommandHelper::UpdateAnimatableProperty<Vector4f>, NodeId, Vector4f, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyRRect,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_RRECT,
        RSNodeCommandHelper::UpdateAnimatableProperty<RRect>, NodeId, RRect, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyDrawCmdList,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_DRAW_CMD_LIST,
        RSNodeCommandHelper::UpdateModifierDrawCmdList,
        NodeId, Drawing::DrawCmdListPtr, PropertyId, PropertyUpdateType))
ADD_COMMAND(RSUpdatePropertyDrawingMatrix,
    ARG(PERMISSION_APP, RS_NODE, UPDATE_MODIFIER_DRAWING_MATRIX,
        RSNodeCommandHelper::UpdateProperty<Drawing::Matrix>, NodeId, Drawing::Matrix, PropertyId, PropertyUpdateType))

ADD_COMMAND(RSSetFreeze,
    ARG(PERMISSION_APP, RS_NODE, SET_FREEZE,
        RSNodeCommandHelper::SetFreeze, NodeId, bool))
ADD_COMMAND(RSSetNodeName,
    ARG(PERMISSION_APP, RS_NODE, SET_NODE_NAME,
        RSNodeCommandHelper::SetNodeName, NodeId, std::string))
ADD_COMMAND(RSMarkNodeGroup,
    ARG(PERMISSION_APP, RS_NODE, MARK_NODE_GROUP,
        RSNodeCommandHelper::MarkNodeGroup, NodeId, bool, bool, bool))
ADD_COMMAND(RSMarkNodeSingleFrameComposer,
    ARG(PERMISSION_APP, RS_NODE, MARK_NODE_SINGLE_FRAME_COMPOSER,
        RSNodeCommandHelper::MarkNodeSingleFrameComposer, NodeId, bool, pid_t))
ADD_COMMAND(RSMarkSuggestOpincNode,
    ARG(PERMISSION_APP, RS_NODE, MARK_SUGGEST_OPINC_NODE,
        RSNodeCommandHelper::MarkSuggestOpincNode, NodeId, bool, bool))

ADD_COMMAND(RSMarkUifirstNode,
    ARG(PERMISSION_APP, RS_NODE, MARK_UIFIRST_NODE,
        RSNodeCommandHelper::MarkUifirstNode, NodeId, bool))

ADD_COMMAND(RSForceUifirstNode,
    ARG(PERMISSION_APP, RS_NODE, MARK_UIFIRST_NODE_FORCE,
        RSNodeCommandHelper::ForceUifirstNode, NodeId, bool, bool))

ADD_COMMAND(RSSetUIFirstSwitch,
    ARG(PERMISSION_APP, RS_NODE, SET_UIFIRST_SWITCH,
        RSNodeCommandHelper::SetUIFirstSwitch, NodeId, RSUIFirstSwitch))

ADD_COMMAND(RSSetDrawRegion,
    ARG(PERMISSION_APP, RS_NODE, SET_DRAW_REGION,
        RSNodeCommandHelper::SetDrawRegion, NodeId, std::shared_ptr<RectF>))
ADD_COMMAND(RSSetOutOfParent,
    ARG(PERMISSION_APP, RS_NODE, SET_OUT_OF_PARENT,
        RSNodeCommandHelper::SetOutOfParent, NodeId, OutOfParentType))

ADD_COMMAND(RSRegisterGeometryTransitionNodePair,
    ARG(PERMISSION_APP, RS_NODE, REGISTER_GEOMETRY_TRANSITION,
        RSNodeCommandHelper::RegisterGeometryTransitionPair, NodeId, NodeId))
ADD_COMMAND(RSUnregisterGeometryTransitionNodePair,
    ARG(PERMISSION_APP, RS_NODE, UNREGISTER_GEOMETRY_TRANSITION,
        RSNodeCommandHelper::UnregisterGeometryTransitionPair, NodeId, NodeId))
ADD_COMMAND(RSRemoveAllModifiers,
    ARG(PERMISSION_APP, RS_NODE, REMOVE_ALL_MODIFIERS,
        RSNodeCommandHelper::RemoveAllModifiers, NodeId))

ADD_COMMAND(RSDumpClientNodeTree,
    ARG(PERMISSION_APP, RS_NODE, DUMP_CLIENT_NODE_TREE,
        RSNodeCommandHelper::DumpClientNodeTree, NodeId, pid_t, uint32_t))
ADD_COMMAND(RSCommitDumpClientNodeTree,
    ARG(PERMISSION_APP, RS_NODE, COMMIT_DUMP_CLIENT_NODE_TREE,
        RSNodeCommandHelper::CommitDumpClientNodeTree, NodeId, pid_t, uint32_t, std::string))


ADD_COMMAND(RSAddModifierNG,
    ARG(PERMISSION_APP, RS_NODE, ADD_MODIFIER_NG,
        RSNodeCommandHelper::AddModifierNG, NodeId, std::shared_ptr<ModifierNG::RSRenderModifier>))
ADD_COMMAND(RSRemoveModifierNG,
    ARG(PERMISSION_APP, RS_NODE, REMOVE_MODIFIER_NG,
        RSNodeCommandHelper::RemoveModifierNG, NodeId, ModifierNG::RSModifierType, ModifierId))
ADD_COMMAND(RSModifierNGAttachProperty,
    ARG(PERMISSION_APP, RS_NODE, MODIFIER_NG_ATTACH_PROPERTY, RSNodeCommandHelper::ModifierNGAttachProperty, NodeId,
        ModifierNG::RSModifierType, ModifierId, ModifierNG::RSPropertyType, std::shared_ptr<RSRenderPropertyBase>))
ADD_COMMAND(RSModifierNGDetachProperty,
    ARG(PERMISSION_APP, RS_NODE, MODIFIER_NG_DETACH_PROPERTY,
        RSNodeCommandHelper::ModifierNGDetachProperty, NodeId, ModifierNG::RSModifierType, ModifierId, ModifierNG::RSPropertyType))
} // namespace Rosen
} // namespace OHOS

#endif // ROSEN_RENDER_SERVICE_BASE_COMMAND_RS_NODE_COMMAND_H
