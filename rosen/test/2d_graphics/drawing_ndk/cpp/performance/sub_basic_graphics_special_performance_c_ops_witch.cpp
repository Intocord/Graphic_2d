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

#include "sub_basic_graphics_special_performance_c_ops_witch.h"

#include <cstdint>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_mask_filter.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_region.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_text_blob.h>
#include "common/drawing_type.h"
#include "native_drawing/drawing_error_code.h"
#include "native_drawing/drawing_shadow_layer.h"
#include "native_drawing/drawing_pixel_map.h"
#include "test_common.h"
#include "hilog/log.h"
#include "common/log_common.h"
#include "performance.h"

void SubBasicGraphicsSpecialPerformanceCOpsWitchOnTestPerformance(OH_Drawing_Canvas* canvas, DrawingType drawingType, int32_t testCount)
{
     DRAWING_LOGI("SubBasicGraphicsSpecialPerformanceCOpsWitch OnTestPerformance");
    const int32_t itemWidth = 100;  // 256 绘图表面的宽度
    const int32_t itemHeight = 100; // 256 绘图表面的高度
    // 只能用gpu来画，用cpu会闪退
    const int32_t width = 256;  // 256 绘图表面的宽度
    const int32_t height = 256; // 256 绘图表面的高度
    if (!canvas) {
        
         DRAWING_LOGE("SubBasicGraphicsSpecialPerformanceCOpsWitch OnTestPerformance canvas ==nullptr");
        return;
    }
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    SET_PEN_AND_BRUSH_EFFECT;
    //画线
    
     ErrorCheck();
    //画path
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(path, itemWidth*2, itemHeight);
    OH_Drawing_PathLineTo (path , itemWidth*2 + 50, itemHeight + 50 );
    OH_Drawing_PathAddRect(path, itemWidth*2 + 50, itemHeight + 50 , itemWidth*2 + 80, itemHeight + 90, PATH_DIRECTION_CCW);
    
     ErrorCheck();
    //创建pixmap
    OH_Pixelmap_InitializationOptions *createOps = nullptr;
    auto ret = OH_PixelmapInitializationOptions_Create(&createOps);
    if (ret != IMAGE_SUCCESS || !createOps) {
        DRAWING_LOGE("SubBasicGraphicsSpecialPerformanceCOpsWitch:: OH_PixelmapInitializationOptions_Create failed %{public}d", ret);
        return;
    }
    int32_t imageWidth = 100;
    int32_t imageHeight = 100;
    OH_PixelmapInitializationOptions_SetWidth(createOps, imageWidth);
    OH_PixelmapInitializationOptions_SetHeight(createOps, imageHeight);
    OH_PixelmapInitializationOptions_SetPixelFormat(createOps, 3); // 3 is RGBA fromat
    OH_PixelmapInitializationOptions_SetSrcPixelFormat(createOps, 3); // 3 is RGBA fromat
    OH_PixelmapInitializationOptions_SetAlphaType(createOps, 2); // 2 is ALPHA_FORMAT_PREMUL

    size_t bufferSize = imageWidth * imageHeight * 4;

    void* bitmapAddr = malloc(bufferSize);
    for (int i = 0; i < imageWidth * imageHeight; i++) {
        ((uint32_t *)bitmapAddr)[i] = 0xFF00FF00;
    }
    ErrorCheck();
    OH_PixelmapNative *pixelMapNative = nullptr;
    OH_Drawing_Rect* dst = OH_Drawing_RectCreate(itemWidth*3, itemHeight, itemWidth*3 + imageWidth, itemHeight + imageHeight);
    OH_Drawing_SamplingOptions* samplingOptions = OH_Drawing_SamplingOptionsCreate(FILTER_MODE_NEAREST, MIPMAP_MODE_NEAREST);
    ret = OH_PixelmapNative_CreatePixelmap((uint8_t *)bitmapAddr, bufferSize, createOps, &pixelMapNative);
     OH_Drawing_PixelMap* pixelMap = OH_Drawing_PixelMapGetFromOhPixelMapNative(pixelMapNative);

     ErrorCheck();
    //画region，region目前不支持左上点大约右下点的情况
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    ErrorCheck();
    OH_Drawing_Rect* regionRect = OH_Drawing_RectCreate(itemWidth *4, itemHeight, itemWidth *4 +70, itemHeight + 70);
    ErrorCheck();
    OH_Drawing_RegionSetRect(region, regionRect);
    ErrorCheck();

   //画点
    int32_t pointCount = 3;
    OH_Drawing_Point2D point2D[] = {{itemWidth + itemWidth*4, itemHeight + 40}, 
        {itemWidth + itemWidth*4 +5, itemHeight + 46}, {itemWidth + itemWidth*4 +8, itemHeight + 68}};
   
    
    //画bitmap
    OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreate();
    OH_Drawing_BitmapFormat bitmapFormat { COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_PREMUL };
    OH_Drawing_BitmapBuild(bitmap, itemWidth, itemHeight, &bitmapFormat);
    
    //画bitmaprect 第二行1
    OH_Drawing_Rect* bitMapSrc = OH_Drawing_RectCreate(0, 0, itemWidth, itemHeight);
    OH_Drawing_Rect* bitMapDst = OH_Drawing_RectCreate(itemWidth , itemHeight*2, itemWidth*2, itemHeight*2 + 100);
    
    //画rect 
    OH_Drawing_Rect* canvasRect = OH_Drawing_RectCreate(itemWidth *2, itemHeight*2 + 20, itemWidth *2 + 30, itemHeight*2 + 50);
   
    //画圆
    OH_Drawing_Point* point = OH_Drawing_PointCreate(itemWidth *3 +10, itemHeight* 2 + 30);
    
    
    OH_Drawing_Rect* ovalRect = OH_Drawing_RectCreate(itemWidth *4, itemHeight*2+10,
        itemWidth *4 +50, itemHeight*2 +80);
    
    //画弧
    OH_Drawing_Rect* arcRect = OH_Drawing_RectCreate(itemWidth *5, itemHeight *2 +10,
        itemWidth *5 +50, itemHeight *2 +100);
 
// 画带边角的rect
    OH_Drawing_Rect* roundRectRect = OH_Drawing_RectCreate(itemWidth*6, itemHeight*2 +10,
        itemWidth*6 + 50, itemHeight*2 +60);
    OH_Drawing_RoundRect* roundRect = OH_Drawing_RoundRectCreate(roundRectRect, 5, 10);
    
// 画textblob 第三行
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    OH_Drawing_FontSetTextSize(font, 18);
    OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString("font test你好 @", font, TEXT_ENCODING_UTF8);

//画阴影
    OH_Drawing_Path* shadowPath = OH_Drawing_PathCreate();
    OH_Drawing_PathArcTo(shadowPath, 0, 0, 10, 10, 0, 1.8);
   
    
    OH_Drawing_Image* image = OH_Drawing_ImageCreate();
    OH_Drawing_ImageBuildFromBitmap(image, bitmap);
    OH_Drawing_Rect *imageRectSrc = OH_Drawing_RectCreate(0, 0, 100, 100);
    OH_Drawing_Rect *imageRectDst = OH_Drawing_RectCreate(itemWidth *2, itemHeight*3, itemWidth *2 + 100, itemHeight*3+100);
   
//
    OH_Drawing_Rect *imageRect = OH_Drawing_RectCreate(itemWidth *3, itemHeight*3 , itemWidth *3 + 100, itemHeight*3 + 100);
    
    
    OH_Drawing_Font* titleFont = OH_Drawing_FontCreate();
    OH_Drawing_FontSetTextSize(titleFont, 12);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    if (drawingType == DrawingTypeAttachBoth) {
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString("pen &&brush", titleFont, TEXT_ENCODING_UTF8);
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, 300 , 600);
        OH_Drawing_TextBlobDestroy(textBlob);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
        OH_Drawing_CanvasAttachPen(canvas, pen);
    } else if (drawingType == DrawingTypeAttachPen) {
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString("pen", titleFont, TEXT_ENCODING_UTF8);
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, 300 , 600);
        OH_Drawing_TextBlobDestroy(textBlob);
        OH_Drawing_CanvasAttachPen(canvas, pen);
    } else if (drawingType == DrawingTypeAttachBrush) {
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString("brush", titleFont, TEXT_ENCODING_UTF8);
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, 300 , 600);
        OH_Drawing_TextBlobDestroy(textBlob);
        OH_Drawing_CanvasDetachPen(canvas);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
    }
    OH_Drawing_FontDestroy(titleFont);
    for (int i = 0; i < testCount; i++) {
        OH_Drawing_CanvasDrawLine(canvas, itemWidth, itemHeight, itemWidth + 30, itemHeight + 70);
        OH_Drawing_CanvasDrawPath(canvas, path);
        OH_Drawing_CanvasDrawPixelMapRect(canvas, pixelMap, nullptr, dst, samplingOptions);
        OH_Drawing_CanvasDrawRegion(canvas, region);
        OH_Drawing_CanvasDrawPoints(canvas, POINT_MODE_POINTS, pointCount, point2D);
        OH_Drawing_CanvasDrawBitmap(canvas, bitmap, itemWidth*6, itemHeight);
        OH_Drawing_CanvasDrawBitmapRect(canvas, bitmap, bitMapSrc, bitMapDst, samplingOptions);
        OH_Drawing_CanvasDrawRect(canvas, canvasRect);
        OH_Drawing_CanvasDrawCircle(canvas, point, 10);
        OH_Drawing_CanvasDrawOval(canvas, ovalRect);
        OH_Drawing_CanvasDrawArc(canvas, arcRect, 0, 1.8);
        OH_Drawing_CanvasDrawRoundRect(canvas, roundRect);
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, itemWidth, itemHeight*3 +50);
        OH_Drawing_CanvasDrawShadow(
        canvas, shadowPath, {5, 6, 7},  {1, 2, 3}, 5,
        0xFF0000FF, 0xFFFF00FF, SHADOW_FLAGS_NONE);
         OH_Drawing_CanvasDrawImageRectWithSrc(canvas, image, imageRectSrc, imageRectDst,
        samplingOptions, STRICT_SRC_RECT_CONSTRAINT);
        OH_Drawing_CanvasDrawImageRect(canvas, image, imageRect, samplingOptions);
    }
    DESTROY_EFFECT;
     OH_Drawing_RectDestroy(imageRect);
    OH_Drawing_RectDestroy(imageRectDst);
    OH_Drawing_RectDestroy(imageRectSrc);
    OH_Drawing_PathDestroy(shadowPath);
    OH_Drawing_FontDestroy(font);
    OH_Drawing_TextBlobDestroy(textBlob);
    OH_Drawing_RoundRectDestroy(roundRect);
    OH_Drawing_RectDestroy(roundRectRect);
    OH_Drawing_RectDestroy(arcRect);
    OH_Drawing_RectDestroy(ovalRect);
    OH_Drawing_PointDestroy(point);
    OH_Drawing_RectDestroy(canvasRect);
    OH_Drawing_RectDestroy(bitMapDst);
    OH_Drawing_RectDestroy(bitMapSrc);
        OH_Drawing_BitmapDestroy(bitmap);
    OH_Drawing_RectDestroy(regionRect);
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_RectDestroy(dst);
    OH_Drawing_SamplingOptionsDestroy(samplingOptions);
    OH_PixelmapNative_Release(pixelMapNative);
    free(bitmapAddr);
    OH_PixelmapInitializationOptions_Release(createOps);
    OH_Drawing_PathDestroy(path);
    
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_BrushDestroy(brush);
}

