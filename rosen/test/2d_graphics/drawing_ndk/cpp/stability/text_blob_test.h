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

#ifndef STABILITY_TEXT_BLOB_TEST_H
#define STABILITY_TEXT_BLOB_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

typedef enum {
    // setting function
    SETTING_FUNCTION_TEXT_BLOB_BUILDER_CREATE = 0,
    SETTING_FUNCTION_TEXT_BLOB_CREATE_FROM_POS_TEXT,
    SETTING_FUNCTION_TEXT_BLOB_CREATE_FROM_STRING,
    SETTING_FUNCTION_TEXT_BLOB_GET_BOUNDS,
    SETTING_FUNCTION_TEXT_BLOB_UNIQUE_ID,
    SETTING_FUNCTION_TEXT_BLOB_BUILDER_ALLOC_RUN_POS,
    SETTING_FUNCTION_TEXT_BLOB_BUILDER_MAKE,
} SetttingFunctionTextBlob;

// TextBlobBuilderCreate-TextBlobBuilderMake-TextBlobDestroy-TextBlobBuilderDestroy循环
class TextBlobBuilderCreateStability : public TestBase {
public:
    TextBlobBuilderCreateStability()
    {
        fileName_ = "TextBlobBuilderCreateStability";
    }
    ~TextBlobBuilderCreateStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

// TextBlobCreateFromText-TextBlobDestroy循环
class TextBlobCreateFromTextStability : public TestBase {
public:
    TextBlobCreateFromTextStability()
    {
        fileName_ = "TextBlobCreateFromTextStability";
    }
    ~TextBlobCreateFromTextStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

// TextBlobCreateFromString-TextBlobDestroy循环
class TextBlobCreateFromStringStability : public TestBase {
public:
    TextBlobCreateFromStringStability()
    {
        fileName_ = "TextBlobCreateFromStringStability";
    }
    ~TextBlobCreateFromStringStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

// TextBlobCreateFromPosText-TextBlobDestroy循环
class TextBlobCreateFromPosTextStability : public TestBase {
public:
    TextBlobCreateFromPosTextStability()
    {
        fileName_ = "TextBlobCreateFromPosTextStability";
    }
    ~TextBlobCreateFromPosTextStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
// TextBlobBuilderAllocRunPos-TextBlobBuilderDestroy循环
class TextBlobBuilderAllocRunPosStability : public TestBase {
public:
    TextBlobBuilderAllocRunPosStability()
    {
        fileName_ = "TextBlobBuilderAllocRunPosStability";
    }
    ~TextBlobBuilderAllocRunPosStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

// TextBlobCreate-相关配置接口全调用-TextBlobDestroy循环
// OH_Drawing_TextBlobGetBounds,
// OH_Drawing_TextBlobUniqueID,
class TextBlobRandomFuncStability : public TestBase {
public:
    TextBlobRandomFuncStability()
    {
        fileName_ = "TextBlobRandomFuncStability";
    }
    ~TextBlobRandomFuncStability() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

#endif // STABILITY_TEXT_BLOB_TEST_H
