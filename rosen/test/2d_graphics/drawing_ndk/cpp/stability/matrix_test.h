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

#ifndef STABILITY_MATRIX_TEST_H
#define STABILITY_MATRIX_TEST_H

#include "test_base.h"
#include "test_common.h"

// MatrixCreate-MatrixDestroy循环
class MatrixCreateStability : public TestBase {
public:
    MatrixCreateStability()
    {
        fileName_ = "MatrixCreateStability";
    }
    ~MatrixCreateStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
// MatrixCreateRotation-MatrixDestroy循环
class MatrixCreateRotationStability : public TestBase {
public:
    MatrixCreateRotationStability()
    {
        fileName_ = "MatrixCreateRotationStability";
    }
    ~MatrixCreateRotationStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
// MatrixCreateScale-MatrixDestroy循环
class MatrixCreateScaleStability : public TestBase {
public:
    MatrixCreateScaleStability()
    {
        fileName_ = "MatrixCreateScaleStability";
    }
    ~MatrixCreateScaleStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
// MatrixCreateTranslation-MatrixDestroy循环
class MatrixCreateTranslationStability : public TestBase {
public:
    MatrixCreateTranslationStability()
    {
        fileName_ = "MatrixCreateTranslationStability";
    }
    ~MatrixCreateTranslationStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
// MatrixCreate-相关配置接口全调用-MatrixDestroy循环
class MatrixAllStability : public TestBase {
public:
    MatrixAllStability()
    {
        fileName_ = "MatrixAllStability";
    }
    ~MatrixAllStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
// Matrix相关操作接口随机循环调用
class MatrixRandomStability : public TestBase {
public:
    MatrixRandomStability()
    {
        fileName_ = "MatrixRandomStability";
    }
    ~MatrixRandomStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
#endif // STABILITY_MATRIX_TEST_H