void SubBasicGraphicsSpecialPerformanceCOpsWitch::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    SubBasicGraphicsSpecialPerformanceCOpsWitchOnTestPerformance(canvas, DrawingTypeAttachBoth, testCount_);
}

void SubBasicGraphicsSpecialPerformanceCOpsWitchPen::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    SubBasicGraphicsSpecialPerformanceCOpsWitchOnTestPerformance(canvas, DrawingTypeAttachPen, testCount_);
}

void SubBasicGraphicsSpecialPerformanceCOpsWitchBrush::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    SubBasicGraphicsSpecialPerformanceCOpsWitchOnTestPerformance(canvas, DrawingTypeAttachBrush, testCount_);
}

void SubBasicGraphicsSpecialPerformanceCLineAndPathOnTestPerformance(OH_Drawing_Canvas* canvas, DrawingType drawingType, int32_t testCount)
{
     DRAWING_LOGI("SubBasicGraphicsSpecialPerformanceCOpsWitch OnTestPerformance");
    const int32_t itemWidth = 100;  // 256 绘图表面的宽度
    const int32_t itemHeight = 100; // 256 绘图表面的高度
    // 只能用gpu来画，用cpu会闪退
    if (!canvas) {
         DRAWING_LOGE("SubBasicGraphicsSpecialPerformanceCOpsWitch OnTestPerformance canvas ==nullptr");
        return;
    }
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    
   
    
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    SET_PEN_AND_BRUSH_EFFECT;
    
    OH_Drawing_BrushSetFilter(brush, filter );
    
    OH_Drawing_Font* titleFont = OH_Drawing_FontCreate();
    OH_Drawing_FontSetTextSize(titleFont, 12);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    if (drawingType == DrawingTypeAttachBoth) {
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString("pen &&brush", titleFont, TEXT_ENCODING_UTF8);
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, 300 , 600);
        OH_Drawing_TextBlobDestroy(textBlob);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
        OH_Drawing_CanvasAttachPen(canvas, pen);
    } else if (drawingType == DrawingTypeAttachPen) {
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString("pen", titleFont, TEXT_ENCODING_UTF8);
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, 300 , 600);
        OH_Drawing_TextBlobDestroy(textBlob);
        OH_Drawing_CanvasAttachPen(canvas, pen);
    } else if (drawingType == DrawingTypeAttachBrush) {
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString("brush", titleFont, TEXT_ENCODING_UTF8);
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, 300 , 600);
        OH_Drawing_TextBlobDestroy(textBlob);
        OH_Drawing_CanvasDetachPen(canvas);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
    }
    OH_Drawing_FontDestroy(titleFont);
    ErrorCheck();
    //画path
    
    int32_t x = 100;
    int32_t y = 100;
    
    for (int i = 0; i < testCount; i++) {
        OH_Drawing_Path* path = OH_Drawing_PathCreate();
        OH_Drawing_CanvasDrawLine(canvas, x, y, x + 10, y + 10);
        OH_Drawing_PathMoveTo(path, x, y);
        OH_Drawing_PathLineTo (path , x + 60, y );
        OH_Drawing_CanvasDrawPath(canvas, path); 
        OH_Drawing_PathQuadTo (path , x+ 30, y +10, x +60, y );
        OH_Drawing_CanvasDrawPath(canvas, path);
        OH_Drawing_PathCubicTo(path, x + 30, y +3, x + 40, y +50, x + 120, y);
        OH_Drawing_CanvasDrawPath(canvas, path);
        OH_Drawing_PathDestroy(path);
        x += 15;
        if (x >600) {
            x = 100;
            y += 15;
        }
    }
    DESTROY_EFFECT;
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_BrushDestroy(brush);
}

void SubBasicGraphicsSpecialPerformanceCLineAndPath::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    SubBasicGraphicsSpecialPerformanceCLineAndPathOnTestPerformance(canvas,DrawingTypeAttachBoth,testCount_);   
}

void SubBasicGraphicsSpecialPerformanceCLineAndPathPen::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    SubBasicGraphicsSpecialPerformanceCLineAndPathOnTestPerformance(canvas,DrawingTypeAttachPen,testCount_);   
}

void SubBasicGraphicsSpecialPerformanceCLineAndPathBrush::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    SubBasicGraphicsSpecialPerformanceCLineAndPathOnTestPerformance(canvas,DrawingTypeAttachBrush,testCount_);
}

