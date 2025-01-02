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
#include "recording/mem_allocator.h"

#include "text/font.h"
#include "text/font_mgr.h"
#include "text/font_style_set.h"
#include "text/rs_xform.h"
#include "text/typeface.h"
#include "utils/point.h"
#include "utils/rect.h"

namespace OHOS {
namespace Rosen {

// 对应用例 FontMgr_LoadDynamicFont_3001
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 1)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3002
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 2)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3003
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 3)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3004
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 4)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadDynamicFont(familyName, nullptr, data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3005
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 5)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3006
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 6)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3007
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 7)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3008
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 8)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3009
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 9)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadDynamicFont(familyName, nullptr, data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3010
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 10)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadDynamicFont(familyName, nullptr, 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3011
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 11)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3012
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 12)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadDynamicFont(familyName, nullptr, data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3013
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 13)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3014
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 14)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3015
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 15)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3016
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 16)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3017
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 17)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3018
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 18)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadDynamicFont(familyName, nullptr, 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3019
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 19)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3020
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 20)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadDynamicFont(familyName, nullptr, 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3021
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 21)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3022
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 22)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadDynamicFont(familyName, nullptr, data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3023
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 23)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3024
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 24)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3025
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 25)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3026
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 26)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3027
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 27)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3028
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 28)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3029
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 29)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3030
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 30)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadDynamicFont(familyName, nullptr, data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3031
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 31)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadDynamicFont(familyName, nullptr, data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3032
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 32)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3033
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 33)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3034
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 34)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadDynamicFont(familyName, nullptr, data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3035
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 35)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadDynamicFont(familyName, nullptr, 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3036
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 36)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadDynamicFont(familyName, nullptr, 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3037
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 37)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3038
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 38)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3039
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 39)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3040
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 40)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadDynamicFont(familyName, nullptr, data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3041
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 41)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadDynamicFont(familyName, nullptr, 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3042
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 42)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3043
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 43)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3044
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 44)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3045
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 45)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3046
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 46)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "abcd";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadDynamicFont(familyName, nullptr, data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3047
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 47)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(fontMgr->LoadDynamicFont(familyName, nullptr, data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3048
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 48)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(-1, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3049
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 49)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDefaultFontMgr());
    std::string familyName = "";
    fontMgr->GetFamilyName(0, familyName);
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->MatchFamily(emoji_familyName.c_str()));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), 0));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

// 对应用例 FontMgr_LoadDynamicFont_3050
DEF_RSDEMO(fontstyleset_loaddynamicfont, TestLevel::L1, 50)
{
    std::shared_ptr<Drawing::FontMgr> fontMgr(Drawing::FontMgr::CreateDynamicFontMgr());
    std::string familyName = "HMOS Color Emoji";
    std::string emoji_familyName = "HMOS Color Emoji";
    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet(fontMgr->CreateStyleSet(0));
    auto emoji_typeface = std::shared_ptr<Drawing::Typeface>(fontStyleSet->CreateTypeface(0));
    auto emoji_data = emoji_typeface->Serialize();

    std::shared_ptr<Drawing::FontStyleSet> fontStyleSet2(fontMgr->CreateStyleSet(0));
    auto typeface1 = std::shared_ptr<Drawing::Typeface>(fontStyleSet2->CreateTypeface(0));
    auto data1 = typeface1->Serialize();

    auto typeface = std::shared_ptr<Drawing::Typeface>(
        fontMgr->LoadDynamicFont(familyName, std::move((uint8_t*)emoji_data->GetData()), data1->GetSize()));

    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);
    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";
    std::string texts[] = { text1, text2, text3 };
    int line = 200;
    for (auto text : texts) {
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

} // namespace Rosen
} // namespace OHOS
