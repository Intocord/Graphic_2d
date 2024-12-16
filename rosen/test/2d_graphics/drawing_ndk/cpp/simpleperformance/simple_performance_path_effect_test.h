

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

#ifndef SIMPLE_PERFORMANCE_PATH_EFFECT_TEST_H
#define SIMPLE_PERFORMANCE_PATH_EFFECT_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"


class SimplePerformancePathEffectCreateDiscretePathEffect : public TestBase {
public:
    SimplePerformancePathEffectCreateDiscretePathEffect(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathEffectCreateDiscretePathEffect";
    }
    ~SimplePerformancePathEffectCreateDiscretePathEffect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathEffectCreateCornerPathEffect : public TestBase {
public:
    SimplePerformancePathEffectCreateCornerPathEffect(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathEffectCreateCornerPathEffect";
    }
    ~SimplePerformancePathEffectCreateCornerPathEffect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathEffectCreateComposePathEffect : public TestBase {
public:
    SimplePerformancePathEffectCreateComposePathEffect(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathEffectCreateComposePathEffect";
    }
    ~SimplePerformancePathEffectCreateComposePathEffect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathEffectCreatePathDashEffect : public TestBase {
public:
    SimplePerformancePathEffectCreatePathDashEffect(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathEffectCreatePathDashEffect";
    }
    ~SimplePerformancePathEffectCreatePathDashEffect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathEffectCreateSumPathEffect : public TestBase {
public:
    SimplePerformancePathEffectCreateSumPathEffect(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathEffectCreateSumPathEffect";
    }
    ~SimplePerformancePathEffectCreateSumPathEffect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // SIMPLE_PERFORMANCE_PATH_EFFECT_TEST_H