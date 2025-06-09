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

#ifndef SIMPLE_PERFORMANCE_FONT_TEST_H
#define SIMPLE_PERFORMANCE_FONT_TEST_H
#include "test_base.h"

class SimplePerformanceFontCountText : public TestBase {
public:
    explicit SimplePerformanceFontCountText(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontCountText";
    };
    ~SimplePerformanceFontCountText() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontCreate : public TestBase {
public:
    explicit SimplePerformanceFontCreate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontCreate";
    };
    ~SimplePerformanceFontCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontSetBaselineSnap : public TestBase {
public:
    explicit SimplePerformanceFontSetBaselineSnap(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontSetBaselineSnap";
    };
    ~SimplePerformanceFontSetBaselineSnap() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontIsBaselineSnap : public TestBase {
public:
    explicit SimplePerformanceFontIsBaselineSnap(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontIsBaselineSnap";
    };
    ~SimplePerformanceFontIsBaselineSnap() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontSetSubpixel : public TestBase {
public:
    explicit SimplePerformanceFontSetSubpixel(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontSetSubpixel";
    };
    ~SimplePerformanceFontSetSubpixel() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontIsSubpixel : public TestBase {
public:
    explicit SimplePerformanceFontIsSubpixel(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontIsSubpixel";
    };
    ~SimplePerformanceFontIsSubpixel() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontSetForceAutoHinting : public TestBase {
public:
    explicit SimplePerformanceFontSetForceAutoHinting(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontSetForceAutoHinting";
    };
    ~SimplePerformanceFontSetForceAutoHinting() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontIsForceAutoHinting : public TestBase {
public:
    explicit SimplePerformanceFontIsForceAutoHinting(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontIsForceAutoHinting";
    };
    ~SimplePerformanceFontIsForceAutoHinting() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontGetTextSize : public TestBase {
public:
    explicit SimplePerformanceFontGetTextSize(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontGetTextSize";
    };
    ~SimplePerformanceFontGetTextSize() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontIsLinearText : public TestBase {
public:
    explicit SimplePerformanceFontIsLinearText(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontIsLinearText";
    };
    ~SimplePerformanceFontIsLinearText() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontGetTextSkewX : public TestBase {
public:
    explicit SimplePerformanceFontGetTextSkewX(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontGetTextSkewX";
    };
    ~SimplePerformanceFontGetTextSkewX() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontIsFakeBoldText : public TestBase {
public:
    explicit SimplePerformanceFontIsFakeBoldText(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontIsFakeBoldText";
    };
    ~SimplePerformanceFontIsFakeBoldText() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontSetScaleX : public TestBase {
public:
    explicit SimplePerformanceFontSetScaleX(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontSetScaleX";
    };
    ~SimplePerformanceFontSetScaleX() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontGetScaleX : public TestBase {
public:
    explicit SimplePerformanceFontGetScaleX(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontGetScaleX";
    };
    ~SimplePerformanceFontGetScaleX() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontSetHinting : public TestBase {
public:
    explicit SimplePerformanceFontSetHinting(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontSetHinting";
    };
    ~SimplePerformanceFontSetHinting() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontGetHinting : public TestBase {
public:
    explicit SimplePerformanceFontGetHinting(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontGetHinting";
    };
    ~SimplePerformanceFontGetHinting() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontSetEmbeddedBitmaps : public TestBase {
public:
    explicit SimplePerformanceFontSetEmbeddedBitmaps(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontSetEmbeddedBitmaps";
    };
    ~SimplePerformanceFontSetEmbeddedBitmaps() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontIsEmbeddedBitmaps : public TestBase {
public:
    explicit SimplePerformanceFontIsEmbeddedBitmaps(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontIsEmbeddedBitmaps";
    };
    ~SimplePerformanceFontIsEmbeddedBitmaps() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontSetEdging : public TestBase {
public:
    explicit SimplePerformanceFontSetEdging(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontSetEdging";
    };
    ~SimplePerformanceFontSetEdging() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontGetEdging : public TestBase {
public:
    explicit SimplePerformanceFontGetEdging(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontGetEdging";
    };
    ~SimplePerformanceFontGetEdging() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontSetFakeBoldText : public TestBase {
public:
    explicit SimplePerformanceFontSetFakeBoldText(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontSetFakeBoldText";
    };
    ~SimplePerformanceFontSetFakeBoldText() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontSetLinearText : public TestBase {
public:
    explicit SimplePerformanceFontSetLinearText(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontSetLinearText";
    };
    ~SimplePerformanceFontSetLinearText() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontSetTextSize : public TestBase {
public:
    explicit SimplePerformanceFontSetTextSize(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontSetTextSize";
    };
    ~SimplePerformanceFontSetTextSize() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontSetTextSkewX : public TestBase {
public:
    explicit SimplePerformanceFontSetTextSkewX(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontSetTextSkewX";
    };
    ~SimplePerformanceFontSetTextSkewX() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontSetTypeface : public TestBase {
public:
    explicit SimplePerformanceFontSetTypeface(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontSetTypeface";
    };
    ~SimplePerformanceFontSetTypeface() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontGetMetrics : public TestBase {
public:
    explicit SimplePerformanceFontGetMetrics(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontGetMetrics";
    };
    ~SimplePerformanceFontGetMetrics() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontGetTypeface : public TestBase {
public:
    explicit SimplePerformanceFontGetTypeface(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontGetTypeface";
    };
    ~SimplePerformanceFontGetTypeface() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontGetWidths : public TestBase {
public:
    explicit SimplePerformanceFontGetWidths(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontGetWidths";
    };
    ~SimplePerformanceFontGetWidths() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontTextToGlyphs : public TestBase {
public:
    explicit SimplePerformanceFontTextToGlyphs(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontTextToGlyphs";
    };
    ~SimplePerformanceFontTextToGlyphs() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontMeasureText : public TestBase {
public:
    explicit SimplePerformanceFontMeasureText(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontMeasureText";
    };
    ~SimplePerformanceFontMeasureText() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceFontMeasureSingleCharacter : public TestBase {
public:
    explicit SimplePerformanceFontMeasureSingleCharacter(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceFontMeasureSingleCharacter";
    };
    ~SimplePerformanceFontMeasureSingleCharacter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
#endif // SIMPLE_PERFORMANCE_FONT_TEST_H