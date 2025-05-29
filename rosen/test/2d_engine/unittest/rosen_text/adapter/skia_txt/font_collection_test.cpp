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

#include <fstream>

#include "gtest/gtest.h"
#include "font_collection.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class OH_Drawing_FontCollectionTest : public testing::Test {
protected:
    void SetUp() override;

private:
    std::string GetFileData(const std::string& path);

    const char* symbolFile_ = "/system/fonts/HMSymbolVF.ttf";
    const char* cjkFile_ = "/system/fonts/NotoSansCJK-Regular.ttc";
    const char* sansFile_ = "/system/fonts/NotoSans[wdth,wght].ttf";
    const char* mathFile_ = "/system/fonts/NotoSansMath-Regular.ttf";
    const char* cjkFamily_ = "Noto Sans CJK JP";
    const char* sansFamily_ = "Noto Sans";
    const char* mathFamily_ = "Noto Sans Math";

    std::shared_ptr<OHOS::Rosen::FontCollection> fontCollection_;
    std::shared_ptr<Drawing::FontMgr> fontMgr_;
};

void OH_Drawing_FontCollectionTest::SetUp()
{
    fontCollection_ = OHOS::Rosen::FontCollection::From(std::make_shared<txt::FontCollection>());
    ASSERT_NE(fontCollection_, nullptr);
    fontMgr_ = fontCollection_->GetFontMgr();
    ASSERT_NE(fontMgr_, nullptr);
}

std::string OH_Drawing_FontCollectionTest::GetFileData(const std::string& path)
{
    std::ifstream file(path, std::ios::binary);
    std::stringstream fileStream;
    fileStream << file.rdbuf();
    std::string fileData = fileStream.str();
    return fileData;
}

/*
 * @tc.name: OH_Drawing_FontCollectionTest001
 * @tc.desc: test for constuctor of FontCollection
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_FontCollectionTest, OH_Drawing_FontCollectionTest001, TestSize.Level1)
{
    fontCollection_->DisableFallback();
    fontCollection_->DisableSystemFont();
    const uint8_t* data = nullptr;
    auto typeface = fontCollection_->LoadFont("familyname", data, 0);
    EXPECT_EQ(typeface == nullptr, true);
    typeface = fontCollection_->LoadThemeFont("familynametest", data, 0);
    EXPECT_EQ(typeface == nullptr, true);
}

/*
 * @tc.name: OH_Drawing_FontCollectionTest002
 * @tc.desc: test for RegisterTypeface
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_FontCollectionTest, OH_Drawing_FontCollectionTest002, TestSize.Level1)
{
    auto fontCollection = OHOS::Rosen::FontCollection::From(nullptr);
    auto typeface = OHOS::Rosen::Drawing::Typeface::MakeDefault();
    OHOS::Rosen::Drawing::Typeface::RegisterCallBackFunc([](std::shared_ptr<OHOS::Rosen::Drawing::Typeface> typeface) {
        return false;
    });
    EXPECT_EQ(fontCollection->RegisterTypeface(typeface), false);
    OHOS::Rosen::Drawing::Typeface::RegisterCallBackFunc([](std::shared_ptr<OHOS::Rosen::Drawing::Typeface> typeface) {
        return typeface != nullptr;
    });
    EXPECT_EQ(fontCollection->RegisterTypeface(nullptr), false);
    EXPECT_EQ(fontCollection->RegisterTypeface(typeface), true);
    EXPECT_EQ(fontCollection->RegisterTypeface(typeface), true);
}

/*
 * @tc.name: OH_Drawing_FontCollectionTest003
 * @tc.desc: test for ClearCaches
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_FontCollectionTest, OH_Drawing_FontCollectionTest003, TestSize.Level1)
{
    fontCollection_->ClearCaches();
    EXPECT_EQ(fontMgr_->CountFamilies(), 0);
}

/*
 * @tc.name: OH_Drawing_FontCollectionTest004
 * @tc.desc: test for LoadSymbolFont
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_FontCollectionTest, OH_Drawing_FontCollectionTest004, TestSize.Level1)
{
    std::ifstream fileStream(symbolFile_);
    fileStream.seekg(0, std::ios::end);
    uint32_t bufferSize = fileStream.tellg();
    fileStream.seekg(0, std::ios::beg);
    std::unique_ptr buffer = std::make_unique<uint8_t[]>(bufferSize);
    fileStream.read(reinterpret_cast<char*>(buffer.get()), bufferSize);
    fileStream.close();

    fontCollection_->ClearThemeFont();
    LoadSymbolErrorCode res = fontCollection_->LoadSymbolFont("testCustomSymbol", nullptr, 0);
    EXPECT_EQ(res, LoadSymbolErrorCode::LOAD_FAILED);

    uint8_t invalidBuffer[] = { 0, 0, 0, 0, 0 };
    res = fontCollection_->LoadSymbolFont("testCustomSymbol", invalidBuffer, sizeof(invalidBuffer));
    EXPECT_EQ(res, LoadSymbolErrorCode::LOAD_FAILED);

    res = fontCollection_->LoadSymbolFont("testCustomSymbol", buffer.get(), bufferSize);
    EXPECT_EQ(res, LoadSymbolErrorCode::SUCCESS);
    auto adaptFontCollection = reinterpret_cast<AdapterTxt::FontCollection*>(fontCollection.get());
    EXPECT_EQ(adaptFontCollection->typefaces_.size(), 1);

    // When loading the same data repeatedly, return success without increasing the count;
    res = fontCollection_->LoadSymbolFont("testCustomSymbol", buffer.get(), bufferSize);
    EXPECT_EQ(res, LoadSymbolErrorCode::SUCCESS);
    EXPECT_EQ(adaptFontCollection->typefaces_.size(), 1);
}

} // namespace Rosen
} // namespace OHOS