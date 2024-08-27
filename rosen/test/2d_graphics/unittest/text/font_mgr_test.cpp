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

#include <cstddef>
#include <fstream>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#include "gtest/gtest.h"
#include "impl_factory.h"
#include "impl_interface/font_mgr_impl.h"

#include "text/font_mgr.h"
#include "include/core/SkFontMgr.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace Drawing {
class FontMgrTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void FontMgrTest::SetUpTestCase() {}
void FontMgrTest::TearDownTestCase() {}
void FontMgrTest::SetUp() {}
void FontMgrTest::TearDown() {}

/**
 * @tc.name:LoadDynamicFont002
 * @tc.desc: Test LoadDynamicFont
 * @tc.type: FUNC
 * @tc.require: I91F9L
 */
HWTEST_F(FontMgrTest, LoadDynamicFont002, TestSize.Level1)
{
    std::shared_ptr<FontMgr> FontMgr = FontMgr::CreateDynamicFontMgr();
    std::vector<uint8_t> emptyFontData;
    Typeface* typeface = FontMgr->LoadDynamicFont("EmptyFont", emptyFontData.data(), emptyFontData.size());
    ASSERT_TRUE(typeface == nullptr);
}

/**
 *
 * @tc.name:MatchFamilyStyleCharacter001
 * @tc.desc: Test MatchFamilyStyleCharacter
 * @tc.type: FUNC
 * @tc.require: I91F9L
 */
HWTEST_F(FontMgrTest, MatchFamilyStyleCharacter001, TestSize.Level1)
{
    std::shared_ptr<FontMgr> FontMgr = FontMgr::CreateDefaultFontMgr();
    FontStyle fontStyle;
    const char* bcp47[] = { "en-US" };
    int bcp47Count = 1;
    int32_t character = 'A';
    Typeface* typeface = FontMgr->MatchFamilyStyleCharacter("serif", fontStyle, bcp47, bcp47Count, character);
    ASSERT_TRUE(typeface != nullptr);
}

/**
 * @tc.name:MatchFamily002
 * @tc.desc: Test MatchFamily
 * @tc.type: FUNC
 * @tc.require: I91F9L
 */
HWTEST_F(FontMgrTest, MatchFamily002, TestSize.Level1)
{
    std::shared_ptr<FontMgr> FontMgr = FontMgr::CreateDefaultFontMgr();
    const char* familyName = "serif";
    FontStyleSet* fontStyleSet = FontMgr->MatchFamily(familyName);
    ASSERT_TRUE(fontStyleSet != nullptr);
}

/**
 * @tc.name:CountFamilies001
 * @tc.desc: Test CountFamilies
 * @tc.type: FUNC
 * @tc.require: I91F9L
 */
HWTEST_F(FontMgrTest, CountFamilies001, TestSize.Level1)
{
    std::shared_ptr<FontMgr> FontMgr = FontMgr::CreateDefaultFontMgr();
    int familyCount = FontMgr->CountFamilies();
    ASSERT_GE(familyCount, 0);
}

/**
 * @tc.name:GetFamilyName001
 * @tc.desc: Test GetFamilyName
 * @tc.type: FUNC
 * @tc.require: I91F9L
 */
HWTEST_F(FontMgrTest, GetFamilyName001, TestSize.Level1)
{
    std::shared_ptr<FontMgr> FontMgr = FontMgr::CreateDefaultFontMgr();
    std::string familyName;
    FontMgr->GetFamilyName(0, familyName);
    ASSERT_TRUE(familyName.length() > 0);
}

/**
 * @tc.name:CreateStyleSet001
 * @tc.desc: Test CreateStyleSet
 * @tc.type: FUNC
 * @tc.require: I91F9L
 */
HWTEST_F(FontMgrTest, CreateStyleSet001, TestSize.Level1)
{
    std::shared_ptr<FontMgr> FontMgr = FontMgr::CreateDefaultFontMgr();
    ASSERT_TRUE(FontMgr != nullptr);
    FontStyleSet* fontStyleSet = FontMgr->CreateStyleSet(0);
    ASSERT_TRUE(fontStyleSet != nullptr);
}

const char* TTF_FILE_PATH = "/system/fonts/HarmonyOS_Sans.ttf";
const char* TTC_FILE_PATH = "/system/fonts/NotoSerifCJK-Regular.ttc";
const char* ERRORPATH_FILE_PATH = "/system/fonts/error_path.ttf";
const char* ERRORFORMAT_FILE_PATH = "/system/etc/fontconfig.json";
const char* JSON_CONFIG_PATH = "/data/fonts/install_fontconfig.json";
const char* ERROR_JSON_CONFIG_PATH = "/data/fonts/error_path.json";
/**
 * @tc.name:GetFontFullname001
 * @tc.desc: Test GetFontFullname
 * @tc.type: FUNC
 * @tc.require: I91F9L
 */
HWTEST_F(FontMgrTest, GetFontFullname001, TestSize.Level1)
{
    std::shared_ptr<FontMgr> fontMgr = FontMgr::CreateDefaultFontMgr();
    ASSERT_TRUE(fontMgr != nullptr);

    // Checks if the font filepath is invalid and returns an error code
    std::vector<std::string> fullnameVec;
    std::string filepath = "";
    int fd = open(filepath.c_str(), O_RDONLY);
    int ret = fontMgr->GetFontFullname(fd, fullnameVec);
    close(fd);
    ASSERT_TRUE(ret != 0);
}
/**
 * @tc.name:GetFontFullname002
 * @tc.desc: Test GetFontFullname
 * @tc.type: FUNC
 * @tc.require: I91F9L
 */
