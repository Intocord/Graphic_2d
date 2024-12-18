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
#include <string>
#include "text/font.h"
#include "text/font_mgr.h"
#include "text/font_style_set.h"
#include "text/font_style.h"
#include "text/typeface.h"
#include <sstream>

/*
测试类：Typeface
测试接口：MakeFromStream
测试内容：对接口入参字体的字节流stream和index取值组合，构造typeface字体格式，并指定在font上，最终通过drawtextblob接口将text内容绘制在画布上
*/

namespace OHOS {
namespace Rosen {

void DrawTexts(std::vector<std::string>& texts, Drawing::Font& font, TestPlaybackCanvas* playbackCanvas)
{
    int line = 200;

    for (auto text : texts) {
        std::shared_ptr<Drawing::TextBlob> textBlob = Drawing::TextBlob::MakeFromText(text.c_str(), text.size(), font);
        Drawing::Brush brush;
        playbackCanvas->AttachBrush(brush);
        playbackCanvas->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas->DetachBrush();
        Drawing::Pen pen;
        playbackCanvas->AttachPen(pen);
        playbackCanvas->DrawTextBlob(textBlob.get(), 200, line);
        line += 200;
        playbackCanvas->DetachPen();
    }
}

//对应用例 TypeFace_3109
DEF_RSDEMO(typeface, TestLevel::L2, 109)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetFamilyName=" + typeface->GetFamilyName();
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3110
DEF_RSDEMO(typeface, TestLevel::L2, 110)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetHash=" + std::to_string(typeface0->GetHash());
    std::string text5 = "GetHash=" + std::to_string(typeface->GetHash());
    std::vector<std::string> texts = {text1, text2, text3, text4, text5};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3111
DEF_RSDEMO(typeface, TestLevel::L2, 111)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string str = "DSIG";
    reverse(str.begin(), str.end());
    uint32_t tagid = *(uint32_t*)(str.c_str());
    text4 = "GetTableSize=" + std::to_string(typeface->GetTableSize(tagid));
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3112
DEF_RSDEMO(typeface, TestLevel::L2, 112)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string str = "CPAL";
    reverse(str.begin(), str.end());
    uint32_t tagid = *(uint32_t*)(str.c_str());
    text4 = "GetTableSize=" + std::to_string(typeface->GetTableSize(tagid));
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3113
DEF_RSDEMO(typeface, TestLevel::L2, 113)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string str = "DSIG";
    reverse(str.begin(), str.end());
    uint32_t tagid = *(uint32_t*)(str.c_str());
    std::string s = "011c50";
    int a;
    std::stringstream ss;
    ss<<std::hex<<s;
    ss>>a;
    text4 = "GetTableData=" + std::to_string(typeface->GetTableData(tagid, a, typeface->GetTableSize(tagid), nullptr));
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3114
DEF_RSDEMO(typeface, TestLevel::L2, 114)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string str = "CPAL";
    reverse(str.begin(), str.end());
    uint32_t tagid = *(uint32_t*)(str.c_str());
    std::string s = "015e7260";
    int a;
    std::stringstream ss;
    ss<<std::hex<<s;
    ss>>a;
    text4 = "GetTableData=" + std::to_string(typeface->GetTableData(tagid, a, typeface->GetTableSize(tagid), nullptr));
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3115
DEF_RSDEMO(typeface, TestLevel::L2, 115)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetItalic=" + typeface->GetItalic();
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3116
DEF_RSDEMO(typeface, TestLevel::L2, 116)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetUniqueID=" + typeface->GetUniqueID();
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3117
DEF_RSDEMO(typeface, TestLevel::L2, 117)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetUnitsPerEm=" + typeface->GetUnitsPerEm();
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3118
DEF_RSDEMO(typeface, TestLevel::L2, 118)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "IsCustomTypeface=" + typeface->IsCustomTypeface();
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3119
DEF_RSDEMO(typeface, TestLevel::L2, 119)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetHash=" + typeface->GetHash();
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3120
DEF_RSDEMO(typeface, TestLevel::L2, 120)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto data = typeface->Serialize();
    auto typeface0 = data->Deserialize();
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetHash=" + std::to_string(typeface0->GetHash());
    std::string text5 = "GetHash=" + std::to_string(typeface->GetHash());
    std::vector<std::string> texts = {text1, text2, text3, text4, text5};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3121
DEF_RSDEMO(typeface, TestLevel::L2, 121)
{
    std::shared_ptr<Drawing::Typeface> typeface0 =
        Drawing::Typeface::MakeFromFile("/system/fonts/HmosColorEmojiCompat.ttf");
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetFamilyName=" + typeface->GetFamilyName();
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3122
DEF_RSDEMO(typeface, TestLevel::L2, 122)
{
    std::shared_ptr<Drawing::Typeface> typeface0 =
        Drawing::Typeface::MakeFromFile("/system/fonts/HmosColorEmojiCompat.ttf");
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetHash=" + std::to_string(typeface0->GetHash());
    std::string text5 = "GetHash=" + std::to_string(typeface->GetHash());
    std::vector<std::string> texts = {text1, text2, text3, text4, text5};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3123
DEF_RSDEMO(typeface, TestLevel::L2, 123)
{
    std::shared_ptr<Drawing::Typeface> typeface0 =
        Drawing::Typeface::MakeFromFile("/system/fonts/HmosColorEmojiCompat.ttf");
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string str = "DSIG";
    reverse(str.begin(), str.end());
    uint32_t tagid = *(uint32_t*)(str.c_str());
    text4 = "GetTableSize=" + std::to_string(typeface->GetTableSize(tagid));
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3124
DEF_RSDEMO(typeface, TestLevel::L2, 124)
{
    std::shared_ptr<Drawing::Typeface> typeface0 =
        Drawing::Typeface::MakeFromFile("/system/fonts/HmosColorEmojiCompat.ttf");
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string str = "CPAL";
    reverse(str.begin(), str.end());
    uint32_t tagid = *(uint32_t*)(str.c_str());
    text4 = "GetTableSize=" + std::to_string(typeface->GetTableSize(tagid));
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3125
DEF_RSDEMO(typeface, TestLevel::L2, 125)
{
    std::shared_ptr<Drawing::Typeface> typeface0 =
        Drawing::Typeface::MakeFromFile("/system/fonts/HmosColorEmojiCompat.ttf");
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string str = "DSIG";
    reverse(str.begin(), str.end());
    uint32_t tagid = *(uint32_t*)(str.c_str());
    std::string s = "011c50";
    int a;
    std::stringstream ss;
    ss<<std::hex<<s;
    ss>>a;
    text4 = "GetTableData=" + std::to_string(typeface->GetTableData(tagid, a, typeface->GetTableSize(tagid), nullptr));
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3126
DEF_RSDEMO(typeface, TestLevel::L2, 126)
{
    std::shared_ptr<Drawing::Typeface> typeface0 =
        Drawing::Typeface::MakeFromFile("/system/fonts/HmosColorEmojiCompat.ttf");
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string str = "CPAL";
    reverse(str.begin(), str.end());
    uint32_t tagid = *(uint32_t*)(str.c_str());
    std::string s = "015e7260";
    int a;
    std::stringstream ss;
    ss<<std::hex<<s;
    ss>>a;
    text4 = "GetTableData=" + std::to_string(typeface->GetTableData(tagid, a, typeface->GetTableSize(tagid), nullptr));
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3127
DEF_RSDEMO(typeface, TestLevel::L2, 127)
{
    std::shared_ptr<Drawing::Typeface> typeface0 =
        Drawing::Typeface::MakeFromFile("/system/fonts/HmosColorEmojiCompat.ttf");
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetItalic=" + typeface->GetItalic();
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3128
DEF_RSDEMO(typeface, TestLevel::L2, 128)
{
    std::shared_ptr<Drawing::Typeface> typeface0 =
        Drawing::Typeface::MakeFromFile("/system/fonts/HmosColorEmojiCompat.ttf");
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetUniqueID=" + typeface->GetUniqueID();
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3129
DEF_RSDEMO(typeface, TestLevel::L2, 129)
{
    std::shared_ptr<Drawing::Typeface> typeface0 =
        Drawing::Typeface::MakeFromFile("/system/fonts/HmosColorEmojiCompat.ttf");
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetUnitsPerEm=" + typeface->GetUnitsPerEm();
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3130
DEF_RSDEMO(typeface, TestLevel::L2, 130)
{
    std::shared_ptr<Drawing::Typeface> typeface0 =
        Drawing::Typeface::MakeFromFile("/system/fonts/HmosColorEmojiCompat.ttf");
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "IsCustomTypeface=" + typeface->IsCustomTypeface();
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3131
DEF_RSDEMO(typeface, TestLevel::L2, 131)
{
    std::shared_ptr<Drawing::Typeface> typeface0 =
        Drawing::Typeface::MakeFromFile("/system/fonts/HmosColorEmojiCompat.ttf");
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetHash=" + typeface->GetHash();
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3132
DEF_RSDEMO(typeface, TestLevel::L2, 132)
{
    std::shared_ptr<Drawing::Typeface> typeface0 =
        Drawing::Typeface::MakeFromFile("/system/fonts/HmosColorEmojiCompat.ttf");
    auto data = typeface0->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto data = typeface->Serialize();
    auto typeface0 = data->Deserialize();
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetHash=" + std::to_string(typeface0->GetHash());
    std::string text5 = "GetHash=" + std::to_string(typeface->GetHash());
    std::vector<std::string> texts = {text1, text2, text3, text4, text5};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3133
DEF_RSDEMO(typeface, TestLevel::L2, 133)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    std::string text0 = "Serialize(TextBlob)";
    std::shared_ptr<Drawing::TextBlob> textBlob =
        Drawing::TextBlob::MakeFromText(text0.c_str(), text0.size(), Drawing::Font(typeface0, 50.f, 1.0f, 0.f));
    auto data = textBlob->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetFamilyName=" + typeface->GetFamilyName();
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3134
DEF_RSDEMO(typeface, TestLevel::L2, 134)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    std::string text0 = "Serialize(TextBlob)";
    std::shared_ptr<Drawing::TextBlob> textBlob =
        Drawing::TextBlob::MakeFromText(text0.c_str(), text0.size(), Drawing::Font(typeface0, 50.f, 1.0f, 0.f));
    auto data = textBlob->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetHash=" + std::to_string(typeface0->GetHash());
    std::string text5 = "GetHash=" + std::to_string(typeface->GetHash());
    std::vector<std::string> texts = {text1, text2, text3, text4, text5};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3135
DEF_RSDEMO(typeface, TestLevel::L2, 135)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    std::string text0 = "Serialize(TextBlob)";
    std::shared_ptr<Drawing::TextBlob> textBlob =
        Drawing::TextBlob::MakeFromText(text0.c_str(), text0.size(), Drawing::Font(typeface0, 50.f, 1.0f, 0.f));
    auto data = textBlob->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string str = "DSIG";
    reverse(str.begin(), str.end());
    uint32_t tagid = *(uint32_t*)(str.c_str());
    text4 = "GetTableSize=" + std::to_string(typeface->GetTableSize(tagid));
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3136
DEF_RSDEMO(typeface, TestLevel::L2, 136)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    std::string text0 = "Serialize(TextBlob)";
    std::shared_ptr<Drawing::TextBlob> textBlob =
        Drawing::TextBlob::MakeFromText(text0.c_str(), text0.size(), Drawing::Font(typeface0, 50.f, 1.0f, 0.f));
    auto data = textBlob->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string str = "CPAL";
    reverse(str.begin(), str.end());
    uint32_t tagid = *(uint32_t*)(str.c_str());
    text4 = "GetTableSize=" + std::to_string(typeface->GetTableSize(tagid));
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3137
DEF_RSDEMO(typeface, TestLevel::L2, 137)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    std::string text0 = "Serialize(TextBlob)";
    std::shared_ptr<Drawing::TextBlob> textBlob =
        Drawing::TextBlob::MakeFromText(text0.c_str(), text0.size(), Drawing::Font(typeface0, 50.f, 1.0f, 0.f));
    auto data = textBlob->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string str = "DSIG";
    reverse(str.begin(), str.end());
    uint32_t tagid = *(uint32_t*)(str.c_str());
    std::string s = "011c50";
    int a;
    std::stringstream ss;
    ss<<std::hex<<s;
    ss>>a;
    text4 = "GetTableData=" + std::to_string(typeface->GetTableData(tagid, a, typeface->GetTableSize(tagid), nullptr));
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3138
DEF_RSDEMO(typeface, TestLevel::L2, 138)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    std::string text0 = "Serialize(TextBlob)";
    std::shared_ptr<Drawing::TextBlob> textBlob =
        Drawing::TextBlob::MakeFromText(text0.c_str(), text0.size(), Drawing::Font(typeface0, 50.f, 1.0f, 0.f));
    auto data = textBlob->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string str = "CPAL";
    reverse(str.begin(), str.end());
    uint32_t tagid = *(uint32_t*)(str.c_str());
    std::string s = "015e7260";
    int a;
    std::stringstream ss;
    ss<<std::hex<<s;
    ss>>a;
    text4 = "GetTableData=" + std::to_string(typeface->GetTableData(tagid, a, typeface->GetTableSize(tagid), nullptr));
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3139
DEF_RSDEMO(typeface, TestLevel::L2, 139)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    std::string text0 = "Serialize(TextBlob)";
    std::shared_ptr<Drawing::TextBlob> textBlob =
        Drawing::TextBlob::MakeFromText(text0.c_str(), text0.size(), Drawing::Font(typeface0, 50.f, 1.0f, 0.f));
    auto data = textBlob->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetItalic=" + typeface->GetItalic();
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

//对应用例 TypeFace_3140
DEF_RSDEMO(typeface, TestLevel::L2, 140)
{
    std::shared_ptr<Drawing::Typeface> typeface0 = Drawing::Typeface::MakeDefault();
    std::string text0 = "Serialize(TextBlob)";
    std::shared_ptr<Drawing::TextBlob> textBlob =
        Drawing::TextBlob::MakeFromText(text0.c_str(), text0.size(), Drawing::Font(typeface0, 50.f, 1.0f, 0.f));
    auto data = textBlob->Serialize();
    atuo stream = std::make_unique<Drawing::MemoryStream>(data->GetData(), data->GetSize());
    auto typeface = Drawing::Typeface::MakeFromStream(std::move(stream));
    auto font = Drawing::Font(typeface, 50.f, 1.0f, 0.f);

    std::string text1 = "DDGR ddgr 鸿蒙 !@#%￥^&*;：，。";
    std::string text2 = "-_=+()123`.---~|{}【】,./?、？<>《》";
    std::string text3 = "\xE2\x99\x88\xE2\x99\x8A\xE2\x99\x88\xE2\x99\x8C\xE2\x99\x8D\xE2\x99\x8D";

	std::string text4 = "GetUniqueID=" + typeface->GetUniqueID();
    std::vector<std::string> texts = {text1, text2, text3, text4};

    DrawTexts(texts, font, playbackCanvas_);
}

}
}
