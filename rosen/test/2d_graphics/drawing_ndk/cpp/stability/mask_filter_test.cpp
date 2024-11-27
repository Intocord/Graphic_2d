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

#include "mask_filter_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_mask_filter.h>
#include <native_drawing/drawing_rect.h>

#include "test_common.h"

#include "common/log_common.h"

// MaskFilterCreateBlur-MaskFilterDestroy循环
void MaskFilterCreateBlurStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100, 100, 200, 200);
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetColor(brush, DRAW_COLORGREEN);
    OH_Drawing_BrushSetAntiAlias(brush, true);
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    TestRend rand = TestRend();
    for (int i = 0; i < testCount_; i++) {
        float min = 1;
        // 50 for test
        float max = 50;
        float sigma = rand.nextRangeF(min, max);
        OH_Drawing_MaskFilter* maskFilter = OH_Drawing_MaskFilterCreateBlur(
            DrawGetEnum(NORMAL, INNER, i), sigma, true);
        OH_Drawing_MaskFilterDestroy(maskFilter);
        OH_Drawing_FilterSetMaskFilter(filter, maskFilter);
        DRAWING_LOGI("MaskFilterCreateBlurStability OnTestStability %{public}d", i);
    }
    OH_Drawing_BrushSetFilter(brush, filter);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_FilterDestroy(filter);
    OH_Drawing_BrushDestroy(brush);
}
