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
#include "../../rs_demo_test_ext.h"
#include "text/font.h"
#include "recording/mem_allocator.h"
#include "text/font_mgr.h"
#include "text/font_style_set.h"
#include "text/rs_xform.h"
#include "utils/point.h"
#include "utils/rect.h"
#include "text/typeface.h"

namespace OHOS {
namespace Rosen {

//对应用例 FontMgr_LoadThemeFont1_3190
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 190)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string themeName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), 0
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3191
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 191)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string themeName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, nullptr, data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3192
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 192)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string themeName = "";
    fontMgr->GetFamilyName(0, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3193
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 193)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string themeName = "";
    fontMgr->GetFamilyName(0, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, nullptr, data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3194
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 194)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string themeName = "";
    fontMgr->GetFamilyName(-1, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3195
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 195)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string themeName = "";
    fontMgr->GetFamilyName(-1, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, nullptr, 0
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3196
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 196)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string themeName = "";
    fontMgr->GetFamilyName(-1, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3197
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 197)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "abcd";
    std::string themeName = "";
    fontMgr->GetFamilyName(0, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, nullptr, 0
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3198
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 198)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string themeName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), 0
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3199
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 199)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string themeName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, nullptr, data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3200
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 200)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string themeName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3201
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 201)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string themeName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3202
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 202)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string themeName = "";
    fontMgr->GetFamilyName(-1, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), 0
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3203
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 203)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string themeName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3204
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 204)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string themeName = "";
    fontMgr->GetFamilyName(-1, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3205
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 205)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "abcd";
    std::string themeName = "";
    fontMgr->GetFamilyName(-1, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3206
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 206)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string themeName = "";
    fontMgr->GetFamilyName(0, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3207
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 207)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string themeName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, nullptr, data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3208
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 208)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string themeName = "";
    fontMgr->GetFamilyName(-1, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3209
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 209)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string themeName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3210
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 210)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string themeName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3211
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 211)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string themeName = "";
    fontMgr->GetFamilyName(-1, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3212
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 212)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string themeName = "";
    fontMgr->GetFamilyName(0, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3213
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 213)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string themeName = "";
    fontMgr->GetFamilyName(-1, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, nullptr, data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3214
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 214)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "abcd";
    std::string themeName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3215
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 215)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "abcd";
    std::string themeName = "";
    fontMgr->GetFamilyName(0, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), 0
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3216
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 216)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string themeName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, nullptr, data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3217
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 217)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "abcd";
    std::string themeName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), 0
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3218
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 218)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string themeName = "";
    fontMgr->GetFamilyName(0, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), 0
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3219
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 219)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string themeName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3220
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 220)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string themeName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3221
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 221)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "abcd";
    std::string themeName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, nullptr, data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3222
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 222)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string themeName = "";
    fontMgr->GetFamilyName(0, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), 0
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3223
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 223)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string themeName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3224
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 224)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string themeName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, nullptr, 0
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3225
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 225)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string themeName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, nullptr, data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3226
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 226)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "abcd";
    std::string themeName = "";
    fontMgr->GetFamilyName(-1, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3227
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 227)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string themeName = "";
    fontMgr->GetFamilyName(0, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3228
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 228)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string themeName = "";
    fontMgr->GetFamilyName(-1, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3229
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 229)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "abcd";
    std::string themeName = "";
    fontMgr->GetFamilyName(0, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, nullptr, data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3230
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 230)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string themeName = "";
    fontMgr->GetFamilyName(0, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, nullptr, data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3231
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 231)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string themeName = "";
    fontMgr->GetFamilyName(0, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3232
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 232)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string themeName = "";
    fontMgr->GetFamilyName(0, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3233
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 233)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string themeName = "";
    fontMgr->GetFamilyName(-1, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3234
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 234)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string themeName = "";
    fontMgr->GetFamilyName(-1, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), 0
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3235
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 235)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string themeName = "";
    fontMgr->GetFamilyName(-1, themeName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, std::move((uint8_t *)emoji_data->GetData()), data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

//对应用例 FontMgr_LoadThemeFont1_3236
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 236)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string themeName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadThemeFont(
        familyName, themeName, nullptr, data1->GetSize()
    ));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】, ./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = {text1, text2, text3};
    int line = 200;
    for (auto text :texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas_->AttachBrush(brush);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas_->AttachPen(pen);
        playbackCanvas_->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas_->DetachPen();
    }
}

}
}
