/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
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

#include "filter/include/filter.h"
#include "filter/include/filter_blur_para.h"
#include "filter/include/filter_pixel_stretch_para.h"
#include "ohos.graphics.uiEffect.BrightnessBlender.proj.1.hpp"
#include "ohos.graphics.uiEffect.VisualEffect.proj.1.hpp"
#include "uiEffect_taihe.h"
#include "ui_effect_taihe_utils.h"
#include "common/rs_vector4.h"
#include "effect/include/background_color_effect_para.h"
#include "effect/include/brightness_blender.h"
#include "effect/include/visual_effect.h"

using namespace ANI::UIEffect;

namespace ANI::UIEffect {

FilterImpl::FilterImpl()
{
    nativeFilter_ = std::make_shared<OHOS::Rosen::Filter>();
}

FilterImpl::FilterImpl(std::shared_ptr<OHOS::Rosen::Filter> filter)
{
    nativeFilter_ = std::make_shared<OHOS::Rosen::Filter>();
}

FilterImpl::~FilterImpl()
{
    Release();
}

void* FilterImpl::GetImplPtr()
{
    return reinterpret_cast<void*>(this);
}

std::shared_ptr<OHOS::Rosen::Filter> FilterImpl::GetNativePtr()
{
    return nativeFilter_;
}

void FilterImpl::Release()
{
    if (!isRelease) {
        if (nativeFilter_ != nullptr) {
            nativeFilter_ = nullptr;
        }
        isRelease = true;
    }
}

Filter FilterImpl::blur(double blurRadius)
{
    auto filterBlurPara = std::make_shared<OHOS::Rosen::filterBlurPara>();
    filterBlurPara->SetRadius(static_cast<float>(blurRadius));

    nativeFilter_->AddPara(filterBlurPara);
    auto filter = nativeFilter_;

    return make_holder<FilterImpl, Filter>(std::move(filter));
}

static bool GetStretchPercent(OHOS::Rosen::Vector4f& stretchPercent,
    taihe::array_view<double> stretchSizes)
{
    if (stretchSizes.size() < OHOS::Rosen::Vector4f::V4SIZE) {
        UIEFFECT_LOG_E("GetStretchPercent stretchSizes size is less than 4");
        return false;
    }

    for (uint32_t i = 0; i < OHOS::Rosen::Vector4f::V4SIZE; ++i) {
        stretchPercent.data_[i] = stretchSizes[i];
    }

    return true;
}

Filter FilterImpl::pixelStretch(taihe::array_view<double> stretchSizes, TileMode tileMode)
{
    auto filter = nativeFilter_;
    auto pixelStretchPara = std::make_shared<OHOS::Rosen::PixelStretchPara>();

    pixelStretchPara->SetTileMode(ConvertTileModeFromTaiheTileMode(tileMode));
    OHOS::Rosen::Vector4f stretchPercent;
    if (!GetStretchPercent(stretchPercent, stretchSizes)) {
        UIEFFECT_LOG_E("pixelStretch GetStretchPercent failed");
        return make_holder<FilterImpl, Filter>(std::move(filter));
    }
    pixelStretchPara->SetStretchPercent(stretchPercent);
    nativeFilter_->AddPara(pixelStretchPara);

    return make_holder<FilterImpl, Filter>(std::move(filter));
}

Filter createFilter()
{
    return make_holder<FilterImpl, Filter>();
}

VisualEffectImpl::VisualEffectImpl()
{
    nativeVisualEffect_ = std::make_shared<OHOS::Rosen::VisualEffect>();
}

VisualEffectImpl::VisualEffectImpl(std::shared_ptr<OHOS::Rosen::VisualEffect> visualEffect)
{
    nativeVisualEffect_ = std::make_shared<OHOS::Rosen::VisualEffect>();
}

VisualEffectImpl::~VisualEffectImpl()
{
    Release();
}

void* VisualEffectImpl::GetImplPtr()
{
    return reinterpret_cast<void*>(this);
}

std::shared_ptr<OHOS::Rosen::VisualEffect> VisualEffectImpl::GetNativePtr()
{
    return nativeVisualEffect_;
}

void VisualEffectImpl::Release()
{
    if (!isRelease) {
        if (nativeVisualEffect_ != nullptr) {
            nativeVisualEffect_ = nullptr;
        }
        isRelease = true;
    }
}

VisualEffect VisualEffectImpl::backgroundColorBlender(BrightnessBlender brightnessBlender)
{
    auto visualEffect = nativeVisualEffect_;
    auto backgroundColorEffectPara = std::make_shared<OHOS::Rosen::BackgroundColorEffectPara>();
    auto blender = std::make_shared<OHOS::Rosen::BrightnessBlender>();
    if (!ParseBrightnessBlender(*blender, brightnessBlender)) {
        UIEFFECT_LOG_E("VisualEffectImpl::backgroundColorBlender parse brightnessBlender failed");
        return make_holder<VisualEffectImpl, VisualEffect>(std::move(visualEffect));
    }

    backgroundColorEffectPara->SetBlender(blender);

    visualEffect->AddPara(backgroundColorEffectPara);
    return make_holder<VisualEffectImpl, VisualEffect>(std::move(visualEffect));
}

VisualEffect createEffect()
{
    return make_holder<VisualEffectImpl, VisualEffect>();
}

} // namespace ANI::UIEffect

// NOLINTBEGIN
TH_EXPORT_CPP_API_createFilter(createFilter);
TH_EXPORT_CPP_API_createEffect(createEffect);
// NOLINTEND