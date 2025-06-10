/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include <gtest/gtest.h>
#include <limits>
#include <test_header.h>

#include "hgm_command.h"
#include "hgm_test_base.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {

namespace {
    std::vector<std::pair<int32_t, int32_t>> partId = {
        {-1, 0},
        {1, 1},
        {2, 2},
        {3, 0},
    };
    std::vector<std::pair<int32_t, int32_t>> partId = {
        {-1, 0},
        {0, -1},
        {1, 1},
        {2, 2},
        {3, 0},
        {0, -1},
    };
}
class HgmCommandTest : public HgmTestBase {
public:
    static void SetUpTestCase()
    {
        HgmTestBase::SetUpTestCase();
    }
    static void TearDownTestCase() {}
    void SetUp() {}
    void TearDown() {}
};

/**
 * @tc.name: GetXmlData
 * @tc.desc: Verify the result of GetXmlData function
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(HgmCommandTest, GetXmlData, Function | SmallTest | Level1)
{
    auto& instance = HgmCore::Instance();
    auto configData = instance.GetPolicyConfigData();
    auto visitor = instance.GetPolicyConfigVisitor();
    if (visitor == nullptr) {
        return;
    }
    EXPECT_EQ(visitor->GetXmlData(), configData);
}

/**
 * @tc.name: GetAceSceneDynamicSettingMap
 * @tc.desc: Verify the result of GetAceSceneDynamicSettingMap function
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(HgmCommandTest, GetAceSceneDynamicSettingMap, Function | SmallTest | Level1)
{
    int32_t maxSpeed = -1;
    auto& instance = HgmCore::Instance();
    auto visitor = instance.GetPolicyConfigVisitor();
    if (visitor == nullptr) {
        return;
    }
    auto dynamicSettingMap = visitor->GetAceSceneDynamicSettingMap("LTPO-DEFAULT");
    EXPECT_EQ(dynamicSettingMap["aaa"]["1"].min, 0);
    EXPECT_EQ(dynamicSettingMap["aaa"]["1"].max, maxSpeed);
    EXPECT_EQ(dynamicSettingMap["aaa"]["1"].preferred_fps, OLED_120_HZ);
}

/**
 * @tc.name: GetRefreshRateModeName
 * @tc.desc: Verify the result of GetRefreshRateModeName function
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(HgmCommandTest, GetRefreshRateModeName, Function | SmallTest | Level1)
{
    std::vector<std::pair<int32_t, int32_t>> testCase = {
        {-1, -1},
        {1, OLED_60_HZ},
        {2, OLED_120_HZ},
        {3, 0},
    };
    auto& instance = HgmCore::Instance();
    auto visitor = instance.GetPolicyConfigVisitor();
    if (visitor == nullptr) {
        return;
    }

    for (const auto& test : testCase) {
        EXPECT_EQ(visitor->GetRefreshRateModeName(test.first), test.second);
    }
}

/**
 * @tc.name: XmlModeId2SettingModeId
 * @tc.desc: Verify the result of XmlModeId2SettingModeId function
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(HgmCommandTest, XmlModeId2SettingModeId, Function | SmallTest | Level1)
{
    int32_t curRefreshRateMode = 0;
    auto& instance = HgmCore::Instance();
    auto visitor = instance.GetPolicyConfigVisitor();
    if (visitor == nullptr) {
        return;
    }

    for (const auto& id : partId) {
        curRefreshRateMode = visitor->XmlModeId2SettingModeId(id.first);
        EXPECT_EQ(curRefreshRateMode, id.second);
    }
}

/**
 * @tc.name: SetSettingModeId
 * @tc.desc: Verify the result of SetSettingModeId function
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(HgmCommandTest, SetSettingModeId, Function | SmallTest | Level1)
{
    int32_t settingModeId = 1;
    auto& instance = HgmCore::Instance();
    auto visitor = instance.GetPolicyConfigVisitor();
    if (visitor == nullptr) {
        return;
    }
    for (const auto& id : partId1) {
        visitor->SetSettingModeId(id.first);
        EXPECT_EQ(visitor->xmlModeId_, id.second);
    }
}

/**
 * @tc.name: ChangeScreen
 * @tc.desc: Verify the result of ChangeScreen function
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(HgmCommandTest, ChangeScreen, Function | SmallTest | Level1)
{
    auto& instance = HgmCore::Instance();
    auto visitor = instance.GetPolicyConfigVisitor();
    if (visitor == nullptr) {
        return;
    }
    visitor->ChangeScreen("LTPS-DEFAULT");
    EXPECT_EQ(visitor->screenConfigType_, "LTPS-DEFAULT");
}

/**
 * @tc.name: GetScreenSetting
 * @tc.desc: Verify the result of GetScreenSetting function
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(HgmCommandTest, GetScreenSetting, Function | SmallTest | Level1)
{
    int32_t settingModeId = 5;
    int32_t settingModeId1 = -1;
    auto& instance = HgmCore::Instance();
    auto visitor = instance.GetPolicyConfigVisitor();
    if (visitor == nullptr) {
        return;
    }
    EXPECT_TRUE(visitor->GetScreenSetting().strategy.empty());
    visitor->ChangeScreen("LTPO-DEFAULT");
    EXPECT_EQ(visitor->screenConfigType_, "LTPO-DEFAULT");
    visitor->SetSettingModeId(settingModeId);
    EXPECT_TRUE(visitor->GetScreenSetting().strategy.empty());
    visitor->SetSettingModeId(settingModeId1);
    visitor->xmlModeId_ = -1;
    EXPECT_TRUE(!visitor->GetScreenSetting().strategy.empty());
}

/**
 * @tc.name: GetAppStrategyConfig
 * @tc.desc: Verify the result of GetAppStrategyConfig function
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(HgmCommandTest, GetAppStrategyConfig, Function | SmallTest | Level1)
{
    int32_t appType = 111;
    int32_t appType1 = 222;
    int32_t appType2 = 333;
    auto& instance = HgmCore::Instance();
    auto visitor = instance.GetPolicyConfigVisitor();
    if (visitor == nullptr) {
        return;
    }
    PolicyConfigData::StrategyConfig settingStrategy;
    EXPECT_EQ(visitor->GetAppStrategyConfig("aaa", appType, settingStrategy), EXEC_SUCCESS);
    EXPECT_EQ(visitor->GetAppStrategyConfig("bbb", appType, settingStrategy), EXEC_SUCCESS);
    EXPECT_EQ(visitor->GetAppStrategyConfig("bbb", appType1, settingStrategy), EXEC_SUCCESS);
    EXPECT_EQ(visitor->GetAppStrategyConfig("bbb", appType2, settingStrategy), HGM_ERROR);
}

/**
 * @tc.name: GetGameNodeName
 * @tc.desc: Verify the result of GetGameNodeName function
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(HgmCommandTest, GetGameNodeName, Function | SmallTest | Level1)
{
    auto& instance = HgmCore::Instance();
    auto visitor = instance.GetPolicyConfigVisitor();
    if (visitor == nullptr) {
        return;
    }
    EXPECT_EQ(visitor->GetGameNodeName("bbb", "12"));
    EXPECT_EQ(visitor->GetGameNodeName("aaa", ""));
}
} // namespace Rosen
} // namespace OHOS
