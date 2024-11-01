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

#include "typeface_test.h"

#include <bits/alltypes.h>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_memory_stream.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_text_blob.h>
#include <native_drawing/drawing_typeface.h>

#include "test_common.h"
#include "typeface_test.h"

#include "common/log_common.h"

const float_t NUM_50 = (50);
const float_t NUM_60 = (60);
const float_t NUM_600 = (600);

void FunctionTypefaceIsEqual::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    bool isEqual = false;
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    OH_Drawing_FontSetTextSize(font, NUM_60);
    OH_Drawing_Typeface* typeface_A = OH_Drawing_TypefaceCreateDefault();
    OH_Drawing_FontSetTypeface(font, typeface_A);
    OH_Drawing_Typeface* typeface_B = OH_Drawing_FontGetTypeface(font);
    OH_Drawing_Typeface* typeface_C = OH_Drawing_TypefaceCreateDefault();
    OH_Drawing_Typeface* typeface_D = OH_Drawing_TypefaceCreateFromFile("/system/fonts/HarmonyOS_Sans.ttf", 0);
    OH_Drawing_Typeface* other = OH_Drawing_TypefaceCreateFromFile("/system/fonts/HarmonyOS_Sans.ttf", 0);

    OH_Drawing_TextBlob* textBlob =
        OH_Drawing_TextBlobCreateFromString("Welcome", font, OH_Drawing_TextEncoding::TEXT_ENCODING_UTF8);
    OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, NUM_50, NUM_600);

    OH_Drawing_ErrorCode errcode = OH_Drawing_TypefaceIsEqual(typeface_A, typeface_B, &isEqual);
    DRAWING_LOGE("OH_Drawing_TypefaceIsEqual errcode = %{public}d, isEqual = %{public}d", errcode, isEqual);

    OH_Drawing_ErrorCode err = OH_Drawing_TypefaceIsEqual(typeface_C, typeface_D, &isEqual);
    DRAWING_LOGE("OH_Drawing_TypefaceIsEqual err = %{public}d, isEquals = %{public}d", err, isEqual);

    OH_Drawing_ErrorCode errcode1 = OH_Drawing_TypefaceIsEqual(typeface_A, nullptr, &isEqual);
    DRAWING_LOGE("OH_Drawing_TypefaceIsEqual errcode1 = %{public}d, isEqual = %{public}d", errcode1, isEqual);

    OH_Drawing_ErrorCode errcode2 = OH_Drawing_TypefaceIsEqual(nullptr, typeface_B, &isEqual);
    DRAWING_LOGE("OH_Drawing_TypefaceIsEqual errcode2 = %{public}d, isEqual = %{public}d", errcode2, isEqual);

    OH_Drawing_ErrorCode errcode3 = OH_Drawing_TypefaceIsEqual(typeface_A, typeface_B, nullptr);
    DRAWING_LOGE("OH_Drawing_TypefaceIsEqual errcode3 = %{public}d", errcode3);

    OH_Drawing_ErrorCode errcode4 = OH_Drawing_TypefaceIsEqual(typeface_A, other, &isEqual);
    DRAWING_LOGE("OH_Drawing_TypefaceIsEqual errcode4 = %{public}d, isEqual = %{public}d", errcode4, isEqual);

    OH_Drawing_TextBlobDestroy(textBlob);
    OH_Drawing_FontDestroy(font);
    OH_Drawing_TypefaceDestroy(typeface_A);
    OH_Drawing_TypefaceDestroy(typeface_C);
    OH_Drawing_TypefaceDestroy(typeface_D);
    OH_Drawing_TypefaceDestroy(other);
}