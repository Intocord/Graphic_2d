/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#include <cstddef>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_mask_filter.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_region.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_text_blob.h>
#include "test_common.h"
#include "common/log_common.h"
#include "font_measure_text_test.h"

const int FONT_SIZE = 50;

// OH_Drawing_FontMeasureText接口正常入参验证,第五个参数传空
void FunctionFontMeasureText::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionFontMeasureText OnTestReliability");
    OH_Drawing_Font *font = OH_Drawing_FontCreate();
    OH_Drawing_FontSetTextSize(font, FONT_SIZE);
    const char *text = "hello world";
    size_t byteLength = strlen(text);
    float textWidth = 50;                                            // 50 for test
    OH_Drawing_Rect *bounds = OH_Drawing_RectCreate(0, 0, 400, 400); // 400, 400 for test
    OH_Drawing_FontMeasureText(font, text, byteLength, TEXT_ENCODING_UTF8, NULL, &textWidth);
    DRAWING_LOGI("textwidth,boundsh,boundsw,%{public}f,%{public}f,%{public}f", textWidth,
        OH_Drawing_RectGetHeight(bounds), OH_Drawing_RectGetWidth(bounds));
    OH_Drawing_TextBlob *textblob = OH_Drawing_TextBlobCreateFromText(text, byteLength, font, TEXT_ENCODING_UTF8);
    OH_Drawing_CanvasDrawTextBlob(canvas, textblob, 100, 100); // 100, 100 for test
    OH_Drawing_RectDestroy(bounds);
    OH_Drawing_TextBlobDestroy(textblob);
    OH_Drawing_FontDestroy(font);
}
// OH_Drawing_FontMeasureText接口正常入参验证,第四个参数枚举值各种情况
void FunctionFontMeasureText2::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionFontMeasureText2 OnTestReliability");
    OH_Drawing_Font *font = OH_Drawing_FontCreate();
    OH_Drawing_FontSetTextSize(font, FONT_SIZE);
    const char *text = "hello world";
    size_t byteLength = strlen(text);
    float textWidth = 50;                                            // 50 for test
    OH_Drawing_Rect *bounds = OH_Drawing_RectCreate(0, 0, 400, 400); // 400, 400 for test
    OH_Drawing_FontMeasureText(font, text, byteLength, TEXT_ENCODING_UTF8, bounds, &textWidth);
    DRAWING_LOGI("textwidth,boundsh,boundsw,%{public}f,%{public}f,%{public}f", textWidth,
        OH_Drawing_RectGetHeight(bounds), OH_Drawing_RectGetWidth(bounds));
    OH_Drawing_TextBlob *textblob = OH_Drawing_TextBlobCreateFromText(text, byteLength, font, TEXT_ENCODING_UTF8);
    OH_Drawing_CanvasDrawTextBlob(canvas, textblob, 100, 100); // 100, 100 for test
    OH_Drawing_TextBlobDestroy(textblob);

    OH_Drawing_FontMeasureText(font, text, byteLength, TEXT_ENCODING_UTF16, bounds, &textWidth);
    OH_Drawing_TextBlob *textblob1 = OH_Drawing_TextBlobCreateFromText(text, byteLength, font, TEXT_ENCODING_UTF8);
    OH_Drawing_CanvasDrawTextBlob(canvas, textblob1, 100, 300); // 100, 300 for test
    OH_Drawing_TextBlobDestroy(textblob1);

    OH_Drawing_FontMeasureText(font, text, byteLength, TEXT_ENCODING_UTF32, bounds, &textWidth);
    DRAWING_LOGI("textwidth,boundsh,boundsw,%{public}f,%{public}f,%{public}f", textWidth,
        OH_Drawing_RectGetHeight(bounds), OH_Drawing_RectGetWidth(bounds));
    OH_Drawing_TextBlob *textblob2 = OH_Drawing_TextBlobCreateFromText(text, byteLength, font, TEXT_ENCODING_UTF8);
    OH_Drawing_CanvasDrawTextBlob(canvas, textblob2, 300, 100); // 300, 100 for test
    OH_Drawing_TextBlobDestroy(textblob2);

    OH_Drawing_FontMeasureText(font, text, byteLength, TEXT_ENCODING_GLYPH_ID, bounds, &textWidth);
    DRAWING_LOGI("textwidth,boundsh,boundsw,%{public}f,%{public}f,%{public}f", textWidth,
        OH_Drawing_RectGetHeight(bounds), OH_Drawing_RectGetWidth(bounds));
    OH_Drawing_TextBlob *textblob3 = OH_Drawing_TextBlobCreateFromText(text, byteLength, font, TEXT_ENCODING_UTF8);
    OH_Drawing_CanvasDrawTextBlob(canvas, textblob3, 300, 300); // 300, 300 for test
    OH_Drawing_TextBlobDestroy(textblob3);

    OH_Drawing_FontDestroy(font);
}
// OH_Drawing_FontMeasureText接口正常入参验证,第五个参数边界框设置小于文本大小
void FunctionFontMeasureText3::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionFontMeasureText3 OnTestReliability");
    OH_Drawing_Font *font = OH_Drawing_FontCreate();
    OH_Drawing_FontSetTextSize(font, 100); // 100 for test
    const char *text = "hello world";
    size_t byteLength = strlen(text);
    float textWidth = 0;
    OH_Drawing_Rect *bounds = OH_Drawing_RectCreate(0, 0, 50, 50); // 50, 50 for test
    OH_Drawing_FontMeasureText(font, text, byteLength, TEXT_ENCODING_UTF8, bounds, &textWidth);
    DRAWING_LOGI("textwidth,boundsh,boundsw,%{public}f,%{public}f,%{public}f", textWidth,
        OH_Drawing_RectGetHeight(bounds), OH_Drawing_RectGetWidth(bounds));
    OH_Drawing_TextBlob *textblob = OH_Drawing_TextBlobCreateFromText(text, byteLength, font, TEXT_ENCODING_UTF8);
    OH_Drawing_CanvasDrawTextBlob(canvas, textblob, 200, 200); // 200, 200 for test
    OH_Drawing_TextBlobDestroy(textblob);
    OH_Drawing_FontDestroy(font);
}
// OH_Drawing_FontMeasureText接口正常入参验证，text传入特殊字符
void FunctionFontMeasureText4::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionFontMeasureText4 OnTestReliability");
    OH_Drawing_Font *font = OH_Drawing_FontCreate();
    OH_Drawing_FontSetTextSize(font, FONT_SIZE);
    const char *text = "$^*)^%)*^@%&^*";
    size_t byteLength = strlen(text);
    float textWidth = 50;                                            // 50 for test
    OH_Drawing_Rect *bounds = OH_Drawing_RectCreate(0, 0, 400, 400); // 400, 400 for test
    OH_Drawing_FontMeasureText(font, text, byteLength, TEXT_ENCODING_UTF8, bounds, &textWidth);
    DRAWING_LOGI("textwidth,boundsh,boundsw,%{public}f,%{public}f,%{public}f", textWidth,
        OH_Drawing_RectGetHeight(bounds), OH_Drawing_RectGetWidth(bounds));
    OH_Drawing_TextBlob *textblob = OH_Drawing_TextBlobCreateFromText(text, byteLength, font, TEXT_ENCODING_UTF8);
    OH_Drawing_CanvasDrawTextBlob(canvas, textblob, 100, 100); // 100, 100 for test
    OH_Drawing_TextBlobDestroy(textblob);
    OH_Drawing_FontDestroy(font);
}
// OH_Drawing_FontMeasureText接口正常入参验证，text传入中文
void FunctionFontMeasureText5::OnTestFunction(OH_Drawing_Canvas *canvas)
{
    DRAWING_LOGI("FunctionFontMeasureText5 OnTestReliability");
    OH_Drawing_Font *font = OH_Drawing_FontCreate();
    OH_Drawing_FontSetTextSize(font, FONT_SIZE);
    const char *text = "中文";
    size_t byteLength = strlen(text);
    float textWidth = 50;                                            // 50 for test
    OH_Drawing_Rect *bounds = OH_Drawing_RectCreate(0, 0, 400, 400); // 400, 400 for test
    OH_Drawing_FontMeasureText(font, text, byteLength, TEXT_ENCODING_UTF8, bounds, &textWidth);
    DRAWING_LOGI("textwidth,boundsh,boundsw,%{public}f,%{public}f,%{public}f", textWidth,
        OH_Drawing_RectGetHeight(bounds), OH_Drawing_RectGetWidth(bounds));
    OH_Drawing_TextBlob *textblob = OH_Drawing_TextBlobCreateFromText(text, byteLength, font, TEXT_ENCODING_UTF8);
    OH_Drawing_CanvasDrawTextBlob(canvas, textblob, 100, 100); // 100, 100 for test
    OH_Drawing_TextBlobDestroy(textblob);
    OH_Drawing_FontDestroy(font);
}