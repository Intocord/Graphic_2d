/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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

void RSModifier::AttachProperty(ModifierNG::RSPropertyType type, std::shared_ptr<RSPropertyBase> property)
{
    // replace existing property if any
    // TODO: maybe we should do this in a additive way?
    properties_[type] = property;
    // actually do the detach
    // property->AttachModifier(shared_from_this());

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

void RSModifier::DetachProperty(ModifierNG::RSPropertyType type)
{
    properties_.erase(type);
    // actually do the detach
    // property->DetachModifier(shared_from_this());
    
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
    // todo
}

void RSModifier::onDetach()
{
    node_.reset();
    // todo
}

std::shared_ptr<RSRenderModifier> RSModifier::CreateRenderModifier()
{
    auto it = RSRenderModifier::ConstructorLUT_.find(GetType());
    if (it == RSRenderModifier::ConstructorLUT_.end()) {
        return nullptr;
    }
    auto rawPointer = it->second();
    if (rawPointer == nullptr) {
        return nullptr;
    }
    std::shared_ptr<RSRenderModifier> renderModifier(
        rawPointer, [](RSRenderModifier* rawPointer) { delete rawPointer; });
    // renderModifier.reset(rawPointer);
    renderModifier->id_ = id_;
    for (auto& [type, property]: properties_) {
        renderModifier->properties_.emplace(type, property->GetRenderProperty());
    }
    // this function is only called before marshalling, no need to actually attach properties
    return renderModifier;
}

} // namespace OHOS::Rosen::ModifierNG