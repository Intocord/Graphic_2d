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

#ifndef INTERFACE_POINT_TEST_H
#define INTERFACE_POINT_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_point.h>

#include "test_base.h"
#include "test_common.h"

class PointCreate : public TestBase {
public:
    explicit PointCreate(int type) : TestBase(type)
    {
        fileName_ = "PointCreate";
    };
    ~PointCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PointGetX : public TestBase {
public:
    explicit PointGetX(int type) : TestBase(type)
    {
        fileName_ = "PointGetX";
    };
    ~PointGetX() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PointGetY : public TestBase {
public:
    explicit PointGetY(int type) : TestBase(type)
    {
        fileName_ = "PointGetY";
    };
    ~PointGetY() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PointSet : public TestBase {
public:
    explicit PointSet(int type) : TestBase(type)
    {
        fileName_ = "PointSet";
    };
    ~PointSet() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
#endif // INTERFACE_POINT_TEST_H