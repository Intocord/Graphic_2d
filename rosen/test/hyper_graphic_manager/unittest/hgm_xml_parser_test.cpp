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
    static constexpr char cotaConfig[] = "/sys_prod/etc/graphic/cota_config.xml";
    static constexpr int stringLogLength = 3700;
};

void HgmXmlParserTest::SetUpTestCase() {}
void HgmXmlParserTest::TearDownTestCase() {}
void HgmXmlParserTest::SetUp() {}
void HgmXmlParserTest::TearDown() {}

xmlNodePtr CreateXmlNode(const char* nodeName, std::map<std::string, std::string> propMap)
{
    xmlNodePtr node = xmlNewNode(NULL, (const xmlChar*)nodeName);
    if (node == nullptr) {
        return node;
    }
    for (auto prop : propMap) {
        xmlSetProp(node, (const xmlChar*)prop.first.c_str(), (const xmlChar*)prop.second.c_str());
    }
    return node;
}

xmlDocPtr StringToXmlDoc(const std::string& xmlContent)
{
    xmlDocPtr docPtr = xmlReadMemory(xmlContent.c_str(), xmlContent.size(), nullptr, nullptr, 0);
    return docPtr;
}

void LogXmlDoc(xmlDocPtr docPtr)
{
    if (docPtr == nullptr) {
        return;
    }
    xmlChar* xmlBuffer;
    int bufferSize;
    xmlDocDumpFormatMemory(docPtr, &xmlBuffer, &bufferSize, 1);
    std::string xmlContentStr((char *)xmlBuffer);
    xmlFree(xmlBuffer);
    int i = 0;
    while (i < xmlContentStr.size()) {
        HGM_LOGI("XMLParser LogXmlDoc %{public}s", xmlContentStr.substr(i, stringLogLength).c_str());
        i = i + stringLogLength
    }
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
            int32_t load = parser->LoadConfiguration(invalidConfig, cotaConfig);
            STEP_ASSERT_EQ(load, static_cast<int32_t>(HgmErrCode::XML_FILE_LOAD_FAIL));
            STEP_ASSERT_EQ(parser->xmlDocument_, nullptr);
            STEP_ASSERT_EQ(parser->Parse(), static_cast<int32_t>(HgmErrCode::HGM_ERROR));
            STEP_ASSERT_EQ(parser->mParsedData_, nullptr);
            load = parser->LoadConfiguration(config, cotaConfig);
            STEP_ASSERT_GE(load, 0);
            STEP_ASSERT_NE(parser->mParsedData_, nullptr);
            load = parser->LoadConfiguration(config, cotaConfig);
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
    std::unique_ptr<XMLParser> parser = std::make_unique<XMLParser>();
    int32_t load = parser->LoadConfiguration(config, cotaConfig);
    EXPECT_GE(load, EXEC_SUCCESS);
    parser->Parse();
    parser->GetParsedData();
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

/**
 * @tc.name: IsSameNodes
 * @tc.desc: Verify the result of IsSameNodes function
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(HgmXmlParserTest, IsSameNodes, Function | SmallTest | Level1)
{
    std::unique_ptr<XMLParser> parser = std::make_unique<XMLParser>();
    xmlNodePtr node1 = CreateXmlNode("Param", {{"name", "default_mode"}, {"value", "1"}});
    xmlNodePtr node2 = CreateXmlNode("Param", {{"name", "default_mode"}, {"value", "1"}});
    xmlNodePtr node3 = CreateXmlNode("Params", {{"name", "default_mode"}, {"value", "1"}});
    xmlNodePtr node4 = CreateXmlNode("Setting", {{"name", "-1"}, {"id", "-1"}});
    xmlNodePtr node5 = CreateXmlNode("Setting", {{"name", "-1"}, {"id", "1"}});
    xmlNodePtr node6 = CreateXmlNode("Setting", {{"name", "1"}, {"id", "-1"}});
    xmlNodePtr node7 = CreateXmlNode("Setting", {{"id", "-1"}, {"Strategy", "8"}});
    xmlNodePtr node8 = CreateXmlNode("Setting", {{"id", "-1"}, {"Strategy", "9"}});
    xmlNodePtr node9 = CreateXmlNode("Setting", {{"id", "1"}, {"Strategy", "9"}});
    xmlNodePtr node10 = CreateXmlNode("Parames", {{"name", "screen_config"}, {"type", "LTPO-DEFAULT"}});
    xmlNodePtr node11 = CreateXmlNode("Parames", {{"name", "screen_config"}, {"type", "LTPO-DEFAULT"}});
    xmlNodePtr node12 = CreateXmlNode("Parames", {{"name", "screen_config"}, {"type", "LTPO-DEFAULT2"}});
    xmlNodePtr node13 = CreateXmlNode("Parames", {{"test", "screen_config"}, {"type", "LTPO-DEFAULT"}});
    xmlNodePtr node14 = CreateXmlNode("Parames", {{"test", "screen_config"}, {"type", "LTPO-DEFAULT"}});
    EXPECT_EQ(parser->IsSameNodes(node1, nullptr), false);
    EXPECT_EQ(parser->IsSameNodes(nullptr, node1), false);
    EXPECT_EQ(parser->IsSameNodes(nullptr, nullptr), false);
    EXPECT_EQ(parser->IsSameNodes(node1, node2), true);
    EXPECT_EQ(parser->IsSameNodes(node1, node3), false);
    EXPECT_EQ(parser->IsSameNodes(node4, node5), true);
    EXPECT_EQ(parser->IsSameNodes(node4, node6), false);
    EXPECT_EQ(parser->IsSameNodes(node4, node7), false);
    EXPECT_EQ(parser->IsSameNodes(node7, node8), true);
    EXPECT_EQ(parser->IsSameNodes(node8, node9), false);
    EXPECT_EQ(parser->IsSameNodes(node10, node11), true);
    EXPECT_EQ(parser->IsSameNodes(node11, node12), false);
    EXPECT_EQ(parser->IsSameNodes(node13, node14), false);

    EXPECT_EQ(parser->MergeXmlNodes(node1, nullptr, false), false); // src nullptr
    EXPECT_EQ(parser->MergeXmlNodes(nullptr, node1, false), false); // dest nullptr
    EXPECT_EQ(parser->MergeXmlNodes(nullptr, nullptr, false), false); // all nullptr
    EXPECT_EQ(parser->MergeXmlNodes(node1, node2, true), true); // src no child
    xmlAddChild(node1, node13);
    xmlAddChild(node2, node14);
    EXPECT_EQ(parser->MergeXmlNodes(node1, node2, true), false); // src no id and name
    xmlAddChild(node4, node7);
    xmlAddChild(node5, node8);
    xmlAddChild(node8, node10);
    EXPECT_EQ(parser->MergeXmlNodes(node4, node5, true), true);

    xmlChar *propId = xmlGetProp(node9, (const xmlChar *)"id");
    EXPECT_NE(propId, nullptr);
    parser->HgmXmlFree(propId);
    EXPECT_EQ(propId, nullptr);

    xmlFreeNode(node14);
    xmlFreeNode(node13);
    xmlFreeNode(node12);
    xmlFreeNode(node11);
    xmlFreeNode(node10);
    xmlFreeNode(node9);
    xmlFreeNode(node8);
    xmlFreeNode(node7);
    xmlFreeNode(node6);
    xmlFreeNode(node5);
    xmlFreeNode(node4);
    xmlFreeNode(node3);
    xmlFreeNode(node2);
    xmlFreeNode(node1);
}

/**
 * @tc.name: MergeXmlDocs
 * @tc.desc: Verify the result of MergeXmlDocs function
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(HgmXmlParserTest, MergeXmlDocs, Function | SmallTest | Level1)
{
    std::string destXmlContent = (R"(<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
                                <!-- Copyright (c) 2025 Huawei Device Co., Ltd.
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
                                    <Param name="default_mode" value="-1"/>
                                    <Params name="strategy_4settings">
                                        <Setting name="-1" id="-1">
                                        <Setting name="-2" id="1">
                                        <Setting name="-4" id="2">
                                    </Params>
                                    <Params name="r_strategy_config">
                                        <Strategy name="1" min="1" max="2" dynamicMode="0"/>
                                        <Strategy name="2" min="3" max="4" dynamicMode="0"/>
                                        <Strategy name="3" min="5" max="6" dynamicMode="1"/>
                                        <Strategy name="4" min="100" max="1000" dynamicMode="1"/>
                                        <Strategy name="5" min="200" max="2000" dynamicMode="1"/>
                                        <Strategy name="6" min="300" max="3000" dynamicMode="1"/>
                                        <Strategy name="7" min="400" max="4000" dynamicMode="1"/>
                                    </Params>
                                    <Params name="s_strategy_config">
                                        <Strategy name="AAAAA" type="AAAAA"/>
                                        <Strategy name="BBBBB" type="BBBBB"/>
                                    </Params>
                                    <Params name="screen_config" type="AAAAA">
                                        <Setting id="-1" strategy="2">
                                            <Category name="xxxx_config1">
                                                <xxxx_config name="AAAAA" value="0"/>
                                                <xxxx_config name="AAAAA" value="360"/>
                                            </Category>
                                            <Category name="xxxx_config2">
                                                <DynamicSettings name="AAAAA">
                                                    <SpeedThresholds name="1" min="1000" max="10000" preferred_value="1000"/>
                                                    <SpeedThresholds name="2" min="900" max="1000" preferred_value="2000"/>
                                                    <SpeedThresholds name="3" min="0" max="900" preferred_value="3000"/>
                                                </DynamicSettings>
                                                <DynamicSettings name="BBBBB">
                                                </DynamicSettings>
                                            </Category>
                                            <Category name="xxxx_config3" multi_strategy="AAAA">
                                                <App name="1" strategy="1000"/>
                                                <App name="2" strategy="2000"/>
                                            </Category>
                                        </Setting>
                                        <Setting id="1" strategy="3">
                                        </Setting>
                                        <Setting id="2" strategy="4">
                                        </Setting>
                                    </Params>
                                    <Params name="screen_config" type="BBBBB">
                                        <Setting id="-1" strategy="5">
                                        </Setting>
                                        <Setting id="1" strategy="6">
                                        </Setting>
                                        <Setting id="2" strategy="7">
                                        </Setting>
                                    </Params>
                                </HgmConfig>)");
    std::string srcXmlContent = (R"(<XmlConfig>
                                        <HgmConfig>
                                            <Param name="default_mode" value="0"/>
                                            <Params name="strategy_4settings">
                                                <Setting name="-3" id="2">
                                                <Setting name="-4" id="3">
                                            </Params>
                                            <Params name="r_strategy_config">
                                                <Strategy name="1" min="2" max="2" dynamicMode="0"/>
                                                <Strategy name="2" min="3" max="3" dynamicMode="0"/>
                                                <Strategy name="3" min="5" max="6" dynamicMode="0"/>
                                                <Strategy name="4" min="10" max="100" dynamicMode="0"/>
                                                <Strategy name="8" min="500" max="5000" dynamicMode="1"/>
                                            </Params>
                                            <Params name="s_strategy_config">
                                                <Strategy name="AAAAA" type="AAAAA"/>
                                                <Strategy name="BBBBB" type="BBBBB"/>
                                                <Strategy name="CCCCC" type="CCCCC"/>
                                            </Params>
                                            <Params name="screen_config" type="AAAAA">
                                                <Setting id="-1" strategy="2">
                                                    <Category name="xxxx_config1">
                                                        <xxxx_config name="AAAAA" value="20"/>
                                                        <xxxx_config name="CCCCC" value="360"/>
                                                    </Category>
                                                    <Category name="xxxx_config2">
                                                        <DynamicSettings name="AAAAA">
                                                            <SpeedThresholds name="2" min="10000" max="20000" preferred_value="20000"/>
                                                            <SpeedThresholds name="4" min="0" max="900" preferred_value="3000"/>
                                                        </DynamicSettings>
                                                        <DynamicSettings name="BBBBB">
                                                            <SpeedThresholds name="1" min="1000" max="1000" preferred_value="1000"/>
                                                        </DynamicSettings>
                                                        <DynamicSettings name="CCCCC">
                                                            <SpeedThresholds name="1" min="1000" max="1000" preferred_value="1000"/>
                                                        </DynamicSettings>
                                                    </Category>
                                                    <Category name="xxxx_config3">
                                                        <App name="1" strategy="3000"/>
                                                        <App name="3" strategy="2000"/>
                                                    </Category>
                                                </Setting>
                                                <Setting id="1" strategy="4">
                                                </Setting>
                                                <Setting id="3" strategy="3">
                                                </Setting>
                                            </Params>
                                            <Params name="screen_config" type="BBBBB">
                                                <Setting id="-1" strategy="2">
                                                    <Category name="xxxx_config1">
                                                        <xxxx_config name="AAAAA" value="20"/>
                                                    </Category>
                                                    <Category name="xxxx_config2">
                                                        <DynamicSettings name="AAAAA">
                                                            <SpeedThresholds name="1" min="1000" max="10000" preferred_value="1000"/>
                                                        </DynamicSettings>
                                                        <DynamicSettings name="BBBBB">
                                                        </DynamicSettings>
                                                    </Category>
                                                    <Category name="xxxx_config3" multi_strategy="focus">
                                                    </Category>
                                                </Setting>
                                                <Setting id="2" strategy="4">
                                                </Setting>
                                            </Params>
                                            <Params name="screen_config" type="AAAA">
                                                <Setting id="-1" strategy="5">
                                                </Setting>
                                                <Setting id="1" strategy="6">
                                                </Setting>
                                                <Setting id="2" strategy="7">
                                                </Setting>
                                            </Params>
                                        </HgmConfig>
                                    </XmlConfig>)");
    std::string srcXmlContentNoIdAndName = (R"(<XmlConfig>
                                                <HgmConfig>
                                                    <Param name="default_mode" value="0"/>
                                                    <Params name="strategy_4settings">
                                                        <Setting value="-3" type="2">
                                                    </Params>
                                                </HgmConfig>
                                            </XmlConfig>)");
    std::string srcXmlContentNoHgm = (R"(<XmlConfig></XmlConfig>)");
    std::string srcXmlContentWrong = ("HgmConfig");

    std::unique_ptr<XMLParser> parser = std::make_unique<XMLParser>();
    xmlDocPtr tempXmlDocument = parser->xmlDocument_;

    parser->xmlDocument_ = StringToXmlDoc(destXmlContent);
    EXPECT_NE(parser->xmlDocument_, nullptr);
    xmlDocPtr cotaNoIdAndNameDocPtr = StringToXmlDoc(srcXmlContentNoIdAndName);
    EXPECT_NE(cotaNoIdAndNameDocPtr, nullptr);
    EXPECT_EQ(parser->MergeXmlDocs(config, cotaNoIdAndNameDocPtr), HGM_ERROR);
    EXPECT_EQ(parser->MergeXmlDocs(invalidConfig, cotaNoIdAndNameDocPtr), XML_FILE_LOAD_FAIL);
    parser->HgmXmlFreeDoc(cotaNoIdAndNameDocPtr);

    parser->HgmXmlFreeDoc(parser->xmlDocument_);
    EXPECT_EQ(parser->xmlDocument_, nullptr);
    xmlDocPtr cotaDocPtr = StringToXmlDoc(srcXmlContent);
    EXPECT_NE(cotaDocPtr, nullptr);
    EXPECT_EQ(parser->MergeXmlDocs(config, cotaDocPtr), HGM_ERROR);
    parser->xmlDocument_ = StringToXmlDoc(destXmlContent);
    EXPECT_NE(parser->xmlDocument_, nullptr);
    EXPECT_EQ(parser->MergeXmlDocs(config, cotaDocPtr), EXEC_SUCCESS);
    LogXmlDoc(parser->xmlDocument_);
    parser->HgmXmlFreeDoc(cotaDocPtr);

    parser->HgmXmlFreeDoc(parser->xmlDocument_);
    parser->xmlDocument_ = StringToXmlDoc(destXmlContent);
    EXPECT_NE(parser->xmlDocument_, nullptr);
    xmlDocPtr cotaNoHgmDocPtr = StringToXmlDoc(srcXmlContentNoHgm);
    EXPECT_NE(cotaNoHgmDocPtr, nullptr);
    EXPECT_EQ(parser->MergeXmlDocs(config, cotaNoHgmDocPtr), HGM_ERROR);
    parser->HgmXmlFreeDoc(cotaNoHgmDocPtr);

    parser->HgmXmlFreeDoc(parser->xmlDocument_);
    xmlDocPtr cotaWrongHgmDocPtr = StringToXmlDoc(srcXmlContentWrong);
    EXPECT_EQ(cotaWrongHgmDocPtr, nullptr);
    EXPECT_EQ(parser->MergeXmlDocs(config, cotaWrongHgmDocPtr), HGM_ERROR);
    parser->xmlDocument_ = StringToXmlDoc(destXmlContent);
    EXPECT_NE(parser->xmlDocument_, nullptr);
    EXPECT_EQ(parser->MergeXmlDocs(config, cotaWrongHgmDocPtr), HGM_ERROR);

    parser->HgmXmlFreeDoc(parser->xmlDocument_);
    parser->HgmXmlFreeDoc(cotaDocPtr);
    parser->HgmXmlFreeDoc(cotaNoIdAndNameDocPtr);
    parser->HgmXmlFreeDoc(cotaNoHgmDocPtr);
    parser->HgmXmlFreeDoc(cotaWrongHgmDocPtr);
    parser->xmlDocument_ = tempXmlDocument;
    tempXmlDocument = nullptr;
}
} // namespace Rosen
} // namespace OHOS