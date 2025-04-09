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

#ifndef C_INCLUDE_DRAWING_IMAGE_FILTER_H
#define C_INCLUDE_DRAWING_IMAGE_FILTER_H

/**
 * @addtogroup Drawing
 * @{
 *
 * @brief Provides functions such as 2D graphics rendering, text drawing, and image display.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 *
 * @since 12
 * @version 1.0
 */

/**
 * @file drawing_image_filter.h
 *
 * @brief Declares functions related to the <b>imageFilter</b> object in the drawing module.
 *
 * @since 12
 * @version 1.0
 */

#include "drawing_error_code.h"
#include "drawing_shader_effect.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Creates an <b>OH_Drawing_ImageFilter</b> object that blurs its input by the separate x and y sigmas.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param sigmaX Indicates the Gaussian sigma value for blurring along the x axis.
 * @param sigmaY Indicates the Gaussian sigma value for blurring along the y axis.
 * @param OH_Drawing_TileMode Indicates the tile mode applied at edges.
 * @param OH_Drawing_ImageFilter Indicates the input filter that is blurred, uses source bitmap if this is null.
 * @return Returns the pointer to the <b>OH_Drawing_ImageFilter</b> object created.
 * @since 12
 * @version 1.0
 */
OH_Drawing_ImageFilter* OH_Drawing_ImageFilterCreateBlur(float sigmaX, float sigmaY, OH_Drawing_TileMode,
    OH_Drawing_ImageFilter*);

/**
 * @brief Creates <b>OH_Drawing_ImageFilter</b> object that combines the "inner" and "outer", so that the result
 * of the "inner" is considered as a source bitmap passed to the "outer".
 *
 * This API generates an error code, you can view the value of the error code by using {@link OH_Drawing_ErrorCodeGet}.
 * Returns OH_DRAWING_SUCCESS when the execution is successful;
 * When either cOuter or cInner is null, OH_DRAWING_ERROR_INVALID_PARAMETER is returned.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param cOuter Indicates the instance to apply its effects to the output of the 'inner' filter.
 * @param cInner Indicates the output as input for "outer" filters.
 * @return Returns the pointer to the <b>OH_Drawing_ImageFilter</b> object created.
 * @since 16
 * @version 1.0
 */
OH_Drawing_ImageFilter* OH_Drawing_ImageFilterCreateComposeImageFilter(
    OH_Drawing_ImageFilter* cOuter, OH_Drawing_ImageFilter* cInner);

/**
 * @brief Creates an <b>OH_Drawing_ImageFilter</b> object that applies the color filter to the input.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param OH_Drawing_ColorFilter Indicates the color filter that transforms the input image.
 * @param OH_Drawing_ImageFilter Indicates the input filter, or uses the source bitmap if this is null.
 * @return Returns the pointer to the <b>OH_Drawing_ImageFilter</b> object created.
 * @since 12
 * @version 1.0
 */
OH_Drawing_ImageFilter* OH_Drawing_ImageFilterCreateFromColorFilter(OH_Drawing_ColorFilter*, OH_Drawing_ImageFilter*);

/**
 * @brief Creates an <b>OH_Drawing_ImageFilter</b> object that applies the bitmap to the input.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param cBitmap Indicates the pointer to an <b>OH_Drawing_Bitmap</b> object.
 * @return Returns the pointer to the <b>OH_Drawing_ImageFilter</b> object created.
 * @since 16
 * @version 1.0
 */
OH_Drawing_ImageFilter* OH_Drawing_ImageFilterCreateFromBitmap(const OH_Drawing_Bitmap* cBitmap);

/**
 * @brief Creates an <b>OH_Drawing_ImageFilter</b> object that applies the bitmap with rect to the input.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param cBitmap Indicates the pointer to an <b>OH_Drawing_Bitmap</b> object.
 * @param cSrcRect Indicates the pointer to a src rect object.
 * @param cDstRect Indicates the pointer to a dst rect object.
 * @return Returns the pointer to the <b>OH_Drawing_ImageFilter</b> object created.
 * @since 16
 * @version 1.0
 */
OH_Drawing_ImageFilter* OH_Drawing_ImageFilterCreateFromBitmapWithRect(
    const OH_Drawing_Bitmap* cBitmap, const OH_Drawing_Rect* cSrcRect, const OH_Drawing_Rect* cDstRect);

/**
 * @brief Creates an <b>OH_Drawing_ImageFilter</b> object that applies the blend to the input.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param cBlendMode Indicates the pointer to an <b>OH_Drawing_BlendMode</b> object.
 * @param cBackground Indicates the background filter.
 * @param cForeground Indicates the foreground filter.
 * @return Returns the pointer to the <b>OH_Drawing_ImageFilter</b> object created.
 * @since 16
 * @version 1.0
 */
OH_Drawing_ImageFilter* OH_Drawing_ImageFilterCreateFromBlend(
    OH_Drawing_BlendMode cBlendMode, OH_Drawing_ImageFilter* cBackground, OH_Drawing_ImageFilter* cForeground);

/**
 * @brief Creates an <b>OH_Drawing_ImageFilter</b> object that instance with the provided x and y offset.
 *
 * This API generates an error code, you can view the value of the error code by using {@link OH_Drawing_ErrorCodeGet}.
 * Returns OH_DRAWING_SUCCESS when the execution is successful.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param dx Indicates the offset in the X direction.
 * @param dy Indicates the offset in the Y direction.
 * @param cInput Indicates the input image filter used to generate offset effects, or uses the source bitmap if this is
 * null.
 * @param cCropRect Indicates the rectangular object that defines the area to which the layer is applied. if the
 * rectangle is null, the entire image will be processed.
 * @return Returns the pointer to the <b>OH_Drawing_ImageFilter</b> object created.
 * @since 16
 * @version 1.0
 */
OH_Drawing_ImageFilter* OH_Drawing_ImageFilterCreateOffsetImageFilter(
    float dx, float dy, OH_Drawing_ImageFilter* cInput, OH_Drawing_Rect* cCropRect);

/**
 * @brief Creates an <b>OH_Drawing_ImageFilter</b> object that renders the contents of the input Shader.
 *
 * This API generates an error code, you can view the value of the error code by using {@link OH_Drawing_ErrorCodeGet}.
 * Returns OH_DRAWING_SUCCESS when the execution is successful;
 * Returns OH_DRAWING_ERROR_INVALID_PARAMETER when cShader is null.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param cShader Indicates the shader effect to be applied to the image.
 * @param cCropRect Indicates the rectangular object that defines the area to which the layer is applied. if the
 * rectangle is null, the entire image will be processed.
 * @return Returns the pointer to the <b>OH_Drawing_ImageFilter</b> object created.
 * @since 16
 * @version 1.0
 */
OH_Drawing_ImageFilter* OH_Drawing_ImageFilterCreateShaderImageFilter(
    OH_Drawing_ShaderEffect* cShader, OH_Drawing_Rect* cCropRect);

/**
 * @brief Destroys an <b>OH_Drawing_ImageFilter</b> object and reclaims the memory occupied by the object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param OH_Drawing_ImageFilter Indicates the pointer to an <b>OH_Drawing_ImageFilter</b> object.
 * @since 12
 * @version 1.0
 */
void OH_Drawing_ImageFilterDestroy(OH_Drawing_ImageFilter*);

#ifdef __cplusplus
}
#endif
/** @} */
#endif