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
#include "image_filter_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_image_filter.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_bitmap.h>

#include "common/log_common.h"

OH_Drawing_Pen* SetPen(uint32_t color, float width)
{
    OH_Drawing_Pen* cPen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetAntiAlias(cPen, true);
    OH_Drawing_PenSetColor(cPen, color);
    OH_Drawing_PenSetWidth(cPen, width);
    OH_Drawing_PenSetJoin(cPen, LINE_ROUND_JOIN);
    return cPen;
}

OH_Drawing_Path* setPath(float startX, float startY)
{
    OH_Drawing_Path* cPath = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(cPath, startX, startY);
    OH_Drawing_PathLineTo(cPath, startX + 50, startY); // 矩形宽度的一半
    OH_Drawing_PathLineTo(cPath, startX + 50, startY + 100);
    OH_Drawing_PathLineTo(cPath, startX, startY + 100);
    OH_Drawing_PathClose(cPath);
    return cPath;
}

void FunctionImageFilterCreateOffsetImageFilter::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    // 设置偏移量
    float dx = 15.0f; // x 方向偏移 15 像素
    float dy = 10.0f; // y 方向偏移 10 像素

    // 创建一个矩形，定义 offset 的应用区域
    OH_Drawing_Rect* cropRect = OH_Drawing_RectCreate(200, 100, 250, 200);

    // 创建偏移图像滤镜
    float blurSigmaX = 10.0f;
    float blurSigmaY = 10.0f;
    OH_Drawing_ImageFilter* inputFilter = OH_Drawing_ImageFilterCreateBlur(blurSigmaX, blurSigmaY, CLAMP, nullptr);

    OH_Drawing_ImageFilter* offsetFilter = OH_Drawing_ImageFilterCreateOffsetImageFilter(dx, dy, inputFilter, cropRect);
    // 检查滤镜是否创建成功
    if (offsetFilter == nullptr) {
        DRAWING_LOGE("ImageFilterCreateOffsetImageFilter::OnTestFunction: Failed to create render effect");
        OH_Drawing_ImageFilterDestroy(inputFilter);
        OH_Drawing_RectDestroy(cropRect);
        return;
    }

    // 创建画笔
    OH_Drawing_Pen* blackPen = SetPen(OH_Drawing_ColorSetArgb(0xFF, 0x00, 0x00, 0x00), 2); // 黑色
    OH_Drawing_Brush* redBrush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetColor(redBrush, OH_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00)); // 红色

    // 创建路径
    float startX = 50, startY = 100;
    OH_Drawing_Path* redPath = setPath(startX, startY);

    // 在画布上绘制原始矩形（红色）
    OH_Drawing_CanvasAttachBrush(canvas, redBrush);
    OH_Drawing_CanvasAttachPen(canvas, blackPen);
    OH_Drawing_CanvasDrawPath(canvas, redPath);

    // 应用偏移滤镜并绘制结果
    // 画一个同大小的矩形
    float startX2 = 200, startY2 = 100;
    OH_Drawing_Path* greenPath = setPath(startX2, startY2);

    // 给滤波器设置滤波器属性
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    OH_Drawing_FilterSetImageFilter(filter, offsetFilter);
    OH_Drawing_BrushSetFilter(redBrush, filter); // 对红色矩形应用偏移图像滤波器
    OH_Drawing_CanvasAttachBrush(canvas, redBrush);
    OH_Drawing_CanvasAttachPen(canvas, blackPen);
    OH_Drawing_CanvasDrawPath(canvas, greenPath);

    // 清理资源
    OH_Drawing_FilterDestroy(filter);
    OH_Drawing_PathDestroy(greenPath);
    OH_Drawing_PathDestroy(redPath);
    OH_Drawing_BrushDestroy(redBrush);
    OH_Drawing_PenDestroy(blackPen);
    OH_Drawing_ImageFilterDestroy(inputFilter);
    OH_Drawing_ImageFilterDestroy(offsetFilter);
    OH_Drawing_RectDestroy(cropRect);
}

