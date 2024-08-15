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
#include "font_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_rect.h>

#include "common/log_common.h"

const float NUMF_15 = 15.0f;
const float NUMF_100 = 100.0f;

void FontCountText::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* DemoRef = OH_Drawing_BrushCreate();
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    int length;
    char* text = "hello word";
    for (int i = 0; i < testCount_; i++) {
        length = OH_Drawing_FontCountText(font, text, strlen(text), OH_Drawing_TextEncoding::TEXT_ENCODING_UTF8);
    }
    OH_Drawing_Rect* rect1 = OH_Drawing_RectCreate(
        length * 10, length * 10, length * 20, length * 20); // length*10, length*10, length*20, length*20 矩形参数
    OH_Drawing_CanvasDrawRect(canvas, rect1);
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_BrushDestroy(DemoRef);
    OH_Drawing_FontDestroy(font);
}

void FontCreate::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Font* font = OH_Drawing_FontCreate();
        OH_Drawing_FontDestroy(font);
    }
}

void FontSetBaselineSnap::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontSetBaselineSnap(font, true);
    }
    OH_Drawing_FontDestroy(font);
}

void FontIsBaselineSnap::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontIsBaselineSnap(font);
    }
    OH_Drawing_FontDestroy(font);
}

void FontSetSubpixel::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontSetSubpixel(font, true);
    }
    OH_Drawing_FontDestroy(font);
}

void FontIsSubpixel::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontIsSubpixel(font);
    }
    OH_Drawing_FontDestroy(font);
}

void FontSetForceAutoHinting::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontSetForceAutoHinting(font, true);
    }
    OH_Drawing_FontDestroy(font);
}

void FontIsForceAutoHinting::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontIsForceAutoHinting(font);
    }
    OH_Drawing_FontDestroy(font);
}

void FontGetTextSize::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontGetTextSize(font);
    }
    OH_Drawing_FontDestroy(font);
}

void FontIsLinearText::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontIsLinearText(font);
    }
    OH_Drawing_FontDestroy(font);
}

void FontGetTextSkewX::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontGetTextSkewX(font);
    }
    OH_Drawing_FontDestroy(font);
}

void FontIsFakeBoldText::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontIsFakeBoldText(font);
    }
    OH_Drawing_FontDestroy(font);
}

void FontSetScaleX::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontSetScaleX(font, NUMF_15);
    }
    OH_Drawing_FontDestroy(font);
}

void FontGetScaleX::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontGetScaleX(font);
    }
    OH_Drawing_FontDestroy(font);
}

void FontSetHinting::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    OH_Drawing_FontHinting hint = OH_Drawing_FontHinting();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontSetHinting(font, hint);
    }
    OH_Drawing_FontDestroy(font);
}

void FontGetHinting::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontGetHinting(font);
    }
    OH_Drawing_FontDestroy(font);
}

void FontSetEmbeddedBitmaps::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontSetEmbeddedBitmaps(font, true);
    }
    OH_Drawing_FontDestroy(font);
}

void FontIsEmbeddedBitmaps::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontIsEmbeddedBitmaps(font);
    }
    OH_Drawing_FontDestroy(font);
}

void FontSetEdging::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    OH_Drawing_FontEdging edge = OH_Drawing_FontEdging();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontSetEdging(font, edge);
    }
    OH_Drawing_FontDestroy(font);
}

void FontGetEdging::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontGetEdging(font);
    }
    OH_Drawing_FontDestroy(font);
}

void FontSetFakeBoldText::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontSetFakeBoldText(font, true);
    }
    OH_Drawing_FontDestroy(font);
}

void FontSetLinearText::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontSetLinearText(font, true);
    }
    OH_Drawing_FontDestroy(font);
}

void FontSetTextSize::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontSetTextSize(font, NUMF_15);
    }
    OH_Drawing_FontDestroy(font);
}

void FontSetTextSkewX::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontSetTextSkewX(font, NUMF_15);
    }
    OH_Drawing_FontDestroy(font);
}

void FontSetTypeface::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    OH_Drawing_Typeface* type = nullptr;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontSetTypeface(font, type);
    }
    OH_Drawing_FontDestroy(font);
}

void FontGetMetrics::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    OH_Drawing_Font_Metrics* metrics = nullptr;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontGetMetrics(font, metrics);
    }
    OH_Drawing_FontDestroy(font);
}

void FontGetTypeface::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontGetTypeface(font);
    }
    OH_Drawing_FontDestroy(font);
}

void FontGetWidths::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    const char* TEXT_DEMO = "Hello,World!";
    int textCount = strlen(TEXT_DEMO);
    uint16_t glyphs[textCount];
    for (int i = 0; i < textCount; ++i) {
        glyphs[i] = 0;
    }
    uint32_t glyphsCount = strlen(TEXT_DEMO);
    float textWidth[glyphsCount];
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontGetWidths(font, glyphs, glyphsCount, textWidth);
    }
    OH_Drawing_FontDestroy(font);
}

void FontTextToGlyphs::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    const char* TEXT_DEMO = "Hello,World!";
    int textCount = strlen(TEXT_DEMO);
    uint16_t glyphs[textCount];
    for (int i = 0; i < textCount; ++i) {
        glyphs[i] = 0;
    }
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontTextToGlyphs(font, TEXT_DEMO, strlen(TEXT_DEMO), TEXT_ENCODING_UTF8, glyphs, textCount);
    }
    OH_Drawing_FontDestroy(font);
}

void FontMeasureText::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    int textCount = strlen("TEXT_DEMO");
    float glyphs[textCount];
    for (int i = 0; i < textCount; ++i) {
        glyphs[i] = 0.0f;
    }
    OH_Drawing_Rect* bounds = OH_Drawing_RectCreate(0, 0, NUMF_100, NUMF_100);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontMeasureText(font, "TEXT_DEMO", strlen("TEXT_DEMO"), TEXT_ENCODING_UTF8, bounds, glyphs);
    }
    OH_Drawing_FontDestroy(font);
    OH_Drawing_RectDestroy(bounds);
}

void FontMeasureSingleCharacter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Font* font = OH_Drawing_FontCreate();
    const char* TEXT_DEMO = "H";
    float textWidth[1] = { 0.0f };
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_FontMeasureSingleCharacter(font, TEXT_DEMO, textWidth);
    }
    OH_Drawing_FontDestroy(font);
}