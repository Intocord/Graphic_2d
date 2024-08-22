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

#include "canvas_test.h"

#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <multimedia/image_framework/image_pixel_map_mdk.h>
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
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_region.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_shadow_layer.h>
#include <native_drawing/drawing_text_blob.h>

#include "native_drawing/drawing_pixel_map.h"
#include "test_common.h"

#include "common/log_common.h"
// CanvasCreate-CanvasDestroy循环
void StabilityCanvasCreate::OnTestStability(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityCanvasCreate OnTestStability %{public}d", i);
        OH_Drawing_Canvas* canvas1 = OH_Drawing_CanvasCreate();

        OH_Drawing_CanvasDetachPen(canvas1);
    }
}

// CanvasCreate-相关配置接口全调用-CanvasDestroy循环
void StabilityCanvasInvoke::OnTestStability(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityCanvasInvoke OnTestStability %{public}d", i);
        OH_Drawing_Canvas* canvas1 = OH_Drawing_CanvasCreate();

        OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreate();
        OH_Drawing_BitmapFormat format = { COLOR_FORMAT_BGRA_8888, ALPHA_FORMAT_UNPREMUL };
        OH_Drawing_BitmapBuild(bitmap, this->bitmapWidth_, bitmapHeight_, &format);
        OH_Drawing_CanvasBind(canvas1, bitmap);

        OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
        OH_Drawing_CanvasAttachPen(canvas1, pen);
        OH_Drawing_CanvasDetachPen(canvas1);
        OH_Drawing_PenDestroy(pen);

        OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
        OH_Drawing_CanvasAttachBrush(canvas1, brush);
        OH_Drawing_CanvasDetachBrush(canvas1);
        OH_Drawing_BrushDestroy(brush);

        OH_Drawing_BitmapDestroy(bitmap);
        OH_Drawing_CanvasDestroy(canvas1);
    }
}

// Save-SaveLayer-Restore-RestoreToCount循环
void StabilityCanvasSave::OnTestStability(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityCanvasSave OnTestStability %{public}d", i);
        OH_Drawing_CanvasSave(canvas);
        OH_Drawing_Rect* rect5 = OH_Drawing_RectCreate(0, 0, 256, 256); // 0, 0, 256, 256 创建矩形x
        // 2 for test,rand true or false
        OH_Drawing_CanvasClipRect(canvas, rect5, DrawGetEnum(DIFFERENCE, INTERSECT, i), i % 2 == 0);
        OH_Drawing_RectDestroy(rect5);
        OH_Drawing_CanvasRestore(canvas);

        uint32_t saveCount = OH_Drawing_CanvasGetSaveCount(canvas);
        OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, 100, 100);
        OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
        OH_Drawing_CanvasSaveLayer(canvas, rect, brush);
        OH_Drawing_CanvasRestoreToCount(canvas, saveCount);
        OH_Drawing_BrushDestroy(brush);
        OH_Drawing_RectDestroy(rect);
    }
}

// AttachPen/Brush-draw-DetachPen/Brush循环
void StabilityCanvasAttach::OnTestStability(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityCanvasAttach OnTestStability %{public}d", i);
        OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, 100, 100);
        OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
        OH_Drawing_CanvasAttachPen(canvas, pen);
        OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
        OH_Drawing_CanvasAttachBrush(canvas, brush);

        OH_Drawing_CanvasDrawRect(canvas, rect);

        OH_Drawing_CanvasDetachPen(canvas);
        OH_Drawing_PenDestroy(pen);
        OH_Drawing_CanvasDetachBrush(canvas);
        OH_Drawing_BrushDestroy(brush);
        OH_Drawing_RectDestroy(rect);
    }
}

