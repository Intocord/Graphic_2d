/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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
#include <test_header.h>

#include "hgm_core.h"
#include "xml_parser.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class HgmXmlParserTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();

    static constexpr char config[] = "/sys_prod/etc/graphic/hgm_policy_config.xml";
    static constexpr char invalidConfig[] = "/sys_prod/etc/graphic/invalid_config.xml";

    const std::string testXmlContent = (R"(<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
        <!-- Copyright (c) 2023 Device Co., Ltd.
            Licensed under the Apache License, Version 2.0 (the "License");
            you may not use this file except in compliance with the License.
            You may obtain a copy of the License at

                http://www.apache.org/licenses/LICENSE-2.0

            Unless required by applicable law or agreed to in writing, software
            distributed under the License is distributed on an "AS IS" BASIS,
            WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
            See the License for the specific language governing permissions and
            limitations under the License.
        -->
        <HgmConfig version="1.0" xmlns:xi="http://www.w3.org/2001/XInclude">
        <Param name="default_refreshrate_mode" value="-1"/>
        <Params name="refresh_rate_4settings">
            <Setting name="-1" id="-1"/>
            <Setting name="60" id="1"/>
            <Setting name="120" id="2"/>
        </Params>
        <Params name="additional_touch_rate_config">
            <Strategy name="AceAnimato"/>
            <Strategy name="Other_SF"/>
            <Strategy name="oh_flutter_"/>
            <Strategy name="oh_rn_"/>
        </Params>
        <Params name="refreshRate_strategy_config">
            <Strategy name="8" min="60" max="120" dynamicMode="1"/>
            <Strategy name="12" min="120" max="120" dynamicMode="0"/>
            <Strategy name="13" min="30" max="45" dynamicMode="0"/>
            <Strategy name="14" min="60" max="120" dynamicMode="2"/>
            <Strategy name="16" min="60" max="120" dynamicMode="2" AceAnimato="0"/>
            <Strategy name="19" min="30" max="120" dynamicMode="2" Other_SF="0" AceAnimato="0" down="60"/>
            <Strategy name="20" min="30" max="120" dynamicMode="2" supportAS="2"/>
        </Params>
        <Params name="refreshRate_virtual_display_config" switch="1"></Params>
        <Params name="screen_strategy_config">
            <Strategy name="screen0_LTPO" type="LTPO-DEFAULT"/>
        </Params>
        <Params name="screen_config" type="LTPO-DEFAULT">
            <Setting id="-1" strategy="8">
            <Category name="LTPO_config">
                <Ltpo name="switch" value="1"/>
                <Ltpo name="maxTE" value="360"/>
                <Ltpo name="alignRate" value="120"/>
                <Ltpo name="pipelineOffsetPulseNum" value="6"/>
            </Category>
            <Category name="rs_animation_power_config">
                <Setting name="animation_energy_assurance_enable" value="true"/>
                <Setting name="animation_idle_fps" value="60"/>
                <Setting name="animation_idle_duration" value="2000"/>
            </Category>
            <Category name="ui_power_config">
                <Setting name="ui_animation" value="60"/>
                <Setting name="display_sync" value="60"/>
                <Setting name="ace_component" value="60"/>
                <Setting name="display_soloist" value="60"/>
            </Category>
            <Category name="component_power_config">
                <Setting name="SWIPER_FLING" value="60"/>
            </Category>
            <Category name="property_animation_dynamic_settings">
                <DynamicSettings name="translate">
                <SpeedThresholds name="1" min="0" max="-1" preferred_fps="60"/>
                </DynamicSettings>
                <DynamicSettings name="scale">
                <SpeedThresholds name="1" min="0" max="-1" preferred_fps="60"/>
                </DynamicSettings>
                <DynamicSettings name="rotation">
                <SpeedThresholds name="1" min="0" max="-1" preferred_fps="60"/>
                </DynamicSettings>
            </Category>
            <Category name="ace_scene_dynamic_settings">
                <DynamicSettings name="refresh_drag_scene">
                <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
                </DynamicSettings>
                <DynamicSettings name="swiper_drag_scene">
                <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
                </DynamicSettings>
                <DynamicSettings name="scrollable_drag_scene">
                <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
                </DynamicSettings>
                <DynamicSettings name="scrollBar_drag_scene">
                <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
                </DynamicSettings>
                <DynamicSettings name="split_drag_scene">
                <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
                </DynamicSettings>
                <DynamicSettings name="picker_drag_scene">
                <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
                </DynamicSettings>
                <DynamicSettings name="scrollable_multi_task_scene">
                <SpeedThresholds name="1" min="0" max="-1" preferred_fps="120"/>
                </DynamicSettings>
                <DynamicSettings name="translate">
                <SpeedThresholds name="1" min="0" max="-1" preferred_fps="60"/>
                </DynamicSettings>
            </Category>
            <Category name="small_size_property_animation_dynamic_settings" area="200" length="100">
                <DynamicSettings name="translate">
                <SpeedThresholds name="1" min="0" max="-1" preferred_fps="60"/>
                </DynamicSettings>
                <DynamicSettings name="scale">
                <SpeedThresholds name="1" min="0" max="-1" preferred_fps="60"/>
                </DynamicSettings>
                <DynamicSettings name="rotation">
                <SpeedThresholds name="1" min="0" max="-1" preferred_fps="60"/>
                </DynamicSettings>
            </Category>
            <Category name="scene_list">
                <Scene name="START_APP_ANIMATION" strategy="12" priority="1"/>
                <Scene name="BACK_APP_ANIMATION" strategy="12" priority="1"/>
                <Scene name="GALLERY_GRID_SCROLLBAR_SCROLL" strategy="13" priority="1"/>
                <Scene name="CAMERA_SETTING_VIEW" strategy="12" priority="1"/>
                <Scene name="CAMERA_TREASURE_BOX" strategy="12" priority="1"/>
                <Scene name="CAMERA_PHOTO_BROWSER" strategy="12" priority="1"/>
                <Scene name="UNLOCK_TO_ENTER_DESKTOP" strategy="12" priority="1"/>
                <Scene name="MULTIPLE_TASK" strategy="12" priority="1"/>
                <Scene name="BANNER_NOTIFICATION" strategy="12" priority="1"/>
                <Scene name="INTO_FLOAT_WINDOW" strategy="12" priority="1"/>
                <Scene name="INTO_FLOAT_WINDOW_WITH_BAR" strategy="12" priority="1"/>
                <Scene name="FLOAT_WINDOW_SCALE" strategy="12" priority="1"/>
                <Scene name="FLOAT_WINDOW_MOVE" strategy="12" priority="1"/>
                <Scene name="FLOAT_WINDOW_TO_FULL" strategy="12" priority="1"/>
                <Scene name="INTO_SPLIT_VIEW" strategy="12" priority="1"/>
                <Scene name="RECOVER_SPLIT_VIEW" strategy="12" priority="1"/>
            </Category>
            <Category name="game_scene_list">
                <Scene name="START_APP_ANIMATION" value="1"/>
                <Scene name="BACK_APP_ANIMATION" value="1"/>
                <Scene name="FOLLOW_HAND" value="1"/>
                <Scene name="S_DDN" value="1"/>
            </Category>
            <Category name="anco_scene_list">
                <Scene name="START_APP_ANIMATION" value="1"/>
                <Scene name="S_DDN" value="1"/>
                <Scene name="IME_SCENE" value="1"/>
            <Scene name="BANNER_NOTIFICATION" value="1"/>
            </Category>
            <Category name="app_list" multi_app_strategy="focus">
                <App name="com.aweme" strategy="19"/>
                <App name="com.settings" strategy="14"/>
                <App name="cn.cnrnetohos" strategy="16"/>
                <App name="com.hw" strategy="20" />
            </Category>
            <Category name="app_types">
                <App name="com.hw" strategy="20" />
            </Category>
            </Setting>
        </Params>
        <Params name="rs_video_frame_rate_vote_config" switch="1">
            <App name="com.xhs_hos" value="1"/>
            <App name="com.stage" value="1"/>
        </Params>
        <Params name="source_tuning_for_yuv420">
            <App name="com.video" value="2"/>
            <App name="com.videohm" value="2"/>
        </Params>
        </HgmConfig>)");
};

