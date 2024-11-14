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

#ifndef SIMPLE_PERFORMANCE_TEXT_BLOB_TEST_H
#define SIMPLE_PERFORMANCE_TEXT_BLOB_TEST_H
#include <bits/alltypes.h>
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"

class SimplePerformanceTextBlobBuilderCreate : public TestBase {
public:
    explicit SimplePerformanceTextBlobBuilderCreate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceTextBlobBuilderCreate";
    };
    ~SimplePerformanceTextBlobBuilderCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceTextBlobCreateFromText : public TestBase {
public:
    explicit SimplePerformanceTextBlobCreateFromText(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceTextBlobCreateFromText";
    };
    ~SimplePerformanceTextBlobCreateFromText() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceTextBlobCreateFromPosText : public TestBase {
public:
    explicit SimplePerformanceTextBlobCreateFromPosText(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceTextBlobCreateFromPosText";
    };
    ~SimplePerformanceTextBlobCreateFromPosText() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceTextBlobCreateFromString : public TestBase {
public:
    explicit SimplePerformanceTextBlobCreateFromString(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceTextBlobCreateFromString";
    };
    ~SimplePerformanceTextBlobCreateFromString() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceTextBlobGetBounds : public TestBase {
public:
    explicit SimplePerformanceTextBlobGetBounds(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceTextBlobGetBounds";
    };
    ~SimplePerformanceTextBlobGetBounds() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceTextBlobBuilderAllocRunPos : public TestBase {
public:
    explicit SimplePerformanceTextBlobBuilderAllocRunPos(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceTextBlobBuilderAllocRunPos";
    };
    ~SimplePerformanceTextBlobBuilderAllocRunPos() override {};

protected:
    int rectWidth_ = 0;
    int rectHeight_ = 0;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceTextBlobUniqueID : public TestBase {
public:
    explicit SimplePerformanceTextBlobUniqueID(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceTextBlobUniqueID";
    };
    ~SimplePerformanceTextBlobUniqueID() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceTextBlobBuilderMake : public TestBase {
public:
    explicit SimplePerformanceTextBlobBuilderMake(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceTextBlobBuilderMake";
    };
    ~SimplePerformanceTextBlobBuilderMake() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // SIMPLE_PERFORMANCE_TEXT_BLOB_TEST_H