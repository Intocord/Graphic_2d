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
#include "render/rs_render_water_ripple_filter.h"

#include "ge_visual_effect.h"
#include "ge_visual_effect_container.h"

#include "effect/color_matrix.h"
#include "effect/runtime_shader_builder.h"
#include "platform/common/rs_system_properties.h"
#include "property/rs_properties.h"
#include "platform/common/rs_log.h"
 
#ifdef USE_M133_SKIA
#include "src/core/SkChecksum.h"
#include "include/gpu/ganesh/GrDirectContext.h"
#else
#include "src/core/SkOpts.h"
#include "include/gpu/GrDirectContext.h"
#endif

namespace OHOS {
namespace Rosen {

void RSWaterRippleShaderFilter::CalculateHash()
{
#ifdef USE_M133_SKIA
    const auto hashFunc = SkChecksum::Hash32;
#else
    const auto hashFunc = SkOpts::hash;
#endif
    hash_ = hashFunc(&progress_, sizeof(progress_), hash_);
    hash_ = hashFunc(&waveCount_, sizeof(waveCount_), hash_);
    hash_ = hashFunc(&rippleCenterX_, sizeof(rippleCenterX_), hash_);
    hash_ = hashFunc(&rippleCenterY_, sizeof(rippleCenterY_), hash_);
    hash_ = hashFunc(&rippleMode_, sizeof(rippleMode_), hash_);
}

std::shared_ptr<RSRenderFilterParaBase> RSWaterRippleShaderFilter::DeepCopy() const
{
    auto copyFilter = std::make_shared<RSWaterRippleShaderFilter>(id_);
    copyFilter->type_ = type_;
    copyFilter->progress_ = progress_;
    copyFilter->waveCount_ = waveCount_;
    copyFilter->rippleCenterX_ = rippleCenterX_;
    copyFilter->rippleCenterY_ = rippleCenterY_;
    copyFilter->rippleMode_ = rippleMode_;
    copyFilter->CalculateHash();
    return copyFilter;
}

void RSWaterRippleShaderFilter::GetDescription(std::string& out) const
{
    out += "RSWaterRippleShaderFilter";
}

bool RSWaterRippleShaderFilter::WriteToParcel(Parcel& parcel)
{
    if (!RSMarshallingHelper::Marshalling(parcel, id_) ||
        !RSMarshallingHelper::Marshalling(parcel, static_cast<int16_t>(type_)) ||
        !RSMarshallingHelper::Marshalling(parcel, static_cast<int16_t>(modifierType_))) {
        ROSEN_LOGE("RSWaterRippleShaderFilter::WriteToParcel typr Error");
        return false;
    }
    if (!parcel.WriteUint32(properties_.size())) {
        ROSEN_LOGE("RSWaterRippleShaderFilter::WriteToParcel size Error");
        return false;
    }
    for (const auto& [key, value] : properties_) {
        if (!RSMarshallingHelper::Marshalling(parcel, key) || !RSMarshallingHelper::Marshalling(parcel, value)) {
            return false;
        }
        ROSEN_LOGD("RSWaterRippleShaderFilter::WriteToParcel type %{public}d", static_cast<int>(key));
    }
    return true;
}

bool RSWaterRippleShaderFilter::ReadFromParcel(Parcel& parcel)
{
    int16_t type = 0;
    int16_t modifierType = 0;
    if (!RSMarshallingHelper::Unmarshalling(parcel, id_) || !RSMarshallingHelper::Unmarshalling(parcel, type) ||
        !RSMarshallingHelper::Unmarshalling(parcel, modifierType)) {
        ROSEN_LOGE("RSWaterRippleShaderFilter::ReadFromParcel type Error");
        return false;
    }
    type_ = static_cast<RSUIFilterType>(type);
    modifierType_ = static_cast<RSModifierType>(modifierType);

    uint32_t size = 0;
    if (!RSMarshallingHelper::Unmarshalling(parcel, size)) {
        ROSEN_LOGE("RSWaterRippleShaderFilter::ReadFromParcel size Error");
        return false;
    }
    if (size > static_cast<size_t>(RSMarshallingHelper::UNMARSHALLING_MAX_VECTOR_SIZE)) {
        ROSEN_LOGE("RSWaterRippleShaderFilter::ReadFromParcel size large Error");
        return false;
    }
    properties_.clear();
    RSUIFilterType progressType;
    if (!RSMarshallingHelper::Unmarshalling(parcel, progressType)) {
        ROSEN_LOGE("RSWaterRippleShaderFilter::ReadFromParcel progressType %{public}d", static_cast<int>(progressType));
        return false;
    }
    std::shared_ptr<RSRenderPropertyBase> progressProperty = std::make_shared<RSRenderAnimatableProperty<float>>();
    if (!RSMarshallingHelper::Unmarshalling(parcel, progressProperty)) {
        ROSEN_LOGE(
            "RSWaterRippleShaderFilter::ReadFromParcel progressProperty %{public}d", static_cast<int>(progressType));
        return false;
    }
    Setter(progressType, progressProperty);

    RSUIFilterType paramsType;
    if (!RSMarshallingHelper::Unmarshalling(parcel, paramsType)) {
        ROSEN_LOGE("RSWaterRippleShaderFilter::ReadFromParcel paramsType %{public}d", static_cast<int>(paramsType));
        return false;
    }
    std::shared_ptr<RSRenderPropertyBase> paramsProperty = std::make_shared<RSRenderProperty<RSWaterRipplePara>>();
    if (!RSMarshallingHelper::Unmarshalling(parcel, paramsProperty)) {
        ROSEN_LOGE("RSWaterRippleShaderFilter::ReadFromParcel paramsProperty %{public}d", static_cast<int>(paramsType));
        return false;
    }
    Setter(paramsType, paramsProperty);
    return true;
}

RSWaterRippleShaderFilter::RSWaterRippleShaderFilter(const float progress, const uint32_t waveCount,
    const float rippleCenterX, const float rippleCenterY, const uint32_t rippleMode)
    : RSRenderFilterParaBase(RSUIFilterType::WATER_RIPPLE)
{
    progress_ = progress;
    waveCount_ = waveCount;
    rippleCenterX_ = rippleCenterX;
    rippleCenterY_ = rippleCenterY;
    rippleMode_ = rippleMode;
}

float RSWaterRippleShaderFilter::GetProgress() const
{
    return progress_;
}
 
uint32_t RSWaterRippleShaderFilter::GetWaveCount() const
{
    return waveCount_;
}
 
float RSWaterRippleShaderFilter::GetRippleCenterX() const
{
    return rippleCenterX_;
}
 
float RSWaterRippleShaderFilter::GetRippleCenterY() const
{
    return rippleCenterY_;
}

uint32_t RSWaterRippleShaderFilter::GetRippleMode() const
{
    return rippleMode_;
}

bool RSWaterRippleShaderFilter::IsWaterRippleValid() const
{
    uint32_t WAVE_COUNT_MAX = 3;
    uint32_t WAVE_COUNT_MIN = 1;
    return ROSEN_GE(progress_, 0.0f) && ROSEN_LE(progress_, 1.0f) && waveCount_ >= WAVE_COUNT_MIN &&
           waveCount_ <= WAVE_COUNT_MAX;
}

bool RSWaterRippleShaderFilter::ParseFilterValues()
{
    progress_ = Getter<float>(RSUIFilterType::WATER_RIPPLE_PROGRESS, 0.0f);
    RSWaterRipplePara defaultParams = { 0, 0.0f, 0.0f, 0 };
    RSWaterRipplePara params = Getter<RSWaterRipplePara>(RSUIFilterType::WATER_RIPPLE_PARAMS, defaultParams);
    waveCount_ = params.waveCount;
    rippleCenterX_ = params.rippleCenterX;
    rippleCenterY_ = params.rippleCenterY;
    rippleMode_ = params.rippleMode;

    if (!IsWaterRippleValid()) {
        ROSEN_LOGE("RSWaterRippleShaderFilter::ParseFilterValues values are invalid");
        return false;
    }
    return true;
}

void RSWaterRippleShaderFilter::GenerateGEVisualEffect(
    std::shared_ptr<Drawing::GEVisualEffectContainer> visualEffectContainer)
{
    auto waterRippleFilter = std::make_shared<Drawing::GEVisualEffect>
        ("WATER_RIPPLE", Drawing::DrawingPaintType::BRUSH);
    waterRippleFilter->SetParam(RS_FILTER_WATER_RIPPLE_PROGRESS, progress_);
    waterRippleFilter->SetParam(RS_FILTER_WATER_RIPPLE_WAVE_NUM, waveCount_);
    waterRippleFilter->SetParam(RS_FILTER_WATER_RIPPLE_RIPPLE_CENTER_X, rippleCenterX_);
    waterRippleFilter->SetParam(RS_FILTER_WATER_RIPPLE_RIPPLE_CENTER_Y, rippleCenterY_);
    waterRippleFilter->SetParam(RS_FILTER_WATER_RIPPLE_RIPPLE_MODE, rippleMode_);
    visualEffectContainer->AddToChainedFilter(waterRippleFilter);
}
} // namespace Rosen
} // namespace OHOS