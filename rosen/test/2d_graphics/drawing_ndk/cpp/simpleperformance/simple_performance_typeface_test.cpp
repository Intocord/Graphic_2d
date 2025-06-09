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

#include "simple_performance_typeface_test.h"

#include "test_common.h"

#include "common/log_common.h"

void SimplePerformanceTypefaceCreateDefault::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Typeface* typeface = OH_Drawing_TypefaceCreateDefault();
        OH_Drawing_TypefaceDestroy(typeface);
    }
}

void SimplePerformanceTypefaceCreateFromFile::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    const char* path = "oom_score_adj";
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Typeface* typeface = OH_Drawing_TypefaceCreateFromFile(path, 0);
        OH_Drawing_TypefaceDestroy(typeface);
    }
}

void SimplePerformanceTypefaceCreateFromStream::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    char data[] = "Hello, World!";
    size_t length = sizeof(data) - 1;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MemoryStream* memoryStream = OH_Drawing_MemoryStreamCreate(data, length, true);
        OH_Drawing_Typeface* typeface = OH_Drawing_TypefaceCreateFromStream(memoryStream, 0);
        OH_Drawing_TypefaceDestroy(typeface);
    }
}