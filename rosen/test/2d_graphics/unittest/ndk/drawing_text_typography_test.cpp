/*
 * Copyright (c) 2022-2024 Huawei Device Co., Ltd.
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

#include <fstream>
#include <string>

#include "drawing_bitmap.h"
#include "drawing_brush.h"
#include "drawing_canvas.h"
#include "drawing_color.h"
#include "drawing_font.h"
#include "drawing_font_collection.h"
#include "drawing_path.h"
#include "drawing_pen.h"
#include "drawing_point.h"
#include "drawing_text_declaration.h"
#include "drawing_text_typography.h"
#include "gtest/gtest.h"
#include "rosen_text/typography.h"
#include "rosen_text/typography_create.h"

using namespace OHOS::Rosen;
using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace {
const double LEFT_POS = 50.0;
const double RIGHT_POS = 150.0;
const double ARC_FONT_SIZE = 30;
const double MAX_WIDTH = 800.0;
const double SWEEP_DEGREE = 180.0;
} // namespace

class OH_Drawing_TypographyTest : public testing::Test {};

static TypographyStyle* ConvertToOriginalText(OH_Drawing_TypographyStyle* style)
{
    return reinterpret_cast<TypographyStyle*>(style);
}

static TextStyle* ConvertToOriginalText(OHDrawingTextStyle* style)
{
    return reinterpret_cast<TextStyle*>(style);
}

/*
 * @tc.name: OH_Drawing_TypographyTest001
 * @tc.desc: test for creating TypographyStyle
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest001, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    EXPECT_EQ(typoStyle == nullptr, false);
    OHDrawingDestroyTypographyStyle(typoStyle);
}

/*
 * @tc.name: OH_Drawing_TypographyTest002
 * @tc.desc: test for text direction
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest002, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextDirection(typoStyle, TEXT_DIRECTION_LTR);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->textDirection, TextDirection::LTR);
    OHDrawingSetTypographyTextDirection(typoStyle, TEXT_DIRECTION_RTL);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->textDirection, TextDirection::RTL);
    OHDrawingSetTypographyTextDirection(typoStyle, -1);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->textDirection, TextDirection::LTR);
}

/*
 * @tc.name: OH_Drawing_TypographyTest003
 * @tc.desc: test for text alignment
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest003, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextAlign(typoStyle, TEXT_ALIGN_LEFT);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->textAlign, TextAlign::LEFT);
    OHDrawingSetTypographyTextAlign(typoStyle, TEXT_ALIGN_RIGHT);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->textAlign, TextAlign::RIGHT);
    OHDrawingSetTypographyTextAlign(typoStyle, TEXT_ALIGN_CENTER);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->textAlign, TextAlign::CENTER);
    OHDrawingSetTypographyTextAlign(typoStyle, TEXT_ALIGN_JUSTIFY);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->textAlign, TextAlign::JUSTIFY);
    OHDrawingSetTypographyTextAlign(typoStyle, TEXT_ALIGN_START);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->textAlign, TextAlign::START);
    OHDrawingSetTypographyTextAlign(typoStyle, TEXT_ALIGN_END);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->textAlign, TextAlign::END);
    OHDrawingSetTypographyTextAlign(typoStyle, -1);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->textAlign, TextAlign::LEFT);
}

/*
 * @tc.name: OH_Drawing_TypographyTest004
 * @tc.desc: test for max lines
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest004, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextMaxLines(typoStyle, 100);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->maxLines, 100);
    OHDrawingSetTypographyTextMaxLines(typoStyle, 200);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->maxLines, 200);
}

/*
 * @tc.name: OH_Drawing_TypographyTest005
 * @tc.desc: test for creating text style
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest005, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    EXPECT_EQ(txtStyle == nullptr, false);
    OHDrawingDestroyTextStyle(txtStyle);
}

/*
 * @tc.name: OH_Drawing_TypographyTest006
 * @tc.desc: test for text color
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest006, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    // black
    OHDrawingSetTextStyleColor(txtStyle, OHDrawingColorSetArgb(0xFF, 0x00, 0x00, 0x00));
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->color, 0xFF000000);
    // red
    OHDrawingSetTextStyleColor(txtStyle, OHDrawingColorSetArgb(0xFF, 0xFF, 0x00, 0x00));
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->color, 0xFFFF0000);
    // blue
    OHDrawingSetTextStyleColor(txtStyle, OHDrawingColorSetArgb(0xFF, 0x00, 0x00, 0xFF));
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->color, 0xFF0000FF);
}

/*
 * @tc.name: OH_Drawing_TypographyTest007
 * @tc.desc: test for font size
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest007, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTextStyleFontSize(txtStyle, 80);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->fontSize, 80);
    OHDrawingSetTextStyleFontSize(txtStyle, 40);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->fontSize, 40);
}

/*
 * @tc.name: OH_Drawing_TypographyTest008
 * @tc.desc: test for font weight
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest008, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_100);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->fontWeight, FontWeight::W100);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_200);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->fontWeight, FontWeight::W200);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_300);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->fontWeight, FontWeight::W300);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_400);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->fontWeight, FontWeight::W400);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_500);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->fontWeight, FontWeight::W500);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_600);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->fontWeight, FontWeight::W600);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_700);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->fontWeight, FontWeight::W700);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_800);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->fontWeight, FontWeight::W800);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_900);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->fontWeight, FontWeight::W900);
    OHDrawingSetTextStyleFontWeight(txtStyle, -1);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->fontWeight, FontWeight::W400);
}

/*
 * @tc.name: OH_Drawing_TypographyTest009
 * @tc.desc: test for baseline location
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest009, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTextStyleBaseLine(txtStyle, TEXT_BASELINE_ALPHABETIC);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->baseline, TextBaseline::ALPHABETIC);
    OHDrawingSetTextStyleBaseLine(txtStyle, TEXT_BASELINE_IDEOGRAPHIC);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->baseline, TextBaseline::IDEOGRAPHIC);
    OHDrawingSetTextStyleBaseLine(txtStyle, -1);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->baseline, TextBaseline::ALPHABETIC);
}

/*
 * @tc.name: OH_Drawing_TypographyTest010
 * @tc.desc: test for text decoration
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest010, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTextStyleDecoration(txtStyle, TEXT_DECORATION_NONE);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->decoration, TextDecoration::NONE);
    OHDrawingSetTextStyleDecoration(txtStyle, TEXT_DECORATION_UNDERLINE);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->decoration, TextDecoration::UNDERLINE);
    OHDrawingSetTextStyleDecoration(txtStyle, TEXT_DECORATION_OVERLINE);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->decoration, TextDecoration::OVERLINE);
    OHDrawingSetTextStyleDecoration(txtStyle, TEXT_DECORATION_LINE_THROUGH);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->decoration, TextDecoration::LINE_THROUGH);
    OHDrawingSetTextStyleDecoration(txtStyle, -1);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->decoration, TextDecoration::NONE);
    OHDrawingSetTextStyleDecoration(txtStyle, TEXT_DECORATION_UNDERLINE | TEXT_DECORATION_LINE_THROUGH);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->decoration, TextDecoration::UNDERLINE | TextDecoration::LINE_THROUGH);
}

/*
 * @tc.name: OH_Drawing_TypographyTest011
 * @tc.desc: test for text decoration color
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest011, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTextStyleDecorationColor(txtStyle, OHDrawingColorSetArgb(0xFF, 0x00, 0x00, 0x00));
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->decorationColor, 0xFF000000);
    OHDrawingSetTextStyleDecorationColor(txtStyle, OHDrawingColorSetArgb(0xFF, 0xFF, 0x00, 0x00));
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->decorationColor, 0xFFFF0000);
}

/*
 * @tc.name: OH_Drawing_TypographyTest012
 * @tc.desc: test for font height
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest012, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTextStyleFontHeight(txtStyle, 0.0);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->heightScale, 0.0);
}

/*
 * @tc.name: OH_Drawing_TypographyTest013
 * @tc.desc: test for font families
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest013, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    const char* fontFamilies[] = { "Roboto" };
    OHDrawingSetTextStyleFontFamilies(txtStyle, 1, fontFamilies);
    std::vector<std::string> fontFamiliesResult = { "Roboto" };
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->fontFamilies, fontFamiliesResult);
}

/*
 * @tc.name: OH_Drawing_TypographyTest014
 * @tc.desc: test for font italic
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest014, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTextStyleFontStyle(txtStyle, FONT_STYLE_NORMAL);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->fontStyle, FontStyle::NORMAL);
    OHDrawingSetTextStyleFontStyle(txtStyle, FONT_STYLE_ITALIC);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->fontStyle, FontStyle::ITALIC);
    OHDrawingSetTextStyleFontStyle(txtStyle, -1);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->fontStyle, FontStyle::NORMAL);
}

/*
 * @tc.name: OH_Drawing_TypographyTest015
 * @tc.desc: test for font locale
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest015, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTextStyleLocale(txtStyle, "en");
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->locale, "en");
}

/*
 * @tc.name: OH_Drawing_TypographyTest016
 * @tc.desc: test for typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest016, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    EXPECT_TRUE(handler != nullptr);

    OHDrawingSetTextStyleColor(txtStyle, OHDrawingColorSetArgb(0xFF, 0x00, 0x00, 0x00));
    double fontSize = 30;
    OHDrawingSetTextStyleFontSize(txtStyle, fontSize);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_400);
    OHDrawingSetTextStyleBaseLine(txtStyle, TEXT_BASELINE_ALPHABETIC);
    const char* fontFamilies[] = { "Roboto" };
    OHDrawingSetTextStyleFontFamilies(txtStyle, 1, fontFamilies);
    OH_Drawing_TypographyHandlerPushTextStyle(handler, txtStyle);

    const char* text = "OpenHarmony\n";
    OH_Drawing_TypographyHandlerAddText(handler, text);
    OH_Drawing_TypographyHandlerPopTextStyle(handler);

    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    const float indents[] = { 1.2, 3.4 };
    OH_Drawing_TypographySetIndents(typography, 2, indents);
    float indent = 3.4;
    EXPECT_EQ(indent, OH_Drawing_TypographyGetIndentsWithIndex(typography, 1));
    double maxWidth = 800.0;
    OH_Drawing_TypographyLayout(typography, maxWidth);
    EXPECT_EQ(maxWidth, OH_Drawing_TypographyGetMaxWidth(typography));
    double position[2] = { 10.0, 15.0 };
    OHDrawingBitmap* cBitmap = OHDrawingBitmapCreate();
    OHDrawingBitmapFormat cFormat { COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE };
    uint32_t width = 20;
    uint32_t height = 40;
    OHDrawingBitmapBuild(cBitmap, width, height, &cFormat);
    EXPECT_EQ(width, OHDrawingBitmapGetWidth(cBitmap));
    EXPECT_EQ(height, OHDrawingBitmapGetHeight(cBitmap));

    OHDrawingCanvas* cCanvas = OHDrawingCanvasCreate();
    OHDrawingCanvasBind(cCanvas, cBitmap);
    OHDrawingCanvasClear(cCanvas, OHDrawingColorSetArgb(0xFF, 0xFF, 0xFF, 0xFF));

    EXPECT_EQ(OH_Drawing_TypographyGetHeight(typography) != 0.0, true);
    EXPECT_EQ(OH_Drawing_TypographyGetLongestLine(typography) != 0.0, true);
    EXPECT_EQ(OH_Drawing_TypographyGetLongestLine(typography) <= maxWidth, true);
    EXPECT_EQ(
        OH_Drawing_TypographyGetMinIntrinsicWidth(typography) <= OH_Drawing_TypographyGetMaxIntrinsicWidth(typography),
        true);
    EXPECT_EQ(OH_Drawing_TypographyGetAlphabeticBaseline(typography) != 0.0, true);
    EXPECT_EQ(OH_Drawing_TypographyGetIdeographicBaseline(typography) != 0.0, true);
    OH_Drawing_TypographyPaint(typography, cCanvas, position[0], position[1]);
    OHDrawingDestroyTypography(typography);
    OHDrawingDestroyTypographyHandler(handler);
}

/*
 * @tc.name: OH_Drawing_TypographyTest017
 * @tc.desc: test for break strategy
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest017, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextBreakStrategy(typoStyle, BREAK_STRATEGY_GREEDY);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->breakStrategy, BreakStrategy::GREEDY);
    OHDrawingSetTypographyTextBreakStrategy(typoStyle, BREAK_STRATEGY_HIGH_QUALITY);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->breakStrategy, BreakStrategy::HIGH_QUALITY);
    OHDrawingSetTypographyTextBreakStrategy(typoStyle, BREAK_STRATEGY_BALANCED);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->breakStrategy, BreakStrategy::BALANCED);
    OHDrawingSetTypographyTextBreakStrategy(typoStyle, -1);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->breakStrategy, BreakStrategy::GREEDY);
}

/*
 * @tc.name: OH_Drawing_TypographyTest018
 * @tc.desc: test for word break type
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest018, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextWordBreakType(typoStyle, WORD_BREAK_TYPE_NORMAL);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->wordBreakType, WordBreakType::NORMAL);
    OHDrawingSetTypographyTextWordBreakType(typoStyle, WORD_BREAK_TYPE_BREAK_ALL);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->wordBreakType, WordBreakType::BREAK_ALL);
    OHDrawingSetTypographyTextWordBreakType(typoStyle, WORD_BREAK_TYPE_BREAK_WORD);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->wordBreakType, WordBreakType::BREAK_WORD);
    OHDrawingSetTypographyTextWordBreakType(typoStyle, -1);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->wordBreakType, WordBreakType::BREAK_WORD);
}

/*
 * @tc.name: OH_Drawing_TypographyTest019
 * @tc.desc: test for ellipsis modal
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest019, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextEllipsisModal(typoStyle, ELLIPSIS_MODAL_HEAD);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->ellipsisModal, EllipsisModal::HEAD);
    OHDrawingSetTypographyTextEllipsisModal(typoStyle, ELLIPSIS_MODAL_MIDDLE);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->ellipsisModal, EllipsisModal::MIDDLE);
    OHDrawingSetTypographyTextEllipsisModal(typoStyle, ELLIPSIS_MODAL_TAIL);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->ellipsisModal, EllipsisModal::TAIL);
    OHDrawingSetTypographyTextEllipsisModal(typoStyle, -1);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->ellipsisModal, EllipsisModal::TAIL);
}

/*
 * @tc.name: OH_Drawing_TypographyTest020
 * @tc.desc: test for decoration style
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest020, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTextStyleDecorationStyle(txtStyle, TEXT_DECORATION_STYLE_SOLID);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->decorationStyle, TextDecorationStyle::SOLID);
    OHDrawingSetTextStyleDecorationStyle(txtStyle, TEXT_DECORATION_STYLE_DOUBLE);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->decorationStyle, TextDecorationStyle::DOUBLE);
    OHDrawingSetTextStyleDecorationStyle(txtStyle, TEXT_DECORATION_STYLE_DOTTED);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->decorationStyle, TextDecorationStyle::DOTTED);
    OHDrawingSetTextStyleDecorationStyle(txtStyle, TEXT_DECORATION_STYLE_DASHED);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->decorationStyle, TextDecorationStyle::DASHED);
    OHDrawingSetTextStyleDecorationStyle(txtStyle, TEXT_DECORATION_STYLE_WAVY);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->decorationStyle, TextDecorationStyle::WAVY);
    OHDrawingSetTextStyleDecorationStyle(txtStyle, -1);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->decorationStyle, TextDecorationStyle::SOLID);
}

/*
 * @tc.name: OH_Drawing_TypographyTest021
 * @tc.desc: test for decoration thickness scale
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest021, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTextStyleDecorationThicknessScale(txtStyle, 10);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->decorationThicknessScale, 10);
    OHDrawingSetTextStyleDecorationThicknessScale(txtStyle, 20);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->decorationThicknessScale, 20);
}

/*
 * @tc.name: OH_Drawing_TypographyTest022
 * @tc.desc: test for letter spacing
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest022, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTextStyleLetterSpacing(txtStyle, 10);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->letterSpacing, 10);
    OHDrawingSetTextStyleLetterSpacing(txtStyle, 20);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->letterSpacing, 20);
}

/*
 * @tc.name: OH_Drawing_TypographyTest023
 * @tc.desc: test for word spacing
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest023, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTextStyleWordSpacing(txtStyle, 10);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->wordSpacing, 10);
    OHDrawingSetTextStyleWordSpacing(txtStyle, 20);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->wordSpacing, 20);
}

/*
 * @tc.name: OH_Drawing_TypographyTest024
 * @tc.desc: test for ellipsis modal
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest024, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTextStyleEllipsisModal(txtStyle, ELLIPSIS_MODAL_HEAD);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->ellipsisModal, EllipsisModal::HEAD);
    OHDrawingSetTextStyleEllipsisModal(txtStyle, ELLIPSIS_MODAL_MIDDLE);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->ellipsisModal, EllipsisModal::MIDDLE);
    OHDrawingSetTextStyleEllipsisModal(txtStyle, ELLIPSIS_MODAL_TAIL);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->ellipsisModal, EllipsisModal::TAIL);
    OHDrawingSetTextStyleEllipsisModal(txtStyle, -1);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->ellipsisModal, EllipsisModal::TAIL);
}

/*
 * @tc.name: OH_Drawing_TypographyTest025
 * @tc.desc: test for set ellipsis
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest025, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTextStyleEllipsis(txtStyle, "...");
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->ellipsis, u"...");
}

/*
 * @tc.name: OH_Drawing_TypographyTest026
 * @tc.desc: test for typography and txtStyle
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest026, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    EXPECT_TRUE(handler != nullptr);
    OHDrawingSetTextStyleColor(txtStyle, OHDrawingColorSetArgb(0xFF, 0x00, 0x00, 0x00));
    double fontSize = 30;
    OHDrawingSetTextStyleFontSize(txtStyle, fontSize);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_400);
    bool halfLeading = true;
    OHDrawingSetTextStyleHalfLeading(txtStyle, halfLeading);
    const char* fontFamilies[] = { "Roboto" };
    OHDrawingSetTextStyleFontFamilies(txtStyle, 1, fontFamilies);
    OH_Drawing_TypographyHandlerPushTextStyle(handler, txtStyle);
    const char* text = "OpenHarmony\n";
    OH_Drawing_TypographyHandlerAddText(handler, text);
    OHDrawingPlaceholderSpan placeholderSpan = { 20, 40, ALIGNMENT_OFFSET_AT_BASELINE, TEXT_BASELINE_ALPHABETIC, 10 };
    OH_Drawing_TypographyHandlerAddPlaceholder(handler, &placeholderSpan);
    OH_Drawing_TypographyHandlerPopTextStyle(handler);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    double maxWidth = 800.0;
    OH_Drawing_TypographyLayout(typography, maxWidth);
    double position[2] = { 10.0, 15.0 };
    OHDrawingBitmap* cBitmap = OHDrawingBitmapCreate();
    OHDrawingBitmapFormat cFormat { COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE };
    uint32_t width = 20;
    uint32_t height = 40;
    OHDrawingBitmapBuild(cBitmap, width, height, &cFormat);
    OHDrawingCanvas* cCanvas = OHDrawingCanvasCreate();
    OHDrawingCanvasBind(cCanvas, cBitmap);
    OHDrawingCanvasClear(cCanvas, OHDrawingColorSetArgb(0xFF, 0xFF, 0xFF, 0xFF));
    EXPECT_EQ(OH_Drawing_TypographyDidExceedMaxLines(typography) != true, true);
    OHDrawingRectHeightStyle heightStyle = RECT_HEIGHT_STYLE_TIGHT;
    OHDrawingRectWidthStyle widthStyle = RECT_WIDTH_STYLE_TIGHT;
    EXPECT_EQ(OH_Drawing_TypographyGetRectsForRange(typography, 1, 2, heightStyle, widthStyle) != nullptr, true);
    EXPECT_EQ(OH_Drawing_TypographyGetRectsForPlaceholders(typography) != nullptr, true);
    EXPECT_EQ(OH_Drawing_TypographyGetGlyphPositionAtCoordinate(typography, 1, 0) != nullptr, true);
    EXPECT_EQ(OH_Drawing_TypographyGetGlyphPositionAtCoordinateWithCluster(typography, 1, 0) != nullptr, true);
    EXPECT_EQ(OH_Drawing_TypographyGetWordBoundary(typography, 1) != nullptr, true);
    EXPECT_EQ(OH_Drawing_TypographyGetLineTextRange(typography, 1, true) != nullptr, true);
    EXPECT_EQ(OH_Drawing_TypographyGetLineCount(typography) != 0, true);
    OH_Drawing_TypographyPaint(typography, cCanvas, position[0], position[1]);
    OHDrawingDestroyTypography(typography);
    OHDrawingDestroyTypographyHandler(handler);
}

/*
 * @tc.name: OH_Drawing_TypographyTest027
 * @tc.desc: test for getting line info for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest027, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    EXPECT_TRUE(handler != nullptr);
    OHDrawingSetTextStyleColor(txtStyle, OHDrawingColorSetArgb(0xFF, 0x00, 0x00, 0x00));
    double fontSize = 30;
    OHDrawingSetTextStyleFontSize(txtStyle, fontSize);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_400);
    bool halfLeading = true;
    OHDrawingSetTextStyleHalfLeading(txtStyle, halfLeading);
    const char* fontFamilies[] = { "Roboto" };
    OHDrawingSetTextStyleFontFamilies(txtStyle, 1, fontFamilies);
    OH_Drawing_TypographyHandlerPushTextStyle(handler, txtStyle);
    const char* text = "OpenHarmony\n";
    OH_Drawing_TypographyHandlerAddText(handler, text);
    OH_Drawing_TypographyHandlerPopTextStyle(handler);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    double maxWidth = 800.0;
    OH_Drawing_TypographyLayout(typography, maxWidth);
    double position[2] = { 10.0, 15.0 };
    OHDrawingBitmap* cBitmap = OHDrawingBitmapCreate();
    OHDrawingBitmapFormat cFormat { COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE };
    uint32_t width = 20;
    uint32_t height = 40;
    OHDrawingBitmapBuild(cBitmap, width, height, &cFormat);
    OHDrawingCanvas* cCanvas = OHDrawingCanvasCreate();
    OHDrawingCanvasBind(cCanvas, cBitmap);
    OHDrawingCanvasClear(cCanvas, OHDrawingColorSetArgb(0xFF, 0xFF, 0xFF, 0xFF));
    OH_Drawing_TypographyPaint(typography, cCanvas, position[0], position[1]);
    int lineNum = 0;
    bool oneLine = true;
    bool includeWhitespace = true;
    OHDrawingLineMetrics lineMetrics;
    EXPECT_EQ(OH_Drawing_TypographyGetLineInfo(typography, lineNum, oneLine, includeWhitespace, nullptr), false);
    EXPECT_EQ(OH_Drawing_TypographyGetLineInfo(typography, -1, oneLine, includeWhitespace, &lineMetrics), false);
    EXPECT_EQ(OH_Drawing_TypographyGetLineInfo(typography, lineNum, oneLine, includeWhitespace, &lineMetrics), true);
    OHDrawingDestroyTypography(typography);
    OHDrawingDestroyTypographyHandler(handler);
}

/*
 * @tc.name: OH_Drawing_TypographyTest028
 * @tc.desc: test for getting line info for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest028, TestSize.Level1)
{
    OHDrawingTextShadow* textShadow = OHDrawingCreateTextShadow();
    EXPECT_EQ(textShadow == nullptr, false);
    OHDrawingDestroyTextShadow(textShadow);
    OHDrawingDestroyTextShadow(nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest029
 * @tc.desc: test for font weight of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest029, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextFontWeight(typoStyle, FONT_WEIGHT_100);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->fontWeight, FontWeight::W100);
    OHDrawingSetTypographyTextFontWeight(typoStyle, FONT_WEIGHT_200);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->fontWeight, FontWeight::W200);
    OHDrawingSetTypographyTextFontWeight(typoStyle, FONT_WEIGHT_300);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->fontWeight, FontWeight::W300);
    OHDrawingSetTypographyTextFontWeight(typoStyle, FONT_WEIGHT_400);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->fontWeight, FontWeight::W400);
}

/*
 * @tc.name: OH_Drawing_TypographyTest030
 * @tc.desc: test for font style of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest030, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextFontStyle(typoStyle, FONT_STYLE_NORMAL);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->fontStyle, FontStyle::NORMAL);
    OHDrawingSetTypographyTextFontStyle(typoStyle, FONT_STYLE_ITALIC);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->fontStyle, FontStyle::ITALIC);
    OHDrawingSetTypographyTextFontStyle(typoStyle, -1);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->fontStyle, FontStyle::NORMAL);
}

/*
 * @tc.name: OH_Drawing_TypographyTest031
 * @tc.desc: test for font family of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest031, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextFontFamily(typoStyle, "monospace");
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->fontFamily, "monospace");
}

/*
 * @tc.name: OH_Drawing_TypographyTest032
 * @tc.desc: test for font size of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest032, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextFontSize(typoStyle, 80);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->fontSize, 80);
    OHDrawingSetTypographyTextFontSize(typoStyle, 40);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->fontSize, 40);
}

/*
 * @tc.name: OH_Drawing_TypographyTest033
 * @tc.desc: test for font height of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest033, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextFontHeight(typoStyle, 0.0);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->heightScale, 0.0);
}

/*
 * @tc.name: OH_Drawing_TypographyTest034
 * @tc.desc: test for font style of line style for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest034, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextLineStyleFontStyle(typoStyle, FONT_STYLE_NORMAL);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleFontStyle, FontStyle::NORMAL);
    OHDrawingSetTypographyTextLineStyleFontStyle(typoStyle, FONT_STYLE_ITALIC);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleFontStyle, FontStyle::ITALIC);
    OHDrawingSetTypographyTextLineStyleFontStyle(typoStyle, -1);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleFontStyle, FontStyle::NORMAL);
}

/*
 * @tc.name: OH_Drawing_TypographyTest035
 * @tc.desc: test for font weight of line style for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest035, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextLineStyleFontWeight(typoStyle, FONT_WEIGHT_100);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleFontWeight, FontWeight::W100);
    OHDrawingSetTypographyTextLineStyleFontWeight(typoStyle, FONT_WEIGHT_200);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleFontWeight, FontWeight::W200);
    OHDrawingSetTypographyTextLineStyleFontWeight(typoStyle, FONT_WEIGHT_300);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleFontWeight, FontWeight::W300);
    OHDrawingSetTypographyTextLineStyleFontWeight(typoStyle, FONT_WEIGHT_400);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleFontWeight, FontWeight::W400);
    OHDrawingSetTypographyTextLineStyleFontWeight(typoStyle, FONT_WEIGHT_500);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleFontWeight, FontWeight::W500);
}

/*
 * @tc.name: OH_Drawing_TypographyTest036
 * @tc.desc: test for font size of line style for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest036, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextLineStyleFontSize(typoStyle, 80);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleFontSize, 80);
    OHDrawingSetTypographyTextLineStyleFontSize(typoStyle, 40);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleFontSize, 40);
}

/*
 * @tc.name: OH_Drawing_TypographyTest037
 * @tc.desc: test for font families of line style for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest037, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    const char* fontFamilies[] = { "Roboto" };
    OHDrawingSetTypographyTextLineStyleFontFamilies(typoStyle, 1, fontFamilies);
    std::vector<std::string> fontFamiliesResult = { "Roboto" };
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleFontFamilies, fontFamiliesResult);
}

/*
 * @tc.name: OH_Drawing_TypographyTest038
 * @tc.desc: test for spacing scale of line style for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest038, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextLineStyleSpacingScale(typoStyle, 1.0);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleSpacingScale, 1.0);
    OHDrawingSetTypographyTextLineStyleSpacingScale(typoStyle, 2.0);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleSpacingScale, 2.0);
}

/*
 * @tc.name: OH_Drawing_TypographyTest039
 * @tc.desc: test for font height of line style for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest039, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextLineStyleFontHeight(typoStyle, 0.0);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleHeightScale, 0.0);
}

/*
 * @tc.name: OH_Drawing_TypographyTest040
 * @tc.desc: test for line metrics for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest040, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    EXPECT_TRUE(handler != nullptr);
    OHDrawingSetTextStyleColor(txtStyle, OHDrawingColorSetArgb(0xFF, 0x00, 0x00, 0x00));
    double fontSize = 30;
    OHDrawingSetTextStyleFontSize(txtStyle, fontSize);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_400);
    OHDrawingSetTextStyleBaseLine(txtStyle, TEXT_BASELINE_ALPHABETIC);
    const char* fontFamilies[] = { "Roboto" };
    OHDrawingSetTextStyleFontFamilies(txtStyle, 1, fontFamilies);
    OH_Drawing_TypographyHandlerPushTextStyle(handler, txtStyle);
    const char* text = "OpenHarmony\n";
    OH_Drawing_TypographyHandlerAddText(handler, text);
    OH_Drawing_TypographyHandlerPopTextStyle(handler);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    double maxWidth = 800.0;
    OH_Drawing_TypographyLayout(typography, maxWidth);
    EXPECT_EQ(maxWidth, OH_Drawing_TypographyGetMaxWidth(typography));
    double position[2] = { 10.0, 15.0 };
    OHDrawingBitmap* cBitmap = OHDrawingBitmapCreate();
    OHDrawingBitmapFormat cFormat { COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE };
    uint32_t width = 20;
    uint32_t height = 40;
    OHDrawingBitmapBuild(cBitmap, width, height, &cFormat);
    OHDrawingCanvas* cCanvas = OHDrawingCanvasCreate();
    OHDrawingCanvasBind(cCanvas, cBitmap);
    OHDrawingCanvasClear(cCanvas, OHDrawingColorSetArgb(0xFF, 0xFF, 0xFF, 0xFF));
    OH_Drawing_TypographyPaint(typography, cCanvas, position[0], position[1]);
    OHDrawingFontDescriptor* descriptor = OHDrawingCreateFontDescriptor();
    OHDrawingFontParser* parser = OHDrawingCreateFontParser();

    static const std::string FILE_NAME = "/system/fonts/visibility_list.json";
    std::ifstream fileStream(FILE_NAME.c_str());
    if (fileStream.is_open()) {
        size_t fontNum;
        char** list = OHDrawingFontParserGetSystemFontList(parser, &fontNum);
        EXPECT_EQ(list != nullptr, true);
        const char* name = "OS Sans Digit";
        EXPECT_EQ(OHDrawingFontParserGetFontByName(parser, name) != nullptr, true);
        OHDrawingDestroySystemFontList(list, fontNum);
    }
    OHDrawingDestroyFontParser(parser);
    OHDrawingDestroyFontDescriptor(descriptor);
    OHDrawingLineMetrics* vectorMetrics = OH_Drawing_TypographyGetLineMetrics(typography);
    EXPECT_EQ(vectorMetrics != nullptr, true);
    EXPECT_EQ(OHDrawingLineMetricsGetSize(vectorMetrics) != 0, true);
    OHDrawingDestroyLineMetrics(vectorMetrics);
    OHDrawingLineMetrics* metrics = new OHDrawingLineMetrics();
    EXPECT_EQ(OH_Drawing_TypographyGetLineMetricsAt(typography, 0, metrics), true);
    OHDrawingDestroyTypography(typography);
    OHDrawingDestroyTypographyHandler(handler);
}

/*
 * @tc.name: OH_Drawing_TypographyTest041
 * @tc.desc: test for font weight of line style for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest041, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextLineStyleFontWeight(typoStyle, FONT_WEIGHT_600);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleFontWeight, FontWeight::W600);
    OHDrawingSetTypographyTextLineStyleFontWeight(typoStyle, FONT_WEIGHT_700);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleFontWeight, FontWeight::W700);
    OHDrawingSetTypographyTextLineStyleFontWeight(typoStyle, FONT_WEIGHT_800);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleFontWeight, FontWeight::W800);
    OHDrawingSetTypographyTextLineStyleFontWeight(typoStyle, FONT_WEIGHT_900);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleFontWeight, FontWeight::W900);
}

/*
 * @tc.name: OH_Drawing_TypographyTest042
 * @tc.desc: test for text shadow for textstyle
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest042, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    EXPECT_TRUE(handler != nullptr);
    OHDrawingSetTextStyleColor(txtStyle, OHDrawingColorSetArgb(0xFF, 0x00, 0x00, 0x00));
    double fontSize = 30;
    OHDrawingSetTextStyleFontSize(txtStyle, fontSize);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_400);
    bool halfLeading = true;
    OHDrawingSetTextStyleHalfLeading(txtStyle, halfLeading);
    const char* fontFamilies[] = { "Roboto" };
    OHDrawingSetTextStyleFontFamilies(txtStyle, 1, fontFamilies);
    OH_Drawing_TypographyHandlerPushTextStyle(handler, txtStyle);
    const char* text = "OpenHarmony\n";
    OH_Drawing_TypographyHandlerAddText(handler, text);
    OH_Drawing_TypographyHandlerPopTextStyle(handler);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    double maxWidth = 800.0;
    OH_Drawing_TypographyLayout(typography, maxWidth);
    double position[2] = { 10.0, 15.0 };
    OHDrawingBitmap* cBitmap = OHDrawingBitmapCreate();
    OHDrawingBitmapFormat cFormat { COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE };
    uint32_t width = 20;
    uint32_t height = 40;
    OHDrawingBitmapBuild(cBitmap, width, height, &cFormat);
    OHDrawingCanvas* cCanvas = OHDrawingCanvasCreate();
    OHDrawingCanvasBind(cCanvas, cBitmap);
    OHDrawingCanvasClear(cCanvas, OHDrawingColorSetArgb(0xFF, 0xFF, 0xFF, 0xFF));
    EXPECT_EQ(OHDrawingTextStyleGetShadows(txtStyle) != nullptr, true);
    OHDrawingTextStyleClearShadows(txtStyle);
    OHDrawingTextShadow* textshadows = OHDrawingTextStyleGetShadows(txtStyle);
    OHDrawingDestroyTextShadows(textshadows);
    OHDrawingDestroyTextShadows(nullptr);
    OHDrawingTextStyleAddShadow(txtStyle, nullptr);
    OHDrawingTextStyleAddShadow(txtStyle, OHDrawingCreateTextShadow());
    EXPECT_EQ(OHDrawingTextStyleGetShadowWithIndex(txtStyle, 0) != nullptr, true);
    EXPECT_EQ(OHDrawingTextStyleGetShadowWithIndex(txtStyle, 10000000) == nullptr, true);
    EXPECT_EQ(OHDrawingTextStyleGetShadowWithIndex(nullptr, 0) == nullptr, true);
    EXPECT_EQ(OHDrawingTextStyleGetShadowCount(txtStyle), 1);
    EXPECT_EQ(OHDrawingTextStyleGetShadowCount(nullptr), 0);
    OH_Drawing_TypographyPaint(typography, cCanvas, position[0], position[1]);
    OHDrawingDestroyTypography(typography);
    OHDrawingDestroyTypographyHandler(handler);
}

/*
 * @tc.name: OH_Drawing_TypographyTest043
 * @tc.desc: test for foreground brush for textstyle
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest043, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    EXPECT_TRUE(handler != nullptr);
    OHDrawingSetTextStyleColor(txtStyle, OHDrawingColorSetArgb(0xFF, 0x00, 0x00, 0x00));
    double fontSize = 30;
    OHDrawingSetTextStyleFontSize(txtStyle, fontSize);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_400);
    bool halfLeading = true;
    OHDrawingSetTextStyleHalfLeading(txtStyle, halfLeading);
    const char* fontFamilies[] = { "Roboto" };
    OHDrawingSetTextStyleFontFamilies(txtStyle, 1, fontFamilies);
    OH_Drawing_TypographyHandlerPushTextStyle(handler, txtStyle);
    const char* text = "OpenHarmony\n";
    OH_Drawing_TypographyHandlerAddText(handler, text);
    OH_Drawing_TypographyHandlerPopTextStyle(handler);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    double maxWidth = 800.0;
    OH_Drawing_TypographyLayout(typography, maxWidth);
    double position[2] = { 10.0, 15.0 };
    OHDrawingBitmap* cBitmap = OHDrawingBitmapCreate();
    OHDrawingBitmapFormat cFormat { COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE };
    uint32_t width = 20;
    uint32_t height = 40;
    OHDrawingBitmapBuild(cBitmap, width, height, &cFormat);
    OHDrawingCanvas* cCanvas = OHDrawingCanvasCreate();
    OHDrawingCanvasBind(cCanvas, cBitmap);
    OHDrawingCanvasClear(cCanvas, OHDrawingColorSetArgb(0xFF, 0xFF, 0xFF, 0xFF));
    OH_Drawing_TypographyPaint(typography, cCanvas, position[0], position[1]);
    OHDrawingBrush* foregroundBrush = OHDrawingBrushCreate();
    uint8_t alpha = 128;
    OHDrawingBrushSetAlpha(foregroundBrush, alpha);
    OHDrawingSetTextStyleForegroundBrush(txtStyle, nullptr);
    OHDrawingSetTextStyleForegroundBrush(txtStyle, foregroundBrush);
    OHDrawingBrush* resForegroundBrush = OHDrawingBrushCreate();
    OHDrawingTextStyleGetForegroundBrush(txtStyle, nullptr);
    OHDrawingTextStyleGetForegroundBrush(txtStyle, resForegroundBrush);
    EXPECT_EQ(OHDrawingBrushGetAlpha(resForegroundBrush), alpha);
    OHDrawingBrushDestroy(resForegroundBrush);
    OHDrawingBrushDestroy(foregroundBrush);
    OHDrawingDestroyTypography(typography);
    OHDrawingDestroyTypographyHandler(handler);
}

/*
 * @tc.name: OH_Drawing_TypographyTest044
 * @tc.desc: test for effectiveAlignment, isLineUnlimited, isEllipsized for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest044, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    EXPECT_TRUE(handler != nullptr);

    OHDrawingSetTextStyleColor(txtStyle, OHDrawingColorSetArgb(0xFF, 0x00, 0x00, 0x00));
    double fontSize = 30;
    OHDrawingSetTextStyleFontSize(txtStyle, fontSize);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_400);
    bool halfLeading = true;
    OHDrawingSetTextStyleHalfLeading(txtStyle, halfLeading);
    const char* fontFamilies[] = { "Roboto" };
    OHDrawingSetTextStyleFontFamilies(txtStyle, 1, fontFamilies);
    OH_Drawing_TypographyHandlerPushTextStyle(handler, txtStyle);
    const char* text = "OpenHarmony\n";
    OH_Drawing_TypographyHandlerAddText(handler, text);
    OH_Drawing_TypographyHandlerPopTextStyle(handler);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    double maxWidth = 800.0;
    OH_Drawing_TypographyLayout(typography, maxWidth);
    double position[2] = { 10.0, 15.0 };
    OHDrawingBitmap* cBitmap = OHDrawingBitmapCreate();
    OHDrawingBitmapFormat cFormat { COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE };
    uint32_t width = 20;
    uint32_t height = 40;
    OHDrawingBitmapBuild(cBitmap, width, height, &cFormat);
    OHDrawingCanvas* cCanvas = OHDrawingCanvasCreate();
    OHDrawingCanvasBind(cCanvas, cBitmap);
    OHDrawingCanvasClear(cCanvas, OHDrawingColorSetArgb(0xFF, 0xFF, 0xFF, 0xFF));
    OH_Drawing_TypographyPaint(typography, cCanvas, position[0], position[1]);
    OHDrawingFont_Metrics fontmetrics;
    EXPECT_EQ(OHDrawingTextStyleGetFontMetrics(typography, txtStyle, &fontmetrics), true);
    EXPECT_EQ(OHDrawingTextStyleGetFontMetrics(nullptr, txtStyle, &fontmetrics), false);
    OHDrawingDisableFontCollectionFallback(OHDrawingCreateFontCollection());
    OHDrawingDisableFontCollectionFallback(nullptr);
    OHDrawingDisableFontCollectionSystemFont(OHDrawingCreateFontCollection());
    OHDrawingSetTypographyTextEllipsis(typoStyle, text);
    OHDrawingSetTypographyTextLocale(typoStyle, text);
    OHDrawingSetTypographyTextSplitRatio(typoStyle, fontSize);
    OH_Drawing_TypographyGetTextStyle(typoStyle);
    EXPECT_EQ(OH_Drawing_TypographyGetEffectiveAlignment(typoStyle) >= 0, true);
    EXPECT_EQ(OH_Drawing_TypographyIsLineUnlimited(typoStyle) != 0, true);
    EXPECT_EQ(OH_Drawing_TypographyIsEllipsized(typoStyle) != 0, true);
    OHDrawingSetTypographyTextStyle(typoStyle, txtStyle);
    OHDrawingDestroyTypography(typography);
    OHDrawingDestroyTypographyHandler(handler);
}

/*
 * @tc.name: OH_Drawing_TypographyTest045
 * @tc.desc: test for background brush for textstyle
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest045, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    EXPECT_TRUE(handler != nullptr);

    OHDrawingSetTextStyleColor(txtStyle, OHDrawingColorSetArgb(0xFF, 0x00, 0x00, 0x00));
    double fontSize = 30;
    OHDrawingSetTextStyleFontSize(txtStyle, fontSize);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_400);
    bool halfLeading = true;
    OHDrawingSetTextStyleHalfLeading(txtStyle, halfLeading);
    const char* fontFamilies[] = { "Roboto" };
    OHDrawingSetTextStyleFontFamilies(txtStyle, 1, fontFamilies);
    OH_Drawing_TypographyHandlerPushTextStyle(handler, txtStyle);
    const char* text = "OpenHarmony\n";
    OH_Drawing_TypographyHandlerAddText(handler, text);
    OH_Drawing_TypographyHandlerPopTextStyle(handler);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    double maxWidth = 800.0;
    OH_Drawing_TypographyLayout(typography, maxWidth);
    double position[2] = { 10.0, 15.0 };
    OHDrawingBitmap* cBitmap = OHDrawingBitmapCreate();
    OHDrawingBitmapFormat cFormat { COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE };
    uint32_t width = 20;
    uint32_t height = 40;
    OHDrawingBitmapBuild(cBitmap, width, height, &cFormat);
    OHDrawingCanvas* cCanvas = OHDrawingCanvasCreate();
    OHDrawingCanvasBind(cCanvas, cBitmap);
    OHDrawingCanvasClear(cCanvas, OHDrawingColorSetArgb(0xFF, 0xFF, 0xFF, 0xFF));
    OH_Drawing_TypographyPaint(typography, cCanvas, position[0], position[1]);
    OHDrawingBrush* backgroundBrush = OHDrawingBrushCreate();
    uint8_t backgroundAlpha = 64;
    OHDrawingBrushSetAlpha(backgroundBrush, backgroundAlpha);
    OHDrawingSetTextStyleBackgroundBrush(txtStyle, nullptr);
    OHDrawingSetTextStyleBackgroundBrush(txtStyle, backgroundBrush);
    OHDrawingBrush* resBackgroundBrush = OHDrawingBrushCreate();
    OHDrawingTextStyleGetBackgroundBrush(txtStyle, nullptr);
    OHDrawingTextStyleGetBackgroundBrush(txtStyle, resBackgroundBrush);
    EXPECT_EQ(OHDrawingBrushGetAlpha(resBackgroundBrush), backgroundAlpha);
    OHDrawingBrushDestroy(resBackgroundBrush);
    OHDrawingBrushDestroy(backgroundBrush);
    OHDrawingDestroyTypography(typography);
    OHDrawingDestroyTypographyHandler(handler);
}

/*
 * @tc.name: OH_Drawing_TypographyTest046
 * @tc.desc: test for background pen for textstyle
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest046, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    EXPECT_TRUE(handler != nullptr);

    OHDrawingSetTextStyleColor(txtStyle, OHDrawingColorSetArgb(0xFF, 0x00, 0x00, 0x00));
    double fontSize = 30;
    OHDrawingSetTextStyleFontSize(txtStyle, fontSize);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_400);
    bool halfLeading = true;
    OHDrawingSetTextStyleHalfLeading(txtStyle, halfLeading);
    const char* fontFamilies[] = { "Roboto" };
    OHDrawingSetTextStyleFontFamilies(txtStyle, 1, fontFamilies);
    OH_Drawing_TypographyHandlerPushTextStyle(handler, txtStyle);
    const char* text = "OpenHarmony\n";
    OH_Drawing_TypographyHandlerAddText(handler, text);
    OH_Drawing_TypographyHandlerPopTextStyle(handler);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    double maxWidth = 800.0;
    OH_Drawing_TypographyLayout(typography, maxWidth);
    double position[2] = { 10.0, 15.0 };
    OHDrawingBitmap* cBitmap = OHDrawingBitmapCreate();
    OHDrawingBitmapFormat cFormat { COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE };
    uint32_t width = 20;
    uint32_t height = 40;
    OHDrawingBitmapBuild(cBitmap, width, height, &cFormat);
    OHDrawingCanvas* cCanvas = OHDrawingCanvasCreate();
    OHDrawingCanvasBind(cCanvas, cBitmap);
    OHDrawingCanvasClear(cCanvas, OHDrawingColorSetArgb(0xFF, 0xFF, 0xFF, 0xFF));
    OH_Drawing_TypographyPaint(typography, cCanvas, position[0], position[1]);
    OHDrawingPen* backgroundPen = OHDrawingPenCreate();
    float backgroundPenWidth = 10;
    OHDrawingPenSetWidth(backgroundPen, backgroundPenWidth);
    OHDrawingSetTextStyleBackgroundPen(txtStyle, nullptr);
    OHDrawingSetTextStyleBackgroundPen(txtStyle, backgroundPen);
    OHDrawingPen* resBackgroundPen = OHDrawingPenCreate();
    OHDrawingTextStyleGetBackgroundPen(txtStyle, nullptr);
    OHDrawingTextStyleGetBackgroundPen(txtStyle, resBackgroundPen);
    EXPECT_EQ(OHDrawingPenGetWidth(resBackgroundPen), backgroundPenWidth);
    OHDrawingPenDestroy(resBackgroundPen);
    OHDrawingPenDestroy(backgroundPen);
    OHDrawingDestroyTypography(typography);
    OHDrawingDestroyTypographyHandler(handler);
}

/*
 * @tc.name: OH_Drawing_TypographyTest047
 * @tc.desc: test for foreground pen for textstyle
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest047, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    EXPECT_TRUE(handler != nullptr);
    OHDrawingSetTextStyleColor(txtStyle, OHDrawingColorSetArgb(0xFF, 0x00, 0x00, 0x00));
    double fontSize = 30;
    OHDrawingSetTextStyleFontSize(txtStyle, fontSize);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_400);
    bool halfLeading = true;
    OHDrawingSetTextStyleHalfLeading(txtStyle, halfLeading);
    const char* fontFamilies[] = { "Roboto" };
    OHDrawingSetTextStyleFontFamilies(txtStyle, 1, fontFamilies);
    OH_Drawing_TypographyHandlerPushTextStyle(handler, txtStyle);
    const char* text = "OpenHarmony\n";
    OH_Drawing_TypographyHandlerAddText(handler, text);
    OH_Drawing_TypographyHandlerPopTextStyle(handler);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    double maxWidth = 800.0;
    OH_Drawing_TypographyLayout(typography, maxWidth);
    double position[2] = { 10.0, 15.0 };
    OHDrawingBitmap* cBitmap = OHDrawingBitmapCreate();
    OHDrawingBitmapFormat cFormat { COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE };
    uint32_t width = 20;
    uint32_t height = 40;
    OHDrawingBitmapBuild(cBitmap, width, height, &cFormat);
    OHDrawingCanvas* cCanvas = OHDrawingCanvasCreate();
    OHDrawingCanvasBind(cCanvas, cBitmap);
    OHDrawingCanvasClear(cCanvas, OHDrawingColorSetArgb(0xFF, 0xFF, 0xFF, 0xFF));
    OH_Drawing_TypographyPaint(typography, cCanvas, position[0], position[1]);
    OHDrawingPen* foregroundPen = OHDrawingPenCreate();
    float foregroundPenWidth = 20;
    OHDrawingPenSetWidth(foregroundPen, foregroundPenWidth);
    OHDrawingSetTextStyleForegroundPen(txtStyle, nullptr);
    OHDrawingSetTextStyleForegroundPen(txtStyle, foregroundPen);
    OHDrawingPen* resForegroundPen = OHDrawingPenCreate();
    OHDrawingTextStyleGetForegroundPen(txtStyle, nullptr);
    OHDrawingTextStyleGetForegroundPen(txtStyle, resForegroundPen);
    EXPECT_EQ(OHDrawingPenGetWidth(resForegroundPen), foregroundPenWidth);
    OHDrawingPenDestroy(resForegroundPen);
    OHDrawingPenDestroy(foregroundPen);
    OHDrawingDestroyTypography(typography);
    OHDrawingDestroyTypographyHandler(handler);
}

/*
 * @tc.name: OH_Drawing_TypographyTest048
 * @tc.desc: test for font weight for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest048, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextFontWeight(typoStyle, FONT_WEIGHT_500);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->fontWeight, FontWeight::W500);
    OHDrawingSetTypographyTextFontWeight(typoStyle, FONT_WEIGHT_600);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->fontWeight, FontWeight::W600);
    OHDrawingSetTypographyTextFontWeight(typoStyle, FONT_WEIGHT_700);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->fontWeight, FontWeight::W700);
    OHDrawingSetTypographyTextFontWeight(typoStyle, FONT_WEIGHT_800);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->fontWeight, FontWeight::W800);
    OHDrawingSetTypographyTextFontWeight(typoStyle, FONT_WEIGHT_900);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->fontWeight, FontWeight::W900);
}

/*
 * @tc.name: OH_Drawing_TypographyTest049
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest049, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    bool halfLeading = true;
    OHDrawingSetTypographyTextHalfLeading(typoStyle, halfLeading);
    OHDrawingSetTypographyTextLineStyleHalfLeading(typoStyle, halfLeading);
    bool uselineStyle = true;
    OHDrawingSetTypographyTextUseLineStyle(typoStyle, uselineStyle);
    bool linestyleOnly = false;
    OHDrawingSetTypographyTextLineStyleOnly(typoStyle, linestyleOnly);
}

/*
 * @tc.name: OH_Drawing_TypographyTest050
 * @tc.desc: test for getting numbers for textstyle
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest050, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTextStyleColor(txtStyle, 1);
    EXPECT_EQ(OHDrawingTextStyleGetColor(txtStyle), 1);
    EXPECT_EQ(OHDrawingTextStyleGetColor(nullptr), 0xFFFFFFFF);
    OHDrawingSetTextStyleDecorationStyle(txtStyle, TEXT_DECORATION_STYLE_SOLID);
    EXPECT_EQ(OHDrawingTextStyleGetDecorationStyle(txtStyle), 0);
    EXPECT_EQ(OHDrawingTextStyleGetDecorationStyle(nullptr), TEXT_DECORATION_STYLE_SOLID);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_100);
    EXPECT_EQ(OHDrawingTextStyleGetFontWeight(txtStyle), 0);
    EXPECT_EQ(OHDrawingTextStyleGetFontWeight(nullptr), FONT_WEIGHT_400);
    OHDrawingSetTextStyleFontStyle(txtStyle, FONT_STYLE_NORMAL);
    EXPECT_EQ(OHDrawingTextStyleGetFontStyle(txtStyle), 0);
    EXPECT_EQ(OHDrawingTextStyleGetFontStyle(nullptr), FONT_STYLE_NORMAL);
    OHDrawingSetTextStyleBaseLine(txtStyle, TEXT_BASELINE_ALPHABETIC);
    EXPECT_EQ(OHDrawingTextStyleGetBaseline(txtStyle), 0);
    EXPECT_EQ(OHDrawingTextStyleGetBaseline(nullptr), TEXT_BASELINE_ALPHABETIC);
    const char* fontFamilies[] = { "Roboto" };
    OHDrawingSetTextStyleFontFamilies(txtStyle, 1, fontFamilies);
    size_t fontFamiliesNumber;
    char** fontFamiliesList = OHDrawingTextStyleGetFontFamilies(txtStyle, &fontFamiliesNumber);
    EXPECT_EQ(fontFamiliesList != nullptr, true);
    EXPECT_EQ(OHDrawingTextStyleGetFontFamilies(nullptr, &fontFamiliesNumber) == nullptr, true);
    OHDrawingTextStyleDestroyFontFamilies(fontFamiliesList, fontFamiliesNumber);
    OHDrawingSetTextStyleFontSize(txtStyle, 60); // 60 means font size for test
    EXPECT_EQ(OHDrawingTextStyleGetFontSize(txtStyle), 60);
    EXPECT_EQ(OHDrawingTextStyleGetFontSize(nullptr), 0.0);
    OHDrawingSetTextStyleLetterSpacing(txtStyle, 20); // 20 means letter spacing for test
    EXPECT_EQ(OHDrawingTextStyleGetLetterSpacing(txtStyle), 20);
    EXPECT_EQ(OHDrawingTextStyleGetLetterSpacing(nullptr), 0.0);
    OHDrawingSetTextStyleWordSpacing(txtStyle, 80); // 80 means word spacing for test
    EXPECT_EQ(OHDrawingTextStyleGetWordSpacing(txtStyle), 80);
    EXPECT_EQ(OHDrawingTextStyleGetWordSpacing(nullptr), 0.0);
    OHDrawingSetTextStyleFontHeight(txtStyle, 0.0); // 0.0 means font height for test
    EXPECT_EQ(OHDrawingTextStyleGetFontHeight(txtStyle), 0.0);
    EXPECT_EQ(OHDrawingTextStyleGetFontHeight(nullptr), 0.0);
    bool halfLeading = true;
    OHDrawingSetTextStyleHalfLeading(txtStyle, halfLeading);
    EXPECT_EQ(OHDrawingTextStyleGetHalfLeading(txtStyle), true);
    EXPECT_EQ(OHDrawingTextStyleGetHalfLeading(nullptr), false);
    OHDrawingSetTextStyleLocale(txtStyle, "en");
    EXPECT_EQ(std::strcmp(OHDrawingTextStyleGetLocale(txtStyle), "en"), 0);
    EXPECT_EQ(OHDrawingTextStyleGetLocale(nullptr) == nullptr, true);
}

/*
 * @tc.name: OH_Drawing_TypographyTest051
 * @tc.desc: test for getting line info for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest051, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    OHDrawingRectStyle_Info rectStyleInfo = { 1, 1.5, 1.5, 1.5, 1.5 }; // 1.5 means corner radius for test
    int styleId = 1;                                                     // 1 means styleId for test
    OHDrawingTextStyleSetBackgroundRect(txtStyle, nullptr, styleId);
    OHDrawingTextStyleSetBackgroundRect(nullptr, &rectStyleInfo, styleId);
    OHDrawingTextStyleSetBackgroundRect(txtStyle, &rectStyleInfo, styleId);
    uint32_t symbol = 2; // 2 means symbol for test
    OH_Drawing_TypographyHandlerAddSymbol(handler, symbol);
    const char* key1 = "宋体";
    int value1 = 1; // 1 for test
    OHDrawingTextStyleAddFontFeature(nullptr, key1, value1);
    OHDrawingTextStyleAddFontFeature(txtStyle, nullptr, value1);
    OHDrawingTextStyleAddFontFeature(txtStyle, key1, value1);
    const char* key2 = "斜体";
    int value2 = 2; // 2 for test
    OHDrawingTextStyleAddFontFeature(txtStyle, key2, value2);
    const char* key3 = "方体";
    int value3 = 3; // 3 for test
    OHDrawingTextStyleAddFontFeature(txtStyle, key3, value3);
    EXPECT_EQ(OHDrawingTextStyleGetFontFeatureSize(txtStyle), 3); // 3 means font feature size for test
    EXPECT_EQ(OHDrawingTextStyleGetFontFeatureSize(nullptr), 0);
    OHDrawingFontFeature* fontFeaturesArray = OHDrawingTextStyleGetFontFeatures(txtStyle);
    EXPECT_EQ(fontFeaturesArray != nullptr, true);
    EXPECT_EQ(OHDrawingTextStyleGetFontFeatures(nullptr) == nullptr, true);
    OHDrawingTextStyleDestroyFontFeatures(fontFeaturesArray, OHDrawingTextStyleGetFontFeatureSize(txtStyle));
    OHDrawingTextStyleDestroyFontFeatures(nullptr, OHDrawingTextStyleGetFontFeatureSize(txtStyle));
    OHDrawingTextStyleClearFontFeature(txtStyle);
    OHDrawingTextStyleClearFontFeature(nullptr);
    EXPECT_EQ(OHDrawingTextStyleGetFontFeatureSize(txtStyle), 0);
    double lineShift = 1.5; // 1.5 means baseline shift for test
    OHDrawingTextStyleSetBaselineShift(nullptr, lineShift);
    EXPECT_EQ(OHDrawingTextStyleGetBaselineShift(nullptr), 0.0);
    OHDrawingTextStyleSetBaselineShift(txtStyle, lineShift);
    EXPECT_EQ(OHDrawingTextStyleGetBaselineShift(txtStyle), 1.5);
}

/*
 * @tc.name: OH_Drawing_TypographyTest052
 * @tc.desc: test for setting the mode of leading over and under text
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest052, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OH_Drawing_TypographyTextSetHeightBehavior(typoStyle, TEXT_HEIGHT_ALL);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->textHeightBehavior, TextHeightBehavior::ALL);
    OH_Drawing_TypographyTextSetHeightBehavior(typoStyle, TEXT_HEIGHT_DISABLE_FIRST_ASCENT);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->textHeightBehavior, TextHeightBehavior::DISABLE_FIRST_ASCENT);
    OH_Drawing_TypographyTextSetHeightBehavior(typoStyle, TEXT_HEIGHT_DISABLE_LAST_ASCENT);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->textHeightBehavior, TextHeightBehavior::DISABLE_LAST_ASCENT);
    OH_Drawing_TypographyTextSetHeightBehavior(typoStyle, TEXT_HEIGHT_DISABLE_ALL);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->textHeightBehavior, TextHeightBehavior::DISABLE_ALL);
}

/*
 * @tc.name: OH_Drawing_TypographyTest053
 * @tc.desc: test for getting the mode of leading over and under text
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest053, TestSize.Level1)
{
    EXPECT_EQ(OH_Drawing_TypographyTextGetHeightBehavior(nullptr) == TEXT_HEIGHT_ALL, true);
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OH_Drawing_TypographyTextSetHeightBehavior(typoStyle, TEXT_HEIGHT_ALL);
    EXPECT_EQ(OH_Drawing_TypographyTextGetHeightBehavior(typoStyle) == TEXT_HEIGHT_ALL, true);
    OH_Drawing_TypographyTextSetHeightBehavior(typoStyle, TEXT_HEIGHT_DISABLE_FIRST_ASCENT);
    EXPECT_EQ(OH_Drawing_TypographyTextGetHeightBehavior(typoStyle) == TEXT_HEIGHT_DISABLE_FIRST_ASCENT, true);
    OH_Drawing_TypographyTextSetHeightBehavior(typoStyle, TEXT_HEIGHT_DISABLE_LAST_ASCENT);
    EXPECT_EQ(OH_Drawing_TypographyTextGetHeightBehavior(typoStyle) == TEXT_HEIGHT_DISABLE_LAST_ASCENT, true);
    OH_Drawing_TypographyTextSetHeightBehavior(typoStyle, TEXT_HEIGHT_DISABLE_ALL);
    EXPECT_EQ(OH_Drawing_TypographyTextGetHeightBehavior(typoStyle) == TEXT_HEIGHT_DISABLE_ALL, true);
}

/*
 * @tc.name: OH_Drawing_TypographyTest054
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest054, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingFontCollection* fontCollection = OHDrawingCreateFontCollection();
    OH_Drawing_TypographyCreate* handler = OHDrawingCreateTypographyHandler(typoStyle, fontCollection);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    OH_Drawing_TypographyMarkDirty(typography);
    OH_Drawing_TypographyMarkDirty(nullptr);
    OHDrawingDestroyTypographyStyle(typoStyle);
    OHDrawingDestroyFontCollection(fontCollection);
    OHDrawingDestroyTypographyHandler(handler);
    OHDrawingDestroyTypography(typography);
    typoStyle = nullptr;
    fontCollection = nullptr;
    handler = nullptr;
    typography = nullptr;
    EXPECT_TRUE(typoStyle == nullptr);
    EXPECT_TRUE(fontCollection == nullptr);
    EXPECT_TRUE(handler == nullptr);
    EXPECT_TRUE(typography == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest055
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest055, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingFontCollection* fontCollection = OHDrawingCreateFontCollection();
    OH_Drawing_TypographyCreate* handler = OHDrawingCreateTypographyHandler(typoStyle, fontCollection);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    int32_t result = OH_Drawing_TypographyGetUnresolvedGlyphsCount(typography);
    EXPECT_TRUE(result != 0);
    result = OH_Drawing_TypographyGetUnresolvedGlyphsCount(nullptr);
    EXPECT_TRUE(result == 0);
    OHDrawingDestroyTypographyStyle(typoStyle);
    OHDrawingDestroyFontCollection(fontCollection);
    OHDrawingDestroyTypographyHandler(handler);
    OHDrawingDestroyTypography(typography);
    typoStyle = nullptr;
    fontCollection = nullptr;
    handler = nullptr;
    typography = nullptr;
    EXPECT_TRUE(typoStyle == nullptr);
    EXPECT_TRUE(fontCollection == nullptr);
    EXPECT_TRUE(handler == nullptr);
    EXPECT_TRUE(typography == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest056
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest056, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingFontCollection* fontCollection = OHDrawingCreateFontCollection();
    OH_Drawing_TypographyCreate* handler = OHDrawingCreateTypographyHandler(typoStyle, fontCollection);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    size_t from = 10;     // 10 means font size for test
    size_t to = 11;       // 11 means font size for test
    float fontSize = 1.0; // 1.0 means font size for test
    OH_Drawing_TypographyUpdateFontSize(typography, from, to, fontSize);
    OH_Drawing_TypographyUpdateFontSize(nullptr, from, to, fontSize);
    OHDrawingDestroyTypographyStyle(typoStyle);
    OHDrawingDestroyFontCollection(fontCollection);
    OHDrawingDestroyTypographyHandler(handler);
    OHDrawingDestroyTypography(typography);
    typoStyle = nullptr;
    fontCollection = nullptr;
    handler = nullptr;
    typography = nullptr;
    EXPECT_TRUE(typoStyle == nullptr);
    EXPECT_TRUE(fontCollection == nullptr);
    EXPECT_TRUE(handler == nullptr);
    EXPECT_TRUE(typography == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest057
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest057, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    bool useLineStyle = true;
    OHDrawingSetTypographyTextUseLineStyle(typoStyle, useLineStyle);
    bool result = OH_Drawing_TypographyTextGetLineStyle(typoStyle);
    EXPECT_TRUE(result == true);
    result = OH_Drawing_TypographyTextGetLineStyle(nullptr);
    EXPECT_TRUE(result == false);
    OHDrawingDestroyTypographyStyle(typoStyle);
    typoStyle = nullptr;
    EXPECT_TRUE(typoStyle == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest058
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest058, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    int weight = FONT_WEIGHT_100;
    OHDrawingSetTypographyTextLineStyleFontWeight(typoStyle, weight);
    OHDrawingFontWeight result = OH_Drawing_TypographyTextlineStyleGetFontWeight(typoStyle);
    EXPECT_TRUE(result == FONT_WEIGHT_100);
    result = OH_Drawing_TypographyTextlineStyleGetFontWeight(nullptr);
    EXPECT_TRUE(result == FONT_WEIGHT_400);
    OHDrawingDestroyTypographyStyle(typoStyle);
    typoStyle = nullptr;
    EXPECT_TRUE(typoStyle == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest059
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest059, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    int fontStyle = FONT_STYLE_ITALIC;
    OHDrawingSetTypographyTextLineStyleFontStyle(typoStyle, fontStyle);
    OHDrawingFontStyle result = OH_Drawing_TypographyTextlineStyleGetFontStyle(typoStyle);
    EXPECT_TRUE(result == FONT_STYLE_ITALIC);
    result = OH_Drawing_TypographyTextlineStyleGetFontStyle(nullptr);
    EXPECT_TRUE(result == FONT_STYLE_NORMAL);
    OHDrawingDestroyTypographyStyle(typoStyle);
    typoStyle = nullptr;
    EXPECT_TRUE(typoStyle == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest060
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest060, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    size_t fontNum = 1; // 1 means font number for test
    const char* fontFamilies[] = { "Roboto" };
    int fontFamiliesNumber = 1; // 1 means font families number for test
    OHDrawingSetTypographyTextLineStyleFontFamilies(typoStyle, fontFamiliesNumber, fontFamilies);
    char** result = OH_Drawing_TypographyTextlineStyleGetFontFamilies(typoStyle, &fontNum);
    EXPECT_TRUE(result != nullptr);
    result = OH_Drawing_TypographyTextlineStyleGetFontFamilies(nullptr, &fontNum);
    EXPECT_TRUE(result == nullptr);
    OH_Drawing_TypographyTextlineStyleDestroyFontFamilies(result, fontNum);
    OHDrawingDestroyTypographyStyle(typoStyle);
    typoStyle = nullptr;
    EXPECT_TRUE(typoStyle == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest061
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest061, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    double result = OH_Drawing_TypographyTextlineStyleGetFontSize(typoStyle);
    // 14.0 Fontsize default value
    EXPECT_TRUE(result == 14.0);
    result = OH_Drawing_TypographyTextlineStyleGetFontSize(nullptr);
    EXPECT_TRUE(result == 0);
    OHDrawingDestroyTypographyStyle(typoStyle);
    typoStyle = nullptr;
    EXPECT_TRUE(typoStyle == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest062
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest062, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    double result = OH_Drawing_TypographyTextlineStyleGetHeightScale(typoStyle);
    EXPECT_TRUE(result == 1.0); // 1.0 means enable the font height for line styles in text layout only
    result = OH_Drawing_TypographyTextlineStyleGetHeightScale(nullptr);
    EXPECT_TRUE(result == 0);
    OHDrawingDestroyTypographyStyle(typoStyle);
    typoStyle = nullptr;
    EXPECT_TRUE(typoStyle == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest063
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest063, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    // 2.0 measn font height for test
    double lineStyleFontHeight = 2.0;
    OHDrawingSetTypographyTextLineStyleFontHeight(typoStyle, lineStyleFontHeight);
    bool result = OH_Drawing_TypographyTextlineStyleGetHeightOnly(typoStyle);
    EXPECT_TRUE(result == true);
    result = OH_Drawing_TypographyTextlineStyleGetHeightOnly(nullptr);
    EXPECT_TRUE(result == false);
    OHDrawingDestroyTypographyStyle(typoStyle);
    typoStyle = nullptr;
    EXPECT_TRUE(typoStyle == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest064
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest064, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    bool lineStyleHalfLeading = true;
    OHDrawingSetTypographyTextLineStyleHalfLeading(typoStyle, lineStyleHalfLeading);
    bool result = OH_Drawing_TypographyTextlineStyleGetHalfLeading(typoStyle);
    EXPECT_TRUE(result == true);
    result = OH_Drawing_TypographyTextlineStyleGetHalfLeading(nullptr);
    EXPECT_TRUE(result == false);
    OHDrawingDestroyTypographyStyle(typoStyle);
    typoStyle = nullptr;
    EXPECT_TRUE(typoStyle == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest065
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest065, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    double result = OH_Drawing_TypographyTextlineStyleGetSpacingScale(typoStyle);
    // -1.0 for test
    EXPECT_TRUE(result == -1.0);
    result = OH_Drawing_TypographyTextlineStyleGetSpacingScale(nullptr);
    EXPECT_TRUE(result == 0);
    OHDrawingDestroyTypographyStyle(typoStyle);
    typoStyle = nullptr;
    EXPECT_TRUE(typoStyle == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest066
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest066, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    int direction = TEXT_DIRECTION_RTL;
    OHDrawingSetTypographyTextDirection(typoStyle, direction);
    OHDrawingTextDirection result = OH_Drawing_TypographyGetTextDirection(typoStyle);
    EXPECT_TRUE(result == TEXT_DIRECTION_RTL);
    result = OH_Drawing_TypographyGetTextDirection(nullptr);
    EXPECT_TRUE(result == TEXT_DIRECTION_LTR);
    OHDrawingDestroyTypographyStyle(typoStyle);
    typoStyle = nullptr;
    EXPECT_TRUE(typoStyle == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest067
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest067, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    size_t result = OH_Drawing_TypographyGetTextMaxLines(typoStyle);
    EXPECT_TRUE(result != 0);
    result = OH_Drawing_TypographyGetTextMaxLines(nullptr);
    EXPECT_TRUE(result == 0);
    OHDrawingDestroyTypographyStyle(typoStyle);
    typoStyle = nullptr;
    EXPECT_TRUE(typoStyle == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest068
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest068, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    char* result = OH_Drawing_TypographyGetTextEllipsis(typoStyle);
    EXPECT_TRUE(result != nullptr);
    result = OH_Drawing_TypographyGetTextEllipsis(nullptr);
    EXPECT_TRUE(result == nullptr);
    OH_Drawing_TypographyDestroyEllipsis(result);
    OHDrawingDestroyTypographyStyle(typoStyle);
    typoStyle = nullptr;
    EXPECT_TRUE(typoStyle == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest069
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest069, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* from = OHDrawingCreateTypographyStyle();
    OH_Drawing_TypographyStyle* to = OHDrawingCreateTypographyStyle();
    bool result = OH_Drawing_TypographyStyleEquals(from, to);
    EXPECT_TRUE(result == true);
    result = OH_Drawing_TypographyStyleEquals(nullptr, to);
    EXPECT_TRUE(result == false);
    result = OH_Drawing_TypographyStyleEquals(from, nullptr);
    EXPECT_TRUE(result == false);
    OHDrawingDestroyTypographyStyle(from);
    OHDrawingDestroyTypographyStyle(to);
    from = nullptr;
    to = nullptr;
    EXPECT_TRUE(from == nullptr);
    EXPECT_TRUE(to == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest070
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest070, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextLineStyleOnly(typoStyle, true);
    bool result = OH_Drawing_TypographyTextlineGetStyleOnly(typoStyle);
    EXPECT_TRUE(result == true);
    result = OH_Drawing_TypographyTextlineGetStyleOnly(nullptr);
    EXPECT_TRUE(result == false);
    OHDrawingDestroyTypographyStyle(typoStyle);
    typoStyle = nullptr;
    EXPECT_TRUE(typoStyle == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest071
 * @tc.desc: test for halfleading, uselinestyle linestyleonly of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest071, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    int align = TEXT_ALIGN_RIGHT;
    OHDrawingSetTypographyTextAlign(typoStyle, align);
    OHDrawingTextAlign result = OH_Drawing_TypographyGetTextAlign(typoStyle);
    EXPECT_TRUE(result == TEXT_ALIGN_RIGHT);
    result = OH_Drawing_TypographyGetTextAlign(nullptr);
    EXPECT_TRUE(result == TEXT_ALIGN_LEFT);
    OHDrawingDestroyTypographyStyle(typoStyle);
    typoStyle = nullptr;
    EXPECT_TRUE(typoStyle == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest072
 * @tc.desc: test for create and releases the memory occupied by system font configuration information
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest072, TestSize.Level1)
{
    OHDrawingFontConfigInfoErrorCode code = ERROR_FONT_CONFIG_INFO_UNKNOWN;
    OHDrawingFontConfigInfo* configJsonInfo = OHDrawingGetSystemFontConfigInfo(&code);
    if (configJsonInfo != nullptr) {
        EXPECT_EQ(code, SUCCESS_FONT_CONFIG_INFO);
    } else {
        EXPECT_NE(code, SUCCESS_FONT_CONFIG_INFO);
    }
    OHDrawingDestroySystemFontConfigInfo(configJsonInfo);
    configJsonInfo = nullptr;
}

/*
 * @tc.name: OH_Drawing_TypographyTest073
 * @tc.desc: test for getting all font metrics array from current line
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest073, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    EXPECT_TRUE(typoStyle != nullptr);
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    EXPECT_TRUE(txtStyle != nullptr);
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    EXPECT_TRUE(handler != nullptr);
    size_t charNumber = 0;
    const char* text = "OpenHarmony\n";
    OH_Drawing_TypographyHandlerAddText(handler, text);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    EXPECT_TRUE(typography != nullptr);
    OHDrawingFont_Metrics* StartLineFont = OH_Drawing_TypographyGetLineFontMetrics(typography, 1, &charNumber);
    EXPECT_TRUE(StartLineFont == nullptr);
    OH_Drawing_TypographyDestroyLineFontMetrics(StartLineFont);
    OHDrawingDestroyTypography(typography);
    OHDrawingDestroyTypographyHandler(handler);
    OHDrawingDestroyTypographyStyle(typoStyle);
    OHDrawingDestroyTextStyle(txtStyle);
}

/*
 * @tc.name: OH_Drawing_TypographyTest074
 * @tc.desc: test for getting and setting strut style
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest074, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingStrutStyle* strutstyle = new OHDrawingStrutStyle();
    strutstyle->weight = FONT_WEIGHT_400;
    strutstyle->style = FONT_STYLE_ITALIC;
    // 17.0 For size
    strutstyle->size = 17.0;
    // 2.0 For heightScale
    strutstyle->heightScale = 2;
    strutstyle->heightOverride = true;
    strutstyle->halfLeading = true;
    // 3.0 For leading
    strutstyle->leading = 3.0;
    strutstyle->forceStrutHeight = true;
    // 4 For families size
    strutstyle->familiesSize = 4;
    strutstyle->families = (char**)malloc(strutstyle->familiesSize * sizeof(char*));
    const char* temp[] = { "1", "2", "3", "4" };
    for (int i = 0; i < strutstyle->familiesSize; i++) {
        // 2 For families member size
        strutstyle->families[i] = (char*)malloc(2 * sizeof(char));
        strcpy_s(strutstyle->families[i], 2, temp[i]);
    }
    OHDrawingSetTypographyStyleTextStrutStyle(typoStyle, strutstyle);
    EXPECT_EQ(OH_Drawing_TypographyStyleGetStrutStyle(typoStyle) != nullptr, true);
    OH_Drawing_TypographyStyleDestroyStrutStyle(strutstyle);
    OHDrawingDestroyTypographyStyle(typoStyle);
}

/*
 * @tc.name: OH_Drawing_TypographyTest075
 * @tc.desc: test for sets and gets isPlaceholder for TextStyle objects
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest075, TestSize.Level1)
{
    EXPECT_EQ(OHDrawingTextStyleIsPlaceholder(nullptr), false);
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    EXPECT_EQ(OHDrawingTextStyleIsPlaceholder(txtStyle), false);
    OHDrawingTextStyleSetPlaceholder(nullptr);
    OHDrawingTextStyleSetPlaceholder(txtStyle);
    EXPECT_EQ(OHDrawingTextStyleIsPlaceholder(txtStyle), true);
    EXPECT_EQ(ConvertToOriginalText(txtStyle)->isPlaceholder, true);
    OHDrawingDestroyTextStyle(txtStyle);
}

/*
 * @tc.name: OH_Drawing_TypographyTest076
 * @tc.desc: test for the two TextStyle objects have matching properties
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest076, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingTextStyle* txtStyleCompare = OHDrawingCreateTextStyle();
    bool result = OHDrawingTextStyleIsAttributeMatched(txtStyle, txtStyleCompare, TEXT_STYLE_ALL_ATTRIBUTES);
    EXPECT_TRUE(result == true);
    OHDrawingSetTextStyleLocale(txtStyle, "en");
    result = OHDrawingTextStyleIsAttributeMatched(txtStyle, txtStyleCompare, TEXT_STYLE_ALL_ATTRIBUTES);
    EXPECT_TRUE(result == false);
    EXPECT_EQ(OHDrawingTextStyleIsAttributeMatched(nullptr, txtStyleCompare, TEXT_STYLE_ALL_ATTRIBUTES), false);
    EXPECT_EQ(OHDrawingTextStyleIsAttributeMatched(txtStyle, nullptr, TEXT_STYLE_ALL_ATTRIBUTES), false);
    OHDrawingDestroyTextStyle(txtStyle);
    OHDrawingDestroyTextStyle(txtStyleCompare);
}

/*
 * @tc.name: OH_Drawing_TypographyTest077
 * @tc.desc: test for strutstyle equals
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest077, TestSize.Level1)
{
    OHDrawingStrutStyle* from = new OHDrawingStrutStyle();
    OHDrawingStrutStyle* to = new OHDrawingStrutStyle();
    bool result = OH_Drawing_TypographyStyleStrutStyleEquals(from, to);
    EXPECT_TRUE(result == true);
    result = OH_Drawing_TypographyStyleStrutStyleEquals(nullptr, to);
    EXPECT_TRUE(result == false);
    result = OH_Drawing_TypographyStyleStrutStyleEquals(from, nullptr);
    EXPECT_TRUE(result == false);
    OH_Drawing_TypographyStyleDestroyStrutStyle(from);
    OH_Drawing_TypographyStyleDestroyStrutStyle(to);
    from = nullptr;
    to = nullptr;
    EXPECT_TRUE(from == nullptr);
    EXPECT_TRUE(to == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest078
 * @tc.desc: test for gets the typoStyle alignment mode and whether to enable text prompts
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest078, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    EXPECT_EQ(OH_Drawing_TypographyStyleGetEffectiveAlignment(typoStyle), TEXT_ALIGN_LEFT);
    EXPECT_EQ(OH_Drawing_TypographyStyleIsHintEnabled(typoStyle), false);
    OHDrawingDestroyTypographyStyle(typoStyle);
}

/*
 * @tc.name: OH_Drawing_TypographyTest079
 * @tc.desc: test for setting the hinting of text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest079, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OH_Drawing_TypographyStyleSetHintsEnabled(typoStyle, true);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->hintingIsOn, true);
    OHDrawingDestroyTypographyStyle(typoStyle);
}

/*
 * @tc.name: OH_Drawing_TypographyTest080
 * @tc.desc: test for whether two TextStyle objects are equal
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest080, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingTextStyle* txtStyleCompare = OHDrawingCreateTextStyle();
    bool result = OHDrawingTextStyleIsEqual(txtStyle, txtStyleCompare);
    EXPECT_TRUE(result == true);

    OHDrawingSetTextStyleColor(txtStyle, 1);
    result = OHDrawingTextStyleIsEqual(txtStyle, txtStyleCompare);
    EXPECT_TRUE(result == false);
    OHDrawingSetTextStyleColor(txtStyleCompare, 1);
    result = OHDrawingTextStyleIsEqual(txtStyle, txtStyleCompare);
    EXPECT_TRUE(result == true);
    EXPECT_EQ(OHDrawingTextStyleIsEqual(nullptr, txtStyleCompare), false);
    EXPECT_EQ(OHDrawingTextStyleIsEqual(txtStyle, nullptr), false);
    EXPECT_EQ(OHDrawingTextStyleIsEqual(nullptr, nullptr), true);
    OHDrawingDestroyTextStyle(txtStyle);
    OHDrawingDestroyTextStyle(txtStyleCompare);
}

/*
 * @tc.name: OH_Drawing_TypographyTest081
 * @tc.desc: test for getting and setting text style
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest081, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    EXPECT_NE(txtStyle, nullptr);
    OHDrawingFontStyleStruct normalStyle;
    normalStyle.weight = FONT_WEIGHT_400;
    normalStyle.width = FONT_WIDTH_NORMAL;
    normalStyle.slant = FONT_STYLE_NORMAL;
    OHDrawingSetTextStyleFontStyleStruct(txtStyle, normalStyle);

    OHDrawingFontStyleStruct style = OHDrawingTextStyleGetFontStyleStruct(txtStyle);
    EXPECT_EQ(style.weight, normalStyle.weight);
    EXPECT_EQ(style.width, normalStyle.width);
    EXPECT_EQ(style.slant, normalStyle.slant);
    OHDrawingDestroyTextStyle(txtStyle);
}

/*
 * @tc.name: OH_Drawing_TypographyTest082
 * @tc.desc: test for getting and setting typography style
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest082, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    EXPECT_NE(typoStyle, nullptr);
    OHDrawingFontStyleStruct normalStyle;
    normalStyle.weight = FONT_WEIGHT_400;
    normalStyle.width = FONT_WIDTH_NORMAL;
    normalStyle.slant = FONT_STYLE_NORMAL;
    OHDrawingSetTypographyStyleFontStyleStruct(typoStyle, normalStyle);

    OHDrawingFontStyleStruct style = OH_Drawing_TypographyStyleGetFontStyleStruct(typoStyle);
    EXPECT_EQ(style.weight, normalStyle.weight);
    EXPECT_EQ(style.width, normalStyle.width);
    EXPECT_EQ(style.slant, normalStyle.slant);
    OHDrawingDestroyTypographyStyle(typoStyle);
}

/*
 * @tc.name: OH_Drawing_TypographyTest083
 * @tc.desc: test for the font properties of two TextStyle objects are equal
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest083, TestSize.Level1)
{
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingTextStyle* txtStyleCompare = OHDrawingCreateTextStyle();
    OHDrawingSetTextStyleLocale(txtStyle, "en");
    OHDrawingSetTextStyleLocale(txtStyleCompare, "en");
    bool result = OHDrawingTextStyleIsEqualByFont(txtStyle, txtStyleCompare);
    EXPECT_TRUE(result == true);

    OHDrawingSetTextStyleLocale(txtStyle, "ch");
    result = OHDrawingTextStyleIsEqualByFont(txtStyle, txtStyleCompare);
    EXPECT_TRUE(result == false);
    EXPECT_EQ(OHDrawingTextStyleIsEqualByFont(nullptr, txtStyleCompare), false);
    EXPECT_EQ(OHDrawingTextStyleIsEqualByFont(txtStyle, nullptr), false);
    OHDrawingDestroyTextStyle(txtStyle);
    OHDrawingDestroyTextStyle(txtStyleCompare);
}

/*
 * @tc.name: OH_Drawing_TypographyTest084
 * @tc.desc: test for BREAK_STRATEGY_GREEDY
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest084, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTypographyTextBreakStrategy(typoStyle, BREAK_STRATEGY_GREEDY);
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    EXPECT_TRUE(handler != nullptr);
    OH_Drawing_TypographyHandlerPushTextStyle(handler, txtStyle);
    const char* text = "breakStrategyTest breakStrategy breakStrategyGreedyTest";
    OH_Drawing_TypographyHandlerAddText(handler, text);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    // {1.2, 3.4} for unit test
    const float indents[] = { 1.2, 3.4 };
    OH_Drawing_TypographySetIndents(typography, 2, indents);
    // 300.0 for unit test
    double maxWidth = 300.0;
    OH_Drawing_TypographyLayout(typography, maxWidth);
    EXPECT_EQ(maxWidth, OH_Drawing_TypographyGetMaxWidth(typography));
}

/*
 * @tc.name: OH_Drawing_TypographyTest085
 * @tc.desc: test for BREAK_STRATEGY_BALANCED
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest085, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTypographyTextBreakStrategy(typoStyle, BREAK_STRATEGY_BALANCED);
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    EXPECT_TRUE(handler != nullptr);
    OH_Drawing_TypographyHandlerPushTextStyle(handler, txtStyle);
    const char* text = "breakStrategyTest breakStrategy breakStrategyBALANCEDTest";
    OH_Drawing_TypographyHandlerAddText(handler, text);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    // {1.2, 3.4} for unit test
    const float indents[] = { 1.2, 3.4 };
    OH_Drawing_TypographySetIndents(typography, 2, indents);
    // 300.0 for unit test
    double maxWidth = 300.0;
    OH_Drawing_TypographyLayout(typography, maxWidth);
    EXPECT_EQ(maxWidth, OH_Drawing_TypographyGetMaxWidth(typography));
}

/*
 * @tc.name: OH_Drawing_TypographyTest086
 * @tc.desc: test for BREAK_STRATEGY_HIGH_QUALITY
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest086, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OHDrawingSetTypographyTextBreakStrategy(typoStyle, BREAK_STRATEGY_HIGH_QUALITY);
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    EXPECT_TRUE(handler != nullptr);
    OH_Drawing_TypographyHandlerPushTextStyle(handler, txtStyle);
    const char* text = "breakStrategyTest breakStrategy breakStrategyHighQualityTest";
    OH_Drawing_TypographyHandlerAddText(handler, text);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    // {1.2, 3.4} for unit test
    const float indents[] = { 1.2, 3.4 };
    OH_Drawing_TypographySetIndents(typography, 2, indents);
    // 300.0 for unit test
    double maxWidth = 300.0;
    OH_Drawing_TypographyLayout(typography, maxWidth);
    EXPECT_EQ(maxWidth, OH_Drawing_TypographyGetMaxWidth(typography));
}

/*
 * @tc.name: OH_Drawing_TypographyTest087
 * @tc.desc: test for adding symbol for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest087, TestSize.Level1)
{
    uint32_t symbol = 0; // 0 means symbol for test
    OH_Drawing_TypographyHandlerAddSymbol(nullptr, symbol);
}

/*
 * @tc.name: OH_Drawing_TypographyTest088
 * @tc.desc: test for setting indents for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest088, TestSize.Level1)
{
    // {1.2, 3.4} for unit test
    const float indents[] = { 1.2, 3.4 };
    OH_Drawing_TypographySetIndents(nullptr, 0, indents);
}

/*
 * @tc.name: OH_Drawing_TypographyTest089
 * @tc.desc: test for getting line  metrics for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest089, TestSize.Level1)
{
    OH_Drawing_Typography* typography = nullptr;
    OHDrawingLineMetrics* vectorMetrics = OH_Drawing_TypographyGetLineMetrics(typography);
    EXPECT_EQ(vectorMetrics == nullptr, true);
}

/*
 * @tc.name: OH_Drawing_TypographyTest090
 * @tc.desc: test for getting size of line metrics for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest090, TestSize.Level1)
{
    OH_Drawing_Typography* typography = nullptr;
    OHDrawingLineMetrics* vectorMetrics = OH_Drawing_TypographyGetLineMetrics(typography);
    EXPECT_EQ(vectorMetrics == nullptr, true);
    EXPECT_EQ(OHDrawingLineMetricsGetSize(vectorMetrics) == 0, true);
    OHDrawingDestroyLineMetrics(vectorMetrics);
}

/*
 * @tc.name: OH_Drawing_TypographyTest091
 * @tc.desc: test returning line metrics info for the line text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest091, TestSize.Level1)
{
    OH_Drawing_Typography* typography = nullptr;
    OHDrawingLineMetrics* metrics = nullptr;
    EXPECT_EQ(OH_Drawing_TypographyGetLineMetricsAt(typography, 0, metrics), false);
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    typography = OHDrawingCreateTypography(handler);
    metrics = new OHDrawingLineMetrics();
    EXPECT_EQ(OH_Drawing_TypographyGetLineMetricsAt(typography, -1, metrics), false);
    OHDrawingDestroyTypography(typography);
    OHDrawingDestroyTypographyHandler(handler);
    delete metrics;
    metrics = nullptr;
}

/*
 * @tc.name: OH_Drawing_TypographyTest092
 * @tc.desc: test for getting indets of index for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest092, TestSize.Level1)
{
    OH_Drawing_Typography* typography = nullptr;
    EXPECT_EQ(0.0, OH_Drawing_TypographyGetIndentsWithIndex(typography, 1));
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    typography = OHDrawingCreateTypography(handler);
    EXPECT_EQ(0.0, OH_Drawing_TypographyGetIndentsWithIndex(typography, -1));
    // {1.2, 3.4} for unit test
    const float indents[] = { 1.2, 3.4 };
    OH_Drawing_TypographySetIndents(typography, 2, indents);
    int indexOutOfBounds = 3;
    EXPECT_EQ(indents[1], OH_Drawing_TypographyGetIndentsWithIndex(typography, indexOutOfBounds));
    OHDrawingDestroyTypography(typography);
    OHDrawingDestroyTypographyHandler(handler);
    OHDrawingDestroyTypographyStyle(typoStyle);
}

/*
 * @tc.name: OH_Drawing_TypographyTest093
 * @tc.desc: test for getting line font metrics for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest093, TestSize.Level1)
{
    size_t charNumber = 0;
    EXPECT_EQ(OH_Drawing_TypographyGetLineFontMetrics(nullptr, 1, &charNumber), nullptr);
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    EXPECT_EQ(OH_Drawing_TypographyGetLineFontMetrics(typography, 1, nullptr), nullptr);
    EXPECT_EQ(OH_Drawing_TypographyGetLineFontMetrics(typography, 0, &charNumber), nullptr);
    OHDrawingDestroyTypography(typography);
    OHDrawingDestroyTypographyHandler(handler);
    OHDrawingDestroyTypographyStyle(typoStyle);
}

/*
 * @tc.name: OH_Drawing_TypographyTest094
 * @tc.desc: test for setting font weight for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest094, TestSize.Level1)
{
    OHDrawingSetTypographyTextFontWeight(nullptr, FONT_WEIGHT_100);
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextFontWeight(typoStyle, -1);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->fontWeight, FontWeight::W400);
    OHDrawingSetTypographyTextFontStyle(nullptr, FONT_STYLE_NORMAL);
    OHDrawingDestroyTypographyStyle(typoStyle);
}

/*
 * @tc.name: OH_Drawing_TypographyTest095
 * @tc.desc: test for setting font height for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest095, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    // -1.2 for unit test
    OHDrawingSetTypographyTextFontHeight(typoStyle, -1.2);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->heightOnly, true);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->heightScale, -1.2);
}

/*
 * @tc.name: OH_Drawing_TypographyTest096
 * @tc.desc: test for setting half leading for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest096, TestSize.Level1)
{
    bool halfLeading = false;
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingSetTypographyTextHalfLeading(typoStyle, halfLeading);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->halfLeading, false);
}

/*
 * @tc.name: OH_Drawing_TypographyTest097
 * @tc.desc: test for setting text line style font weight for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest097, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    // -1 for unit test
    int weight = -1;
    OHDrawingSetTypographyTextLineStyleFontWeight(typoStyle, weight);
    EXPECT_EQ(ConvertToOriginalText(typoStyle)->lineStyleFontWeight, FontWeight::W400);
}

/*
 * @tc.name: OH_Drawing_TypographyTest098
 * @tc.desc: test for text line style getting font families for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest098, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    char** result = OH_Drawing_TypographyTextlineStyleGetFontFamilies(typoStyle, nullptr);
    EXPECT_TRUE(result == nullptr);
}

/*
 * @tc.name: OH_Drawing_TypographyTest099
 * @tc.desc: test for text line style setting half leading for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest099, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    bool lineStyleHalfLeading = false;
    OHDrawingSetTypographyTextLineStyleHalfLeading(typoStyle, lineStyleHalfLeading);
    bool result = OH_Drawing_TypographyTextlineStyleGetHalfLeading(typoStyle);
    EXPECT_TRUE(result == false);
}

/*
 * @tc.name: OH_Drawing_TypographyTest100
 * @tc.desc: test for getting style struct for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest100, TestSize.Level1)
{
    // 0.0 for unit test
    double lineShift = 0.0;
    EXPECT_EQ(OH_Drawing_TypographyStyleGetStrutStyle(nullptr) == nullptr, true);
    OHDrawingTextStyleSetBaselineShift(nullptr, lineShift);
    EXPECT_EQ(OHDrawingTextStyleGetBaselineShift(nullptr), 0.0);
    EXPECT_EQ(OH_Drawing_TypographyStyleGetEffectiveAlignment(nullptr), TEXT_ALIGN_START);
    EXPECT_EQ(OH_Drawing_TypographyStyleIsHintEnabled(nullptr), false);
}

/*
 * @tc.name: OH_Drawing_TypographyTest101
 * @tc.desc: test for getting font style struct for text typography
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest101, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    EXPECT_NE(typoStyle, nullptr);
    OHDrawingFontStyleStruct normalStyle;
    normalStyle.weight = FONT_WEIGHT_900;
    normalStyle.width = FONT_WIDTH_ULTRA_EXPANDED;
    normalStyle.slant = FONT_STYLE_ITALIC;
    OHDrawingSetTypographyStyleFontStyleStruct(typoStyle, normalStyle);

    OHDrawingFontStyleStruct style = OH_Drawing_TypographyStyleGetFontStyleStruct(typoStyle);
    EXPECT_EQ(style.weight, FONT_WEIGHT_900);
    EXPECT_EQ(style.width, FONT_WIDTH_ULTRA_EXPANDED);
    EXPECT_EQ(style.slant, FONT_STYLE_ITALIC);
    OHDrawingDestroyTypographyStyle(typoStyle);
}

/*
 * @tc.name: OH_Drawing_TypographyTest102
 * @tc.desc: test for the font parser
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest102, TestSize.Level1)
{
    OHDrawingFontParser* parser = OHDrawingCreateFontParser();
    static const std::string FILE_NAME = "/system/fonts/visibility_list.json";
    std::ifstream fileStream(FILE_NAME.c_str());
    if (fileStream.is_open()) {
        size_t fontNum;
        char** list = OHDrawingFontParserGetSystemFontList(parser, &fontNum);
        EXPECT_EQ(list != nullptr, true);
        EXPECT_EQ(OHDrawingFontParserGetSystemFontList(nullptr, &fontNum) == nullptr, true);
        const char* name = "HarmonyOS Sans Digit";
        EXPECT_EQ(OHDrawingFontParserGetFontByName(parser, name) != nullptr, true);
        EXPECT_EQ(OHDrawingFontParserGetFontByName(nullptr, name) == nullptr, true);
        OHDrawingDestroySystemFontList(list, fontNum);
        OHDrawingDestroySystemFontList(nullptr, fontNum);
    }
    OHDrawingDestroyFontParser(parser);
}

/*
 * @tc.name: OH_Drawing_TypographyTest103
 * @tc.desc: test arc text offset
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest104, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    EXPECT_TRUE(handler != nullptr);
    OHDrawingSetTextStyleColor(txtStyle, OHDrawingColorSetArgb(0xFF, 0x00, 0x00, 0x00));
    OHDrawingSetTextStyleFontSize(txtStyle, ARC_FONT_SIZE);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_400);
    bool halfLeading = true;
    OHDrawingSetTextStyleHalfLeading(txtStyle, halfLeading);
    const char* fontFamilies[] = { "Roboto" };
    OHDrawingSetTextStyleFontFamilies(txtStyle, 1, fontFamilies);
    OH_Drawing_TypographyHandlerPushTextStyle(handler, txtStyle);
    const char* text = "OpenHarmony\n";
    OH_Drawing_TypographyHandlerAddText(handler, text);
    OH_Drawing_TypographyHandlerPopTextStyle(handler);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    OH_Drawing_TypographyLayout(typography, MAX_WIDTH);
    OHDrawingPath* cPath = OHDrawingPathCreate();
    OHDrawingPathArcTo(cPath, LEFT_POS, LEFT_POS, RIGHT_POS, RIGHT_POS, 0, SWEEP_DEGREE);

    OHDrawingCanvas* cCanvas = OHDrawingCanvasCreate();
    OHDrawingCanvasClear(cCanvas, OHDrawingColorSetArgb(0xFF, 0xFF, 0xFF, 0xFF));
    OHDrawingCanvasDrawPath(cCanvas, cPath);
    OH_Drawing_TypographyPaintOnPath(typography, cCanvas, cPath, ARC_FONT_SIZE, ARC_FONT_SIZE);
    OHDrawingFont_Metrics fontmetrics;
    EXPECT_EQ(OHDrawingTextStyleGetFontMetrics(typography, txtStyle, &fontmetrics), true);
    OHDrawingSetTypographyTextStyle(typoStyle, txtStyle);
    OHDrawingDestroyTypography(typography);
    OHDrawingDestroyTypographyHandler(handler);
    OHDrawingDestroyTypographyStyle(typoStyle);
    OHDrawingDestroyTextStyle(txtStyle);
    OHDrawingPathDestroy(cPath);
    OHDrawingCanvasDestroy(cCanvas);
}

/*
 * @tc.name: OH_Drawing_TypographyTest104
 * @tc.desc: test arc text drawing
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest103, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OHDrawingTextStyle* txtStyle = OHDrawingCreateTextStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    EXPECT_TRUE(handler != nullptr);
    OHDrawingSetTextStyleColor(txtStyle, OHDrawingColorSetArgb(0xFF, 0x00, 0x00, 0x00));
    OHDrawingSetTextStyleFontSize(txtStyle, ARC_FONT_SIZE);
    OHDrawingSetTextStyleFontWeight(txtStyle, FONT_WEIGHT_400);
    bool halfLeading = true;
    OHDrawingSetTextStyleHalfLeading(txtStyle, halfLeading);
    const char* fontFamilies[] = { "Roboto" };
    OHDrawingSetTextStyleFontFamilies(txtStyle, 1, fontFamilies);
    OH_Drawing_TypographyHandlerPushTextStyle(handler, txtStyle);
    const char* text = "OpenHarmony\n";
    OH_Drawing_TypographyHandlerAddText(handler, text);
    OH_Drawing_TypographyHandlerPopTextStyle(handler);
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    OH_Drawing_TypographyLayout(typography, MAX_WIDTH);
    OHDrawingPath* cPath = OHDrawingPathCreate();
    OHDrawingPathArcTo(cPath, LEFT_POS, LEFT_POS, RIGHT_POS, RIGHT_POS, 0, SWEEP_DEGREE);

    OHDrawingCanvas* cCanvas = OHDrawingCanvasCreate();
    OHDrawingCanvasClear(cCanvas, OHDrawingColorSetArgb(0xFF, 0xFF, 0xFF, 0xFF));
    OHDrawingCanvasDrawPath(cCanvas, cPath);
    OH_Drawing_TypographyPaintOnPath(typography, cCanvas, cPath, ARC_FONT_SIZE, ARC_FONT_SIZE);
    OHDrawingFont_Metrics fontmetrics;
    EXPECT_EQ(OHDrawingTextStyleGetFontMetrics(typography, txtStyle, &fontmetrics), true);
    OHDrawingSetTypographyTextStyle(typoStyle, txtStyle);
    OHDrawingDestroyTypography(typography);
    OHDrawingDestroyTypographyHandler(handler);
    OHDrawingDestroyTypographyStyle(typoStyle);
    OHDrawingDestroyTextStyle(txtStyle);
    OHDrawingPathDestroy(cPath);
    OHDrawingCanvasDestroy(cCanvas);
}

/*
 * @tc.name: OH_Drawing_TypographyTest105
 * @tc.desc: test for the text box
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest105, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    OHDrawingTextBox* textBox = OH_Drawing_TypographyGetRectsForPlaceholders(typography);
    OHDrawingGetLeftFromTextBox(textBox, 0);
    OHDrawingGetRightFromTextBox(textBox, 0);
    OHDrawingGetTopFromTextBox(textBox, 0);
    OHDrawingGetBottomFromTextBox(textBox, 0);
    EXPECT_EQ(OHDrawingGetTextDirectionFromTextBox(textBox, 0), 0);
    EXPECT_EQ(OHDrawingGetSizeOfTextBox(textBox), 0);

    OHDrawingPositionAndAffinity* positionAndAffinity =
        OH_Drawing_TypographyGetGlyphPositionAtCoordinate(typography, 1, 0);
    OHDrawingGetPositionFromPositionAndAffinity(positionAndAffinity);
    OHDrawingGetAffinityFromPositionAndAffinity(positionAndAffinity);

    OHDrawingRange* range = OH_Drawing_TypographyGetWordBoundary(typography, 1);
    OHDrawingGetStartFromRange(range);
    OHDrawingGetEndFromRange(range);
    OH_Drawing_TypographyGetLineHeight(typography, 1);
    OH_Drawing_TypographyGetLineWidth(typography, 1);
}

/*
 * @tc.name: OH_Drawing_TypographyTest106
 * @tc.desc: test for the textbox.
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest106, TestSize.Level1)
{
    OH_Drawing_TypographyStyle* typoStyle = OHDrawingCreateTypographyStyle();
    OH_Drawing_TypographyCreate* handler =
        OHDrawingCreateTypographyHandler(typoStyle, OHDrawingCreateFontCollection());
    OH_Drawing_Typography* typography = OHDrawingCreateTypography(handler);
    OHDrawingTextBox* textBox = OH_Drawing_TypographyGetRectsForPlaceholders(typography);
    EXPECT_EQ(textBox == nullptr, false);
    OHDrawingDestroyTypographyStyle(typoStyle);
    OHDrawingDestroyTypographyHandler(handler);
    OHDrawingDestroyTypography(typography);
    OH_Drawing_TypographyDestroyTextBox(textBox);
}

/*
 * @tc.name: OH_Drawing_TypographyTest107
 * @tc.desc: test for the textshadow.
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyTest, OH_Drawing_TypographyTest107, TestSize.Level1)
{
    OHDrawingTextShadow* shadow = OHDrawingCreateTextShadow();
    uint32_t color = 0;
    OHDrawingPoint* offset = OHDrawingPointCreate(0, 0);
    double blurRadius = 0.0;
    OHDrawingSetTextShadow(shadow, color, offset, blurRadius);
    OHDrawingDestroyTextShadow(shadow);
    OHDrawingPointDestroy(offset);
    EXPECT_TRUE(shadow != nullptr);
}
} // namespace OHOS