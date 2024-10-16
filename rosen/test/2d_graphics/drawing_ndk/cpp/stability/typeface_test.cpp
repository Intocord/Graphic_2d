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

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_memory_stream.h>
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
#include <native_drawing/drawing_typeface.h>
#include <native_drawing/drawing_types.h>

#include "test_common.h"

#include "common/log_common.h"
// TypefaceCreateDefault-TypefaceDestroy循环
void TypefaceCreateDefaultStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("TypefaceCreateDefaultStability OnTestStability");
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("typeFace=%{public}d ", i);
        OH_Drawing_Typeface* typeFace = OH_Drawing_TypefaceCreateDefault();
        OH_Drawing_TypefaceDestroy(typeFace);
    }
}
// TypefaceCreateFromFile-TypefaceDestroy循环
void TypefaceCreateFromFileStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("TypefaceCreateFromFileStability OnTestStability");
    const char path[] = "hello%&(*$#&**(*(";
    TestRend rand;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("typefaceCreateDefault=%{public}d ", i);
        OH_Drawing_Typeface* typeFace = OH_Drawing_TypefaceCreateFromFile(path, rand.nextULessThan(17));
        OH_Drawing_TypefaceDestroy(typeFace);
    }
}
// TypefaceCreateFromStream-TypefaceDestroy循环
void TypefaceCreateFromStreamStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("TypefaceCreateFromStreamStability OnTestStability");
    const char data[] = "hello%&(*$#&**(*(";
    size_t length = sizeof(data);
    OH_Drawing_MemoryStream* memoryStream = nullptr;
    for (int i = 0; i < testCount_; i++) {
        DRAWING_LOGI("TypefaceCreateFromStreamStability=%{public}d ", i);
        memoryStream = OH_Drawing_MemoryStreamCreate(data, length, true);
        OH_Drawing_Typeface* typeface = OH_Drawing_TypefaceCreateFromStream(memoryStream, 0);
        OH_Drawing_TypefaceDestroy(typeface);
    }
}