void FunctionImageFilterCreateShaderImageFilter::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    // 红色的矩形通过绿色渲染的手段变成红色
    // 创建绿色的图像滤镜
    OH_Drawing_ShaderEffect* shaderEffect =
        OH_Drawing_ShaderEffectCreateColorShader(OH_Drawing_ColorSetArgb(0xFF, 0x00, 0xFF, 0x00));

    // 创建一个矩形，定义 Shader 的应用区域
    OH_Drawing_Rect* cropRect = OH_Drawing_RectCreate(200, 100, 250, 200);

    // 创建一个 RenderEffect
    OH_Drawing_ImageFilter* renderEffect = OH_Drawing_ImageFilterCreateShaderImageFilter(shaderEffect, cropRect);
    // 检查 RenderEffect 是否创建成功
    if (renderEffect == nullptr) {
        DRAWING_LOGE("ImageFilterCreateShaderImageFilter::OnTestFunction: Failed to create render effect");
        OH_Drawing_ShaderEffectDestroy(shaderEffect);
        OH_Drawing_RectDestroy(cropRect);
        return;
    }

    // 创建画笔
    OH_Drawing_Pen* blackPen = SetPen(OH_Drawing_ColorSetArgb(0xFF, 0x00, 0x00, 0x00), 2); // 黑色
    OH_Drawing_Brush* redBrush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetColor(redBrush, OH_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00)); // 红色

    // 创建路径
    float startX = 50, startY = 100;
    OH_Drawing_Path* redPath = setPath(startX, startY);

    // 画原始矩形（红色）
    OH_Drawing_CanvasAttachBrush(canvas, redBrush);
    OH_Drawing_CanvasAttachPen(canvas, blackPen);
    OH_Drawing_CanvasDrawPath(canvas, redPath);

    // 给滤波器设置滤波器属性
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    OH_Drawing_FilterSetImageFilter(filter, renderEffect);

    // 画一个同大小的矩形
    float startX2 = 200, startY2 = 100;
    OH_Drawing_Path* greenPath = setPath(startX2, startY2);

    OH_Drawing_BrushSetFilter(redBrush, filter); // 对红色矩形应用绿色图像滤波器
    OH_Drawing_CanvasAttachBrush(canvas, redBrush);
    OH_Drawing_CanvasAttachPen(canvas, blackPen);
    OH_Drawing_CanvasDrawPath(canvas, greenPath);

    // 清理资源
    OH_Drawing_FilterDestroy(filter);
    OH_Drawing_PenDestroy(blackPen);
    OH_Drawing_BrushDestroy(redBrush);
    OH_Drawing_PathDestroy(redPath);
    OH_Drawing_PathDestroy(greenPath);
    OH_Drawing_ShaderEffectDestroy(shaderEffect);
    OH_Drawing_RectDestroy(cropRect);
    OH_Drawing_ImageFilterDestroy(renderEffect);
}

