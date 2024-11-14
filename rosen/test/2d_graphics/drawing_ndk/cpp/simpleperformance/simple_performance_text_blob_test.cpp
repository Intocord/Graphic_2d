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

#include "simple_performance_text_blob_test.h"

#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_text_blob.h>

#include "test_common.h"

#include "common/log_common.h"

void SimplePerformanceTextBlobBuilderCreate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_TextBlobBuilder* builder = OH_Drawing_TextBlobBuilderCreate();
        OH_Drawing_TextBlobBuilderDestroy(builder);
    }
}

void SimplePerformanceTextBlobCreateFromText::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    const char* str = "123456";
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromText(str, strlen(str), font,
            OH_Drawing_TextEncoding::TEXT_ENCODING_UTF8);
        OH_Drawing_TextBlobDestroy(textBlob);
    }
    OH_Drawing_FontDestroy(font);
}

void SimplePerformanceTextBlobCreateFromPosText::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    const char* str = "123456";
    int count = strlen(str);
    OH_Drawing_Point2D pts[count];
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromPosText(str, count, &pts[0], font,
            OH_Drawing_TextEncoding::TEXT_ENCODING_UTF8);
        OH_Drawing_TextBlobDestroy(textBlob);
    }
    OH_Drawing_FontDestroy(font);
}

void SimplePerformanceTextBlobCreateFromString::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    const char* str = "123456";
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString(str, font,
            OH_Drawing_TextEncoding::TEXT_ENCODING_UTF8);
        OH_Drawing_TextBlobDestroy(textBlob);
    }
    OH_Drawing_FontDestroy(font);
}

void SimplePerformanceTextBlobGetBounds::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    const char* str = "123456";
    OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString(str, font,
        OH_Drawing_TextEncoding::TEXT_ENCODING_UTF8);
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, 100, 100); // 创建一个矩形 100 100
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_TextBlobGetBounds(textBlob, rect);
    }
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_TextBlobDestroy(textBlob);
    OH_Drawing_FontDestroy(font);
}

void SimplePerformanceTextBlobBuilderAllocRunPos::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    OH_Drawing_TextBlobBuilder* builder = OH_Drawing_TextBlobBuilderCreate();
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, 100, 100); // 创建一个矩形 100 100
    const int count = 9; // 9 个字形
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_TextBlobBuilderAllocRunPos(builder, font, count, rect);
    }
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_TextBlobBuilderDestroy(builder);
    OH_Drawing_FontDestroy(font);
}

void SimplePerformanceTextBlobUniqueID::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    const char* str = "123456";
    OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString(str, font,
        OH_Drawing_TextEncoding::TEXT_ENCODING_UTF8);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_TextBlobUniqueID(textBlob);
    }
    OH_Drawing_TextBlobDestroy(textBlob);
    OH_Drawing_FontDestroy(font);
}

void SimplePerformanceTextBlobBuilderMake::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_TextBlobBuilder* builder = OH_Drawing_TextBlobBuilderCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_TextBlobBuilderMake(builder);
    }
    OH_Drawing_TextBlobBuilderDestroy(builder);
}
