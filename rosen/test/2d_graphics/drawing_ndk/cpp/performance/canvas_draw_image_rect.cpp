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

#include "canvas_draw_image_rect.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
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

#include "performance.h"
#include "test_common.h"

#include "common/drawing_type.h"

const int G_FIVE_HUNDRED_E = -500;
const int G_TEN = 10;
const int G_FIFTY = 50;
const int G_THIRTY = 30;
const float G_SIXTY_FOUR_F = 64.f;
const float G_ZERO_F = 0.f;
const float G_THIRTY_TWO_F = 32.f;
const int G_HUNDRED = 100;
OH_Drawing_Image* precondItion()
{
    uint32_t w = 64;
    uint32_t h = 64;
    OH_Drawing_Bitmap* bm = OH_Drawing_BitmapCreate();
    OH_Drawing_BitmapFormat format = { OH_Drawing_ColorFormat::COLOR_FORMAT_RGBA_8888,
        OH_Drawing_AlphaFormat::ALPHA_FORMAT_PREMUL };
    OH_Drawing_BitmapBuild(bm, w, h, &format);
    OH_Drawing_Canvas* bitcanvas = OH_Drawing_CanvasCreate();
    OH_Drawing_CanvasBind(bitcanvas, bm);
    OH_Drawing_CanvasClear(bitcanvas, OH_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00));
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetAntiAlias(brush, true);
    OH_Drawing_Point* startPt = OH_Drawing_PointCreate(G_ZERO_F, G_ZERO_F);
    OH_Drawing_Point* endPt = OH_Drawing_PointCreate(G_SIXTY_FOUR_F, G_SIXTY_FOUR_F);
    const uint32_t Color[] = {
        0xFFFFFFFF,
        0xFF0000FF,
    };
    OH_Drawing_ShaderEffect* shaderEffect =
        OH_Drawing_ShaderEffectCreateLinearGradient(startPt, endPt, Color, nullptr, 2, OH_Drawing_TileMode::CLAMP);
    OH_Drawing_BrushSetShaderEffect(brush, shaderEffect);
    OH_Drawing_CanvasAttachBrush(bitcanvas, brush);
    OH_Drawing_Point* center = OH_Drawing_PointCreate(G_THIRTY_TWO_F, G_THIRTY_TWO_F);
    float radius = 32;
    OH_Drawing_CanvasDrawCircle(bitcanvas, center, radius);
    OH_Drawing_Image* image = OH_Drawing_ImageCreate();
    OH_Drawing_ImageBuildFromBitmap(image, bm);
    OH_Drawing_BitmapDestroy(bm);
    OH_Drawing_ShaderEffectDestroy(shaderEffect);
    OH_Drawing_CanvasDetachBrush(bitcanvas);
    OH_Drawing_BrushDestroy(brush);
    OH_Drawing_CanvasDestroy(bitcanvas);
    OH_Drawing_PointDestroy(startPt);
    OH_Drawing_PointDestroy(endPt);
    OH_Drawing_PointDestroy(center);
    return image;
}

void CanvasDrawImageRectTest(OH_Drawing_Canvas* canvas, DrawingType drawingType, int32_t testCount)
{
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    SET_PEN_AND_BRUSH_EFFECT;
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    if (drawingType == DRAWING_TYPE_ATTACH_BOTH) {
        OH_Drawing_CanvasAttachBrush(canvas, brush);
        OH_Drawing_CanvasAttachPen(canvas, pen);
    } else if (drawingType == DRAWING_TYPE_ATTACH_PEN) {
        OH_Drawing_CanvasDetachBrush(canvas);
        OH_Drawing_CanvasAttachPen(canvas, pen);
    } else if (drawingType == DRAWING_TYPE_ATTACH_BRUSH) {
        OH_Drawing_CanvasDetachPen(canvas);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
    }

    OH_Drawing_SamplingOptions* option = OH_Drawing_SamplingOptionsCreate(
        OH_Drawing_FilterMode::FILTER_MODE_NEAREST, OH_Drawing_MipmapMode::MIPMAP_MODE_NONE);
    auto image = precondItion();
    OH_Drawing_Rect* dst = OH_Drawing_RectCreate(0, 0, G_HUNDRED, G_HUNDRED);
    OH_Drawing_Rect* dstR = OH_Drawing_RectCreate(0, G_HUNDRED, G_HUNDRED, G_HUNDRED);
    for (size_t i = 0; i < testCount; ++i) {
        if ((i + 1) % G_FIFTY == 0) {
            OH_Drawing_CanvasTranslate(canvas, G_FIVE_HUNDRED_E, G_THIRTY);
        }
        OH_Drawing_CanvasDrawImageRect(canvas, image, dst, option);
        OH_Drawing_CanvasTranslate(canvas, G_TEN, 0);
        OH_Drawing_CanvasDrawRect(canvas, dstR);
    }
    DESTROY_EFFECT;
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_SamplingOptionsDestroy(option);
    OH_Drawing_RectDestroy(dst);
    OH_Drawing_RectDestroy(dstR);
    OH_Drawing_ImageDestroy(image);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_BrushDestroy(brush);
}

void OHCanvasDrawImageRect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    CanvasDrawImageRectTest(canvas, DRAWING_TYPE_ATTACH_BOTH, testCount_);
}

void OHCanvasDrawImageRectPen::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    CanvasDrawImageRectTest(canvas, DRAWING_TYPE_ATTACH_PEN, testCount_);
}

void OHCanvasDrawImageRectBrush::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    CanvasDrawImageRectTest(canvas, DRAWING_TYPE_ATTACH_BRUSH, testCount_);
}
