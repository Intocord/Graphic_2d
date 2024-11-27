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

#ifndef FUNCTION_RECT_TEST_H
#define FUNCTION_RECT_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class FunctionRectCopy : public TestBase {
public:
    FunctionRectCopy()
    {
        fileName_ = "FunctionRectCopy";
    }
    ~FunctionRectCopy() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionRectSetAndGet : public TestBase {
public:
    FunctionRectSetAndGet()
    {
        fileName_ = "FunctionRectSetAndGet";
    }
    ~FunctionRectSetAndGet() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionRectIntersect : public TestBase {
public:
    FunctionRectIntersect()
    {
        fileName_ = "FunctionRectIntersect";
    }
    ~FunctionRectIntersect() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionRegionSetRect : public TestBase {
public:
    FunctionRegionSetRect()
    {
        fileName_ = "FunctionRegionSetRect";
    }
    ~FunctionRegionSetRect() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};
#endif // FUNCTION_RECT_TEST_H
