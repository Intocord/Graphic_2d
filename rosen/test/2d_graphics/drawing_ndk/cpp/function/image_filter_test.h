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

#ifndef FUNCTION_IMAGE_FILTER_TEST_H
#define FUNCTION_IMAGE_FILTER_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class FunctionImageFilterCreateComposeImageFilter : public TestBase {
public:
    explicit FunctionImageFilterCreateComposeImageFilter(int type) : TestBase(type)
    {
        fileName_ = "FunctionImageFilterCreateComposeImageFilter";
    };
    ~FunctionImageFilterCreateComposeImageFilter() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionImageFilterCreateOffsetImageFilter : public TestBase {
public:
    explicit FunctionImageFilterCreateOffsetImageFilter(int type) : TestBase(type)
    {
        fileName_ = "FunctionImageFilterCreateOffsetImageFilter";
    };
    ~FunctionImageFilterCreateOffsetImageFilter() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionImageFilterCreateShaderImageFilter : public TestBase {
public:
    explicit FunctionImageFilterCreateShaderImageFilter(int type) : TestBase(type)
    {
        fileName_ = "FunctionImageFilterCreateShaderImageFilter";
    };
    ~FunctionImageFilterCreateShaderImageFilter() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionImageFilterCreateFromBitmap : public TestBase {
public:
    explicit FunctionImageFilterCreateFromBitmap(int type) : TestBase(type)
    {
        fileName_ = "FunctionImageFilterCreateFromBitmap";
    };
    ~FunctionImageFilterCreateFromBitmap() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionImageFilterCreateFromBitmapWithRect : public TestBase {
public:
    explicit FunctionImageFilterCreateFromBitmapWithRect(int type) : TestBase(type)
    {
        fileName_ = "FunctionImageFilterCreateFromBitmapWithRect";
    };
    ~FunctionImageFilterCreateFromBitmapWithRect() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

class FunctionImageFilterCreateFromBlend : public TestBase {
public:
    explicit FunctionImageFilterCreateFromBlend(int type) : TestBase(type)
    {
        fileName_ = "FunctionImageFilterCreateFromBlend";
    };
    ~FunctionImageFilterCreateFromBlend() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};
#endif // FUNCTION_IMAGE_FILTER_TEST_H