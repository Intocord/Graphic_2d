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

#include "render/rs_pixel_map_shader_obj.h"
#include "effect/shader_effect_lazy.h"
#include "render/rs_pixel_map_util.h"

#ifdef ROSEN_OHOS
#include "utils/object_helper.h"
#endif

namespace OHOS {
namespace Rosen {

std::shared_ptr<Drawing::ShaderEffect> RSPixelMapShaderObj::CreatePixelMapShader(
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

RSPixelMapShaderObj::RSPixelMapShaderObj(
    std::shared_ptr<Media::PixelMap> pixelMap, 
    Drawing::TileMode tileX, 
    Drawing::TileMode tileY,
    const Drawing::SamplingOptions& sampling, 
    const Drawing::Matrix& matrix)
    : Drawing::ShaderEffectObj(static_cast<int32_t>(Drawing::ShaderEffect::ShaderEffectType::IMAGE)),
      pixelMap_(pixelMap),
      tileX_(tileX),
      tileY_(tileY),
      sampling_(sampling),
      matrix_(matrix)
{
}

std::shared_ptr<void> RSPixelMapShaderObj::GenerateBaseObject()
{
    if (!pixelMap_) {
        return nullptr;
    }

    // Convert PixelMap to Drawing::Image
    auto image = RSPixelMapUtil::ExtractDrawingImage(pixelMap_);
    if (!image) {
        return nullptr;
    }

    // Create ImageShader using Drawing::Image
    auto imageShader = Drawing::ShaderEffect::CreateImageShader(
        *image, tileX_, tileY_, sampling_, matrix_);

    return std::static_pointer_cast<void>(imageShader);
}

#ifdef ROSEN_OHOS
bool RSPixelMapShaderObj::Marshalling(Parcel& parcel)
{
    // Serialize type_/subType_
    parcel.WriteInt32(type_);
    parcel.WriteInt32(subType_);

    // Serialize PixelMap using optimized cross-process mechanism
    if (!pixelMap_) {
        return false;
    }

    if (!pixelMap_->Marshalling(parcel)) {
        return false;
    }

    // Serialize TileMode parameters
    parcel.WriteInt32(static_cast<int32_t>(tileX_));
    parcel.WriteInt32(static_cast<int32_t>(tileY_));

    // Serialize SamplingOptions
    parcel.WriteInt32(static_cast<int32_t>(sampling_.GetFilterMode()));
    parcel.WriteInt32(static_cast<int32_t>(sampling_.GetMipmapMode()));

    // Serialize Matrix
    Drawing::Matrix::Buffer matrixBuffer;
    matrix_.GetAll(matrixBuffer);
    for (int i = 0; i < 9; i++) {
        parcel.WriteFloat(matrixBuffer[i]);
    }

    return true;
}

bool RSPixelMapShaderObj::Unmarshalling(Parcel& parcel)
{
    // Create PixelMap from Parcel
    pixelMap_.reset(Media::PixelMap::Unmarshalling(parcel));
    if (!pixelMap_) {
        return false;
    }

    // Read TileMode parameters
    tileX_ = static_cast<Drawing::TileMode>(parcel.ReadInt32());
    tileY_ = static_cast<Drawing::TileMode>(parcel.ReadInt32());

    // Read SamplingOptions
    auto filterMode = static_cast<Drawing::FilterMode>(parcel.ReadInt32());
    auto mipmapMode = static_cast<Drawing::MipmapMode>(parcel.ReadInt32());
    sampling_ = Drawing::SamplingOptions(filterMode, mipmapMode);

    // Read Matrix
    Drawing::Matrix::Buffer matrixBuffer;
    for (int i = 0; i < 9; i++) {
        matrixBuffer[i] = parcel.ReadFloat();
    }
    matrix_.SetAll(matrixBuffer);

    return true;
}

// Register RSPixelMapShaderObj to ObjectHelper
OBJECT_UNMARSHALLING_REGISTER(RSPixelMapShaderObj, 
    static_cast<int32_t>(Drawing::Object::ObjectType::SHADER_EFFECT),
    static_cast<int32_t>(Drawing::ShaderEffect::ShaderEffectType::IMAGE));

#endif
} // namespace Rosen
} // namespace OHOS