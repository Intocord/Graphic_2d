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

#ifndef SIMPLE_PERFORMANCE_BITMAP_TEST_H
#define SIMPLE_PERFORMANCE_BITMAP_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class SimplePerformanceBitmapReadPixels : public TestBase {
public:
    explicit SimplePerformanceBitmapReadPixels(int type, OH_Drawing_ColorFormat ct, OH_Drawing_AlphaFormat at)
        : TestBase(type), fCT(ct), fAT(at)
    {
        fileName_ = "SimplePerformanceBitmapReadPixels";
    };
    ~SimplePerformanceBitmapReadPixels() override = default;

protected:
    OH_Drawing_ColorFormat fCT;
    OH_Drawing_AlphaFormat fAT;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBitmapBuild : public TestBase {
public:
    explicit SimplePerformanceBitmapBuild(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBitmapBuild";
    };
    ~SimplePerformanceBitmapBuild() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBitmapCreateFromPixels : public TestBase {
public:
    explicit SimplePerformanceBitmapCreateFromPixels(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBitmapCreateFromPixels";
    };
    ~SimplePerformanceBitmapCreateFromPixels() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBitmapCreate : public TestBase {
public:
    explicit SimplePerformanceBitmapCreate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBitmapCreate";
    };
    ~SimplePerformanceBitmapCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBitmapGetWidth : public TestBase {
public:
    explicit SimplePerformanceBitmapGetWidth(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBitmapGetWidth";
    };
    ~SimplePerformanceBitmapGetWidth() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBitmapGetHeight : public TestBase {
public:
    explicit SimplePerformanceBitmapGetHeight(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBitmapGetHeight";
    };
    ~SimplePerformanceBitmapGetHeight() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBitmapGetPixels : public TestBase {
public:
    explicit SimplePerformanceBitmapGetPixels(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBitmapGetPixels";
    };
    ~SimplePerformanceBitmapGetPixels() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBitmapGetColorFormat : public TestBase {
public:
    explicit SimplePerformanceBitmapGetColorFormat(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBitmapGetColorFormat";
    };
    ~SimplePerformanceBitmapGetColorFormat() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBitmapGetAlphaFormat : public TestBase {
public:
    explicit SimplePerformanceBitmapGetAlphaFormat(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBitmapGetAlphaFormat";
    };
    ~SimplePerformanceBitmapGetAlphaFormat() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceBitmapGetImageInfo : public TestBase {
public:
    explicit SimplePerformanceBitmapGetImageInfo(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceBitmapGetImageInfo";
    };
    ~SimplePerformanceBitmapGetImageInfo() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // SIMPLE_PERFORMANCE_BITMAP_TEST_H
