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

#ifndef STABILITY_PATH_TEST_H
#define STABILITY_PATH_TEST_H

#include "test_base.h"
#include "test_common.h"
// PathCreate-PathDestroy循环
class PathCreateStability : public TestBase {
public:
    PathCreateStability()
    {
        fileName_ = "PathCreateStability";
    }
    ~PathCreateStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
// PathCopy-PathDestroy循环
class PathCopyStability : public TestBase {
public:
    PathCopyStability()
    {
        fileName_ = "PathCopyStability";
    }
    ~PathCopyStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
// PathCreate-相关配置接口全调用-PathDestroy循环
class PathAllStability : public TestBase {
public:
    PathAllStability()
    {
        fileName_ = "PathAllStability";
    }
    ~PathAllStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
// Path相关操作接口随机循环调用
class PathRandomStability : public TestBase {
public:
    PathRandomStability()
    {
        fileName_ = "PathRandomStability";
    }
    ~PathRandomStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
#endif // STABILITY_PATH_TEST_H