static void RandInvoke(OH_Drawing_Canvas* canvas, uint32_t width, uint32_t height, int32_t i)
{
    TestRend rand;
    uint32_t funcIndexMax = 39;
    uint32_t index = rand.nextRangeU(0, funcIndexMax);
    switch (index) {
        case RAND_INDEX_0: {
            OH_Drawing_CanvasSave(canvas);
            OH_Drawing_CanvasRestore(canvas);
            break;
        }
        case RAND_INDEX_1: {
            OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, 100, 100);
            OH_Drawing_Brush* brush1 = OH_Drawing_BrushCreate();
            OH_Drawing_CanvasSaveLayer(canvas, rect, brush1);
            OH_Drawing_BrushDestroy(brush1);
            OH_Drawing_RectDestroy(rect);
            OH_Drawing_CanvasRestore(canvas);
            break;
        }
        case RAND_INDEX_2: {
            uint32_t saveCount = OH_Drawing_CanvasGetSaveCount(canvas);
            OH_Drawing_CanvasRestoreToCount(canvas, saveCount);
            break;
        }
        case RAND_INDEX_3: {
            OH_Drawing_Path* path = OH_Drawing_PathCreate();
            //100,100,40 for test
            OH_Drawing_PathAddCircle(path, 100, 100, 40, PATH_DIRECTION_CW);
            OH_Drawing_CanvasDrawPath(canvas, path);
            OH_Drawing_PathDestroy(path);
            break;
        }
        case RAND_INDEX_4: {
            // 0, 0, 256, 256 创建矩形
            OH_Drawing_Rect* src = OH_Drawing_RectCreate(0, 0, 256, 256);
            //100, 100, 256, 256 指定区域
            OH_Drawing_Rect* dst = OH_Drawing_RectCreate(100, 100, 256, 256);
            // 创建pixmap
            OH_Pixelmap_InitializationOptions* createOps = nullptr;
            auto ret = OH_PixelmapInitializationOptions_Create(&createOps);
            if (ret != IMAGE_SUCCESS || !createOps) {
                DRAWING_LOGE("SubBasicGraphicsSpecialPerformanceCOpsWitch:: OH_PixelmapInitializationOptions_Create "
                             "failed %{public}d",
                    ret);
                return;
            }
            int32_t imageWidth = width;
            int32_t imageHeight = height;
            OH_PixelmapInitializationOptions_SetWidth(createOps, imageWidth);
            OH_PixelmapInitializationOptions_SetHeight(createOps, imageHeight);
            OH_PixelmapInitializationOptions_SetPixelFormat(createOps, 3);    // 3 is RGBA fromat
            OH_PixelmapInitializationOptions_SetSrcPixelFormat(createOps, 3); // 3 is RGBA fromat
            OH_PixelmapInitializationOptions_SetAlphaType(createOps, 2);      // 2 is ALPHA_FORMAT_PREMUL

            size_t bufferSize = imageWidth * imageHeight * 4;

            void* bitmapAddr = malloc(bufferSize);
            for (int i = 0; i < imageWidth * imageHeight; i++) {
                // 3 for test
                if (i < imageWidth * imageHeight / 3) {
                    ((uint32_t*)bitmapAddr)[i] = 0xFF5500FF;
                // 2,3 for test
                } else if (i < imageWidth * imageHeight * 2 / 3) {
                    ((uint32_t*)bitmapAddr)[i] = 0xFF0055FF;
                } else {
                    ((uint32_t*)bitmapAddr)[i] = 0xFFFF5500;
                }
            }
            OH_PixelmapNative* pixelMapNative = nullptr;

            OH_Drawing_SamplingOptions* samplingOptions =
                OH_Drawing_SamplingOptionsCreate(FILTER_MODE_NEAREST, MIPMAP_MODE_NEAREST);
            OH_PixelmapNative_CreatePixelmap((uint8_t*)bitmapAddr, bufferSize, createOps, &pixelMapNative);
            OH_Drawing_PixelMap* pixelMap = OH_Drawing_PixelMapGetFromOhPixelMapNative(pixelMapNative);
            OH_Drawing_CanvasDrawPixelMapRect(canvas, pixelMap, src, dst, samplingOptions);
            OH_Drawing_PixelMapDissolve(pixelMap);
            OH_PixelmapNative_Release(pixelMapNative);
            OH_Drawing_SamplingOptionsDestroy(samplingOptions);
            free(bitmapAddr);
            OH_PixelmapInitializationOptions_Release(createOps);
            OH_Drawing_RectDestroy(src);
            OH_Drawing_RectDestroy(dst);
            break;
        }
        case RAND_INDEX_5: {
            OH_Drawing_Brush* brush2 = OH_Drawing_BrushCreate();
            OH_Drawing_CanvasAttachBrush(canvas, brush2);
            OH_Drawing_CanvasDrawBackground(canvas, brush2);
            OH_Drawing_CanvasDetachBrush(canvas);
            OH_Drawing_BrushDestroy(brush2);
            break;
        }
        case RAND_INDEX_6: {
            OH_Drawing_Rect* regionRect = OH_Drawing_RectCreate(0, 0, 256, 256); // 0, 0, 256, 256 创建矩形
            OH_Drawing_Region* region = OH_Drawing_RegionCreate();
            OH_Drawing_RegionSetRect(region, regionRect);
            OH_Drawing_CanvasDrawRegion(canvas, region);
            OH_Drawing_RegionDestroy(region);
            OH_Drawing_RectDestroy(regionRect);
            break;
        }
        case RAND_INDEX_7: {
            // 10,20 for test
            OH_Drawing_Point2D point = { 10, 20 };
            OH_Drawing_CanvasDrawPoint(canvas, &point);
            break;
        }
        case RAND_INDEX_8: {
            //3 length,10,20,15,34,45, for test
            OH_Drawing_Point2D points[3] = { { 10, 20 }, { 15, 20 }, { 34, 45 } };
            //3 length
            OH_Drawing_CanvasDrawPoints(canvas, DrawGetEnum(POINT_MODE_POINTS, POINT_MODE_POLYGON, i), 3, points);
            break;
        }

        case RAND_INDEX_9: {
            OH_Drawing_ColorFormat colorFormat = DrawGetEnum(COLOR_FORMAT_ALPHA_8, COLOR_FORMAT_BGRA_8888, i);
            OH_Drawing_BitmapFormat format = { colorFormat,
                DrawGetEnum(ALPHA_FORMAT_OPAQUE, ALPHA_FORMAT_UNPREMUL, i) };
            OH_Drawing_Bitmap* bitmap1 = OH_Drawing_BitmapCreate();
            OH_Drawing_BitmapBuild(bitmap1, width, height, &format);
            OH_Drawing_CanvasDrawBitmap(canvas, bitmap1, 0, 0);
            OH_Drawing_BitmapDestroy(bitmap1);
            break;
        }
        case RAND_INDEX_10: {
            OH_Drawing_ColorFormat colorFormat = DrawGetEnum(COLOR_FORMAT_ALPHA_8, COLOR_FORMAT_BGRA_8888, i);
            OH_Drawing_BitmapFormat format = { colorFormat,
                DrawGetEnum(ALPHA_FORMAT_OPAQUE, ALPHA_FORMAT_UNPREMUL, i) };
            // 0, 0, 256, 256 创建矩形    
            OH_Drawing_Rect* src1 = OH_Drawing_RectCreate(0, 0, 256, 256);
            //100, 100, 256, 256 指定区域
            OH_Drawing_Rect* dst1 = OH_Drawing_RectCreate(100, 100, 256, 256);
            OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreate();
            OH_Drawing_SamplingOptions* sampling = OH_Drawing_SamplingOptionsCreate(
                OH_Drawing_FilterMode::FILTER_MODE_LINEAR, OH_Drawing_MipmapMode::MIPMAP_MODE_NEAREST);
            OH_Drawing_BitmapBuild(bitmap, width, height, &format);
            OH_Drawing_CanvasDrawBitmapRect(canvas, bitmap, src1, dst1, sampling);
            OH_Drawing_SamplingOptionsDestroy(sampling);
            OH_Drawing_RectDestroy(src1);
            OH_Drawing_RectDestroy(dst1);
            break;
        }
        case RAND_INDEX_11: {
            OH_Drawing_Rect* rect1 = OH_Drawing_RectCreate(0, 0, 256, 256); // 0, 0, 256, 256 创建矩形
            OH_Drawing_CanvasDrawRect(canvas, rect1);
            OH_Drawing_RectDestroy(rect1);
            break;
        }
        case RAND_INDEX_12: {
            // 100, 50.0 for test
            OH_Drawing_Point* point1 = OH_Drawing_PointCreate(100, 50.0);
            // 5.0 for test
            OH_Drawing_CanvasDrawCircle(canvas, point1, 5.0);
            OH_Drawing_PointDestroy(point1);
            break;
        }
        case RAND_INDEX_13: {
            OH_Drawing_CanvasDrawColor(canvas, 0xFFFF0000, DrawGetEnum(BLEND_MODE_CLEAR, BLEND_MODE_LUMINOSITY, i));
            break;
        }
        case RAND_INDEX_14: {
            OH_Drawing_Rect* rect2 = OH_Drawing_RectCreate(0, 0, 256, 256); // 0, 0, 256, 256 创建矩形
            OH_Drawing_CanvasDrawOval(canvas, rect2);
            OH_Drawing_RectDestroy(rect2);
            break;
        }
        case RAND_INDEX_15: {
            OH_Drawing_Rect* rect3 = OH_Drawing_RectCreate(0, 0, 256, 256); // 0, 0, 256, 256 创建矩形
            //367 > 360
            OH_Drawing_CanvasDrawArc(canvas, rect3, 0, 367);
            OH_Drawing_RectDestroy(rect3);
            break;
        }
        case RAND_INDEX_16: {
            // 0, 0, 256, 256 创建矩形
            OH_Drawing_Rect* rect4 = OH_Drawing_RectCreate(0, 0, 256, 256);
            //5.0, 10.0 for test
            OH_Drawing_RoundRect* roundRect = OH_Drawing_RoundRectCreate(rect4, 5.0, 10.0);
            OH_Drawing_CanvasDrawRoundRect(canvas, roundRect);
            OH_Drawing_RectDestroy(rect4);
            OH_Drawing_RoundRectDestroy(roundRect);
            break;
        }
        case RAND_INDEX_17: {
            OH_Drawing_Font* font = OH_Drawing_FontCreate();
            // 20 font size for test
            OH_Drawing_FontSetTextSize(font, 20);
            // 100,100 position for test
            OH_Drawing_CanvasDrawSingleCharacter(canvas, "c", font, 100, 100);
            OH_Drawing_FontDestroy(font);
            break;
        }
        case RAND_INDEX_18: {
            OH_Drawing_Font* font1 = OH_Drawing_FontCreate();
            OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString(
                "test textBlob", font1, DrawGetEnum(TEXT_ENCODING_UTF8, TEXT_ENCODING_GLYPH_ID, i));
            // 100, position x,y for test
            OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, 100, 100);
            OH_Drawing_FontDestroy(font1);
            OH_Drawing_TextBlobDestroy(textBlob);
            break;
        }

        case RAND_INDEX_19: {
            OH_Drawing_CanvasSave(canvas);
            OH_Drawing_Rect* rect5 = OH_Drawing_RectCreate(0, 0, 256, 256); // 0, 0, 256, 256 创建矩形
            // 2 for test,rand true or false
            OH_Drawing_CanvasClipRect(canvas, rect5, DrawGetEnum(DIFFERENCE, INTERSECT, i), i % 2 == 0);
            OH_Drawing_RectDestroy(rect5);
            OH_Drawing_CanvasRestore(canvas);
            break;
        }
        case RAND_INDEX_20: {
            OH_Drawing_CanvasSave(canvas);
            OH_Drawing_Rect* rect6 = OH_Drawing_RectCreate(0, 0, 256, 256); // 0, 0, 256, 256 创建矩形
            OH_Drawing_RoundRect* roundRect1 = OH_Drawing_RoundRectCreate(rect6, 5.0, 10.0);
            // 2 for test,rand true or false
            OH_Drawing_CanvasClipRoundRect(canvas, roundRect1, DrawGetEnum(DIFFERENCE, INTERSECT, i), i % 2 == 0);
            OH_Drawing_RectDestroy(rect6);
            OH_Drawing_RoundRectDestroy(roundRect1);
            break;
        }
        case RAND_INDEX_21: {
            OH_Drawing_Path* path1 = OH_Drawing_PathCreate();
            // 100,100,40 for test
            OH_Drawing_PathAddCircle(path1, 100, 100, 40, PATH_DIRECTION_CW);
            // 2 for test,rand true or false
            OH_Drawing_CanvasClipPath(canvas, path1, DrawGetEnum(DIFFERENCE, INTERSECT, i), i % 2 == 0);
            OH_Drawing_PathDestroy(path1);
            break;
        }
        case RAND_INDEX_22: {
            OH_Drawing_Rect* regionRect1 = OH_Drawing_RectCreate(0, 0, 256, 256); // 0, 0, 256, 256 创建矩形
            OH_Drawing_Region* region1 = OH_Drawing_RegionCreate();
            OH_Drawing_RegionSetRect(region1, regionRect1);
            OH_Drawing_CanvasClipRegion(canvas, region1, DrawGetEnum(DIFFERENCE, INTERSECT, i));
            OH_Drawing_RegionDestroy(region1);
            OH_Drawing_RectDestroy(regionRect1);
            break;
        }
        case RAND_INDEX_23: {
            // 50.0, 100,100 for test
            OH_Drawing_CanvasRotate(canvas, 50.0, 100, 100);
            break;
        }
        case RAND_INDEX_24: {
            // 100, 100 for test
            OH_Drawing_CanvasTranslate(canvas, 100, 100);
            break;
        }
        case RAND_INDEX_25: {
            // 2, 3 for test
            OH_Drawing_CanvasScale(canvas, 2, 3);
            break;
        }
        case RAND_INDEX_26: {
            OH_Drawing_CanvasGetWidth(canvas);
            break;
        }
        case RAND_INDEX_27: {
            OH_Drawing_CanvasGetHeight(canvas);
            break;
        }
        case RAND_INDEX_28: {
            OH_Drawing_Rect* rect7 = OH_Drawing_RectCreate(0, 0, 256, 256); // 0, 0, 256, 256 创建矩形
            OH_Drawing_CanvasGetLocalClipBounds(canvas, rect7);
            OH_Drawing_RectDestroy(rect7);
            break;
        }
        case RAND_INDEX_29: {
            OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
            OH_Drawing_CanvasGetTotalMatrix(canvas, matrix);
            OH_Drawing_CanvasConcatMatrix(canvas, matrix);
            OH_Drawing_MatrixDestroy(matrix);
            break;
        }

        case RAND_INDEX_30: {
            OH_Drawing_Path* path2 = OH_Drawing_PathCreate();
            // 100,100,40 for test
            OH_Drawing_PathAddCircle(path2, 100, 100, 40, PATH_DIRECTION_CW);
            // 100,10,10.f,for test
            OH_Drawing_CanvasDrawShadow(canvas, path2, { 100, 100, 10 }, { 100, 100, 10 }, 10.f, 0xFF000000, 0xFFFF0000,
                DrawGetEnum(SHADOW_FLAGS_NONE, SHADOW_FLAGS_ALL, i));
            OH_Drawing_PathDestroy(path2);
            break;
        }
        case RAND_INDEX_31: {
            OH_Drawing_CanvasClear(canvas, 0xFFFFFFFA);
            break;
        }
        case RAND_INDEX_32: {
            OH_Drawing_Matrix* matrix1 = OH_Drawing_MatrixCreate();
            OH_Drawing_CanvasSetMatrix(canvas, matrix1);
            OH_Drawing_MatrixDestroy(matrix1);
            OH_Drawing_CanvasResetMatrix(canvas);
            break;
        }
        case RAND_INDEX_33: {
            int32_t imageWidth = width;
            int32_t imageHeight = height;
            size_t bufferSize1 = imageWidth * imageHeight * 4;
            void* bitmapAddr1 = malloc(bufferSize1);
            for (int i = 0; i < imageWidth * imageHeight; i++) {
                // 3 for test
                if (i < imageWidth * imageHeight / 3) {
                    ((uint32_t*)bitmapAddr1)[i] = 0xFF5500FF;
                // 2,3 for test    
                } else if (i < imageWidth * imageHeight * 2 / 3) {
                    ((uint32_t*)bitmapAddr1)[i] = 0xFF0055FF;
                } else {
                    ((uint32_t*)bitmapAddr1)[i] = 0xFFFF5500;
                }
            }
            OH_Drawing_Image_Info imageInfo { imageWidth, imageHeight, COLOR_FORMAT_RGBA_8888,
                ALPHA_FORMAT_PREMUL };
            // 4 rgba
            OH_Drawing_Bitmap* bitmap3 = OH_Drawing_BitmapCreateFromPixels(&imageInfo, bitmapAddr1, imageWidth * 4);
            OH_Drawing_Image* image = OH_Drawing_ImageCreate();
            OH_Drawing_ImageBuildFromBitmap(image, bitmap3);
            // 0, 0, 256, 256 创建矩形
            OH_Drawing_Rect* src2 = OH_Drawing_RectCreate(0, 0, 256, 256);
            //100, 100, 256, 256 指定区域
            OH_Drawing_Rect* dst2 = OH_Drawing_RectCreate(100, 100, 256, 256);
            OH_Drawing_SamplingOptions* samplingOptions1 =
                OH_Drawing_SamplingOptionsCreate(FILTER_MODE_LINEAR, MIPMAP_MODE_NEAREST);
            OH_Drawing_CanvasDrawImageRectWithSrc(canvas, image, src2, dst2, samplingOptions1,
                DrawGetEnum(STRICT_SRC_RECT_CONSTRAINT, FAST_SRC_RECT_CONSTRAINT, i));
            OH_Drawing_SamplingOptionsDestroy(samplingOptions1);
            OH_Drawing_ImageDestroy(image);
            OH_Drawing_BitmapDestroy(bitmap3);
            free(bitmapAddr1);
            break;
        }
        case RAND_INDEX_34: {
            int32_t imageWidth = width;
            int32_t imageHeight = height;
            size_t bufferSize1 = imageWidth * imageHeight * 4;
            void* bitmapAddr1 = malloc(bufferSize1);
            for (int i = 0; i < imageWidth * imageHeight; i++) {
                // 3 for test
                if (i < imageWidth * imageHeight / 3) {
                    ((uint32_t*)bitmapAddr1)[i] = 0xFF5500FF;
                // 2,3 for test    
                } else if (i < imageWidth * imageHeight * 2 / 3) {
                    ((uint32_t*)bitmapAddr1)[i] = 0xFF0055FF;
                } else {
                    ((uint32_t*)bitmapAddr1)[i] = 0xFFFF5500;
                }
            }
            OH_Drawing_Image_Info imageInfo { imageWidth, imageHeight, COLOR_FORMAT_RGBA_8888,
                ALPHA_FORMAT_PREMUL };
            OH_Drawing_Bitmap* bitmap3 = OH_Drawing_BitmapCreateFromPixels(&imageInfo, bitmapAddr1, imageWidth * 4);
            OH_Drawing_Image* image = OH_Drawing_ImageCreate();
            OH_Drawing_ImageBuildFromBitmap(image, bitmap3);
            // 0, 0, 256, 256 创建矩形
            OH_Drawing_Rect* src2 = OH_Drawing_RectCreate(0, 0, 256, 256);
            //100, 100, 256, 256 指定区域
            OH_Drawing_Rect* dst2 = OH_Drawing_RectCreate(100, 100, 256, 256); 
            OH_Drawing_SamplingOptions* samplingOptions1 =
                OH_Drawing_SamplingOptionsCreate(FILTER_MODE_LINEAR, MIPMAP_MODE_NEAREST);
            OH_Drawing_CanvasDrawImageRect(canvas, image, dst2, samplingOptions1);
            OH_Drawing_SamplingOptionsDestroy(samplingOptions1);
            OH_Drawing_ImageDestroy(image);
            OH_Drawing_BitmapDestroy(bitmap3);
            free(bitmapAddr1);
            break;
        }
        case RAND_INDEX_35: {
            int32_t imageWidth = width;
            int32_t imageHeight = height;
            size_t bufferSize1 = imageWidth * imageHeight * 4;
            void* bitmapAddr1 = malloc(bufferSize1);
            for (int i = 0; i < imageWidth * imageHeight; i++) {
                // 3 for test
                if (i < imageWidth * imageHeight / 3) {
                    ((uint32_t*)bitmapAddr1)[i] = 0xFF5500FF;
                // 2,3 for test
                } else if (i < imageWidth * imageHeight * 2 / 3) {
                    ((uint32_t*)bitmapAddr1)[i] = 0xFF0055FF;
                } else {
                    ((uint32_t*)bitmapAddr1)[i] = 0xFFFF5500;
                }
            }
            OH_Drawing_Image_Info imageInfo { imageWidth, imageHeight, COLOR_FORMAT_RGBA_8888,
                ALPHA_FORMAT_PREMUL }; // 100 用于宽高
            OH_Drawing_Bitmap* bitmap3 = OH_Drawing_BitmapCreateFromPixels(&imageInfo, bitmapAddr1, imageWidth * 4);
            OH_Drawing_Image* image = OH_Drawing_ImageCreate();
            OH_Drawing_ImageBuildFromBitmap(image, bitmap3);
            // 0, 0, 256, 256 创建矩形
            OH_Drawing_Rect* src2 = OH_Drawing_RectCreate(0, 0, 256, 256);
            //100, 100, 256, 256 指定区域
            OH_Drawing_Rect* dst2 = OH_Drawing_RectCreate(100, 100, 256, 256);
            OH_Drawing_SamplingOptions* samplingOptions1 =
                OH_Drawing_SamplingOptionsCreate(FILTER_MODE_LINEAR, MIPMAP_MODE_NEAREST);
            //4 rgba
            OH_Drawing_CanvasReadPixels(canvas, &imageInfo, bitmapAddr1, imageWidth * 4, 0, 0);
            OH_Drawing_SamplingOptionsDestroy(samplingOptions1);
            OH_Drawing_ImageDestroy(image);
            OH_Drawing_BitmapDestroy(bitmap3);
            free(bitmapAddr1);
            break;
        }
        case RAND_INDEX_36: {
            OH_Drawing_Image_Info imageInfo { 0, 0, COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_PREMUL }; // 100 用于宽高
            OH_Drawing_CanvasGetImageInfo(canvas, &imageInfo);

            break;
        }
        case RAND_INDEX_37: {
            int32_t imageWidth = width;
            int32_t imageHeight = height;

            OH_Drawing_Image_Info imageInfo { imageWidth, imageHeight, COLOR_FORMAT_RGBA_8888,
                ALPHA_FORMAT_PREMUL }; // 100 用于宽高
            size_t bufferSize1 = imageWidth * imageHeight * 4;
            void* bitmapAddr1 = malloc(bufferSize1);
            for (int i = 0; i < imageWidth * imageHeight; i++) {
                // 3 for test
                if (i < imageWidth * imageHeight / 3) {
                    ((uint32_t*)bitmapAddr1)[i] = 0xFF5500FF;
                // 2,3 for test
                } else if (i < imageWidth * imageHeight * 2 / 3) {
                    ((uint32_t*)bitmapAddr1)[i] = 0xFF0055FF;
                } else {
                    ((uint32_t*)bitmapAddr1)[i] = 0xFFFF5500;
                }
            }
            OH_Drawing_Bitmap* bitmap3 = OH_Drawing_BitmapCreateFromPixels(&imageInfo, bitmapAddr1, imageWidth * 4);

            OH_Drawing_CanvasReadPixelsToBitmap(canvas, bitmap3, 0, 0);
            OH_Drawing_BitmapDestroy(bitmap3);
            free(bitmapAddr1);
            break;
        }
        case RAND_INDEX_38: {
            OH_Drawing_Point2D positions[] = { { 100, 100 }, { 200, 100 },
                { 150, 200 } }; // 100, 200, 150, 200 这些数字用于指定要在画布上绘制的三角形的顶点位置
            OH_Drawing_Point2D texs[] = { { 0.0f, 0.0f }, { 1.0f, 0.0f },
                { 0.5f, 1.0f } }; // 0.0f, 1.0f, 0.5f, 1.0f 这些浮点数值定义了texs数组中三个纹理坐标
            const uint16_t indices[] = { 0, 1, 2 }; // 0, 1, 2 这些整数定义了indices数组中的索引值
            uint32_t colors[] = { 0xFFFF0000, 0xFF00FF00, 0xFF0000FF };
            int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
            int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
            OH_Drawing_CanvasDrawVertices(canvas, DrawGetEnum(VERTEX_MODE_TRIANGLES, VERTEX_MODE_TRIANGLE_FAN, i),
                vertexCount, positions, texs, colors, indexCount, indices,
                DrawGetEnum(BLEND_MODE_CLEAR, BLEND_MODE_LUMINOSITY, i));
            break;
        }
        case RAND_INDEX_39: {
            bool isClipEmpty = false;
            OH_Drawing_CanvasIsClipEmpty(canvas, &isClipEmpty);
            break;
        }
        default:
        {
            break;
        }
    }
}

