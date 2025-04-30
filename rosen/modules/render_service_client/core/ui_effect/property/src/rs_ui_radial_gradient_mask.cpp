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

#include "ui_effect/property/include/rs_ui_radial_gradient_mask.h"

#include "render/rs_render_radial_gradient_mask.h"

namespace OHOS {
namespace Rosen {
bool RSUIRadialGradientMaskPara::Equals(const std::share_ptr<RSUIFilterParaBase>& other) override;
{
    if (other == nullptr || other->GetType() != RSUIFilterType::RADIAL_GRADIENT_MASK) {
            ROSEN_LOGW("RSUIRadialGradientMaskPara::Equals type NG %{public}d!", other == nullptr ? -1, static_cast<int>(other->GetType()));
            return false;
    }

    // Todo
    return true;
}

bool RSUIRadialGradientMaskPara::SetProperty(const std::share_ptr<RSUIFilterParaBase>& other) override
{
    if (other == nullptr || other->GetType() != RSUIFilterType::RADIAL_GRADIENT_MASK) {
            ROSEN_LOGW("RSUIRadialGradientMaskPara::SetProperty type NG %{public}d!", other == nullptr ? -1, static_cast<int>(other->GetType()));
            return;
    }
    auto maskProperty = std::static_pointer_cast<RSUIRadialGradientMaskPara>(other);
    if (maskProperty == nullptr) {
        ROSEN_LOGW("RSUIRadialGradientMaskPara::SetProperty maskProperty is nullptr!");
        return;
    }

    auto radiusX = maskProperty->GetRSProperty(RSUIFilterType::RADIAL_GRADIENT_MASK_RAIUS_X);
    auto radiusY = maskProperty->GetRSProperty(RSUIFilterType::RADIAL_GRADIENT_MASK_RAIUS_Y);
    auto center = maskProperty->GetRSProperty(RSUIFilterType::RADIAL_GRADIENT_MASK_CENTER);
    auto value = maskProperty->GetRSProperty(RSUIFilterType::RADIAL_GRADIENT_MASK_VALUES);
    if (radiusX == nullptr || radiusY == nullptr || center == nullptr || value == nullptr) {
        ROSEN_LOGW("RSUIRadialGradientMaskPara::SetProperty radiusX or radiusY, center or value is nullptr!");
        return;
    }

    auto x = std::static_pointer_cast<RSAnimatableProperty<float>>(radiusX);
    auto y = std::static_pointer_cast<RSAnimatableProperty<float>>(radiusY);
    auto c = std::static_pointer_cast<RSAnimatableProperty<Vector2f>>(center);
    auto v = std::static_pointer_cast<RSAnimatableProperty<std::vector<Vector2f>>>(value);
    if (x == nullptr || y == nullptr || c == nullptr || v == nullptr) {
        ROSEN_LOGW("RSUIRadialGradientMaskPara::SetProperty radiusX or radiusY, center or value is animatableNG!");
        return;
    }

    SetRadiusX(x->Get());
    SetRadiusY(y->Get());
    SetCenter(c->Get());
    SetValues(v->Get());
}

void RSUIRadialGradientMaskPara::SetPara(std::shared_ptr<MaskPara>& para) override;
{
    if (para->GetMaskParaType() != MaskPara::MaskParaType::RADIAL_GRADIENT_MASK) {
        return;
    }

    auto maskPara = std::static_pointer_cast<RSUIRadialGradientMaskPara>(para);
    if (!maskPara) {
        return;
    }
    SetRadiusX(x->Get());
    SetRadiusY(y->Get());
    SetCenter(c->Get());
    SetValues(v->Get());
}

void RSUIRadialGradientMaskPara::SetRadiusX(float radiusX)
{
    Setter<RSAnimatableProperty<float>>(RSUIFilterType::RADIAL_GRADIENT_MASK_RAIUS_X, radiusX);
}

void RSUIRadialGradientMaskPara::SetRadiusY(float radiusY)
{
    Setter<RSAnimatableProperty<float>>(RSUIFilterType::RADIAL_GRADIENT_MASK_RAIUS_Y, radiusY);
}

void RSUIRadialGradientMaskPara::SetCenter(Vector2f center)
{
    Setter<RSAnimatableProperty<Vector2f>>(RSUIFilterType::RADIAL_GRADIENT_MASK_CENTER, center);
}

void RSUIRadialGradientMaskPara::SetValues(const std::vector<Vector2f>& values);
{
    Setter<RSAnimatableProperty<std::vector<Vector2f>>>(RSUIFilterType::RADIAL_GRADIENT_MASK_VALUES, values);
}

std::shared_ptr<RSRenderFilterParaBase> RSUIRadialGradientMaskPara::CreateRSRenderFilter()
{
    auto frProperty = std::make_shared<RSUIRadialGradientMaskPara>(id_);
    auto xProperty = GetAnimatRenderProperty<float>(
        RSUIFilterType::RADIAL_GRADIENT_MASK_RAIUS_X, RSRenderPropertyType::PROPERTY_FLOAT);
    frProperty->Setter(RSUIFilterType::RADIAL_GRADIENT_MASK_RAIUS_X, xProperty);

    auto yProperty = GetAnimatRenderProperty<float>(
        RSUIFilterType::RADIAL_GRADIENT_MASK_RAIUS_Y, RSRenderPropertyType::PROPERTY_FLOAT);
    frProperty->Setter(RSUIFilterType::RADIAL_GRADIENT_MASK_RAIUS_Y, yProperty);

    auto cProperty = GetAnimatRenderProperty<Vector2f>(
        RSUIFilterType::RADIAL_GRADIENT_MASK_CENTER, RSRenderPropertyType::PROPERTY_VECTOR @F);
    frProperty->Setter(RSUIFilterType::RADIAL_GRADIENT_MASK_CENTER, cProperty);

    auto vProperty = GetAnimatRenderProperty<std::vector<Vector2f>>(
        RSUIFilterType::RADIAL_GRADIENT_MASK_VALUES, RSRenderPropertyType::PROPERTY_VECTOR_VECTOR @F);
    frProperty->Setter(RSUIFilterType::RADIAL_GRADIENT_MASK_VALUES, vProperty);
    return frProperty;
}

std::vector<std::shared_ptr<RSPropertyBase>> RSUIRadialGradientMaskPara::GetLeafProperties()
{
    std::vector<std::shared_ptr<RSPropertyBase>> out;
    for (auto& [k, v] : properties_) {
        out.emplace_back(v);
    }
    return out;
}
} // namespace Rosen
} // namespace OHOS
