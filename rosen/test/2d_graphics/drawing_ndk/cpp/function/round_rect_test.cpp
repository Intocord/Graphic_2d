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
#include "round_rect_test.h"

#include <cstdint>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_region.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>

#include "test_common.h"

#include "common/log_common.h"

static void DrawRoundRectOffset(
    OH_Drawing_Canvas* canvas, OH_Drawing_Rect* rect, float dx, float dy)
{
    // 5, 5 for test
    OH_Drawing_RoundRect* roundRect = OH_Drawing_RoundRectCreate(rect, 5, 5);
    OH_Drawing_RoundRectOffset(roundRect, dx, dy);
    OH_Drawing_CanvasDrawRoundRect(canvas, roundRect);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RoundRectDestroy(roundRect);
}

static void DrawRoundRect(
    OH_Drawing_Canvas* canvas, float left, float top, float right, float bottom, float xRad, float yRad)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(left, top, right, bottom);
    OH_Drawing_RoundRect* roundRect = OH_Drawing_RoundRectCreate(rect, xRad, yRad);
    OH_Drawing_CanvasDrawRoundRect(canvas, roundRect);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RoundRectDestroy(roundRect);
}

/*
 * OH_Drawing_RoundRectOffset接口绘制图形一半在画布内，一半在画布外
 * OH_Drawing_RoundRectOffset接口绘制图形全部在画布外
 */
void FunctionRoundRectOffset::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("FunctionRoundRectOffset OnTestFunction");
    // reference, -50, 30, 150, 80, 0, 0 for test
    float left_1 = -50;
    float top_1 = 30;
    float right_1 = 150;
    float bottom_1 = 80;
    float dx_1 = 0;
    float dy_1 = 0;
    OH_Drawing_Rect* rect_1 = OH_Drawing_RectCreate(left_1, top_1, right_1, bottom_1);
    DrawRoundRectOffset(canvas, rect_1, dx_1, dy_1);
    // reference,  300, 100, 400, 200, 0, 0 for test
    float left_2 = 300;
    float top_2 = 100;
    float right_2 = 400;
    float bottom_2 = 200;
    float dx_2 = 0;
    float dy_2 = 0;
    OH_Drawing_Rect* rect_2 = OH_Drawing_RectCreate(left_2, top_2, right_2, bottom_2);
    DrawRoundRectOffset(canvas, rect_2, dx_2, dy_2);
    // -50, 100, 150, 200, 20, 30 for test
    float left_3 = -50;
    float top_3 = 100;
    float right_3 = 150;
    float bottom_3 = 100;
    float dx_3 = 20;
    float dy_3 = 30;
    OH_Drawing_Rect* rect_3 = OH_Drawing_RectCreate(left_3, top_3, right_3, bottom_3);
    DrawRoundRectOffset(canvas, rect_3, dx_3, dx_3);
    // 100, -100, 300, -10, 20, 30 for test
    float left_4 = 100;
    float top_4 = -100;
    float right_4 = 300;
    float bottom_4 = -10;
    float dx_4 = 20;
    float dy_4 = 30;
    OH_Drawing_Rect* rect_4 = OH_Drawing_RectCreate(left_4, top_4, right_4, bottom_4);
    DrawRoundRectOffset(canvas, rect_4, dx_4, dy_4);
}

/*
 * OH_Drawing_RoundRectCreate接口异常入参验证传入正方形，参数2,3设置超过正方形边长一半
 * OH_Drawing_RoundRectCreate接口正常入参验证传入长方形，参数2,3设置20,20
 * OH_Drawing_RoundRectCreate接口异常入参验证传入长方形，参数2,3设置超过最短边长一半
 * OH_Drawing_RoundRectCreate接口正常入参验证传入长方形，参数2,3设置20,80
 * OH_Drawing_RoundRectCreate接口绘制图形一半在画布内，一半在画布外
 * OH_Drawing_RoundRectCreate接口绘制图形全部在画布外
 */
void FunctionRoundRectCreate::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("RoundRectCreate OnTestFunction");
    // 100, 470, 200, 570, 60, 60; for test first
    DrawRoundRect(canvas, 100, 470, 200, 570, 60, 60);
    // 100, 360, 300, 460, 20, 20; for test second
    DrawRoundRect(canvas, 100, 360, 300, 460, 20, 20);
    // 100, 250, 300, 350, 80, 80; for test third
    DrawRoundRect(canvas, 100, 250, 300, 350, 80, 80);
    // 100, 100, 300, 200, 20, 80; for test forth
    DrawRoundRect(canvas, 100, 100, 300, 200, 20, 80);
    // -100, -100, 100, 100, 5, 5; for test fifth
    DrawRoundRect(canvas, -100, -100, 100, 100, 5, 5);
    // -100, -100, -20, -20, 5, 5; for test sixth
    DrawRoundRect(canvas, -100, -100, -20, -20, 5, 5);
}
