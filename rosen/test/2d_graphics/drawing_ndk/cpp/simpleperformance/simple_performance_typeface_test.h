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

#ifndef SIMPLE_PERFORMANCE_TYPEFACE_TEST_H
#define SIMPLE_PERFORMANCE_TYPEFACE_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_memory_stream.h>
#include <native_drawing/drawing_typeface.h>
#include "test_base.h"
#include "test_common.h"

class SimplePerformanceTypefaceCreateDefault : public TestBase {
public:
    explicit SimplePerformanceTypefaceCreateDefault(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceTypefaceCreateDefault";
    }
    ~SimplePerformanceTypefaceCreateDefault() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceTypefaceCreateFromFile : public TestBase {
public:
    explicit SimplePerformanceTypefaceCreateFromFile(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceTypefaceCreateFromFile";
    }
    ~SimplePerformanceTypefaceCreateFromFile() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceTypefaceCreateFromStream : public TestBase {
public:
    explicit SimplePerformanceTypefaceCreateFromStream(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceTypefaceCreateFromStream";
    }
    ~SimplePerformanceTypefaceCreateFromStream() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // SIMPLE_PERFORMANCE_TYPEFACE_TEST_H