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

#include "modifier_ng/rs_modifier_ng.h"

#include "modifier_ng/rs_render_modifier_ng.h"

#include "command/rs_node_command.h"
#include "ui/rs_node.h"

namespace OHOS::Rosen::ModifierNG {

void RSModifier::AttachProperty(RSModifierType type, std::shared_ptr<RSPropertyBase> property)
{
    properties_[type] = property;
    auto node = node_.lock();
    if (!node) {
        // not attached yet
        return;
    }

    auto transactionProxy = RSTransactionProxy::GetInstance();
    if (transactionProxy == nullptr) {
        return;
    }
    std::unique_ptr<RSCommand> command =
        std::make_unique<RSModifierNGAttachProperty>(node->GetId(), id_, type, property->GetRenderProperty());
    transactionProxy->AddCommand(command, node->IsUniRenderEnabled());
}

void RSModifier::DetachProperty(RSModifierType type)
{
    properties_.erase(type);
    
    auto node = node_.lock();
    if (!node) {
        // not attached yet
        return;
    }

    auto transactionProxy = RSTransactionProxy::GetInstance();
    if (transactionProxy == nullptr) {
        return;
    }
    std::unique_ptr<RSCommand> command =
        std::make_unique<RSModifierNGDetachProperty>(node->GetId(), id_, type);
    transactionProxy->AddCommand(command, node->IsUniRenderEnabled());
}

void RSModifier::onAttach(RSNode& node)
{
    node_ = node.weak_from_this();
}

void RSModifier::onDetach()
{
    node_.reset();
}

std::shared_ptr<RSRenderModifier> RSBorderModifier::CreateRenderModifier()
{
    // TODO: create render modifier from *this*, with all the properties
    return std::make_shared<RSBorderRenderModifier>();
}
} // namespace OHOS::Rosen::ModifierNG