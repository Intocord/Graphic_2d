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

#ifndef INTERFACE_FILTER_TEST_H
#define INTERFACE_FILTER_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class FilterCreate : public TestBase {
public:
    explicit FilterCreate(int type) : TestBase(type)
    {
        fileName_ = "FilterCreate";
    }
    ~FilterCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
class FilterSetMaskFilter : public TestBase {
public:
    explicit FilterSetMaskFilter(int type) : TestBase(type)
    {
        fileName_ = "FilterSetMaskFilter";
    }
    ~FilterSetMaskFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
class FilterSetImageFilter : public TestBase {
public:
    explicit FilterSetImageFilter(int type) : TestBase(type)
    {
        fileName_ = "FilterSetImageFilter";
    }
    ~FilterSetImageFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
class FilterSetColorFilter : public TestBase {
public:
    explicit FilterSetColorFilter(int type) : TestBase(type)
    {
        fileName_ = "FilterSetColorFilter";
    }
    ~FilterSetColorFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FilterGetColorFilter : public TestBase {
public:
    explicit FilterGetColorFilter(int type) : TestBase(type)
    {
        fileName_ = "FilterGetColorFilter";
    };
    ~FilterGetColorFilter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
#endif // INTERFACE_FILTER_TEST_H