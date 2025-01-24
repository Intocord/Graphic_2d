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

#include "color_filter_test.h"

#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_pen.h>

#include "test_common.h"

void FunctionColorFilterCreateLighting::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_ColorFilter* colorFilter = nullptr;

    colorFilter = OH_Drawing_ColorFilterCreateLighting(0xFFFFFF, 0xFF0000);
    OH_Drawing_ColorFilterDestroy(colorFilter);

    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    colorFilter = OH_Drawing_ColorFilterCreateLighting(0x646464, 0x640000);
    OH_Drawing_FilterSetColorFilter(styleFilter_, colorFilter);
    OH_Drawing_PenSetFilter(stylePen_, styleFilter_);
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_ColorFilterDestroy(colorFilter);
}