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
#include <map>
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"


typedef enum OperateFunctionBitmap {
//operate function
OperateFunctionBitmapGetWidth = 0,
OperateFunctionBitmapGetHeight,
OperateFunctionBitmapGetColorFormat,
OperateFunctionBitmapGetAlphaFormat,
OperateFunctionBitmapGetPixels,
OperateFunctionBitmapGetImageInfo,
OperateFunctionBitmapReadPixels,
};

typedef enum {
//setting function
FunctionBitmapCreate = 0,
FunctionBitmapDestroy,
FunctionBitmapCreateFromPixels,
FunctionBitmapBuild,
} SettingFunctionBitmap;

typedef enum {
//operate function
OperateFunctionImageGetWidth = 0,
OperateFunctionImageGetHeight,
OperateFunctionImageGetImageInfo,
} OperateFunctionImage;

typedef enum {
//setting function
FunctionImageCreate = 0,
FunctionImageDestroy,
FunctionImageCreateFromPixels,
FunctionImageBuild,
} SettingFunctionImage;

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
private:
    void BitmapGetWidthTest(OH_Drawing_Bitmap* bitmap);
    void BitmapGetHeightTest(OH_Drawing_Bitmap* bitmap);
    void BitmapGetColorFormatTest(OH_Drawing_Bitmap* bitmap);
    void BitmapGetAlphaFormatTest(OH_Drawing_Bitmap* bitmap);
    void BitmapGetPixelsTest(OH_Drawing_Bitmap* bitmap);
    void BitmapGetImageInfoTest(OH_Drawing_Bitmap* bitmap);
    void BitmapReadPixelsTest(OH_Drawing_Bitmap* bitmap);
    using HandlerFunc = std::function<void(OH_Drawing_Bitmap*)>;
    std::map<uint32_t, HandlerFunc> handlers_ = {
        {OperateFunctionBitmapGetWidth,
            [this](OH_Drawing_Bitmap* bitmap) { return BitmapGetWidthTest(bitmap);}},
         {OperateFunctionBitmapGetHeight,
            [this](OH_Drawing_Bitmap* image) { return BitmapGetHeightTest(bitmap);}},
         {OperateFunctionBitmapGetColorFormat,
            [this](OH_Drawing_Bitmap* bitmap) { return BitmapGetColorFormatTest(bitmap);}},
         {OperateFunctionBitmapGetAlphaFormat,
            [this](OH_Drawing_Bitmap* bitmap) { return BitmapGetAlphaFormatTest(bitmap);}},
         {OperateFunctionBitmapGetPixels,
            [this](OH_Drawing_Bitmap* bitmap) { return BitmapGetPixelsTest(bitmap);}},
         {OperateFunctionBitmapGetImageInfo,
            [this](OH_Drawing_Bitmap* bitmap) { return BitmapGetImageInfoTest(bitmap);}},
        {OperateFunctionBitmapReadPixels,
            [this](OH_Drawing_Bitmap* bitmap) { return BitmapReadPixelsTest(bitmap);}}
       };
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