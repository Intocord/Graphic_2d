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
#include <test_header.h>

#include "xml_parser_base.h"

#include "config_policy_utils.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class XmlParserBaseTest : public testing::Test {
public:
    XmlParserBaseTest()
    {
        emptyRootDoc = xmlNewDoc((const xmlChar*)"1.0");
        onlyRootDoc = xmlNewDoc((const xmlChar*)"1.0");
        xmlNodePtr root = xmlNewNode(NULL, (const xmlChar*)"root");
        xmlDocSetRootElement(onlyRootDoc, root);
    }
    
    ~XmlParserBaseTest()
    {
        xmlFreeDoc(emptyRootDoc);
        xmlFreeDoc(onlyRootDoc);
    }

    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();

    std::string graphicConfigPath = "etc/graphic/graphic_config.xml";
    std::string notExistConfigPath = "/sys_prod/etc/graphic/no_exist_config.xml";

    xmlDocPtr onlyRootDoc = nullptr;
    xmlDocPtr emptyRootDoc = nullptr;
    std::string dummyDocumentPath = "/sys_prod/etc/dummy/graphic_config.xml";
};

void XmlParserBaseTest::SetUpTestCase() {}
void XmlParserBaseTest::TearDownTestCase() {}
void XmlParserBaseTest::SetUp() {}
void XmlParserBaseTest::TearDown() {}

/**
 * @tc.name: LoadGraphicConfiguration
 * @tc.desc: Verify the result of LoadGraphicConfiguration function
 * @tc.type: FUNC
 * @tc.require: #IBIE4T
 */
HWTEST_F(XmlParserBaseTest, LoadGraphicConfiguration, Function | SmallTest | Level1)
{
    std::unique_ptr<XMLParserBase> parser = std::make_unique<XMLParserBase>();

    PART("CaseDescription") {
        STEP("1. get an graphic xml parser") {
            STEP_ASSERT_NE(parser, nullptr);
        }
        STEP("2. check the result of configuration") {
            int32_t load = parser->LoadGraphicConfiguration(notExistConfigPath); // config files not exists
            STEP_ASSERT_EQ(load, static_cast<int32_t>(PARSE_EXEC_SUCCESS));
            STEP_ASSERT_EQ(parser->xmlDocumentVec_.size(), 0);

            load = parser->LoadGraphicConfiguration(graphicConfigPath); // config files exists
            STEP_ASSERT_GE(load, static_cast<int32_t>(PARSE_EXEC_SUCCESS));
        }
    }
}

/**
 * @tc.name: Parse
 * @tc.desc: Verify the result of parsing functions
 * @tc.type: FUNC
 * @tc.require: #IBIE4T
 */
HWTEST_F(XmlParserBaseTest, Parse, Function | SmallTest | Level1)
{
    std::unique_ptr<XMLParserBase> parser = std::make_unique<XMLParserBase>();

    PART("CaseDescription") {
        STEP("1. get an graphic xml parser") {
            STEP_ASSERT_NE(parser, nullptr);
        }
        STEP("2. check the parse result") {
            int32_t parseRes = parser->ParseDocVec();
            STEP_ASSERT_EQ(parseRes, static_cast<int32_t>(PARSE_CFG_EMPTY_FAIL)); // empty xmlDocumentVec_

            parser->xmlDocumentVec_.push_back(static_cast<xmlDoc*>(emptyRootDoc));
            parser->xmlDocumentPathVec_.push_back(dummyDocumentPath);
            parseRes = parser->ParseDocVec();
            STEP_ASSERT_EQ(parseRes, static_cast<int32_t>(PARSE_GET_ROOT_FAIL)); // empty root
            
            parser->xmlDocumentVec_.clear();
            parser->xmlDocumentVec_.push_back(static_cast<xmlDoc*>(onlyRootDoc));
            parseRes = parser->ParseDocVec();
            STEP_ASSERT_EQ(parseRes, static_cast<int32_t>(PARSE_INTERNAL_FAIL)); // only root

            parser->xmlDocumentVec_.clear();
            parser->xmlDocumentPathVec_.clear();
            parser->LoadGraphicConfiguration(graphicConfigPath);
            int parseSuccess = parser->ParseDocVec();
            EXPECT_GE(parseSuccess, PARSE_EXEC_SUCCESS);
        }
    }
}
} // namespace Rosen
} // namespace OHOS