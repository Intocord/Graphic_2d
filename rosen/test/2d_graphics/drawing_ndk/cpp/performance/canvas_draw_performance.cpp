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

#include "performance/canvas_draw_performance.h"

#include <native_drawing/drawing_bitmap.h>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_text_blob.h>

#include "performance/performance.h"

// 超多点绘制性能-OH_Drawing_CanvasDrawPoints attach pen and brush
// 超多点绘制性能-OH_Drawing_CanvasDrawPoints attach pen
// 超多点绘制性能-OH_Drawing_CanvasDrawPoints attach brush
void PerformanceDrawPoints::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    performance_->AttachWithType(canvas, attachType_);
    brush_ = performance_->GetBrush();
    OH_Drawing_BrushSetAntiAlias(brush_, false);
    OH_Drawing_BrushSetFilter(brush_, nullptr);
    OH_Drawing_CanvasAttachBrush(canvas, brush_);
    int pointCount = 100;
    int interval = 4;
    OH_Drawing_Point2D pts[pointCount];
    for (int i = 0; i < testCount_; i++) {
        for (int j = 0; j < pointCount; j++) {
            pts[j].x = interval * j;
            pts[j].y = interval * i;
        }
        OH_Drawing_CanvasDrawPoints(canvas, POINT_MODE_POINTS, pointCount, pts);
    }
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
}
// 超大折线段绘制性能-OH_Drawing_Path attach pen and brush
// 超大折线段绘制性能-OH_Drawing_Path attach pen
// 超大折线段绘制性能-OH_Drawing_Path attach brush
void PerformanceDrawBrokenLine::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    performance_->AttachWithType(canvas, attachType_);
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(path, 0, 0);
    int numLines = 200;
    int lineHeight = 10;
    int lineSpacing = 10;
    int currentX = 0;
    int currentY = 0;
    // Line direction sign
    int isUp = true;
    int interval = 2;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_PathMoveTo(path, 0, interval * i);
        currentX = 0;
        currentY = interval * i;
        for (int j = 0; j < numLines; j++) {
            if (isUp) {
                currentY += lineHeight;
            } else {
                currentY -= lineHeight;
            }
            // Switch the direction of the polyline
            isUp = !isUp;
            currentX += lineSpacing;
            OH_Drawing_PathLineTo(path, currentX, currentY);
        }
    }
    OH_Drawing_CanvasDrawPath(canvas, path);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
}
// 超大曲线段绘制性能-OH_Drawing_Path attach pen and brush
// 超大曲线段绘制性能-OH_Drawing_Path attach pen
// 超大曲线段绘制性能-OH_Drawing_Path attach brush
void PerformanceDrawCurveLine::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    performance_->AttachWithType(canvas, attachType_);
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    int drawCount = 10;
    float xInterval = 20;
    float yInterval = 30;
    for (int i = 0; i < drawCount; i++) {
        for (int j = 0; j < drawCount; j++) {
            float left = xInterval * j;
            float top = yInterval * i;
            float right = xInterval + xInterval * j;
            float bottom = yInterval + yInterval * i;
            OH_Drawing_Rect* rect = OH_Drawing_RectCreate(left, top, right, bottom);
            OH_Drawing_CanvasDrawOval(canvas, rect);
            OH_Drawing_PathMoveTo(path, xInterval * j, yInterval * i);
            OH_Drawing_PathRQuadTo(path, xInterval * j, yInterval * i, xInterval * j + xInterval, yInterval * i);
            OH_Drawing_CanvasDrawPath(canvas, path);
        }
        OH_Drawing_PathMoveTo(path, 0, yInterval * i);
    }
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
}
// 超大矩形组绘制性能-OH_Drawing_CanvasDrawRegion attach pen and brush
// 超大矩形组绘制性能-OH_Drawing_CanvasDrawRegion attach pen
// 超大矩形组绘制性能-OH_Drawing_CanvasDrawRegion attach brush
void PerformanceDrawRegion::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    performance_->AttachWithType(canvas, attachType_);
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    int drawCount = 100;
    float xInterval = 10;
    float yInterval = 15;
    float width = 20;
    float height = 30;
    for (int i = 0; i < testCount_; i++) {
        for (int j = 0; j < drawCount; j++) {
            float left = xInterval * j;
            float top = yInterval * i;
            float right = width + xInterval * j;
            float bottom = height + yInterval * i;
            float xRad = 5;
            float yRad = 5;
            OH_Drawing_CanvasDrawRegion(canvas, region);
            OH_Drawing_Rect* rect = OH_Drawing_RectCreate(left, top, right, bottom);
            OH_Drawing_RoundRect* roundRect = OH_Drawing_RoundRectCreate(rect, xRad, yRad);
            int even = 2;
            if (j % even) {
                OH_Drawing_CanvasDrawRect(canvas, rect);
                OH_Drawing_RectDestroy(rect);
            } else {
                OH_Drawing_CanvasDrawRoundRect(canvas, roundRect);
                OH_Drawing_RoundRectDestroy(roundRect);
            }
        }
    }
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
}
// 超大位图绘制性能-OH_Drawing_CanvasDrawBitmap attach pen and brush
// 超大位图绘制性能-OH_Drawing_CanvasDrawBitmap attach pen
// 超大位图绘制性能-OH_Drawing_CanvasDrawBitmap attach brush
void PerformanceDrawBitMap::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    performance_->AttachWithType(canvas, attachType_);
    int32_t imageWidth = 1920 * 4;  // 1920, 4 for test
    int32_t imageHeight = 1080 * 2; // 1080, 2 for test
    OH_Drawing_Image_Info imageInfo { imageWidth, imageHeight, COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE };
    char* pixels = static_cast<char*>(malloc(imageWidth * imageHeight * 4)); // 4 for test
    if (pixels == nullptr) {
        return;
    }
    for (int i = 0; i < imageWidth * imageHeight; i++) {
        ((uint32_t*)pixels)[i] = 0xFF0000FF;
    }
    OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreateFromPixels(&imageInfo, pixels, imageWidth * 4); // 4 for test
    int drawCount = 20;
    for (int i = 0; i < drawCount; i++) {
        OH_Drawing_CanvasDrawBitmap(canvas, bitmap, i, i);
    }
    OH_Drawing_BitmapDestroy(bitmap);
    free(pixels);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
}
// 超大位图绘制性能-OH_Drawing_CanvasDrawBitmapRect attach pen and brush
// 超大位图绘制性能-OH_Drawing_CanvasDrawBitmapRect attach pen
// 超大位图绘制性能-OH_Drawing_CanvasDrawBitmapRect attach brush
void PerformanceDrawBitMapRect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    performance_->AttachWithType(canvas, attachType_);
    const int32_t itemWidth = 100;
    const int32_t itemHeight = 100;
    int32_t imageWidth = 1920 * 4;  // 1920, 4 for test
    int32_t imageHeight = 1080 * 2; // 1080, 2 for test
    OH_Drawing_Image_Info imageInfo { imageWidth, imageHeight, COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE };
    char* pixels = static_cast<char*>(malloc(imageWidth * imageHeight * 4));
    if (pixels == nullptr) {
        return;
    }
    for (int i = 0; i < imageWidth * imageHeight; i++) {
        ((uint32_t*)pixels)[i] = 0xFF0000FF;
    }
    OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreateFromPixels(&imageInfo, pixels, imageWidth * 4); // 4 for test
    OH_Drawing_SamplingOptions* samplingOptions =
        OH_Drawing_SamplingOptionsCreate(FILTER_MODE_NEAREST, MIPMAP_MODE_NEAREST);
    OH_Drawing_Rect* bitMapSrc = OH_Drawing_RectCreate(0, 0, itemWidth, itemHeight);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Rect* bitMapDst = OH_Drawing_RectCreate(itemWidth, 0, itemWidth * 2, itemHeight + i); // 2 for test
        OH_Drawing_CanvasDrawBitmapRect(canvas, bitmap, bitMapSrc, bitMapDst, samplingOptions);
        OH_Drawing_RectDestroy(bitMapDst);
    }
    OH_Drawing_RectDestroy(bitMapSrc);
    OH_Drawing_BitmapDestroy(bitmap);
    OH_Drawing_SamplingOptionsDestroy(samplingOptions);

    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
}
// 超大图片绘制性能 attach pen and brush
// 超大图片绘制性能 attach pen
// 超大图片绘制性能 attach brush
void PerformanceDrawImage::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    performance_->AttachWithType(canvas, attachType_);
    const int32_t itemWidth = 100;
    const int32_t itemHeight = 100;
    int32_t imageWidth = 1920 * 4;  // 1920, 4 for test
    int32_t imageHeight = 1080 * 2; // 1080, 2 for test
    OH_Drawing_Image_Info imageInfo { imageWidth, imageHeight, COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE };
    char* pixels = static_cast<char*>(malloc(imageWidth * imageHeight * 4)); // 4 for test
    if (pixels == nullptr) {
        return;
    }
    for (int i = 0; i < imageWidth * imageHeight; i++) {
        ((uint32_t*)pixels)[i] = 0xFF0000FF;
    }
    OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreateFromPixels(&imageInfo, pixels, imageWidth * 4);
    OH_Drawing_SamplingOptions* samplingOptions =
        OH_Drawing_SamplingOptionsCreate(FILTER_MODE_NEAREST, MIPMAP_MODE_NEAREST);
    OH_Drawing_Image* image = OH_Drawing_ImageCreate();
    OH_Drawing_ImageBuildFromBitmap(image, bitmap);
    OH_Drawing_Rect* imageRectSrc = OH_Drawing_RectCreate(0, 0, itemWidth, itemHeight);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Rect* imageRectDst =
            OH_Drawing_RectCreate(itemWidth, itemHeight, itemWidth + 100, itemHeight + i); // 100 for test
        OH_Drawing_Rect* imageRect =
            OH_Drawing_RectCreate(itemWidth * 3, itemHeight, itemWidth * 3 + 100, itemHeight + i); // 3, 100 for test
        OH_Drawing_CanvasDrawImageRectWithSrc(
            canvas, image, imageRectSrc, imageRectDst, samplingOptions, STRICT_SRC_RECT_CONSTRAINT);
        OH_Drawing_CanvasDrawImageRect(canvas, image, imageRect, samplingOptions);
        OH_Drawing_RectDestroy(imageRect);
        OH_Drawing_RectDestroy(imageRectDst);
    }
    OH_Drawing_RectDestroy(imageRectSrc);
    OH_Drawing_BitmapDestroy(bitmap);
    OH_Drawing_SamplingOptionsDestroy(samplingOptions);

    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
}

