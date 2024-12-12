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

//对应用例 FontMgr_LoadThemeFont1_3096
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 96)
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

//对应用例 FontMgr_LoadThemeFont1_3097
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 97)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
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

//对应用例 FontMgr_LoadThemeFont1_3098
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 98)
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

//对应用例 FontMgr_LoadThemeFont1_3099
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 99)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "abcd";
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

//对应用例 FontMgr_LoadThemeFont1_3100
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 100)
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

//对应用例 FontMgr_LoadThemeFont1_3101
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 101)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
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

//对应用例 FontMgr_LoadThemeFont1_3102
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 102)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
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

//对应用例 FontMgr_LoadThemeFont1_3103
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 103)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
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

//对应用例 FontMgr_LoadThemeFont1_3104
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 104)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "abcd";
    std::string themeName = "abcd";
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

//对应用例 FontMgr_LoadThemeFont1_3105
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 105)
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

//对应用例 FontMgr_LoadThemeFont1_3106
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 106)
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

//对应用例 FontMgr_LoadThemeFont1_3107
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 107)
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

//对应用例 FontMgr_LoadThemeFont1_3108
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 108)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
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

//对应用例 FontMgr_LoadThemeFont1_3109
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 109)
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

//对应用例 FontMgr_LoadThemeFont1_3110
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 110)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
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

//对应用例 FontMgr_LoadThemeFont1_3111
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 111)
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

//对应用例 FontMgr_LoadThemeFont1_3112
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 112)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "abcd";
    std::string themeName = "HMOS Color Emoji";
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

//对应用例 FontMgr_LoadThemeFont1_3113
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 113)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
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

//对应用例 FontMgr_LoadThemeFont1_3114
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 114)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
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

//对应用例 FontMgr_LoadThemeFont1_3115
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 115)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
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

//对应用例 FontMgr_LoadThemeFont1_3116
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 116)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string themeName = "HMOS Color Emoji";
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

//对应用例 FontMgr_LoadThemeFont1_3117
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 117)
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

//对应用例 FontMgr_LoadThemeFont1_3118
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 118)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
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

//对应用例 FontMgr_LoadThemeFont1_3119
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 119)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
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

//对应用例 FontMgr_LoadThemeFont1_3120
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 120)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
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

//对应用例 FontMgr_LoadThemeFont1_3121
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 121)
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

//对应用例 FontMgr_LoadThemeFont1_3122
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 122)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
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

//对应用例 FontMgr_LoadThemeFont1_3123
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 123)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "abcd";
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

//对应用例 FontMgr_LoadThemeFont1_3124
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 124)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "abcd";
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

//对应用例 FontMgr_LoadThemeFont1_3125
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 125)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "HMOS Color Emoji";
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

//对应用例 FontMgr_LoadThemeFont1_3126
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 126)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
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

//对应用例 FontMgr_LoadThemeFont1_3127
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 127)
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

//对应用例 FontMgr_LoadThemeFont1_3128
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 128)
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

//对应用例 FontMgr_LoadThemeFont1_3129
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 129)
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

//对应用例 FontMgr_LoadThemeFont1_3130
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 130)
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

//对应用例 FontMgr_LoadThemeFont1_3131
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 131)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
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

//对应用例 FontMgr_LoadThemeFont1_3132
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 132)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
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

//对应用例 FontMgr_LoadThemeFont1_3133
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 133)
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

//对应用例 FontMgr_LoadThemeFont1_3134
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 134)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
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

//对应用例 FontMgr_LoadThemeFont1_3135
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 135)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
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

//对应用例 FontMgr_LoadThemeFont1_3136
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 136)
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

//对应用例 FontMgr_LoadThemeFont1_3137
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 137)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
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

//对应用例 FontMgr_LoadThemeFont1_3138
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 138)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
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

//对应用例 FontMgr_LoadThemeFont1_3139
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 139)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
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

//对应用例 FontMgr_LoadThemeFont1_3140
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 140)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string themeName = "HMOS Color Emoji";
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

//对应用例 FontMgr_LoadThemeFont1_3141
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 141)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "abcd";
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

//对应用例 FontMgr_LoadThemeFont1_3142
DEF_RSDEMO(fontstyleset_loadthemefont1, TestLevel::L1, 142)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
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

}
}
