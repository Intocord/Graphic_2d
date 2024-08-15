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

#ifndef INTERFACE_FONT_TEST_H
#define INTERFACE_FONT_TEST_H
#include "test_base.h"

class FontCountText : public TestBase {
public:
    explicit FontCountText(int type) : TestBase(type)
    {
        fileName_ = "FontCountText";
    };
    ~FontCountText() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontCreate : public TestBase {
public:
    explicit FontCreate(int type) : TestBase(type)
    {
        fileName_ = "FontCreate";
    };
    ~FontCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontSetBaselineSnap : public TestBase {
public:
    explicit FontSetBaselineSnap(int type) : TestBase(type)
    {
        fileName_ = "FontSetBaselineSnap";
    };
    ~FontSetBaselineSnap() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontIsBaselineSnap : public TestBase {
public:
    explicit FontIsBaselineSnap(int type) : TestBase(type)
    {
        fileName_ = "FontIsBaselineSnap";
    };
    ~FontIsBaselineSnap() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontSetSubpixel : public TestBase {
public:
    explicit FontSetSubpixel(int type) : TestBase(type)
    {
        fileName_ = "FontSetSubpixel";
    };
    ~FontSetSubpixel() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontIsSubpixel : public TestBase {
public:
    explicit FontIsSubpixel(int type) : TestBase(type)
    {
        fileName_ = "FontIsSubpixel";
    };
    ~FontIsSubpixel() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontSetForceAutoHinting : public TestBase {
public:
    explicit FontSetForceAutoHinting(int type) : TestBase(type)
    {
        fileName_ = "FontSetForceAutoHinting";
    };
    ~FontSetForceAutoHinting() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontIsForceAutoHinting : public TestBase {
public:
    explicit FontIsForceAutoHinting(int type) : TestBase(type)
    {
        fileName_ = "FontIsForceAutoHinting";
    };
    ~FontIsForceAutoHinting() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontGetTextSize : public TestBase {
public:
    explicit FontGetTextSize(int type) : TestBase(type)
    {
        fileName_ = "FontGetTextSize";
    };
    ~FontGetTextSize() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontIsLinearText : public TestBase {
public:
    explicit FontIsLinearText(int type) : TestBase(type)
    {
        fileName_ = "FontIsLinearText";
    };
    ~FontIsLinearText() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontGetTextSkewX : public TestBase {
public:
    explicit FontGetTextSkewX(int type) : TestBase(type)
    {
        fileName_ = "FontGetTextSkewX";
    };
    ~FontGetTextSkewX() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontIsFakeBoldText : public TestBase {
public:
    explicit FontIsFakeBoldText(int type) : TestBase(type)
    {
        fileName_ = "FontIsFakeBoldText";
    };
    ~FontIsFakeBoldText() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontSetScaleX : public TestBase {
public:
    explicit FontSetScaleX(int type) : TestBase(type)
    {
        fileName_ = "FontSetScaleX";
    };
    ~FontSetScaleX() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontGetScaleX : public TestBase {
public:
    explicit FontGetScaleX(int type) : TestBase(type)
    {
        fileName_ = "FontGetScaleX";
    };
    ~FontGetScaleX() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontSetHinting : public TestBase {
public:
    explicit FontSetHinting(int type) : TestBase(type)
    {
        fileName_ = "FontSetHinting";
    };
    ~FontSetHinting() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
class FontGetHinting : public TestBase {
public:
    explicit FontGetHinting(int type) : TestBase(type)
    {
        fileName_ = "FontGetHinting";
    };
    ~FontGetHinting() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
class FontSetEmbeddedBitmaps : public TestBase {
public:
    explicit FontSetEmbeddedBitmaps(int type) : TestBase(type)
    {
        fileName_ = "FontSetEmbeddedBitmaps";
    };
    ~FontSetEmbeddedBitmaps() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
class FontIsEmbeddedBitmaps : public TestBase {
public:
    explicit FontIsEmbeddedBitmaps(int type) : TestBase(type)
    {
        fileName_ = "FontIsEmbeddedBitmaps";
    };
    ~FontIsEmbeddedBitmaps() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
class FontSetEdging : public TestBase {
public:
    explicit FontSetEdging(int type) : TestBase(type)
    {
        fileName_ = "FontSetEdging";
    };
    ~FontSetEdging() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
class FontGetEdging : public TestBase {
public:
    explicit FontGetEdging(int type) : TestBase(type)
    {
        fileName_ = "FontGetEdging";
    };
    ~FontGetEdging() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
class FontSetFakeBoldText : public TestBase {
public:
    explicit FontSetFakeBoldText(int type) : TestBase(type)
    {
        fileName_ = "FontSetFakeBoldText";
    };
    ~FontSetFakeBoldText() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontSetLinearText : public TestBase {
public:
    explicit FontSetLinearText(int type) : TestBase(type)
    {
        fileName_ = "FontSetLinearText";
    };
    ~FontSetLinearText() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontSetTextSize : public TestBase {
public:
    explicit FontSetTextSize(int type) : TestBase(type)
    {
        fileName_ = "FontSetTextSize";
    };
    ~FontSetTextSize() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontSetTextSkewX : public TestBase {
public:
    explicit FontSetTextSkewX(int type) : TestBase(type)
    {
        fileName_ = "FontSetTextSkewX";
    };
    ~FontSetTextSkewX() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontSetTypeface : public TestBase {
public:
    explicit FontSetTypeface(int type) : TestBase(type)
    {
        fileName_ = "FontSetTypeface";
    };
    ~FontSetTypeface() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontGetMetrics : public TestBase {
public:
    explicit FontGetMetrics(int type) : TestBase(type)
    {
        fileName_ = "FontGetMetrics";
    };
    ~FontGetMetrics() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontGetTypeface : public TestBase {
public:
    explicit FontGetTypeface(int type) : TestBase(type)
    {
        fileName_ = "FontGetTypeface";
    };
    ~FontGetTypeface() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontGetWidths : public TestBase {
public:
    explicit FontGetWidths(int type) : TestBase(type)
    {
        fileName_ = "FontGetWidths";
    };
    ~FontGetWidths() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontTextToGlyphs : public TestBase {
public:
    explicit FontTextToGlyphs(int type) : TestBase(type)
    {
        fileName_ = "FontTextToGlyphs";
    };
    ~FontTextToGlyphs() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontMeasureText : public TestBase {
public:
    explicit FontMeasureText(int type) : TestBase(type)
    {
        fileName_ = "FontMeasureText";
    };
    ~FontMeasureText() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class FontMeasureSingleCharacter : public TestBase {
public:
    explicit FontMeasureSingleCharacter(int type) : TestBase(type)
    {
        fileName_ = "FontMeasureSingleCharacter";
    };
    ~FontMeasureSingleCharacter() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};
#endif // INTERFACE_FONT_TEST_H