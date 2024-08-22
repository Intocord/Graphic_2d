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

#ifndef STABILITY_RECT_TEST_H
#define STABILITY_RECT_TEST_H

#include "test_base.h"
#include "test_common.h"

// RectCreate-RectDestroy循环
class RectCreateStability : public TestBase {
public:
    RectCreateStability()
    {
        fileName_ = "RectCreateStability";
    }
    ~RectCreateStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
// RectCopy-RectDestroy循环
class RectCopyStability : public TestBase {
public:
    RectCopyStability()
    {
        fileName_ = "RectCopyStability";
    }
    ~RectCopyStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
// RectCreate-相关配置接口全调用-RectDestroy循环
class RectAllStability : public TestBase {
public:
    RectAllStability()
    {
        fileName_ = "RectAllStability";
    }
    ~RectAllStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
// Rec相关操作接口随机循环调用
class RectRandomStability : public TestBase {
public:
    RectRandomStability()
    {
        fileName_ = "RectRandomStability";
    }
    ~RectRandomStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
#endif // STABILITY_RECT_TEST_H