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

#ifndef STABILITY_CANVAS_TEST_H
#define STABILITY_CANVAS_TEST_H
#include "test_base.h"

class StabilityCanvasCreate : public TestBase {
public:
    StabilityCanvasCreate()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityCanvasCreate";
    }
    ~StabilityCanvasCreate() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class StabilityCanvasInvoke : public TestBase {
public:
    StabilityCanvasInvoke()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityCanvasInvoke";
    }
    ~StabilityCanvasInvoke() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class StabilityCanvasSave : public TestBase {
public:
    StabilityCanvasSave()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityCanvasSave";
    }
    ~StabilityCanvasSave() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class StabilityCanvasAttach : public TestBase {
public:
    StabilityCanvasAttach()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityCanvasAttach";
    }
    ~StabilityCanvasAttach() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class StabilityCanvasRandInvoke : public TestBase {
public:
    StabilityCanvasRandInvoke()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityCanvasRandInvoke";
    }
    ~StabilityCanvasRandInvoke() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
#endif // STABILITY_CANVAS_TEST_H