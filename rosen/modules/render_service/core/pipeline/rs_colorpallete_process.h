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

#ifndef RS_COLORPALLETE_PROCESS_H
#define RS_COLORPALLETE_PROCESS_H

#include <cstdint>
#include <set>
#include "common/rs_common_def.h"
#include "modifier/rs_modifier_type.h"
#include "modifier/rs_render_modifier.h"

namespace OHOS {
namespace Rosen {
class RSColorpalleteProcess {
public:
    static void SwitchColorByColorpallete(uint32_t type);

private:
    static void SwitchSingleNodeColorpalleteByAnimation(uint32_t type, NodeId id,
        const std::set<RSModifierType>& typeSet);
    static AnimationId GenerateId();
    static void CreateSwitchColorpalleteAnimation(uint32_t type, NodeId nodeId,
        PropertyId propertyId, std::shared_ptr<RSRenderModifier> modifier);
    static std::shared_ptr<RSRenderPropertyBase> CreateEndRenderProperty(uint32_t type, NodeId nodeId,
        std::shared_ptr<RSRenderPropertyBase> originValue, RSModifierType modifierType);
    static void SwitchSingleNodeColorpalleteNoAnimation(uint32_t type, NodeId id,
        const std::set<RSModifierType>& typeSet);
    static void UpdateModifier(uint32_t type, NodeId nodeId, PropertyId propertyId, RSModifierType modifierType);
    static void UpdateBackgroundColorModifier(uint32_t type, NodeId nodeId,
        PropertyId propertyId, RSProperties& properties);
    static void UpdateForegroundColorModifier(uint32_t type, NodeId nodeId,
        PropertyId propertyId, RSProperties& properties);
    static void UpdateBorderColorModifier(uint32_t type, NodeId nodeId,
        PropertyId propertyId, RSProperties& properties);
    static void UpdateOutlineColorModifier(uint32_t type, NodeId nodeId,
        PropertyId propertyId, RSProperties& properties);
    static void UpdateShadowColorModifier(uint32_t type, NodeId nodeId,
        PropertyId propertyId, RSProperties& properties);
    static void UpdateLightColorModifier(uint32_t type, NodeId nodeId,
        PropertyId propertyId, RSProperties& properties);
    static std::shared_ptr<RSRenderPropertyBase> CreateBackgroundColorEndRenderProperty(uint32_t type,
        std::shared_ptr<RSRenderPropertyBase> originValue, RSProperties& properties);
    static std::shared_ptr<RSRenderPropertyBase> CreateForegroundColorEndRenderProperty(uint32_t type,
        std::shared_ptr<RSRenderPropertyBase> originValue, RSProperties& properties);
    static std::shared_ptr<RSRenderPropertyBase> CreateBorderColorEndRenderProperty(uint32_t type,
        std::shared_ptr<RSRenderPropertyBase> originValue, RSProperties& properties);
    static std::shared_ptr<RSRenderPropertyBase> CreateOutlineColorEndRenderProperty(uint32_t type,
        std::shared_ptr<RSRenderPropertyBase> originValue, RSProperties& properties);
    static std::shared_ptr<RSRenderPropertyBase> CreateShadowColorEndRenderProperty(uint32_t type,
        std::shared_ptr<RSRenderPropertyBase> originValue, RSProperties& properties);
    static std::shared_ptr<RSRenderPropertyBase> CreateLightColorEndRenderProperty(uint32_t type,
        std::shared_ptr<RSRenderPropertyBase> originValue, RSProperties& properties);
};

} // namespace Rosen
} // namespace OHOS

#endif // RS_COLORPALLETE_PROCESS_H