void FunctionImageFilterCreateComposeImageFilter::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    // 红绿矩形分别通过颜色过滤器和红色过滤器展现不同的效果
    // 创建模糊滤波器
    float blurSigmaX = 10.0f;
    float blurSigmaY = 10.0f;
    OH_Drawing_ImageFilter* blurFilter = OH_Drawing_ImageFilterCreateBlur(blurSigmaX, blurSigmaY, CLAMP, nullptr);

    // 创建颜色滤波器以去掉红色
    float colorMatrix[20] = {
        0, 0, 0, 0, 0, // 红色通道的输出
        0, 1, 0, 0, 0, // 绿色通道的输出保持不变
        0, 0, 1, 0, 0, // 蓝色通道的输出保持不变
        0, 0, 0, 1, 0  // alpha 通道保持不变
    };
    OH_Drawing_ColorFilter* redRemovalFilter = OH_Drawing_ColorFilterCreateMatrix(colorMatrix);
    OH_Drawing_ImageFilter* colorFilter = OH_Drawing_ImageFilterCreateFromColorFilter(redRemovalFilter, nullptr);

    // 设置组合滤波器
    OH_Drawing_ImageFilter* composedImageFilter =
        OH_Drawing_ImageFilterCreateComposeImageFilter(colorFilter, blurFilter);
    if (composedImageFilter == nullptr) {
        DRAWING_LOGE("ImageFilterCreateComposeImageFilter::OnTestFunction: Failed to create composed filter");
        OH_Drawing_ImageFilterDestroy(blurFilter);
        OH_Drawing_ColorFilterDestroy(redRemovalFilter);
        OH_Drawing_ImageFilterDestroy(colorFilter);
        return;
    }
    // 创建画笔
    OH_Drawing_Pen* blackPen = SetPen(OH_Drawing_ColorSetArgb(0xFF, 0x00, 0x00, 0x00), 2); // 黑色
    OH_Drawing_Brush* redBrush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetColor(redBrush, OH_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00)); // 红色
    OH_Drawing_Brush* greenBrush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetColor(greenBrush, OH_Drawing_ColorSetArgb(0xFF, 0x00, 0xFF, 0x00)); // 绿色

    // 创建路径
    float startX = 50, startY = 50;
    OH_Drawing_Path* initialRedPath = setPath(startX, startY);
    OH_Drawing_Path* initialGreenPath = setPath(startX + 50, startY); // 绿色矩形的起始位置

    // 画原始矩形（红色和绿色）
    OH_Drawing_CanvasAttachBrush(canvas, redBrush);
    OH_Drawing_CanvasAttachPen(canvas, blackPen);
    OH_Drawing_CanvasDrawPath(canvas, initialRedPath);

    OH_Drawing_CanvasAttachBrush(canvas, greenBrush);
    OH_Drawing_CanvasDrawPath(canvas, initialGreenPath);

    // 给滤波器设置滤波器属性
    // 为了对比比较直观,需要对红绿色部分都应用组合滤波器
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    OH_Drawing_FilterSetImageFilter(filter, composedImageFilter);

    float startX2 = 200, startY2 = 50;
    OH_Drawing_Path* blurredRedPath = setPath(startX2, startY);
    OH_Drawing_BrushSetFilter(redBrush, filter); // 对红色部分应用组合滤波器
    OH_Drawing_CanvasAttachBrush(canvas, redBrush);
    OH_Drawing_CanvasAttachPen(canvas, blackPen);
    OH_Drawing_CanvasDrawPath(canvas, blurredRedPath);

    OH_Drawing_Path* unchangedGreenPath = setPath(startX2 + 50, startY); // 绿色矩形的起始位置
    OH_Drawing_BrushSetFilter(greenBrush, filter);                       // 对绿色部分应用组合滤波器
    OH_Drawing_CanvasAttachBrush(canvas, greenBrush);
    OH_Drawing_CanvasDrawPath(canvas, unchangedGreenPath); // 绿色部分保持不变

    // 清理资源
    OH_Drawing_ImageFilterDestroy(blurFilter);
    OH_Drawing_ColorFilterDestroy(redRemovalFilter);
    OH_Drawing_ImageFilterDestroy(colorFilter);
    OH_Drawing_ImageFilterDestroy(composedImageFilter);
    OH_Drawing_FilterDestroy(filter);
    OH_Drawing_PenDestroy(blackPen);
    OH_Drawing_BrushDestroy(redBrush);
    OH_Drawing_BrushDestroy(greenBrush);
    OH_Drawing_PathDestroy(initialRedPath);
    OH_Drawing_PathDestroy(initialGreenPath);
    OH_Drawing_PathDestroy(blurredRedPath);
    OH_Drawing_PathDestroy(unchangedGreenPath);
}

void FunctionImageFilterCreateFromBitmap::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    // 1. 创建ImageFilter过滤器
    OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreate();
    OH_Drawing_BitmapFormat format = { COLOR_FORMAT_RGB_565, ALPHA_FORMAT_PREMUL };
    OH_Drawing_BitmapBuild(bitmap, 100, 100, &format); // 100, 100 宽高
    OH_Drawing_ImageFilter* imageFilter = OH_Drawing_ImageFilterCreateFromBitmap(bitmap);
    
    // 2. 使用未设置过滤器的笔刷，画一个长宽100的矩形
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetColor(brush, OH_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00)); // 红色
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_Rect* rect1 = OH_Drawing_RectCreate(400, 400, 500, 500); // 400, 400, 500, 500 矩形参数
    OH_Drawing_CanvasDrawRect(canvas, rect1);
    OH_Drawing_CanvasDetachBrush(canvas);
    
    // 3. 将过滤器应用到笔刷上，随后绘制，看下实际效果，发现绘制位置等替换成bitmap的了
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    OH_Drawing_FilterSetImageFilter(filter, imageFilter);
    OH_Drawing_BrushSetFilter(brush, filter);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_Rect* rect2 = OH_Drawing_RectCreate(200, 200, 300, 300); // 200, 200, 300, 300 矩形参数
    OH_Drawing_CanvasDrawRect(canvas, rect2);
    
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_RectDestroy(rect2);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_BrushDestroy(brush);
    OH_Drawing_ImageFilterDestroy(imageFilter);
    OH_Drawing_BitmapDestroy(bitmap);
}

