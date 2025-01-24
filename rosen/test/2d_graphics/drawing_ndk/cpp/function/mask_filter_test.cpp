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
#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_mask_filter.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_text_blob.h>

#include "test_common.h"

void FunctionMaskFilterCreateTable::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    OH_Drawing_FontSetTextSize(font, 40); // textSize 40
    OH_Drawing_TextBlob* stringTextBlob =
        OH_Drawing_TextBlobCreateFromString("welcome to openHarmony", font, TEXT_ENCODING_UTF8);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    // 用于功能对照
    OH_Drawing_CanvasDrawTextBlob(canvas, stringTextBlob, 100, 400); // 水平偏移量 100, 垂直偏移量 400
    OH_Drawing_CanvasDetachBrush(canvas);
    // 创建一个滤波器对象
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    // 创建一个模板滤波器
    OH_Drawing_MaskFilter* maskFilter = nullptr;
    uint8_t table[256] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 100,
    };

    for (int i = 0; i < testCount_; i++) {
        maskFilter = OH_Drawing_MaskFilterCreateTable(table);
    }
    // 为滤波器设置模板
    OH_Drawing_FilterSetMaskFilter(filter, maskFilter);
    // 设置画笔滤波器
    OH_Drawing_BrushSetFilter(brush, filter);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    // 上画布
    OH_Drawing_CanvasDrawTextBlob(canvas, stringTextBlob, 100, 500); // 水平偏移量 100, 垂直偏移量 500
    // 释放
    OH_Drawing_MaskFilterDestroy(maskFilter);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_TextBlobDestroy(stringTextBlob);
    OH_Drawing_FilterDestroy(filter);
    OH_Drawing_BrushDestroy(brush);
}

void FunctionMaskFilterCreateClipTable::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    // 创建画刷brush对象
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    OH_Drawing_FontSetTextSize(font, 40); // textSize 40
    OH_Drawing_TextBlob* stringTextBlob =
        OH_Drawing_TextBlobCreateFromString("welcome to openHarmony", font, TEXT_ENCODING_UTF8);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    // 用于功能对照
    OH_Drawing_CanvasDrawTextBlob(canvas, stringTextBlob, 100, 400); // 水平偏移量 100, 垂直偏移量 400
    OH_Drawing_CanvasDetachBrush(canvas);
    // 创建一个滤波器对象
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    // 创建一个模板滤波器
    OH_Drawing_MaskFilter* maskFilter = nullptr;
    maskFilter = OH_Drawing_MaskFilterCreateClipTable(100, 200); // min 100, max 200
    // 为滤波器设置模板
    OH_Drawing_FilterSetMaskFilter(filter, maskFilter);
    // 设置画笔滤波器
    OH_Drawing_BrushSetFilter(brush, filter);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    // 上画布
    OH_Drawing_CanvasDrawTextBlob(canvas, stringTextBlob, 100, 500); // 水平偏移量 100, 垂直偏移量 500
    // 释放
    OH_Drawing_MaskFilterDestroy(maskFilter);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_FilterDestroy(filter);
    OH_Drawing_BrushDestroy(brush);
    OH_Drawing_TextBlobDestroy(stringTextBlob);
}

void FunctionMaskFilterCreateGammaTable::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    // 创建画刷brush对象
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    OH_Drawing_FontSetTextSize(font, 40); // textSize 40
    OH_Drawing_TextBlob* stringTextBlob =
        OH_Drawing_TextBlobCreateFromString("welcome to openHarmony", font, TEXT_ENCODING_UTF8);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    // 用于功能对照
    OH_Drawing_CanvasDrawTextBlob(canvas, stringTextBlob, 100, 400); // 水平偏移量 100, 垂直偏移量 400
    OH_Drawing_CanvasDetachBrush(canvas);

    // 创建一个滤波器对象
    OH_Drawing_Filter* filter = OH_Drawing_FilterCreate();
    // 创建一个模板滤波器
    OH_Drawing_MaskFilter* maskFilter = nullptr;

    maskFilter = OH_Drawing_MaskFilterCreateGammaTable(4.0); // gamma value 4.0
    // 为滤波器设置模板
    OH_Drawing_FilterSetMaskFilter(filter, maskFilter);
    // 设置画笔滤波器
    OH_Drawing_BrushSetFilter(brush, filter);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    // 上画布
    OH_Drawing_CanvasDrawTextBlob(canvas, stringTextBlob, 100, 500); // 水平偏移量 100, 垂直偏移量 500
    // 释放
    OH_Drawing_MaskFilterDestroy(maskFilter);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_FilterDestroy(filter);
    OH_Drawing_BrushDestroy(brush);
    OH_Drawing_TextBlobDestroy(stringTextBlob);
}