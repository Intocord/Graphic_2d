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
#include "font_measure_text_test.h"

#include <cstddef>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_mask_filter.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_region.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_text_blob.h>

#include "test_common.h"

#include "common/log_common.h"
const int FONT_SIZE = 50;

/*
 * OH_Drawing_FontMeasureText接口正常入参验证,第五个参数传空
 * OH_Drawing_FontMeasureText接口正常入参验证,第四个参数枚举值各种情况
 * OH_Drawing_FontMeasureText接口正常入参验证,第五个参数边界框设置小于文本大小
 * OH_Drawing_FontMeasureText接口正常入参验证，text传入特殊字符
 * OH_Drawing_FontMeasureText接口正常入参验证，text传入中文
 */
void FunctionFontMeasureText::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("FunctionFontMeasureText OnTestReliability");
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    OH_Drawing_FontSetTextSize(font, FONT_SIZE);
    OH_Drawing_FontMeasureText(font, text_, strlen(text_), textEncoding_, bounds_, &textWidth_);
    DRAWING_LOGI("textwidth,boundsh,boundsw,%{public}f,%{public}f,%{public}f", textWidth_,
        OH_Drawing_RectGetHeight(bounds_), OH_Drawing_RectGetWidth(bounds_));
    OH_Drawing_TextBlob* textblob = OH_Drawing_TextBlobCreateFromText(text_, strlen(text_), font, TEXT_ENCODING_UTF8);
    OH_Drawing_CanvasDrawTextBlob(canvas, textblob, 100, 100); // 100, 100 for test
    OH_Drawing_RectDestroy(bounds_);
    OH_Drawing_TextBlobDestroy(textblob);
    OH_Drawing_FontDestroy(font);
}
