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

#include "effect/image_filter.h"

using namespace OHOS;
using namespace Rosen;
using namespace Drawing;

static ColorFilter* CastToColorFilter(OH_Drawing_ColorFilter* cColorFilter)
{
    return reinterpret_cast<ColorFilter*>(cColorFilter);
}

static Rect* CastToRect(OH_Drawing_Rect* cRect)
{
    return reinterpret_cast<Rect*>(cRect);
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

OH_Drawing_ImageFilter* OH_Drawing_ImageFilterCreateComposeImageFilter(
    OH_Drawing_ImageFilter* cOuter, OH_Drawing_ImageFilter* cInner)
{
    if (cOuter == nullptr) {
        g_drawingErrorCode = OH_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    NativeHandle<ImageFilter>* outerFilterHandle =
        Helper::CastTo<OH_Drawing_ImageFilter*, NativeHandle<ImageFilter>*>(cOuter);
    if (cInner == nullptr) {
        g_drawingErrorCode = OH_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    NativeHandle<ImageFilter>* innerFilterHandle =
        Helper::CastTo<OH_Drawing_ImageFilter*, NativeHandle<ImageFilter>*>(cInner);

    NativeHandle<ImageFilter>* imageFilterHandle = new NativeHandle<ImageFilter>;
    imageFilterHandle->value =
        ImageFilter::CreateComposeImageFilter(outerFilterHandle->value, innerFilterHandle->value);
    if (imageFilterHandle->value == nullptr) {
        delete imageFilterHandle;
        return nullptr;
    }
    g_drawingErrorCode = OH_DRAWING_SUCCESS;
    return Helper::CastTo<NativeHandle<ImageFilter>*, OH_Drawing_ImageFilter*>(imageFilterHandle);
}

OH_Drawing_ImageFilter* OH_Drawing_ImageFilterCreateOffsetImageFilter(
    float dx, float dy, OH_Drawing_ImageFilter* cInput, OH_Drawing_Rect* cCropRect)
{
    NativeHandle<ImageFilter>* inputHandle = nullptr;
    if (cInput) {
        inputHandle = Helper::CastTo<OH_Drawing_ImageFilter*, NativeHandle<ImageFilter>*>(cInput);
    }

    Rect* cropRect = CastToRect(cCropRect);
    NativeHandle<ImageFilter>* imageFilterHandle = new NativeHandle<ImageFilter>;

    if (cropRect) {
        imageFilterHandle->value =
            ImageFilter::CreateOffsetImageFilter(dx, dy, inputHandle ? inputHandle->value : nullptr, *cropRect);
    } else {
        imageFilterHandle->value =
            ImageFilter::CreateOffsetImageFilter(dx, dy, inputHandle ? inputHandle->value : nullptr);
    }
    if (imageFilterHandle->value == nullptr) {
        delete imageFilterHandle;
        return nullptr;
    }
    g_drawingErrorCode = OH_DRAWING_SUCCESS;
    return Helper::CastTo<NativeHandle<ImageFilter>*, OH_Drawing_ImageFilter*>(imageFilterHandle);
}

OH_Drawing_ImageFilter* OH_Drawing_ImageFilterCreateShaderImageFilter(
    OH_Drawing_ShaderEffect* cShader, OH_Drawing_Rect* cCropRect)
{
    if (cShader == nullptr) {
        g_drawingErrorCode = OH_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    NativeHandle<ShaderEffect>* shaderFilterHandle =
        Helper::CastTo<OH_Drawing_ShaderEffect*, NativeHandle<ShaderEffect>*>(cShader);

    Rect* cropRect = CastToRect(cCropRect);
    NativeHandle<ImageFilter>* imageFilterHandle = new NativeHandle<ImageFilter>;

    if (cropRect) {
        imageFilterHandle->value =
            ImageFilter::CreateShaderImageFilter(shaderFilterHandle ? shaderFilterHandle->value : nullptr, *cropRect);
    } else {
        imageFilterHandle->value =
            ImageFilter::CreateShaderImageFilter(shaderFilterHandle ? shaderFilterHandle->value : nullptr);
    }
    if (imageFilterHandle->value == nullptr) {
        delete imageFilterHandle;
        return nullptr;
    }
    g_drawingErrorCode = OH_DRAWING_SUCCESS;
    return Helper::CastTo<NativeHandle<ImageFilter>*, OH_Drawing_ImageFilter*>(imageFilterHandle);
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

void OH_Drawing_ImageFilterDestroy(OH_Drawing_ImageFilter* cImageFilter)
{
    if (!cImageFilter) {
        return;
    }
    delete reinterpret_cast<ImageFilter*>(cImageFilter);
}
