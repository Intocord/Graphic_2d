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

#include "simple_performance_image_test.h"

#include <native_drawing/drawing_image.h>

#include "test_common.h"

void SimplePerformanceImageCreate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Image* image = OH_Drawing_ImageCreate();
        OH_Drawing_ImageDestroy(image);
    }
}

void SimplePerformanceImageBuildFromBitmap::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Image* image = OH_Drawing_ImageCreate();
    OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ImageBuildFromBitmap(image, bitmap);
    }
    OH_Drawing_BitmapDestroy(bitmap);
    OH_Drawing_ImageDestroy(image);
}

void SimplePerformanceImageGetWidth::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Image* image = OH_Drawing_ImageCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ImageGetWidth(image);
    }
    OH_Drawing_ImageDestroy(image);
}

void SimplePerformanceImageGetHeight::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Image* image = OH_Drawing_ImageCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ImageGetHeight(image);
    }
    OH_Drawing_ImageDestroy(image);
}

void SimplePerformanceImageGetImageInfo::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Image* image = OH_Drawing_ImageCreate();
    OH_Drawing_Image_Info imageInfo;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_ImageGetImageInfo(image, &imageInfo);
    }
    OH_Drawing_ImageDestroy(image);
}
