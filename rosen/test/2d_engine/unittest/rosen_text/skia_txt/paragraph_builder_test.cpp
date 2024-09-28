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

#include "gtest/gtest.h"
#include "font_collection.h"
#include "paragraph_builder.h"
#include "paragraph_builder_impl.h"
#include "paragraph_style.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Rosen::SPText;

namespace txt {
class ParagraphBuilderTest : public testing::Test {};

/*
 * @tc.name: ParagraphBuilderTest001
 * @tc.desc: test for PushStyle
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphBuilderTest, ParagraphBuilderTest001, TestSize.Level1)
{
    ParagraphStyle paragraphStyle;
    std::shared_ptr<FontCollection> fontCollection = std::make_shared<FontCollection>();
    auto paragraphBuilder = std::make_shared<ParagraphBuilderImpl>(paragraphStyle, fontCollection);
    ASSERT_NE(paragraphBuilder, nullptr);
    TextStyle style;
    paragraphBuilder->PushStyle(style);
    auto peekStyle = paragraphBuilder->builder_->peekStyle();
    EXPECT_EQ(peekStyle.fFontSize, style.fontSize);
    EXPECT_EQ(peekStyle.fHeight, style.height);
    EXPECT_EQ(peekStyle.fHeightOverride, style.heightOverride);
    EXPECT_EQ(peekStyle.fBaselineShift, style.baseLineShift);
    EXPECT_EQ(peekStyle.fHalfLeading, style.halfLeading);
    EXPECT_EQ(peekStyle.fLocale, style.locale);
    EXPECT_EQ(peekStyle.fBackgroundRect.color, style.backgroundRect.color);
    EXPECT_EQ(peekStyle.fStyleId, style.styleId);
    EXPECT_EQ(peekStyle.fLetterSpacing, style.letterSpacing);
    EXPECT_EQ(peekStyle.fWordSpacing, style.wordSpacing);
    EXPECT_EQ(static_cast<int>(peekStyle.fTextBaseline), static_cast<int>(style.baseline));
    EXPECT_EQ(peekStyle.fColor, style.color);
    EXPECT_EQ(peekStyle.fHasBackground, style.background.has_value());
    EXPECT_EQ(peekStyle.fHasForeground, style.foreground.has_value());
    EXPECT_EQ(peekStyle.fIsPlaceholder, style.isPlaceholder);
}

/*
 * @tc.name: ParagraphBuilderTest002
 * @tc.desc: test for Pop
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphBuilderTest, ParagraphBuilderTest002, TestSize.Level1)
{
    ParagraphStyle paragraphStyle;
    std::shared_ptr<FontCollection> fontCollection = std::make_shared<FontCollection>();
    auto paragraphBuilder = std::make_shared<ParagraphBuilderImpl>(paragraphStyle, fontCollection);
    ASSERT_NE(paragraphBuilder, nullptr);
    TextStyle style;
    // 10 is just for test
    style.styleId = 10;
    paragraphBuilder->PushStyle(style);
    TextStyle style1;
    paragraphBuilder->PushStyle(style1);
    paragraphBuilder->Pop();
    EXPECT_EQ(paragraphBuilder->builder_->peekStyle().fStyleId, 10);
}

/*
 * @tc.name: ParagraphBuilderTest004
 * @tc.desc: test for AddText
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphBuilderTest, ParagraphBuilderTest004, TestSize.Level1)
{
    ParagraphStyle paragraphStyle;
    std::shared_ptr<FontCollection> fontCollection = std::make_shared<FontCollection>();
    auto paragraphBuilder = std::make_shared<ParagraphBuilderImpl>(paragraphStyle, fontCollection);
    ASSERT_NE(paragraphBuilder, nullptr);
    std::u16string text = u"text";
    paragraphBuilder->AddText(text);
    auto skText = paragraphBuilder->builder_->getText();
    EXPECT_EQ(std::string(skText.data()), std::string(reinterpret_cast<const char*>(text.c_str())));
}

/*
 * @tc.name: ParagraphBuilderTest005
 * @tc.desc: test for AddPlaceholder
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphBuilderTest, ParagraphBuilderTest005, TestSize.Level1)
{
    ParagraphStyle paragraphStyle;
    std::shared_ptr<FontCollection> fontCollection = std::make_shared<FontCollection>();
    auto paragraphBuilder = std::make_shared<ParagraphBuilderImpl>(paragraphStyle, fontCollection);
    ASSERT_NE(paragraphBuilder, nullptr);
    PlaceholderRun placeholderRunDefault;
    // 50 just for test
    PlaceholderRun placeholderRun(50, 50, PlaceholderAlignment::BASELINE, TextBaseline::ALPHABETIC, 0.0);
    paragraphBuilder->AddPlaceholder(placeholderRunDefault);
    paragraphBuilder->AddPlaceholder(placeholderRun);
    std::unique_ptr<Paragraph> paragraph = paragraphBuilder->Build();
    EXPECT_NE(paragraph, nullptr);
    std::vector<TextBox> placeholders = paragraph->GetRectsForPlaceholders();
    EXPECT_EQ(placeholders.size(), 2);
    EXPECT_EQ(placeholders[0].rect.width(), 0);
    EXPECT_EQ(placeholders[0].rect.height(), 0);
    EXPECT_EQ(placeholders[1].rect.width(), 50);
    EXPECT_EQ(placeholders[1].rect.height(), 50);
}

/*
 * @tc.name: ParagraphBuilderTest007
 * @tc.desc: test for locale
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphBuilderTest, ParagraphBuilderTest007, TestSize.Level1)
{
    std::string localeZh = "zh-Hans";
    ParagraphStyle paragraphStyle;
    std::shared_ptr<FontCollection> fontCollection = std::make_shared<FontCollection>();
    auto paragraphBuilder = std::make_shared<ParagraphBuilderImpl>(paragraphStyle, fontCollection);
    ASSERT_NE(paragraphBuilder, nullptr);
    TextStyle textStyle;
    textStyle.locale = localeZh;

    paragraphBuilder->PushStyle(textStyle);
    paragraphBuilder->AddText(u"text");
    EXPECT_EQ(paragraphBuilder->builder_->peekStyle().fLocale, SkString(localeZh));
    std::unique_ptr<Paragraph> paragraph = paragraphBuilder->Build();
    auto lineMetrics = paragraph->GetLineMetrics();
    EXPECT_EQ(lineMetrics.size(), 1);
    EXPECT_EQ(lineMetrics.at(0).fLineMetrics.at(0).text_style->fLocale, SkString(localeZh));
}

/*
 * @tc.name: ParagraphBuilderTest008
 * @tc.desc: test for italic font style
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphBuilderTest, ParagraphBuilderTest008, TestSize.Level1)
{
    ParagraphStyle paragraphStyle;
    std::shared_ptr<FontCollection> fontCollection = std::make_shared<FontCollection>();
    auto paragraphBuilder = std::make_shared<ParagraphBuilderImpl>(paragraphStyle, fontCollection);
    ASSERT_NE(paragraphBuilder, nullptr);
    TextStyle textStyle;
    textStyle.fontStyle = FontStyle::ITALIC;
    paragraphBuilder->PushStyle(textStyle);
    std::unique_ptr<Paragraph> paragraph = paragraphBuilder->Build();
    auto lineMetrics = paragraph->GetLineMetrics();
    EXPECT_EQ(lineMetrics.size(), 1);
    EXPECT_EQ(lineMetrics.at(0).fLineMetrics.at(0).text_style->fFontStyle.GetSlant(), OHOS::Rosen::Drawing::FontStyle::Slant::UPRIGHT_SLANT);
}

/*
 * @tc.name: ParagraphBuilderTest009
 * @tc.desc: test for oblique font style
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphBuilderTest, ParagraphBuilderTest009, TestSize.Level1)
{
    ParagraphStyle paragraphStyle;
    std::shared_ptr<FontCollection> fontCollection = std::make_shared<FontCollection>();
    auto paragraphBuilder = std::make_shared<ParagraphBuilderImpl>(paragraphStyle, fontCollection);
    ASSERT_NE(paragraphBuilder, nullptr);
    TextStyle textStyle;
    textStyle.fontStyle = FontStyle::OBLIQUE;
    paragraphBuilder->PushStyle(textStyle);
    std::unique_ptr<Paragraph> paragraph = paragraphBuilder->Build();
    auto lineMetrics = paragraph->GetLineMetrics();
    EXPECT_EQ(lineMetrics.size(), 1);
    EXPECT_EQ(lineMetrics.at(0).fLineMetrics.at(0).text_style->fFontStyle.GetSlant(), OHOS::Rosen::Drawing::FontStyle::Slant::OBLIQUE_SLANT);
}

/*
 * @tc.name: ParagraphBuilderTest010
 * @tc.desc: test for default font style
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphBuilderTest, ParagraphBuilderTest010, TestSize.Level1)
{
    ParagraphStyle paragraphStyle;
    std::shared_ptr<FontCollection> fontCollection = std::make_shared<FontCollection>();
    auto paragraphBuilder = std::make_shared<ParagraphBuilderImpl>(paragraphStyle, fontCollection);
    ASSERT_NE(paragraphBuilder, nullptr);
    TextStyle textStyle;
    textStyle.fontStyle = static_cast<FontStyle>(999);
    paragraphBuilder->PushStyle(textStyle);
    std::unique_ptr<Paragraph> paragraph = paragraphBuilder->Build();
    auto lineMetrics = paragraph->GetLineMetrics();
    EXPECT_EQ(lineMetrics.size(), 1);
    EXPECT_EQ(lineMetrics.at(0).fLineMetrics.at(0).text_style->fFontStyle.GetSlant(), OHOS::Rosen::Drawing::FontStyle::Slant::UPRIGHT_SLANT);
}

/*
 * @tc.name: ParagraphBuilderTest011
 * @tc.desc: test for MakeTextShadow
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphBuilderTest, ParagraphBuilderTest011, TestSize.Level1)
{
    ParagraphStyle paragraphStyle;
    std::shared_ptr<FontCollection> fontCollection = std::make_shared<FontCollection>();
    auto paragraphBuilder = std::make_shared<ParagraphBuilderImpl>(paragraphStyle, fontCollection);
    ASSERT_NE(paragraphBuilder, nullptr);
    TextStyle textStyle;
    textStyle.textShadows.clear();
    SkColor color = 255;
    SkPoint offset { 0, 0 };
    TextShadow shadow(color, offset, 0.0);
    textStyle.textShadows.emplace_back(shadow);
    EXPECT_EQ(textStyle.textShadows.size(), 1);
    paragraphBuilder->PushStyle(textStyle);
    std::unique_ptr<Paragraph> paragraph = paragraphBuilder->Build();
    auto lineMetrics = paragraph->GetLineMetrics();
    EXPECT_EQ(lineMetrics.size(), 1);
    EXPECT_EQ(lineMetrics.at(0).fLineMetrics.at(0).text_style->fTextShadows[0].fColor, color);
    EXPECT_EQ(lineMetrics.at(0).fLineMetrics.at(0).text_style->fTextShadows[0].fOffset, offset);
}

/*
 * @tc.name: ParagraphBuilderTest012
 * @tc.desc: test for isPlaceholder is true
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphBuilderTest, ParagraphBuilderTest012, TestSize.Level1)
{
    ParagraphStyle paragraphStyle;
    std::shared_ptr<FontCollection> fontCollection = std::make_shared<FontCollection>();
    auto paragraphBuilder = std::make_shared<ParagraphBuilderImpl>(paragraphStyle, fontCollection);
    ASSERT_NE(paragraphBuilder, nullptr);
    TextStyle textStyle;
    textStyle.isPlaceholder = true;
    paragraphBuilder->PushStyle(textStyle);
    std::unique_ptr<Paragraph> paragraph = paragraphBuilder->Build();
    auto lineMetrics = paragraph->GetLineMetrics();
    EXPECT_EQ(lineMetrics.size(), 1);
    EXPECT_EQ(lineMetrics.at(0).fLineMetrics.at(0).text_style->isPlaceholder(), true);
}
} // namespace txt