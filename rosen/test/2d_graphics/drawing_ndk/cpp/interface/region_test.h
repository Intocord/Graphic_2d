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

#ifndef INTERFACE_REGION_TEST_H
#define INTERFACE_REGION_TEST_H
#include <bits/alltypes.h>
#include <multimedia/player_framework/native_avscreen_capture_base.h>
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_sampling_options.h>

#include "napi/native_api.h"
#include "test_base.h"
#include "test_common.h"

class RegionGetBounds : public TestBase {
public:
    explicit RegionGetBounds(int type) : TestBase(type)
    {
        fileName_ = "RegionGetBounds";
    };
    ~RegionGetBounds() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RegionEquals : public TestBase {
public:
    explicit RegionEquals(int type) : TestBase(type)
    {
        fileName_ = "RegionEquals";
    };
    ~RegionEquals() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RegionQuickContains : public TestBase {
public:
    explicit RegionQuickContains(int type) : TestBase(type)
    {
        fileName_ = "RegionQuickContains";
    };
    ~RegionQuickContains() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RegionQuickReject : public TestBase {
public:
    explicit RegionQuickReject(int type) : TestBase(type)
    {
        fileName_ = "QuickReject";
    };
    ~RegionQuickReject() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RegionOpWithRect : public TestBase {
public:
    explicit RegionOpWithRect(int type) : TestBase(type)
    {
        fileName_ = "RegionOpWithRect";
    };
    ~RegionOpWithRect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RegionTranslate : public TestBase {
public:
    explicit RegionTranslate(int type) : TestBase(type)
    {
        fileName_ = "RegionTranslate";
    };
    ~RegionTranslate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // INTERFACE_REGION_TEST_H
