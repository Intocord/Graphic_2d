/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "drawing_image_filter.h"

#include "drawing_canvas_utils.h"
#include "drawing_helper.h"
#include "effect/image_filter.h"

using namespace OHOS;
using namespace Rosen;
using namespace Drawing;

static ColorFilter* CastToColorFilter(OH_Drawing_ColorFilter* cColorFilter)
{
    return reinterpret_cast<ColorFilter*>(cColorFilter);
}

static std::shared_ptr<ImageFilter> CastToImageFilter(OH_Drawing_ImageFilter* cImageFilter)
{
    return std::shared_ptr<ImageFilter>{reinterpret_cast<ImageFilter*>(cImageFilter), [](auto p) {}};
}

OH_Drawing_ImageFilter* OH_Drawing_ImageFilterCreateBlur(float sigmaX, float sigmaY, OH_Drawing_TileMode cTileMode,
    OH_Drawing_ImageFilter* input)
{
    return (OH_Drawing_ImageFilter*)new ImageFilter(ImageFilter::FilterType::BLUR, sigmaX, sigmaY,
        static_cast<TileMode>(cTileMode), CastToImageFilter(input), ImageBlurType::GAUSS);
}

OH_Drawing_ImageFilter* OH_Drawing_ImageFilterCreateFromColorFilter(
    OH_Drawing_ColorFilter* cf, OH_Drawing_ImageFilter* input)
{
    if (cf == nullptr) {
        g_drawingErrorCode = OH_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    return (OH_Drawing_ImageFilter*)new ImageFilter(
        ImageFilter::FilterType::COLOR_FILTER, *CastToColorFilter(cf), CastToImageFilter(input));
}

OH_Drawing_ImageFilter* OH_Drawing_ImageFilterCreateOffset(float x, float y, OH_Drawing_ImageFilter* imageFilter)
{
    NativeHandle<ImageFilter>* inputHandle = nullptr;
    if (imageFilter) {
        inputHandle = Helper::CastTo<OH_Drawing_ImageFilter*, NativeHandle<ImageFilter>*>(imageFilter);
    }
    NativeHandle<ImageFilter>* imageFilterHandle = new NativeHandle<ImageFilter>;
    imageFilterHandle->value =
        ImageFilter::CreateOffsetImageFilter(x, y, inputHandle ? inputHandle->value : nullptr);
    if (imageFilterHandle->value == nullptr) {
        delete imageFilterHandle;
        return nullptr;
    }
    g_drawingErrorCode = OH_DRAWING_SUCCESS;
    return Helper::CastTo<NativeHandle<ImageFilter>*, OH_Drawing_ImageFilter*>(imageFilterHandle);
}

OH_Drawing_ImageFilter* OH_Drawing_ImageFilterCreateShaderImageFilter(OH_Drawing_ShaderEffect* shaderEffct)
{
    if (shaderEffct == nullptr) {
        g_drawingErrorCode = OH_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    NativeHandle<ShaderEffect>* shaderFilterHandle =
        Helper::CastTo<OH_Drawing_ShaderEffect*, NativeHandle<ShaderEffect>*>(shaderEffct);
    if (shaderFilterHandle->value == nullptr) {
        g_drawingErrorCode = OH_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    NativeHandle<ImageFilter>* imageFilterHandle = new NativeHandle<ImageFilter>;
    imageFilterHandle->value = ImageFilter::CreateShaderImageFilter(shaderFilterHandle->value);
    if (imageFilterHandle->value == nullptr) {
        delete imageFilterHandle;
        return nullptr;
    }
    g_drawingErrorCode = OH_DRAWING_SUCCESS;
    return Helper::CastTo<NativeHandle<ImageFilter>*, OH_Drawing_ImageFilter*>(imageFilterHandle);
}

void OH_Drawing_ImageFilterDestroy(OH_Drawing_ImageFilter* cImageFilter)
{
    if (!cImageFilter) {
        return;
    }
    delete reinterpret_cast<ImageFilter*>(cImageFilter);
}