void HgmXmlParserTest::SetUpTestCase() {}
void HgmXmlParserTest::TearDownTestCase() {}
void HgmXmlParserTest::SetUp() {}
void HgmXmlParserTest::TearDown() {}

xmlDoc* StringToXmlDoc(const std::string& xmlContent)
{
    xmlDoc* docPtr = xmlReadMemory(xmlContent.c_str(), xmlContent.size(), nullptr, nullptr, 0);
    return docPtr;
}

/**
 * @tc.name: LoadConfiguration
 * @tc.desc: Verify the result of LoadConfiguration function
 * @tc.type: FUNC
 * @tc.require: I7DMS1
 */
HWTEST_F(HgmXmlParserTest, LoadConfiguration, Function | SmallTest | Level1)
{
    std::unique_ptr<XMLParser> parser = std::make_unique<XMLParser>();

    PART("CaseDescription") {
        STEP("1. get an xml parser") {
            STEP_ASSERT_NE(parser, nullptr);
        }
        STEP("2. check the result of configuration") {
            int32_t load = parser->LoadConfiguration(invalidConfig);
            STEP_ASSERT_EQ(load, static_cast<int32_t>(HgmErrCode::XML_FILE_LOAD_FAIL));
            STEP_ASSERT_EQ(parser->xmlDocument_, nullptr);
            STEP_ASSERT_EQ(parser->Parse(), static_cast<int32_t>(HgmErrCode::HGM_ERROR));
            STEP_ASSERT_EQ(parser->mParsedData_, nullptr);
            load = parser->LoadConfiguration(config);
            STEP_ASSERT_GE(load, 0);
            if (parser->mParsedData_ == nullptr) {
                return;
            }
            STEP_ASSERT_NE(parser->mParsedData_, nullptr);
            load = parser->LoadConfiguration(config);
            STEP_ASSERT_GE(load, 0);
        }
    }
}

