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
#include "render/rs_variable_radius_blur_shader_filter.h"
#include "ge_shader_filter_params.h"
#include "platform/common/rs_log.h"

namespace OHOS {
namespace Rosen {
RSVariableRadiusBlurShaderFilter::RSVariableRadiusBlurShaderFilter(const VariableRadiusBlurShaderFilterParam& param)
    : mask_(param.mask), blurRadius_(param.blurRadius)
{
    type_ = ShaderFilterType::VARIABLE_RADIUS_BLUR;

#ifndef ENABLE_M133_SKIA
    const auto hashFunc = SkOpts::hash;
#else
    const auto hashFunc = SkChecksum::Hash32;
#endif
    if (mask_) {
        auto maskHash = mask_->Hash();
        hash_ = hashFunc(&maskHash, sizeof(maskHash), hash_);
    }
    hash_ = hashFunc(&blurRadius_, sizeof(blurRadius), hash_)
}

void RSVariableRadiusBlurShaderFilter::GenerateGEVisualEffect(
    std::shared_ptr<Drawing::GEVisualEffectContainer> visualEffectContainer)
{
    if (visualEffectContainer == nullptr) {
        return;
    }
    if (mask_ == nullptr) {
        ROSEN_LOGW("RSVariableRadiusBlurShaderFilter::GenerateGEVisualEffect mask_ is nullptr.");
    }

    auto variableRadiusBlurShaderFilter = std::make_shared<Drawing::GEVisualEffect>(
        Drawing::GE_FILTER_VARIABLE_RADIUS_BLUR, Drawing::DrawingPaintType::BRUSH);
    variableRadiusBlurShaderFilter->SetParam(Drawing::GE_FILTER_VARIABLE_RADIUS_BLUR_RADIUS, blurRadius_);
    visualEffectContainer->AddToChainedFilter(variableRadiusBlurShaderFilter);
}

const std::shared_ptr<Rosen::RSShaderMask>& RSVariableRadiusBlurShaderFilter::GetMask() const
{
    return mask_;
}

} // namespace Rosen
} // namespace OHOS