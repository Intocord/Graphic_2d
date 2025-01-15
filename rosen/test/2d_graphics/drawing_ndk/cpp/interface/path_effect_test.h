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

#ifndef INTERFACE_PATH_EFFECT_TEST_H
#define INTERFACE_PATH_EFFECT_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class PathEffectCreateCornerPathEffect : public TestBase {
public:
    PathEffectCreateCornerPathEffect(int type) : TestBase(type)
    {
        fileName_ = "PathEffectCreateCornerPathEffect";
    }
    ~PathEffectCreateCornerPathEffect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PathEffectCreateDiscretePathEffect : public TestBase {
public:
    PathEffectCreateDiscretePathEffect(int type) : TestBase(type)
    {
        fileName_ = "PathEffectCreateDiscretePathEffect";
    }
    ~PathEffectCreateDiscretePathEffect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PathEffectCreateComposePathEffect : public TestBase {
public:
    PathEffectCreateComposePathEffect(int type) : TestBase(type)
    {
        fileName_ = "PathEffectCreateComposePathEffect";
    }
    ~PathEffectCreateComposePathEffect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PathEffectCreatePathDashEffect : public TestBase {
public:
    PathEffectCreatePathDashEffect(int type) : TestBase(type)
    {
        fileName_ = "PathEffectCreatePathDashEffect";
    }
    ~PathEffectCreatePathDashEffect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class PathEffectCreateSumPathEffect : public TestBase {
public:
    PathEffectCreateSumPathEffect(int type) : TestBase(type)
    {
        fileName_ = "PathEffectCreateSumPathEffect";
    }
    ~PathEffectCreateSumPathEffect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
#endif // INTERFACE_PATH_EFFECT_TEST_H
