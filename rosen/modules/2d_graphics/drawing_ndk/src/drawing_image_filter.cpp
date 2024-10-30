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

static Rect* CastToRect(OH_Drawing_Rect* cRect)
{
    return reinterpret_cast<Rect*>(cRect);
}

OH_Drawing_ImageFilter* OH_Drawing_ImageFilterCreateBlur(float sigmaX, float sigmaY, OH_Drawing_TileMode cTileMode,
    OH_Drawing_ImageFilter* input)
{
    NativeHandle<ImageFilter>* inputHandle = nullptr;
    if (input) {
        inputHandle = Helper::CastTo<OH_Drawing_ImageFilter*, NativeHandle<ImageFilter>*>(input);
    }
    NativeHandle<ImageFilter>* imageFilterHandle = new NativeHandle<ImageFilter>;
    imageFilterHandle->value = ImageFilter::CreateBlurImageFilter(sigmaX, sigmaY, static_cast<TileMode>(cTileMode),
        inputHandle ? inputHandle->value : nullptr, ImageBlurType::GAUSS);
    if (imageFilterHandle->value == nullptr) {
        delete imageFilterHandle;
        return nullptr;
    }
    return Helper::CastTo<NativeHandle<ImageFilter>*, OH_Drawing_ImageFilter*>(imageFilterHandle);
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
    if (outerFilterHandle->value == nullptr || cInner == nullptr) {
        g_drawingErrorCode = OH_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    NativeHandle<ImageFilter>* innerFilterHandle =
        Helper::CastTo<OH_Drawing_ImageFilter*, NativeHandle<ImageFilter>*>(cInner);
    if (innerFilterHandle->value == nullptr) {
        g_drawingErrorCode = OH_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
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
    if (shaderFilterHandle->value == nullptr) {
        g_drawingErrorCode = OH_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }

    Rect* cropRect = CastToRect(cCropRect);
    NativeHandle<ImageFilter>* imageFilterHandle = new NativeHandle<ImageFilter>;
    if (cropRect) {
        imageFilterHandle->value = ImageFilter::CreateShaderImageFilter(shaderFilterHandle->value, *cropRect);
    } else {
        imageFilterHandle->value = ImageFilter::CreateShaderImageFilter(shaderFilterHandle->value);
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
    NativeHandle<ColorFilter>* colorFilterHandle = Helper::CastTo<OH_Drawing_ColorFilter*,
        NativeHandle<ColorFilter>*>(cf);
    NativeHandle<ImageFilter>* inputHandle = nullptr;
    if (input) {
        inputHandle = Helper::CastTo<OH_Drawing_ImageFilter*, NativeHandle<ImageFilter>*>(input);
    }
    NativeHandle<ImageFilter>* imageFilterHandle = new NativeHandle<ImageFilter>;
    imageFilterHandle->value = ImageFilter::CreateColorFilterImageFilter(*colorFilterHandle->value,
        inputHandle ? inputHandle->value : nullptr);
    if (imageFilterHandle->value == nullptr) {
        delete imageFilterHandle;
        return nullptr;
    }
    return Helper::CastTo<NativeHandle<ImageFilter>*, OH_Drawing_ImageFilter*>(imageFilterHandle);
}

void OH_Drawing_ImageFilterDestroy(OH_Drawing_ImageFilter* cImageFilter)
{
    if (!cImageFilter) {
        return;
    }
    delete Helper::CastTo<OH_Drawing_ImageFilter*, NativeHandle<ImageFilter>*>(cImageFilter);
}
