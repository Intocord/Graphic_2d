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

#ifndef STABILITY_BITMAP_TEST_H
#define STABILITY_BITMAP_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class StabilityBitmapCreate : public TestBase {
public:
    StabilityBitmapCreate()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityBitmapCreate";
    }
    ~StabilityBitmapCreate() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class StabilityBitmapCreateFromPixels : public TestBase {
public:
    StabilityBitmapCreateFromPixels()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityBitmapCreateFromPixels";
    }
    ~StabilityBitmapCreateFromPixels() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class StabilityBitmapInit : public TestBase {
public:
    StabilityBitmapInit()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityBitmapInit";
    }
    ~StabilityBitmapInit() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class StabilityBitmapRandInvoke : public TestBase {
public:
    StabilityBitmapRandInvoke()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityBitmapRandInvoke";
    }
    ~StabilityBitmapRandInvoke() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class StabilityImageCreate : public TestBase {
public:
    StabilityImageCreate()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityImageCreate";
    }
    ~StabilityImageCreate() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class StabilityImageInvoke : public TestBase {
public:
    StabilityImageInvoke()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityImageInvoke";
    }
    ~StabilityImageInvoke() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class StabilityImageRandInvoke : public TestBase {
public:
    StabilityImageRandInvoke()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityImageRandInvoke";
    }
    ~StabilityImageRandInvoke() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

#endif // STABILITY_BITMAP_TEST_H