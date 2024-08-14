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

#ifndef INTERFACE_ROUND_RECT_TEST_H
#define INTERFACE_ROUND_RECT_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_round_rect.h>

#include "test_base.h"
#include "test_common.h"

class RoundRectCreate : public TestBase {
public:
    explicit RoundRectCreate(int type) : TestBase(type)
    {
        fileName_ = "RoundRectCreate";
    };
    ~RoundRectCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RoundRectSetCorner : public TestBase {
public:
    explicit RoundRectSetCorner(int type) : TestBase(type)
    {
        fileName_ = "RoundRectSetCorner";
    };
    ~RoundRectSetCorner() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RoundRectGetCorner : public TestBase {
public:
    explicit RoundRectGetCorner(int type) : TestBase(type)
    {
        fileName_ = "RoundRectGetCorner";
    };
    ~RoundRectGetCorner() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RoundRectOffset : public TestBase {
public:
    explicit RoundRectOffset(int type) : TestBase(type)
    {
        fileName_ = "RoundRectOffset";
    };
    ~RoundRectOffset() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // INTERFACE_ROUND_RECT_TEST_H