void StabilityCanvasRandInvoke::OnTestStability(OH_Drawing_Canvas* canvas)
{
    int32_t width = bitmapWidth_;
    int32_t height = bitmapHeight_;

    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_PenSetAlpha(pen, 0xF0);
    // 5 for test
    OH_Drawing_PenSetWidth(pen, 5);
    OH_Drawing_PenSetAntiAlias(pen, true);
    OH_Drawing_BlendMode model = BLEND_MODE_SRC;
    OH_Drawing_PenSetBlendMode(pen, model);
    OH_Drawing_PenLineCapStyle lineCapStyle = LINE_FLAT_CAP;
    OH_Drawing_PenSetCap(pen, lineCapStyle);
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    OH_Drawing_ColorFilter* colorFilter = OH_Drawing_ColorFilterCreateBlendMode(0xFFFF00FF, BLEND_MODE_DST_IN);
    OH_Drawing_FilterSetColorFilter(filter, colorFilter);
    // 10.0 for test
    OH_Drawing_MaskFilter* maskFilter = OH_Drawing_MaskFilterCreateBlur(NORMAL, 10.0, true);
    OH_Drawing_FilterSetMaskFilter(filter, maskFilter);
    OH_Drawing_PenSetFilter(pen, filter);
    OH_Drawing_PenLineJoinStyle lineJoinStyle = LINE_ROUND_JOIN;
    OH_Drawing_PenSetJoin(pen, lineJoinStyle);
    // 10.0 for test
    OH_Drawing_PenSetMiterLimit(pen, 10.0);
    float intervals[] = { 1.0, 1.0 };
    // 2 for test
    OH_Drawing_PathEffect* pathEffect = OH_Drawing_CreateDashPathEffect(intervals, 2, 0);
    OH_Drawing_PenSetPathEffect(pen, pathEffect);
    // 100, 100 for test
    OH_Drawing_Point* styleCenter = OH_Drawing_PointCreate(100, 100);
    uint32_t styleColors[] = { 0xFFFF0000, 0xFF00FF00, 0xFF0000FF };
    // 0.5, 1.0 for test
    float pos[] = { 0, 0.5, 1.0 };
    // 100, 3 for test
    OH_Drawing_ShaderEffect* shaderEffect =
        OH_Drawing_ShaderEffectCreateRadialGradient(styleCenter, 100, styleColors, pos, 3, OH_Drawing_TileMode::CLAMP);
    OH_Drawing_PenSetShaderEffect(pen, shaderEffect);
    // 3 pen width for test
    OH_Drawing_PenSetWidth(pen, 3);
    // 4.0, 3, 3 for test
    OH_Drawing_ShadowLayer* shadowLayer = OH_Drawing_ShadowLayerCreate(4.0, 3, 3, 0xFFFFFFFF);
    OH_Drawing_PenSetShadowLayer(pen, shadowLayer);
    OH_Drawing_BrushSetAlpha(brush, 0xF0);
    OH_Drawing_BrushSetAntiAlias(brush, true);
    OH_Drawing_BrushSetColor(brush, 0xFFFF0000);
    OH_Drawing_BrushSetBlendMode(brush, model);
    OH_Drawing_BrushSetFilter(brush, filter);
    OH_Drawing_BrushSetShaderEffect(brush, shaderEffect);
    OH_Drawing_BrushSetShadowLayer(brush, shadowLayer);

    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("StabilityCanvasRandInvoke OnTestStability %{public}d", i);

        RandInvoke(canvas, width, height, i);
    }
    OH_Drawing_MaskFilterDestroy(maskFilter);
    OH_Drawing_PointDestroy(styleCenter);
    OH_Drawing_ShadowLayerDestroy(shadowLayer);
    OH_Drawing_ShaderEffectDestroy(shaderEffect);
    OH_Drawing_PathEffectDestroy(pathEffect);
    OH_Drawing_ColorFilterDestroy(colorFilter);
    OH_Drawing_FilterDestroy(filter);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_BrushDestroy(brush);
}