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

#include "text_blob_test.h"

#include <cstdint>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_font.h>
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
#include <native_drawing/drawing_shadow_layer.h>
#include <native_drawing/drawing_text_blob.h>
#include <native_drawing/drawing_types.h>

#include "test_common.h"

#include "common/log_common.h"
// TextBlobBuilderCreate-TextBlobBuilderMake-TextBlobDestroy-TextBlobBuilderDestroy循环
void TextBlobBuilderCreateStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("TextBlobBuilderCreate OnTestStability");
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("TextBlobBuilderCreate=%{public}d ", i);
        OH_Drawing_TextBlobBuilder* textBlobBuilder = OH_Drawing_TextBlobBuilderCreate();
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobBuilderMake(textBlobBuilder);
        OH_Drawing_TextBlobDestroy(textBlob);
        OH_Drawing_TextBlobBuilderDestroy(textBlobBuilder);
    }
}
// TextBlobCreateFromText-TextBlobDestroy循环
void TextBlobCreateFromTextStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("TextBlobCreateFromText OnTestStability");
    const char* text = "hello%&(*$#&**(*(";
    size_t len = strlen(text);
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("TextBlobCreateFromText=%{public}d ", i);
        OH_Drawing_TextBlob* textblob = OH_Drawing_TextBlobCreateFromText(text, len, font,
            DrawGetEnum(TEXT_ENCODING_UTF8, TEXT_ENCODING_GLYPH_ID, i));
        OH_Drawing_TextBlobDestroy(textblob);
    }
    OH_Drawing_FontDestroy(font);
}
// TextBlobCreateFromPosText-TextBlobDestroy循环
void TextBlobCreateFromStringStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("TextBlobCreateFromString OnTestStability");
    const char* text = "hello%&(*$#&**(*(";
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("TextBlobCreateFromString=%{public}d ", i);
        OH_Drawing_TextBlob* textblob = OH_Drawing_TextBlobCreateFromString(text, font,
            DrawGetEnum(TEXT_ENCODING_UTF8, TEXT_ENCODING_GLYPH_ID, i));
        OH_Drawing_TextBlobDestroy(textblob);
    }
    OH_Drawing_FontDestroy(font);
}
// TextBlobCreateFromString-TextBlobDestroy循环
void TextBlobCreateFromPosTextStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("TextBlobCreateFromPosText OnTestStability");
    TestRend rand;
    const char* text = "hello%&(*$#&**(*(";
    size_t len = strlen(text);
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("TextBlobCreateFromPosText=%{public}d ", i);
        OH_Drawing_Point2D pos = { rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_) };
        OH_Drawing_TextBlob* textblob = OH_Drawing_TextBlobCreateFromPosText(text, len, &pos, font,
            DrawGetEnum(TEXT_ENCODING_UTF8, TEXT_ENCODING_GLYPH_ID, i));
        OH_Drawing_TextBlobDestroy(textblob);
    }
    OH_Drawing_FontDestroy(font);
}
// TextBlobBuilderAllocRunPos-TextBlobBuilderDestroy循环
void TextBlobBuilderAllocRunPosStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("TextBlobBuilderAllocRunPos OnTestStability");
    TestRend rand;
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("TextBlobBuilderAllocRunPos=%{public}d ", i);
        int32_t count = (int32_t)rand.nextULessThan(bitmapHeight_);
        OH_Drawing_Rect* rect = OH_Drawing_RectCreate(rand.nextULessThan(bitmapWidth_),
            rand.nextULessThan(bitmapWidth_), rand.nextULessThan(bitmapWidth_), rand.nextULessThan(bitmapWidth_));
        OH_Drawing_TextBlobBuilder* textBlobBuilder = OH_Drawing_TextBlobBuilderCreate();
        const OH_Drawing_RunBuffer* buffer = OH_Drawing_TextBlobBuilderAllocRunPos(textBlobBuilder, font, count, rect);
        DRAWING_LOGI("buffer build");
        OH_Drawing_RectDestroy(rect);
    }
    OH_Drawing_FontDestroy(font);
}
// TextBlobCreate-相关配置接口全调用-TextBlobDestroy循环
void TextBlobRandomFuncStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("TextBlobRandomFunc OnTestStability");
    TestRend rand;
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    const char* text = "hello%&(*$#&**(*(";
    size_t len = strlen(text);
    OH_Drawing_Rect* bound = nullptr;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("TextBlobRandomFunc=%{public}d ", i);
        OH_Drawing_TextBlob* textblob = OH_Drawing_TextBlobCreateFromText(text, len, font,
            DrawGetEnum(TEXT_ENCODING_UTF8, TEXT_ENCODING_GLYPH_ID, i));
        OH_Drawing_Point2D pos = { rand.nextRangeF(0, bitmapWidth_), rand.nextRangeF(0, bitmapHeight_) };
        textblob = OH_Drawing_TextBlobCreateFromPosText(text, len, &pos, font,
            DrawGetEnum(TEXT_ENCODING_UTF8, TEXT_ENCODING_GLYPH_ID, i));
        textblob = OH_Drawing_TextBlobCreateFromString(text, font,
            DrawGetEnum(TEXT_ENCODING_UTF8, TEXT_ENCODING_GLYPH_ID, i));
        OH_Drawing_TextBlobGetBounds(textblob, bound); // 有可能过不了
        OH_Drawing_TextBlobUniqueID(textblob);
        int32_t count = (int32_t)rand.nextULessThan(bitmapHeight_);
        OH_Drawing_Rect* rect = OH_Drawing_RectCreate(rand.nextULessThan(bitmapWidth_),
            rand.nextULessThan(bitmapWidth_), rand.nextULessThan(bitmapWidth_), rand.nextULessThan(bitmapWidth_));
        OH_Drawing_TextBlobBuilder* textBlobBuilder = OH_Drawing_TextBlobBuilderCreate();
        OH_Drawing_TextBlobBuilderAllocRunPos(textBlobBuilder, font, count, rect);
        OH_Drawing_TextBlobDestroy(textblob);
        OH_Drawing_TextBlobBuilderDestroy(textBlobBuilder);
    }
    OH_Drawing_FontDestroy(font);
}