HWTEST_F(FontMgrTest, GetFontFullname002, TestSize.Level1)
{
    std::shared_ptr<FontMgr> fontMgr = FontMgr::CreateDefaultFontMgr();
    ASSERT_TRUE(fontMgr != nullptr);

    // Checks if the font file is valid and returns an array with a fullname
    std::vector<std::string> fullnameVec;
    std::string fontPath = TTF_FILE_PATH;
    int fd = open(fontPath.c_str(), O_RDONLY);
    int ret = fontMgr->GetFontFullname(fd, fullnameVec);
    close(fd);
    ASSERT_TRUE(ret == 0 && fullnameVec.size() == 1);
}
/**
 * @tc.name:GetFontFullname003
 * @tc.desc: Test GetFontFullname
 * @tc.type: FUNC
 * @tc.require: I91F9L
 */
HWTEST_F(FontMgrTest, GetFontFullname003, TestSize.Level1)
{
    std::shared_ptr<FontMgr> fontMgr = FontMgr::CreateDefaultFontMgr();
    ASSERT_TRUE(fontMgr != nullptr);

    // Checks if the font file is valid and returns an array with 5 fullnames
    std::vector<std::string> fullnameVec;
    std::string fontPath = TTC_FILE_PATH;
    int fd = open(fontPath.c_str(), O_RDONLY);
    int ret = fontMgr->GetFontFullname(fd, fullnameVec);
    close(fd);
    ASSERT_TRUE(ret == 0 && fullnameVec.size() == 5);
}
/**
 * @tc.name:GetFontFullname004
 * @tc.desc: Test GetFontFullname
 * @tc.type: FUNC
 * @tc.require: I91F9L
 */
HWTEST_F(FontMgrTest, GetFontFullname004, TestSize.Level1)
{
    std::shared_ptr<FontMgr> fontMgr = FontMgr::CreateDefaultFontMgr();
    ASSERT_TRUE(fontMgr != nullptr);

    // Checks if the font file is invalid and returns an error code
    std::vector<std::string> fullnameVec;
    std::string fontPath = ERRORPATH_FILE_PATH;
    int fd = open(fontPath.c_str(), O_RDONLY);
    int ret = fontMgr->GetFontFullname(fd, fullnameVec);
    close(fd);
    ASSERT_TRUE(ret == ERROR_FILE_NOT_EXISTS);
}
/**
 * @tc.name:GetFontFullname005
 * @tc.desc: Test GetFontFullname
 * @tc.type: FUNC
 * @tc.require: I91F9L
 */
HWTEST_F(FontMgrTest, GetFontFullname005, TestSize.Level1)
{
    std::shared_ptr<FontMgr> fontMgr = FontMgr::CreateDefaultFontMgr();
    ASSERT_TRUE(fontMgr != nullptr);

    // Checks if the font file is invalid and returns an error code
    std::vector<std::string> fullnameVec;
    std::string fontPath = ERRORFORMAT_FILE_PATH;
    int fd = open(fontPath.c_str(), O_RDONLY);
    int ret = fontMgr->GetFontFullname(fd, fullnameVec);
    close(fd);
    ASSERT_TRUE(ret == ERROR_TYPE_OTHER);
}
/**
 * @tc.name:ParseInstallFontConfig001
 * @tc.desc: Test ParseInstallFontConfig
 * @tc.type: FUNC
 * @tc.require: I91F9L
 */
HWTEST_F(FontMgrTest, ParseInstallFontConfig001, TestSize.Level1)
{
    std::shared_ptr<FontMgr> fontMgr = FontMgr::CreateInstallFontMgr();
    ASSERT_TRUE(fontMgr != nullptr);

    std::vector<std::string> fontPathVec;
    std::string configPath = JSON_CONFIG_PATH;
    std::ifstream configFile(configPath, std::ios::in);
    if (configFile.is_open()) {
        configFile.close();
        int ret = fontMgr->ParseInstallFontConfig(configPath, fontPathVec);
        ASSERT_TRUE(ret == 0 && fontPathVec.size() > 0);
    }
}
/**
 * @tc.name:ParseInstallFontConfig002
 * @tc.desc: Test ParseInstallFontConfig
 * @tc.type: FUNC
 * @tc.require: I91F9L
 */
HWTEST_F(FontMgrTest, ParseInstallFontConfig002, TestSize.Level1)
{
    std::shared_ptr<FontMgr> fontMgr = FontMgr::CreateInstallFontMgr();
    ASSERT_TRUE(fontMgr != nullptr);

    std::vector<std::string> fontPathVec;
    std::string configPath = ERROR_JSON_CONFIG_PATH;
    int ret = fontMgr->ParseInstallFontConfig(configPath, fontPathVec);
    ASSERT_TRUE(ret != 0);
}
/**
 * @tc.name:ParseInstallFontConfig003
 * @tc.desc: Test ParseInstallFontConfig
 * @tc.type: FUNC
 * @tc.require: I91F9L
 */
HWTEST_F(FontMgrTest, ParseInstallFontConfig003, TestSize.Level1)
{
    std::shared_ptr<FontMgr> fontMgr = FontMgr::CreateInstallFontMgr();
    ASSERT_TRUE(fontMgr != nullptr);

    std::vector<std::string> fontPathVec;
    std::string configPath = "";
    int ret = fontMgr->ParseInstallFontConfig(configPath, fontPathVec);
    ASSERT_TRUE(ret != 0);
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
