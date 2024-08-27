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

#ifndef STABILITY_REGION_TEST_H
#define STABILITY_REGION_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"
class RegionCreateStability : public TestBase {
public:
    RegionCreateStability()
    {
        fileName_ = "RegionCreateStability";
    }
    ~RegionCreateStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class RegionAllStability : public TestBase {
public:
    RegionAllStability()
    {
        fileName_ = "RegionAllStability";
    }
    ~RegionAllStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class RegionRandomFuncStability : public TestBase {
public:
    RegionRandomFuncStability()
    {
        fileName_ = "RegionRandomFuncStability";
    }
    ~RegionRandomFuncStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
#endif // STABILITY_REGION_TEST_H
