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

#include "canvas_draw_image_rect_with_src.h"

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

#include "test_common.h"
const int g_Size = 100;
const int g_Five = 5;
const int g_One = 1;
const int g_Two = 2;
const int g_Three = 3;
const int g_Zero = 4;
const int g_Fivee = -500;
const int g_Thirty = 30;
const int g_ThreeTwo = 32;
const int g_SixFour = 64;
const int g_Eighty = 80;
const int g_nineSix = 96;
const float g_ThreeTwof = 32.f;
const float g_SixFourf = 64.f;
const int g_TwoHundred = 200;
const int g_OneTwoEight = 128;
const int g_ThreeEight = 380;
OH_Drawing_Image* precondItions()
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
    OH_Drawing_Point* startPt = OH_Drawing_PointCreate(0.f, 0.f);
    OH_Drawing_Point* endPt = OH_Drawing_PointCreate(g_SixFourf, g_SixFourf);
    const uint32_t Color[] = {
        0xFFFFFFFF,
        0xFF0000FF,
    };
    OH_Drawing_ShaderEffect* shaderEffect =
        OH_Drawing_ShaderEffectCreateLinearGradient(startPt, endPt, Color, nullptr, 2, OH_Drawing_TileMode::CLAMP);
    OH_Drawing_BrushSetShaderEffect(brush, shaderEffect);
    OH_Drawing_CanvasAttachBrush(bitcanvas, brush);
    OH_Drawing_Point* center = OH_Drawing_PointCreate(g_ThreeTwof, g_ThreeTwof);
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

void OHCanvasDrawImageRectWithSrc::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_CanvasClear(canvas, 0xFFCCCCCC);
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_SamplingOptions* option = OH_Drawing_SamplingOptionsCreate(
        OH_Drawing_FilterMode::FILTER_MODE_NEAREST, OH_Drawing_MipmapMode::MIPMAP_MODE_NONE);
    auto image = precondItions();
    OH_Drawing_Rect* arrayRect[4];
    arrayRect[0] = OH_Drawing_RectCreate(0, 0, g_ThreeTwo, g_ThreeTwo);
    arrayRect[1] = OH_Drawing_RectCreate(0, 0, g_Eighty, g_Eighty);
    arrayRect[2] = OH_Drawing_RectCreate(g_ThreeTwo, g_ThreeTwo, g_nineSix, g_nineSix);
    arrayRect[3] = OH_Drawing_RectCreate(-g_ThreeTwo, -g_ThreeTwo, g_ThreeTwo, g_ThreeTwo);
    const size_t ARRAY_SIZE = sizeof(arrayRect) / sizeof(arrayRect[0]);
    OH_Drawing_Rect* dstR = OH_Drawing_RectCreate(0, g_TwoHundred, g_OneTwoEight, g_ThreeEight);
    OH_Drawing_Rect* dst = OH_Drawing_RectCreate(0, 0, g_SixFour, g_SixFour);
    for (size_t i = 0; i < testCount_; ++i) {
        if ((i + 1) % g_Size == 0) {
            OH_Drawing_CanvasTranslate(canvas, g_Fivee, g_Thirty);
        }
        OH_Drawing_Rect* srcR = arrayRect[i % 4];
        OH_Drawing_CanvasDrawImageRect(canvas, image, dst, option);
        OH_Drawing_CanvasDrawImageRectWithSrc(
            canvas, image, srcR, dstR, option, OH_Drawing_SrcRectConstraint::STRICT_SRC_RECT_CONSTRAINT);
        OH_Drawing_CanvasDrawRect(canvas, dstR);
        OH_Drawing_CanvasDrawRect(canvas, srcR);
        OH_Drawing_CanvasTranslate(canvas, g_Five, 0);
    }
    OH_Drawing_RectDestroy(arrayRect[g_Zero]);
    OH_Drawing_RectDestroy(arrayRect[g_One]);
    OH_Drawing_RectDestroy(arrayRect[g_Two]);
    OH_Drawing_RectDestroy(arrayRect[g_Three]);
    OH_Drawing_SamplingOptionsDestroy(option);
    OH_Drawing_RectDestroy(dst);
    OH_Drawing_RectDestroy(dstR);
    OH_Drawing_ImageDestroy(image);
    OH_Drawing_PenDestroy(pen);
}