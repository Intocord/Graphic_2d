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

#ifndef STABILITY_FILTER_TEST_H
#define STABILITY_FILTER_TEST_H
#include "test_base.h"

class StabilityFilterCreate : public TestBase {
public:
    StabilityFilterCreate()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityFilterCreate";
    }
    ~StabilityFilterCreate() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class StabilityFilterInvoke : public TestBase {
public:
    StabilityFilterInvoke()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityFilterInvoke";
    }
    ~StabilityFilterInvoke() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class StabilityFilterRandInvoke : public TestBase {
public:
    StabilityFilterRandInvoke()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityFilterRandInvoke";
    }
    ~StabilityFilterRandInvoke() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class StabilityImageFilterCreateBlur : public TestBase {
public:
    StabilityImageFilterCreateBlur()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityImageFilterCreateBlur";
    }
    ~StabilityImageFilterCreateBlur() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class StabilityImageFilterCreateFromColorFilter : public TestBase {
public:
    StabilityImageFilterCreateFromColorFilter()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityImageFilterCreateFromColorFilter";
    }
    ~StabilityImageFilterCreateFromColorFilter() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};

class StabilityMaskFilterCreateBlur : public TestBase {
public:
    StabilityMaskFilterCreateBlur()
    {
        bitmapWidth_ = 640;  // 640宽度
        bitmapHeight_ = 480; // 480高度
        fileName_ = "StabilityMaskFilterCreateBlur";
    }
    ~StabilityMaskFilterCreateBlur() override {};

protected:
    void OnTestStability(OH_Drawing_Canvas* canvas) override;
};
#endif // STABILITY_FILTER_TEST_H