// 超大源绘制性能-OH_Drawing_CanvasDrawPixelMapRect attach pen and brush
// 超大源绘制性能-OH_Drawing_CanvasDrawPixelMapRect attach pen
// 超大源绘制性能-OH_Drawing_CanvasDrawPixelMapRect attach brush
void PerformanceDrawPixelMap::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    performance_->AttachWithType(canvas, attachType_);
    const int32_t itemWidth = 100;
    const int32_t itemHeight = 100;
    OH_Pixelmap_InitializationOptions* createOps = nullptr;
    auto ret = OH_PixelmapInitializationOptions_Create(&createOps);
    int32_t imageWidth = 100;
    int32_t imageHeight = 100;
    OH_PixelmapInitializationOptions_SetWidth(createOps, imageWidth);
    OH_PixelmapInitializationOptions_SetHeight(createOps, imageHeight);
    OH_PixelmapInitializationOptions_SetPixelFormat(createOps, 3);    // 3 is RGBA fromat
    OH_PixelmapInitializationOptions_SetSrcPixelFormat(createOps, 3); // 3 is RGBA fromat
    OH_PixelmapInitializationOptions_SetAlphaType(createOps, 2);      // 2 is ALPHA_FORMAT_PREMUL
    size_t bufferSize = imageWidth * imageHeight * 4;                 // 4 for test
    void* bitmapAddr = malloc(bufferSize);
    if (bitmapAddr == nullptr) {
        return;
    }
    for (int i = 0; i < imageWidth * imageHeight; i++) {
        ((uint32_t*)bitmapAddr)[i] = DRAW_COLORBLUE;
    }
    OH_PixelmapNative* pixelMapNative = nullptr;
    OH_Drawing_SamplingOptions* samplingOptions =
        OH_Drawing_SamplingOptionsCreate(FILTER_MODE_NEAREST, MIPMAP_MODE_NEAREST);
    ret = OH_PixelmapNative_CreatePixelmap((uint8_t*)bitmapAddr, bufferSize, createOps, &pixelMapNative);
    OH_Drawing_PixelMap* pixelMap = OH_Drawing_PixelMapGetFromOhPixelMapNative(pixelMapNative);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Rect* dst = OH_Drawing_RectCreate(itemWidth * 3, 0, itemWidth * 8, itemHeight + i); // 3, 8 for test
        OH_Drawing_CanvasDrawPixelMapRect(canvas, pixelMap, nullptr, dst, samplingOptions);
        OH_Drawing_RectDestroy(dst);
    }
    OH_Drawing_SamplingOptionsDestroy(samplingOptions);
    OH_PixelmapNative_Release(pixelMapNative);
    free(bitmapAddr);
    OH_PixelmapInitializationOptions_Release(createOps);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
}