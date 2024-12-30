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

#ifndef RENDER_SERVICE_CLIENT_CORE_MODIFIER_RS_MODIFIER__H
#define RENDER_SERVICE_CLIENT_CORE_MODIFIER_RS_MODIFIER__H

#include "common/rs_macros.h"
#include "common/rs_obj_abs_geometry.h"
#include "modifier/rs_property.h"

namespace OHOS::Rosen::ModifierNG
{
class RSRenderModifier;

class RSC_EXPORT RSModifier : public std::enable_shared_from_this<RSModifier> {
public:

    ModifierId GetId() const { return id_; }

    void AttachProperty(RSModifierType type, std::shared_ptr<RSPropertyBase> property);
    void DetachProperty(RSModifierType type);

    void onAttach(RSNode& node);
    void onDetach();

protected:
    RSModifier() = default;
    ~RSModifier() = default;

    virtual std::shared_ptr<RSRenderModifier> CreateRenderModifier();

    // only accept properties on white list ?
    std::map<RSModifierType, std::shared_ptr<RSPropertyBase>> properties_;
    ModifierId id_;

    std::weak_ptr<RSNode> node_;

    friend class OHOS::Rosen::RSNode;
};

class RSC_EXPORT RSBorderModifier : public RSModifier {
public: 
    RSBorderModifier() = default;

protected:
    std::shared_ptr<RSRenderModifier> CreateRenderModifier() override;
};
} // namespace OHOS::Rosen::ModifierNG

#endif // RENDER_SERVICE_CLIENT_CORE_MODIFIER_RS_MODIFIER__H
