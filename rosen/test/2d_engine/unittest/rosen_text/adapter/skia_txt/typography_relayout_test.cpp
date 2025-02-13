/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.. All rights reserved.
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
#include <bitset>
#include "gtest/gtest.h"

#include "typography.h"
#include "typography_create.h"
#include "font_collection.h"
#include "typography_types.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
const double LAYOUT_WIDTH = 1000;
const double UNIQUEID = 999;
class OH_Drawing_TypographyRelayoutTest : public testing::Test {
};

/*
 * @tc.name: OH_Drawing_TypographyRelayoutTest001
 * @tc.desc: test for relayout textstyle font size
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyRelayoutTest, OH_Drawing_TypographyRelayoutTest001, TestSize.Level1)
{
    double maxWidth = LAYOUT_WIDTH;
    OHOS::Rosen::TypographyStyle typographyStyle;
    std::shared_ptr<OHOS::Rosen::FontCollection> fontCollection =
        OHOS::Rosen::FontCollection::From(std::make_shared<txt::FontCollection>());
    std::unique_ptr<OHOS::Rosen::TypographyCreate> typographyCreate =
        OHOS::Rosen::TypographyCreate::Create(typographyStyle, fontCollection);
    std::u16string text = u"relayout test";
    OHOS::Rosen::TextStyle textStyle;
    textStyle.textStyleUid = UNIQUEID;
    textStyle.fontSize = 10;
    typographyCreate->PushStyle(textStyle);
    typographyCreate->AppendText(text);
    std::unique_ptr<OHOS::Rosen::Typography> typography = typographyCreate->CreateTypography();
    typography->Layout(maxWidth);
    double preLongestLineWithIndent = typography->GetLongestLineWithIndent();

    std::bitset<32> styleBitset;
    styleBitset.set(0);
    textStyle.fontSize = 100;
    textStyle.textStyleBitmap = styleBitset;
    std::vector<OHOS::Rosen::TextStyle> relayoutTextStyles;
    relayoutTextStyles.push_back(textStyle);
    typography->Relayout(maxWidth, typographyStyle, relayoutTextStyles);
    double relayoutLongestLineWithIndent = typography->GetLongestLineWithIndent();

    ASSERT_TRUE(skia::textlayout::nearlyEqual(10 * preLongestLineWithIndent, relayoutLongestLineWithIndent));
}

/*
 * @tc.name: OH_Drawing_TypographyRelayoutTest002
 * @tc.desc: test for relayout textstyle font weight
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyRelayoutTest, OH_Drawing_TypographyRelayoutTest002, TestSize.Level1)
{
    double maxWidth = LAYOUT_WIDTH;
    OHOS::Rosen::TypographyStyle typographyStyle;
    std::shared_ptr<OHOS::Rosen::FontCollection> fontCollection =
        OHOS::Rosen::FontCollection::From(std::make_shared<txt::FontCollection>());
    std::unique_ptr<OHOS::Rosen::TypographyCreate> typographyCreate =
        OHOS::Rosen::TypographyCreate::Create(typographyStyle, fontCollection);
    std::u16string text = u"relayout test";
    OHOS::Rosen::TextStyle textStyle;
    textStyle.textStyleUid = UNIQUEID;
    textStyle.fontWeight = FontWeight::W100;
    typographyCreate->PushStyle(textStyle);
    typographyCreate->AppendText(text);
    std::unique_ptr<OHOS::Rosen::Typography> typography = typographyCreate->CreateTypography();
    typography->Layout(maxWidth);
    double preLongestLineWithIndent = typography->GetLongestLineWithIndent();

    std::bitset<32> styleBitset;
    styleBitset.set(1);
    textStyle.fontWeight = FontWeight::W900;
    textStyle.textStyleBitmap = styleBitset;
    std::vector<OHOS::Rosen::TextStyle> relayoutTextStyles;
    relayoutTextStyles.push_back(textStyle);
    typography->Relayout(maxWidth, typographyStyle, relayoutTextStyles);
    double relayoutLongestLineWithIndent = typography->GetLongestLineWithIndent();

    ASSERT_FALSE(skia::textlayout::nearlyEqual(preLongestLineWithIndent, relayoutLongestLineWithIndent));
}

/*
 * @tc.name: OH_Drawing_TypographyRelayoutTest003
 * @tc.desc: test for relayout textstyle letter spacing
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyRelayoutTest, OH_Drawing_TypographyRelayoutTest003, TestSize.Level1)
{
    double maxWidth = LAYOUT_WIDTH;
    OHOS::Rosen::TypographyStyle typographyStyle;
    std::shared_ptr<OHOS::Rosen::FontCollection> fontCollection =
        OHOS::Rosen::FontCollection::From(std::make_shared<txt::FontCollection>());
    std::unique_ptr<OHOS::Rosen::TypographyCreate> typographyCreate =
        OHOS::Rosen::TypographyCreate::Create(typographyStyle, fontCollection);
    std::u16string text = u"test";
    OHOS::Rosen::TextStyle textStyle;
    textStyle.textStyleUid = UNIQUEID;
    typographyCreate->PushStyle(textStyle);
    typographyCreate->AppendText(text);
    std::unique_ptr<OHOS::Rosen::Typography> typography = typographyCreate->CreateTypography();
    typography->Layout(maxWidth);
    double preLongestLineWithIndent = typography->GetLongestLineWithIndent();

    std::bitset<32> styleBitset;
    styleBitset.set(5);
    textStyle.textStyleBitmap = styleBitset;
    textStyle.letterSpacing = 10;
    std::vector<OHOS::Rosen::TextStyle> relayoutTextStyles;
    relayoutTextStyles.push_back(textStyle);
    typography->Relayout(maxWidth, typographyStyle, relayoutTextStyles);
    double relayoutLongestLineWithIndent = typography->GetLongestLineWithIndent();

    ASSERT_TRUE(skia::textlayout::nearlyEqual(relayoutLongestLineWithIndent, (preLongestLineWithIndent + 4 * 10)));
}

/*
 * @tc.name: OH_Drawing_TypographyRelayoutTest004
 * @tc.desc: test for relayout textstyle height scale and height override
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyRelayoutTest, OH_Drawing_TypographyRelayoutTest004, TestSize.Level1)
{
    double maxWidth = LAYOUT_WIDTH;
    OHOS::Rosen::TypographyStyle typographyStyle;
    std::shared_ptr<OHOS::Rosen::FontCollection> fontCollection =
        OHOS::Rosen::FontCollection::From(std::make_shared<txt::FontCollection>());
    std::unique_ptr<OHOS::Rosen::TypographyCreate> typographyCreate =
        OHOS::Rosen::TypographyCreate::Create(typographyStyle, fontCollection);
    std::u16string text = u"relayout test";
    OHOS::Rosen::TextStyle textStyle;
    textStyle.textStyleUid = UNIQUEID;
    textStyle.heightOnly = true;
    textStyle.heightScale = 2;
    typographyCreate->PushStyle(textStyle);
    typographyCreate->AppendText(text);
    std::unique_ptr<OHOS::Rosen::Typography> typography = typographyCreate->CreateTypography();
    typography->Layout(maxWidth);
    double preParagraphHeight = typography->GetHeight();

    std::bitset<32> styleBitset;
    styleBitset.set(7);
    textStyle.textStyleBitmap = styleBitset;
    textStyle.heightOnly = false;
    std::vector<OHOS::Rosen::TextStyle> relayoutTextStyles;
    relayoutTextStyles.push_back(textStyle);
    typography->Relayout(maxWidth, typographyStyle, relayoutTextStyles);
    double relayoutParagraphHeight = typography->GetHeight();

    ASSERT_FALSE(skia::textlayout::nearlyEqual(preParagraphHeight, relayoutParagraphHeight));
}

/*
 * @tc.name: OH_Drawing_TypographyRelayoutTest005
 * @tc.desc: test for relayout textstyle font feature
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyRelayoutTest, OH_Drawing_TypographyRelayoutTest005, TestSize.Level1)
{
    double maxWidth = LAYOUT_WIDTH;
    OHOS::Rosen::TypographyStyle typographyStyle;
    std::shared_ptr<OHOS::Rosen::FontCollection> fontCollection =
        OHOS::Rosen::FontCollection::From(std::make_shared<txt::FontCollection>());
    std::unique_ptr<OHOS::Rosen::TypographyCreate> typographyCreate =
        OHOS::Rosen::TypographyCreate::Create(typographyStyle, fontCollection);
    std::u16string text = u"rf";
    OHOS::Rosen::TextStyle textStyle;
    textStyle.textStyleUid = UNIQUEID;
    typographyCreate->PushStyle(textStyle);
    typographyCreate->AppendText(text);
    std::unique_ptr<OHOS::Rosen::Typography> typography = typographyCreate->CreateTypography();
    typography->Layout(maxWidth);
    double preLongestLineWithIndent = typography->GetLongestLineWithIndent();

    std::bitset<32> styleBitset;
    styleBitset.set(9);
    textStyle.textStyleBitmap = styleBitset;
    textStyle.fontFeatures.SetFeature("liga", 0);
    std::vector<OHOS::Rosen::TextStyle> relayoutTextStyles;
    relayoutTextStyles.push_back(textStyle);
    typography->Relayout(maxWidth, typographyStyle, relayoutTextStyles);
    double relayoutLongestLineWithIndent = typography->GetLongestLineWithIndent();

    ASSERT_FALSE(skia::textlayout::nearlyEqual(preLongestLineWithIndent, relayoutLongestLineWithIndent));
}

/*
 * @tc.name: OH_Drawing_TypographyRelayoutTest006
 * @tc.desc: test for relayout textstyle font variation
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyRelayoutTest, OH_Drawing_TypographyRelayoutTest006, TestSize.Level1)
{
    double maxWidth = LAYOUT_WIDTH;
    OHOS::Rosen::TypographyStyle typographyStyle;
    std::shared_ptr<OHOS::Rosen::FontCollection> fontCollection =
        OHOS::Rosen::FontCollection::From(std::make_shared<txt::FontCollection>());
    std::unique_ptr<OHOS::Rosen::TypographyCreate> typographyCreate =
        OHOS::Rosen::TypographyCreate::Create(typographyStyle, fontCollection);
    std::u16string text = u"relayout test";
    OHOS::Rosen::TextStyle textStyle;
    textStyle.textStyleUid = UNIQUEID;
    typographyCreate->PushStyle(textStyle);
    typographyCreate->AppendText(text);
    std::unique_ptr<OHOS::Rosen::Typography> typography = typographyCreate->CreateTypography();
    typography->Layout(maxWidth);
    double preLongestLineWithIndent = typography->GetLongestLineWithIndent();

    std::bitset<32> styleBitset;
    styleBitset.set(10);
    textStyle.textStyleBitmap = styleBitset;
    textStyle.fontVariations.SetAxisValue("wght", 900);
    std::vector<OHOS::Rosen::TextStyle> relayoutTextStyles;
    relayoutTextStyles.push_back(textStyle);
    typography->Relayout(maxWidth, typographyStyle, relayoutTextStyles);
    double relayoutLongestLineWithIndent = typography->GetLongestLineWithIndent();

    ASSERT_FALSE(skia::textlayout::nearlyEqual(preLongestLineWithIndent, relayoutLongestLineWithIndent));
}

/*
 * @tc.name: OH_Drawing_TypographyRelayoutTest007
 * @tc.desc: test for relayout paragraph style default font size
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyRelayoutTest, OH_Drawing_TypographyRelayoutTest007, TestSize.Level1)
{
    double maxWidth = LAYOUT_WIDTH;
    OHOS::Rosen::TypographyStyle typographyStyle;
    std::shared_ptr<OHOS::Rosen::FontCollection> fontCollection =
        OHOS::Rosen::FontCollection::From(std::make_shared<txt::FontCollection>());
    std::unique_ptr<OHOS::Rosen::TypographyCreate> typographyCreate =
        OHOS::Rosen::TypographyCreate::Create(typographyStyle, fontCollection);
    std::u16string text = u"relayout test";
    OHOS::Rosen::TextStyle textStyle;
    typographyCreate->AppendText(text);
    std::unique_ptr<OHOS::Rosen::Typography> typography = typographyCreate->CreateTypography();
    typography->Layout(maxWidth);
    double preLongestLineWithIndent = typography->GetLongestLineWithIndent();

    typographyStyle.fontSize = 100;
    std::bitset<32> styleBitset;
    styleBitset.set(0);
    typographyStyle.paragraphStyleBitmap = styleBitset;
    std::vector<OHOS::Rosen::TextStyle> relayoutTextStyles;
    relayoutTextStyles.push_back(textStyle);
    typography->Relayout(maxWidth, typographyStyle, relayoutTextStyles);
    double relayoutLongestLineWithIndent = typography->GetLongestLineWithIndent();

    ASSERT_FALSE(skia::textlayout::nearlyEqual(preLongestLineWithIndent, relayoutLongestLineWithIndent));
}

/*
 * @tc.name: OH_Drawing_TypographyRelayoutTest008
 * @tc.desc: test for relayout paragraph style maxlines
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyRelayoutTest, OH_Drawing_TypographyRelayoutTest008, TestSize.Level1)
{
    double maxWidth = LAYOUT_WIDTH;
    OHOS::Rosen::TypographyStyle typographyStyle;
    std::shared_ptr<OHOS::Rosen::FontCollection> fontCollection =
        OHOS::Rosen::FontCollection::From(std::make_shared<txt::FontCollection>());
    std::unique_ptr<OHOS::Rosen::TypographyCreate> typographyCreate =
        OHOS::Rosen::TypographyCreate::Create(typographyStyle, fontCollection);
    std::u16string text = u"relayout test";
    OHOS::Rosen::TextStyle textStyle;
    typographyCreate->AppendText(text);
    std::unique_ptr<OHOS::Rosen::Typography> typography = typographyCreate->CreateTypography();
    typography->Layout(maxWidth);
    int preLineCnt = typography->GetLineCount();

    typographyStyle.maxLines = 0;
    std::bitset<32> styleBitset;
    styleBitset.set(2);
    typographyStyle.paragraphStyleBitmap = styleBitset;
    std::vector<OHOS::Rosen::TextStyle> relayoutTextStyles;
    relayoutTextStyles.push_back(textStyle);
    typography->Relayout(maxWidth, typographyStyle, relayoutTextStyles);
    int relayoutLineCnt = typography->GetLineCount();

    EXPECT_NE(preLineCnt, relayoutLineCnt);
}

/*
 * @tc.name: OH_Drawing_TypographyRelayoutTest009
 * @tc.desc: test for relayout paragraph style ellipsis
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyRelayoutTest, OH_Drawing_TypographyRelayoutTest009, TestSize.Level1)
{
    double maxWidth = 50;
    OHOS::Rosen::TypographyStyle typographyStyle;
    typographyStyle.wordBreakType = WordBreakType::NORMAL;
    typographyStyle.ellipsisModal = EllipsisModal::TAIL;
    typographyStyle.maxLines = 1;
    std::shared_ptr<OHOS::Rosen::FontCollection> fontCollection =
        OHOS::Rosen::FontCollection::From(std::make_shared<txt::FontCollection>());
    std::unique_ptr<OHOS::Rosen::TypographyCreate> typographyCreate =
        OHOS::Rosen::TypographyCreate::Create(typographyStyle, fontCollection);
    std::u16string text = u"relayout test";
    OHOS::Rosen::TextStyle textStyle;
    textStyle.textStyleUid = UNIQUEID;
    typographyCreate->PushStyle(textStyle);
    typographyCreate->AppendText(text);
    std::unique_ptr<OHOS::Rosen::Typography> typography = typographyCreate->CreateTypography();
    typography->Layout(maxWidth);
    double preLongestLineWithIndent = typography->GetLongestLineWithIndent();

    typographyStyle.ellipsis = u"省略号";
    std::bitset<32> styleBitset;
    styleBitset.set(21);
    typographyStyle.paragraphStyleBitmap = styleBitset;
    std::vector<OHOS::Rosen::TextStyle> relayoutTextStyles;
    relayoutTextStyles.push_back(textStyle);
    typography->Relayout(maxWidth, typographyStyle, relayoutTextStyles);
    double relayoutLongestLineWithIndent = typography->GetLongestLineWithIndent();

    ASSERT_FALSE(skia::textlayout::nearlyEqual(preLongestLineWithIndent, relayoutLongestLineWithIndent));
}

/*
 * @tc.name: OH_Drawing_TypographyRelayoutTest010
 * @tc.desc: test for relayout paragraph style ellipsis modal
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyRelayoutTest, OH_Drawing_TypographyRelayoutTest010, TestSize.Level1)
{
    double maxWidth = 50;
    OHOS::Rosen::TypographyStyle typographyStyle;
    typographyStyle.ellipsisModal = EllipsisModal::TAIL;
    typographyStyle.maxLines = 1;
    std::shared_ptr<OHOS::Rosen::FontCollection> fontCollection =
        OHOS::Rosen::FontCollection::From(std::make_shared<txt::FontCollection>());
    std::unique_ptr<OHOS::Rosen::TypographyCreate> typographyCreate =
        OHOS::Rosen::TypographyCreate::Create(typographyStyle, fontCollection);
    std::u16string text = u"测试relayout test";
    OHOS::Rosen::TextStyle textStyle;
    textStyle.textStyleUid = UNIQUEID;
    typographyCreate->PushStyle(textStyle);
    typographyCreate->AppendText(text);
    std::unique_ptr<OHOS::Rosen::Typography> typography = typographyCreate->CreateTypography();
    typography->Layout(maxWidth);
    double preLongestLineWithIndent = typography->GetLongestLineWithIndent();

    typographyStyle.ellipsisModal = EllipsisModal::HEAD;
    std::bitset<32> styleBitset;
    styleBitset.set(22);
    typographyStyle.paragraphStyleBitmap = styleBitset;
    std::vector<OHOS::Rosen::TextStyle> relayoutTextStyles;
    relayoutTextStyles.push_back(textStyle);
    typography->Relayout(maxWidth, typographyStyle, relayoutTextStyles);
    double relayoutLongestLineWithIndent = typography->GetLongestLineWithIndent();

    ASSERT_FALSE(skia::textlayout::nearlyEqual(preLongestLineWithIndent, relayoutLongestLineWithIndent));
}

/*
 * @tc.name: OH_Drawing_TypographyRelayoutTest011
 * @tc.desc: test for relayout paragraph style use line style
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyRelayoutTest, OH_Drawing_TypographyRelayoutTest011, TestSize.Level1)
{
    double maxWidth = LAYOUT_WIDTH;
    OHOS::Rosen::TypographyStyle typographyStyle;
    typographyStyle.useLineStyle = true;
    typographyStyle.lineStyleFontSize = 50;
    std::shared_ptr<OHOS::Rosen::FontCollection> fontCollection =
        OHOS::Rosen::FontCollection::From(std::make_shared<txt::FontCollection>());
    std::unique_ptr<OHOS::Rosen::TypographyCreate> typographyCreate =
        OHOS::Rosen::TypographyCreate::Create(typographyStyle, fontCollection);
    std::u16string text = u"relayout test";
    OHOS::Rosen::TextStyle textStyle;
    textStyle.textStyleUid = UNIQUEID;
    textStyle.fontSize = 14;
    typographyCreate->PushStyle(textStyle);
    typographyCreate->AppendText(text);
    std::unique_ptr<OHOS::Rosen::Typography> typography = typographyCreate->CreateTypography();
    typography->Layout(maxWidth);
    double preParagraphHeight = typography->GetHeight();

    typographyStyle.useLineStyle = false;
    std::bitset<32> styleBitset;
    styleBitset.set(9);
    typographyStyle.paragraphStyleBitmap = styleBitset;
    std::vector<OHOS::Rosen::TextStyle> relayoutTextStyles;
    relayoutTextStyles.push_back(textStyle);
    typography->Relayout(maxWidth, typographyStyle, relayoutTextStyles);
    double relayoutParagraphHeight = typography->GetHeight();

    ASSERT_FALSE(skia::textlayout::nearlyEqual(preParagraphHeight, relayoutParagraphHeight));
}

/*
 * @tc.name: OH_Drawing_TypographyRelayoutTest012
 * @tc.desc: test for relayout strut style font size
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyRelayoutTest, OH_Drawing_TypographyRelayoutTest012, TestSize.Level1)
{
    double maxWidth = LAYOUT_WIDTH;
    OHOS::Rosen::TypographyStyle typographyStyle;
    std::shared_ptr<OHOS::Rosen::FontCollection> fontCollection =
    OHOS::Rosen::FontCollection::From(std::make_shared<txt::FontCollection>());
    std::unique_ptr<OHOS::Rosen::TypographyCreate> typographyCreate =
        OHOS::Rosen::TypographyCreate::Create(typographyStyle, fontCollection);
    std::u16string text = u"relayout test";
    OHOS::Rosen::TextStyle textStyle;
    textStyle.textStyleUid = UNIQUEID;
    textStyle.fontSize = 14;
    typographyCreate->PushStyle(textStyle);
    typographyCreate->AppendText(text);
    std::unique_ptr<OHOS::Rosen::Typography> typography = typographyCreate->CreateTypography();
    typography->Layout(maxWidth);
    double preParagraphHeight = typography->GetHeight();

    typographyStyle.useLineStyle = true;
    typographyStyle.lineStyleFontSize = 50;
    std::bitset<32> styleBitset;
    styleBitset.set(9);
    styleBitset.set(14);
    typographyStyle.paragraphStyleBitmap = styleBitset;
    std::vector<OHOS::Rosen::TextStyle> relayoutTextStyles;
    relayoutTextStyles.push_back(textStyle);
    typography->Relayout(maxWidth, typographyStyle, relayoutTextStyles);
    double relayoutParagraphHeight = typography->GetHeight();

    ASSERT_FALSE(skia::textlayout::nearlyEqual(preParagraphHeight, relayoutParagraphHeight));
}

/*
 * @tc.name: OH_Drawing_TypographyRelayoutTest013
 * @tc.desc: test for relayout strut style height and height only
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_TypographyRelayoutTest, OH_Drawing_TypographyRelayoutTest013, TestSize.Level1)
{
    double maxWidth = LAYOUT_WIDTH;
    OHOS::Rosen::TypographyStyle typographyStyle;
    std::shared_ptr<OHOS::Rosen::FontCollection> fontCollection =
    OHOS::Rosen::FontCollection::From(std::make_shared<txt::FontCollection>());
    std::unique_ptr<OHOS::Rosen::TypographyCreate> typographyCreate =
        OHOS::Rosen::TypographyCreate::Create(typographyStyle, fontCollection);
    std::u16string text = u"relayout test";
    OHOS::Rosen::TextStyle textStyle;
    textStyle.textStyleUid = UNIQUEID;
    textStyle.fontSize = 14;
    typographyCreate->PushStyle(textStyle);
    typographyCreate->AppendText(text);
    std::unique_ptr<OHOS::Rosen::Typography> typography = typographyCreate->CreateTypography();
    typography->Layout(maxWidth);
    double preParagraphHeight = typography->GetHeight();

    typographyStyle.useLineStyle = true;
    typographyStyle.lineStyleHeightScale = 10;
    typographyStyle.lineStyleHeightOnly = true;
    std::bitset<32> styleBitset;
    styleBitset.set(9);
    styleBitset.set(15);
    styleBitset.set(16);
    typographyStyle.paragraphStyleBitmap = styleBitset;
    std::vector<OHOS::Rosen::TextStyle> relayoutTextStyles;
    relayoutTextStyles.push_back(textStyle);
    typography->Relayout(maxWidth, typographyStyle, relayoutTextStyles);
    double relayoutParagraphHeight = typography->GetHeight();

    ASSERT_FALSE(skia::textlayout::nearlyEqual(preParagraphHeight, relayoutParagraphHeight));
}
} // namespace Rosen
} // namespace OHOS