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

#ifndef TAIHE_INCLUDE_UIEFFECT_FILTER_TAIHE_H
#define TAIHE_INCLUDE_UIEFFECT_FILTER_TAIHE_H

#include "filter/include/filter.h"
#include "ohos.graphics.uiEffect.BrightnessBlender.proj.1.hpp"
#include "ohos.graphics.uiEffect.VisualEffect.proj.1.hpp"
#include "ohos.graphics.uiEffect.TileMode.proj.1.hpp"
#include "ohos.graphics.uiEffect.proj.hpp"
#include "ohos.graphics.uiEffect.impl.hpp"
#include "stdexcept"
#include "taihe/array.hpp"
#include "filter/include/filter_bezier_warp_para.h"
#include "filter/include/filter_blur_para.h"
#include "filter/include/filter_content_light_para.h"
#include "filter/include/filter_direction_light_para.h"
#include "filter/include/filter_displacement_distort_para.h"
#include "filter/include/filter_distort_para.h"
#include "filter/include/filter_fly_out_para.h"
#include "filter/include/filter_hdr_para.h"
#include "filter/include/filter_mask_transition_para.h"
#include "filter/include/filter_pixel_stretch_para.h"
#include "filter/include/filter_radius_gradient_blur_para.h"
#include "filter/include/filter_variable_radius_blur_para.h"
#include "filter/include/filter_water_ripple_para.h"

namespace ANI::UIEffect {
using namespace taihe;
using namespace ohos::graphics::uiEffect;

class FilterImpl {
public:
    FilterImpl();
    explicit FilterImpl(std::shared_ptr<OHOS::Rosen::Filter> filter);
    ~FilterImpl();

    Filter blur(double blurRadius);
    Filter pixelStretch(taihe::array_view<double> stretchSizes, TileMode tileMode);
    Filter distort(double distortionK);
    Filter flyInFlyOutEffect(double degree, FlyMode flyMode);
    Filter waterRipple(double progress, int32_t waveCount, double x, double y, WaterRippleMode rippleMode);
    Filter bezierWarp(taihe::array_view<uintptr_t> controlPoints);
    Filter maskTransition(::ohos::graphics::uiEffect::weak::Mask alphaMask, taihe::optional_view<double> factor,
        taihe::optional_view<bool> inversee);
    Filter directionLight(uintptr_t direction, ::ohos::graphics::uiEffect::Color const& color, double intensity,
        taihe::optional_view<::ohos::graphics::uiEffect::Mask> mask, taihe::optional_view<double> factor);
    Filter displacementDistort(::ohos::graphics::uiEffect::weak::Mask displacementMap,
        taihe::optional_view<uintptr_t> factor);
    Filter variableRadiusBlur(double radius, ::ohos::graphics::uiEffect::weak::Mask radiusMap);
    Filter hdrBrightnessRatio(double ratio);
    Filter contentLight(uintptr_t lightPosition, uintptr_t lightColor, double lightIntensity,
        taihe::optional_view<Mask> displacementMap);

private:
    bool IsFilterValid() const;

    std::shared_ptr<OHOS::Rosen::Filter> nativeFilter_;
};
} // namespace ANI::UIEffect

#endif