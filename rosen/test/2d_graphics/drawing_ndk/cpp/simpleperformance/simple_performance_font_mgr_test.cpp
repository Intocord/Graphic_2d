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
#include "simple_performance_font_mgr_test.h"

#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_font_mgr.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_typeface.h>

const int NUM_2 = 2;
const int NUM_3 = 3;
const int NUM_5 = 5;
const int NUM_10 = 10;

void SimplePerformanceFontMgrGetFamilyCount::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_FontMgr* fontMgr = OH_Drawing_FontMgrCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontMgrGetFamilyCount(fontMgr);
    }
    OH_Drawing_FontMgrDestroy(fontMgr);
}

void SimplePerformanceFontMgrMatchFamilyStyle::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_FontMgr* fontMgr = OH_Drawing_FontMgrCreate();
    char familyName[NUM_10] = "halloword";
    OH_Drawing_FontStyleStruct fontStyle = { FONT_WEIGHT_100, FONT_WIDTH_ULTRA_CONDENSED, FONT_STYLE_NORMAL };
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontMgrMatchFamilyStyle(fontMgr, familyName, fontStyle);
    }
    OH_Drawing_FontMgrDestroy(fontMgr);
}

void SimplePerformanceFontMgrMatchFamilyStyleCharacter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_FontMgr* fontMgr = OH_Drawing_FontMgrCreate();
    char familyName[NUM_10] = "halloword";
    OH_Drawing_FontStyleStruct fontStyle = { FONT_WEIGHT_400, FONT_WIDTH_NORMAL, FONT_STYLE_NORMAL };
    const char* bcp47[] = { "zh-Hans", "zh-CN" };
    int bcp47Count = NUM_2;
    int32_t character = NUM_5;

    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Typeface* CharTypeface =
            OH_Drawing_FontMgrMatchFamilyStyleCharacter(fontMgr, familyName, fontStyle, bcp47, bcp47Count, character);
        OH_Drawing_TypefaceDestroy(CharTypeface);
    }
    OH_Drawing_FontMgrDestroy(fontMgr);
}

void SimplePerformanceFontMgrMatchFamily::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_FontMgr* fontMgr = OH_Drawing_FontMgrCreate();
    char familyName[NUM_10] = "halloword";
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontStyleSet* fontStyleSet = OH_Drawing_FontMgrMatchFamily(fontMgr, familyName);
        OH_Drawing_FontMgrDestroyFontStyleSet(fontStyleSet);
    }
    OH_Drawing_FontMgrDestroy(fontMgr);
}

void SimplePerformanceFontMgrGetFamilyName::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_FontMgr* fontMgr = OH_Drawing_FontMgrCreate();
    int index = NUM_3;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontMgrGetFamilyName(fontMgr, index);
    }
    OH_Drawing_FontMgrDestroy(fontMgr);
}

void SimplePerformanceFontMgrCreateFontStyleSet::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_FontMgr* fontMgr = OH_Drawing_FontMgrCreate();
    int index = NUM_3;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontMgrCreateFontStyleSet(fontMgr, index);
    }
    OH_Drawing_FontMgrDestroy(fontMgr);
}

void SimplePerformanceFontMgrCreate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontMgr* fontMgr = OH_Drawing_FontMgrCreate();
        OH_Drawing_FontMgrDestroy(fontMgr);
    }
}

void SimplePerformanceFontStyleSetCreateTypeface::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_FontMgr* mgr = OH_Drawing_FontMgrCreate();
    OH_Drawing_FontStyleSet* fontStyleSet = OH_Drawing_FontMgrCreateFontStyleSet(mgr, 0);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Typeface* typeface = OH_Drawing_FontStyleSetCreateTypeface(fontStyleSet, 0);
        OH_Drawing_TypefaceDestroy(typeface);
    }
    OH_Drawing_FontMgrDestroyFontStyleSet(fontStyleSet);
    OH_Drawing_FontMgrDestroy(mgr);
}

void SimplePerformanceFontStyleSetGetStyle::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_FontMgr* mgr = OH_Drawing_FontMgrCreate();
    OH_Drawing_FontStyleSet* fontStyleSet = OH_Drawing_FontMgrCreateFontStyleSet(mgr, 0);
    char** styleName = nullptr;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontStyleSetGetStyle(fontStyleSet, 0, styleName);
    }
    OH_Drawing_FontStyleSetFreeStyleName(styleName);
    OH_Drawing_FontMgrDestroyFontStyleSet(fontStyleSet);
    OH_Drawing_FontMgrDestroy(mgr);
}

void SimplePerformanceFontStyleSetFreeStyleName::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_FontMgr* mgr = OH_Drawing_FontMgrCreate();
    OH_Drawing_FontStyleSet* fontStyleSet = OH_Drawing_FontMgrCreateFontStyleSet(mgr, 0);
    char** styleName = nullptr;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontStyleSetGetStyle(fontStyleSet, 0, styleName);
    }
    OH_Drawing_FontStyleSetFreeStyleName(styleName);
    OH_Drawing_FontMgrDestroyFontStyleSet(fontStyleSet);
    OH_Drawing_FontMgrDestroy(mgr);
}

void SimplePerformanceFontStyleSetMatchStyle::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_FontMgr* mgr = OH_Drawing_FontMgrCreate();
    OH_Drawing_FontStyleSet* fontStyleSet = OH_Drawing_FontMgrCreateFontStyleSet(mgr, 0);
    OH_Drawing_FontStyleStruct normalStyle;
    normalStyle.weight = FONT_WEIGHT_400;
    normalStyle.width = FONT_WIDTH_NORMAL;
    normalStyle.slant = FONT_STYLE_NORMAL;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Typeface* typeface = OH_Drawing_FontStyleSetMatchStyle(fontStyleSet, normalStyle);
        OH_Drawing_TypefaceDestroy(typeface);
    }
    OH_Drawing_FontMgrDestroyFontStyleSet(fontStyleSet);
    OH_Drawing_FontMgrDestroy(mgr);
}

void SimplePerformanceFontStyleSetCount::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_FontMgr* mgr = OH_Drawing_FontMgrCreate();
    OH_Drawing_FontStyleSet* fontStyleSet = OH_Drawing_FontMgrCreateFontStyleSet(mgr, 0);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontStyleSetCount(fontStyleSet);
    }
    OH_Drawing_FontMgrDestroyFontStyleSet(fontStyleSet);
    OH_Drawing_FontMgrDestroy(mgr);
}