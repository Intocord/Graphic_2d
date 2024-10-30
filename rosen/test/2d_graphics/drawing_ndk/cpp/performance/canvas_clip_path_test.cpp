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

#include "canvas_clip_path_test.h"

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

void PerformanceCanvasClipPathLine::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("PerformanceCanvasClipPathLine OnTestPerformance OH_Drawing_CanvasClipPath");

    if (!canvas) {
        DRAWING_LOGE("PerformanceCanvasClipPathLine OnTestPerformance canvas ==nullptr");
        return;
    }
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    performance_->AttachWithType(canvas, attachType_);

    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(path, 0, 0);
    TestRend rand = TestRend();
    for (int j = 1; j <= 1000; j++) {                                          // 1000 for test
        for (int i = 0; i < 1000; i++) {                                       // 1000 for test
            int x = rand.nextUScalar1() * 2;                                   // 2 for test
            OH_Drawing_PathLineTo(path, i * 2 + x, (i % 2) * 2 + 2 * (j - 1)); // 2 for test
        }
        OH_Drawing_PathMoveTo(path, 0, 2 * j); // 2 for test
    }
    OH_Drawing_CanvasDrawPath(canvas, path);
    int drawCount = 10;
    for (int i = 0; i < drawCount; i++) {
        OH_Drawing_CanvasClipPath(canvas, path, OH_Drawing_CanvasClipOp::INTERSECT, true);
    }

    OH_Drawing_PathDestroy(path);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
}

void PerformanceCanvasClipPathCurve::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("PerformanceCanvasClipPathCurve OnTestPerformance OH_Drawing_CanvasClipPath");

    if (!canvas) {
        DRAWING_LOGE("PerformanceCanvasClipPathCurve OnTestPerformance canvas ==nullptr");
        return;
    }
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    performance_->AttachWithType(canvas, attachType_);

    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    for (int j = 0; j < 50; j++) {                                                          // 50 for test
        for (int i = 0; i < 50; i++) {                                                      // 50 for test
            OH_Drawing_PathMoveTo(path, (i + 1) * 20, 5 + j * 10);                          // 5 20 50 for test
            OH_Drawing_PathArcTo(path, i * 20, j * 10, (i + 1) * 20, (j + 1) * 10, 0, 180); // 10 20 180 for test
            OH_Drawing_PathQuadTo(path, 10 + i * 20, j * 10, (i + 1) * 20, 5 + j * 10);     // 5 10 20 for test
        }
        OH_Drawing_CanvasDrawPath(canvas, path);
    }
    int drawCount = 10;
    for (int j = 0; j < drawCount; j++) {
        OH_Drawing_CanvasClipPath(canvas, path, OH_Drawing_CanvasClipOp::INTERSECT, true);
    }

    OH_Drawing_PathDestroy(path);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
}