void FunctionImageFilterCreateFromBitmapWithRect::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    // 1. 创建ImageFilter过滤器
    OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreate();
    OH_Drawing_BitmapFormat format = { COLOR_FORMAT_RGB_565, ALPHA_FORMAT_PREMUL };
    OH_Drawing_BitmapBuild(bitmap, 100, 100, &format); // 100, 100 宽高
    
    // 源矩形：从原始图像bitmap.image中选择的一部分（例如，红色区域）。
    OH_Drawing_Rect* srcRect = OH_Drawing_RectCreate(10, 10, 80, 80); // 10, 10, 80, 80 矩形参数
    // 目标矩形：决定了如何在画布上放置这部分图像
    OH_Drawing_Rect* dstRect = OH_Drawing_RectCreate(200, 200, 400, 400); // 200, 200, 400, 400 矩形参数
    OH_Drawing_ImageFilter* imageFilter = OH_Drawing_ImageFilterCreateFromBitmapWithRect(bitmap, srcRect, dstRect);
    
    // 2. 创建笔刷，准备绘制矩形
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    // 没有应用filter，绘制出来的应该是红色，而且绘制到指定位置
    OH_Drawing_BrushSetColor(brush, OH_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00)); // 红色
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRect(canvas, srcRect);
    OH_Drawing_CanvasDetachBrush(canvas);
    
    // 3. 将过滤器应用到笔刷上，随后绘制，看下实际效果，发现绘制位置等替换成bitmap的了
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    OH_Drawing_FilterSetImageFilter(filter, imageFilter);
    OH_Drawing_BrushSetFilter(brush, filter);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRect(canvas, dstRect);
    
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_BrushDestroy(brush);
    OH_Drawing_ImageFilterDestroy(imageFilter);
    OH_Drawing_RectDestroy(srcRect);
    OH_Drawing_RectDestroy(dstRect);
    OH_Drawing_BitmapDestroy(bitmap);
}

void FunctionImageFilterCreateFromBlend::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    // 1. 创建ImageFilter过滤器
    OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreate();
    OH_Drawing_BitmapFormat format = { COLOR_FORMAT_RGB_565, ALPHA_FORMAT_PREMUL };
    OH_Drawing_BitmapBuild(bitmap, 100, 100, &format); // 100, 100 宽高
    
    // 源矩形：从原始图像bitmap.image中选择的一部分。
    OH_Drawing_Rect* srcRect = OH_Drawing_RectCreate(10, 10, 80, 80); // 10, 10, 80, 80 矩形参数
    // 目标矩形：决定了如何在画布上放置这部分图像
    OH_Drawing_Rect* dstRect1 = OH_Drawing_RectCreate(200, 200, 400, 400); // 200, 200, 400, 400 矩形参数
    OH_Drawing_Rect* dstRect2 = OH_Drawing_RectCreate(300, 300, 400, 400); // 300, 300, 400, 400 矩形参数
    OH_Drawing_ImageFilter* cBackgroundFilter = OH_Drawing_ImageFilterCreateFromBitmapWithRect(bitmap, srcRect, dstRect1);
    OH_Drawing_ImageFilter* cForegroundFilter = OH_Drawing_ImageFilterCreateFromBitmapWithRect(bitmap, srcRect, dstRect2);
    OH_Drawing_ImageFilter* blendFilter = OH_Drawing_ImageFilterCreateFromBlend(OH_Drawing_BlendMode::BLEND_MODE_SRC_IN, cBackgroundFilter, cForegroundFilter);
    
    // 2. 创建笔刷，准备绘制矩形
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    // 没有应用filter，绘制出来的应该是红色，而且绘制到指定位置
    OH_Drawing_BrushSetColor(brush, OH_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00)); // 红色
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRect(canvas, srcRect);
    OH_Drawing_CanvasDetachBrush(canvas);

    // 3. 将过滤器应用到笔刷上，随后绘制，看下实际效果，发现绘制位置等替换成bitmap的了
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    OH_Drawing_FilterSetImageFilter(filter, blendFilter);
    OH_Drawing_BrushSetFilter(brush, filter);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRect(canvas, dstRect2);
    OH_Drawing_CanvasDetachBrush(canvas);

    OH_Drawing_BrushDestroy(brush);
    OH_Drawing_ImageFilterDestroy(blendFilter);
    OH_Drawing_RectDestroy(srcRect);
    OH_Drawing_RectDestroy(dstRect1);
    OH_Drawing_RectDestroy(dstRect2);
    OH_Drawing_BitmapDestroy(bitmap);  
    OH_Drawing_ImageFilterDestroy(cBackgroundFilter);
    OH_Drawing_ImageFilterDestroy(cForegroundFilter);
}