/**
 * @tc.name: Parse
 * @tc.desc: Verify the result of parsing functions
 * @tc.type: FUNC
 * @tc.require: I7DMS1
 */
HWTEST_F(HgmXmlParserTest, Parse, Function | SmallTest | Level1)
{
    auto& hgmCore = HgmCore::Instance();
    std::unique_ptr<XMLParser> parser = std::make_unique<XMLParser>();
    parser->mParsedData_ = std::make_unique<PolicyConfigData>();
    ASSERT_NE(parser->mParsedData_, nullptr);
    parser->xmlDocument_ = StringToXmlDoc(testXmlContent);
    ASSERT_NE(parser->xmlDocument_, nullptr);
    parser->Parse();
    hgmCore.mPolicyConfigData_ = parser->GetParsedData();
    hgmCore.mParser_ = std::move(parser);
}

/**
 * @tc.name: StringToVector001
 * @tc.desc: Verify the result of StringToVector001 functions
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(HgmXmlParserTest, StringToVector001, Function | SmallTest | Level1)
{
    std::unique_ptr<XMLParser> parser = std::make_unique<XMLParser>();
    std::string emptyInput = "";
    std::vector<uint32_t> result = parser->StringToVector(emptyInput);
    EXPECT_TRUE(result.empty());
}

/**
 * @tc.name: StringToVector002
 * @tc.desc: Verify the result of StringToVector002 functions
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(HgmXmlParserTest, StringToVector002, Function | SmallTest | Level1)
{
    std::unique_ptr<XMLParser> parser = std::make_unique<XMLParser>();
    std::string spacesBetweenNumbersInput = "1 2   3  45 ";
    std::vector<uint32_t> expected = {1, 2, 3, 45};
    std::vector<uint32_t> result = parser->StringToVector(spacesBetweenNumbersInput);
    EXPECT_EQ(expected, result);
}

/**
 * @tc.name: StringToVector003
 * @tc.desc: Verify the result of StringToVector003 functions
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(HgmXmlParserTest, StringToVector003, Function | SmallTest | Level1)
{
    std::unique_ptr<XMLParser> parser = std::make_unique<XMLParser>();
    std::string invalidInput = "abc";
    std::vector<uint32_t> result = parser->StringToVector(invalidInput);
    EXPECT_TRUE(result.empty());
}

/**
 * @tc.name: IsNumber
 * @tc.desc: Verify the result of IsNumber function
 * @tc.type: FUNC
 * @tc.require: IBCFDD
 */
HWTEST_F(HgmXmlParserTest, IsNumber, Function | SmallTest | Level1)
{
    std::vector<std::pair<std::string, bool>> cases = {
        {"", false},
        {"123456789", false},
        {"a023", false},
        {"02a3", false},
        {"023a", false},
        {"123", true},
        {"-123", true},
        {"023", true},
        {"12345678", true}
    };
    for (const auto& [str, res] : cases) {
        EXPECT_EQ(XMLParser::IsNumber(str), res);
    }
}
} // namespace Rosen
} // namespace OHOS