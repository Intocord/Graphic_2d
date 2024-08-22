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

#ifndef STABILITY_ROUND_RECT_TEST_H
#define STABILITY_ROUND_RECT_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"
class RoundRectCreateStability : public TestBase {
public:
    RoundRectCreateStability()
    {
        fileName_ = "RoundRectCreateStability";
    }
    ~RoundRectCreateStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class RoundRectAllStability : public TestBase {
public:
    RoundRectAllStability()
    {
        fileName_ = "RoundRectAllStability";
    }
    ~RoundRectAllStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class RoundRectRandomFuncStability : public TestBase {
public:
    RoundRectRandomFuncStability()
    {
        fileName_ = "RoundRectRandomFuncStability";
    }
    ~RoundRectRandomFuncStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

#endif // STABILITY_ROUND_RECT_TEST_H
