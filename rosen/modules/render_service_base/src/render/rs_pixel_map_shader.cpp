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

#include "render/rs_pixel_map_shader.h"
#include "render/rs_pixel_map_shader_obj.h"
#include "effect/shader_effect_lazy.h"

namespace OHOS {
namespace Rosen {

std::shared_ptr<Drawing::ShaderEffect> RSPixelMapShader::CreatePixelMapShader(
    std::shared_ptr<Media::PixelMap> pixelMap, 
    Drawing::TileMode tileX, 
    Drawing::TileMode tileY,
    const Drawing::SamplingOptions& sampling, 
    const Drawing::Matrix& matrix)
{
    if (!pixelMap) {
        return nullptr;
    }
    
    // Create RSPixelMapShaderObj
    auto shaderObj = std::make_shared<RSPixelMapShaderObj>(pixelMap, tileX, tileY, sampling, matrix);
    
    // Create ShaderEffectLazy wrapping the ShaderObj
    return Drawing::ShaderEffectLazy::CreateFromShaderEffectObj(shaderObj);
}

} // namespace Rosen
} // namespace OHOS