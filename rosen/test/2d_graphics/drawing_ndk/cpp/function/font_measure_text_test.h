/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef FUNCTION_FONT_MEASURE_TEXT_TEST_H
#define FUNCTION_FONT_MEASURE_TEXT_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>
#include "test_base.h"
#include "test_common.h"
class FunctionFontMeasureText : public TestBase {
public:
    FunctionFontMeasureText()
    {
        fileName_ = "FunctionFontMeasureText";
    }
    ~FunctionFontMeasureText() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};
class FunctionFontMeasureText2 : public TestBase {
public:
    FunctionFontMeasureText2()
    {
        fileName_ = "FunctionFontMeasureText2";
    }
    ~FunctionFontMeasureText2() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};
class FunctionFontMeasureText3 : public TestBase {
public:
    FunctionFontMeasureText3()
    {
        fileName_ = "FunctionFontMeasureText3";
    }
    ~FunctionFontMeasureText3() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};
class FunctionFontMeasureText4 : public TestBase {
public:
    FunctionFontMeasureText4()
    {
        fileName_ = "FunctionFontMeasureText4";
    }
    ~FunctionFontMeasureText4() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};
class FunctionFontMeasureText5 : public TestBase {
public:
    FunctionFontMeasureText5()
    {
        fileName_ = "FunctionFontMeasureText5";
    }
    ~FunctionFontMeasureText5() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};
#endif // FUNCTION_FONT_MEASURE_TEXT_TEST_H
