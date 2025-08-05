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
#include "subtree_param_parse.h"

#include "graphic_feature_param_manager.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class SubtreeParamParseTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void SubtreeParamParseTest::SetUpTestCase() {}
void SubtreeParamParseTest::TearDownTestCase() {}
void SubtreeParamParseTest::SetUp() {}
void SubtreeParamParseTest::TearDown() {}

/**
 * @tc.name: ParseFeatureParamTest
 * @tc.desc: Test ParseFeatureParam
 * @tc.type: FUNC
 * @tc.require: #IBEL7U
 */
HWTEST_F(SubtreeParamParseTest, ParseFeatureParamTest, TestSize.Level1)
{
    SubtreeParamParse SubtreeParamParse;
    FeatureParamMapType paramMapType;

    GraphicFeatureParamManager::GetInstance().Init();

    auto subtreeParam = std::static_pointer_cast<SubtreeParam>(
        GraphicFeatureParamManager::GetInstance().GetFeatureParam(FEATURE_CONFIGS[SUBTREE]));

    bool subtreeenable = subtreeParam->GetSubtreeEnable();
    std::cout << "DFX:Subtree Parallel GetSubtreeEnable:" <<  subtreeenable << std::endl;

    bool subtree_rb_enable =  subtreeParam->GetRBPolicyEnabled();
    std::cout << "DFX:Subtree Parallel GetRBPolicyEnabled:" <<  subtree_rb_enable << std::endl;

    bool subtree_multiwin_enable = subtreeParam->GetMultiWinPolicyEnabled();
    std::cout << "DFX:Subtree Parallel GetMultiWinPolicyEnabled:" <<  subtree_multiwin_enable << std::endl;

    int multiwin_surface_num =  subtreeParam->GetMutliWinSurfaceNum();
    std::cout << "DFX:Subtree Parallel GetMutliWinSurfaceNum:" <<  multiwin_surface_num << std::endl;

    int subtree_child_weight = subtreeParam->GetRBChildrenWeight();
    std::cout << "DFX:Subtree Parallel GetRBChildrenWeight:" <<  subtree_child_weight << std::endl;

    int subtree_rb_weight = subtreeParam->GetRBSubtreeWeight();
    std::cout << "DFX:Subtree Parallel GetRBSubtreeWeight:" <<  subtree_rb_weight << std::endl;

    std::unordered_map<std::string, std::string> subtreeScene = subtreeParam->GetSubtreeScene();
    
    for (auto& pair : subtreeScene) {
        std::cout << "DFX:Subtree Parallel subtreeScene:" <<  pair.first << ":" << pair.second  << std::endl;
    }
    EXPECT_NE(subtreeParam, nullptr);
}

/**
 * @tc.name: ParseFeatureParamTest
 * @tc.desc: Test ParseFeatureParam
 * @tc.type: FUNC
 * @tc.require: issue#IBZZ8D
 */
HWTEST_F(SubtreeParamParseTest, ParseFeatureParamTest001, TestSize.Level1)
{
    SubtreeParamParse paramParse;  
    FeatureParamMapType paramMapType;
    xmlNode node;
    auto res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(res, ParseErrCode::PARSE_GET_CHILD_FAIL);

    xmlNode childNode;
    childNode.type = xmlElementType::XML_ATTRIBUTE_NODE;
    node.xmlChildrenNode = &childNode;
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(res, ParseErrCode::PARSE_EXEC_SUCCESS);

    xmlNode nextNode;
    nextNode.type = xmlElementType::XML_ELEMENT_NODE;
    string name = "FeatureSwitch";
    nextNode.name = reinterpret_cast<const xmlChar*>(name.c_str());
    node.xmlChildrenNode->next = &nextNode;
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(res, ParseErrCode::PARSE_EXEC_SUCCESS);

    xmlSetProp(&nextNode, (const xmlChar*)("name"), (const xmlChar*)("SubtreeEnabled"));
    xmlSetProp(&nextNode, (const xmlChar*)("value"), (const xmlChar*)("true"));
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(SubtreeParam::GetSubtreeEnable(), true);

    xmlSetProp(&nextNode, (const xmlChar*)("name"), (const xmlChar*)("MutliWinPolicyEnabled"));
    xmlSetProp(&nextNode, (const xmlChar*)("value"), (const xmlChar*)("true"));
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(SubtreeParam::GetMultiWinPolicyEnabled(), true);

    xmlSetProp(&nextNode, (const xmlChar*)("name"), (const xmlChar*)("RBPolicyEnabled"));
    xmlSetProp(&nextNode, (const xmlChar*)("value"), (const xmlChar*)("true"));
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(SubtreeParam::GetRBPolicyEnabled(), true);

    xmlSetProp(&nextNode, (const xmlChar*)("name"), (const xmlChar*)("UnknownName"));
    xmlSetProp(&nextNode, (const xmlChar*)("value"), (const xmlChar*)("false"));
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(res, ParseErrCode::PARSE_EXEC_SUCCESS);
}

/**
 * @tc.name: ParseFeatureParamTest
 * @tc.desc: Test ParseFeatureParam
 * @tc.type: FUNC
 * @tc.require: issue#IBZZ8D
 */
HWTEST_F(SubtreeParamParseTest, ParseFeatureParamTest002, TestSize.Level1)
{
    SubtreeParamParse paramParse;  
    FeatureParamMapType paramMapType;
    xmlNode node;
    auto res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(res, ParseErrCode::PARSE_GET_CHILD_FAIL);

    xmlNode childNode;
    childNode.type = xmlElementType::XML_ATTRIBUTE_NODE;
    node.xmlChildrenNode = &childNode;
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(res, ParseErrCode::PARSE_EXEC_SUCCESS);

    xmlNode nextNode;
    nextNode.type = xmlElementType::XML_ELEMENT_NODE;
    string name = "FeatureSingleParam";
    nextNode.name = reinterpret_cast<const xmlChar*>(name.c_str());
    node.xmlChildrenNode = &nextNode;
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(res, ParseErrCode::PARSE_INTERNAL_FAIL);

    xmlSetProp(&nextNode, (const xmlChar*)("name"), (const xmlChar*)("IsNotNumber"));
    xmlSetProp(&nextNode, (const xmlChar*)("value"), (const xmlChar*)("false"));
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(res, ParseErrCode::PARSE_INTERNAL_FAIL);

    xmlSetProp(&nextNode, (const xmlChar*)("name"), (const xmlChar*)("MutliWinPolicySurfaceNumber"));
    xmlSetProp(&nextNode, (const xmlChar*)("value"), (const xmlChar*)("2"));
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(SubtreeParam::GetMutliWinSurfaceNum(), 2);

    xmlSetProp(&nextNode, (const xmlChar*)("name"), (const xmlChar*)("RBPolicyChildrenWeight"));
    xmlSetProp(&nextNode, (const xmlChar*)("value"), (const xmlChar*)("4"));
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(SubtreeParam::GetRBChildrenWeight(), 4);

    xmlSetProp(&nextNode, (const xmlChar*)("name"), (const xmlChar*)("RBPolicySubtreeWeight"));
    xmlSetProp(&nextNode, (const xmlChar*)("value"), (const xmlChar*)("100"));
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(SubtreeParam::GetRBSubtreeWeight(), 100);

    xmlSetProp(&nextNode, (const xmlChar*)("name"), (const xmlChar*)("UnknownName"));
    xmlSetProp(&nextNode, (const xmlChar*)("value"), (const xmlChar*)("1"));
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(res, ParseErrCode::PARSE_INTERNAL_FAIL);
}

/**
 * @tc.name: ParseFeatureParamTest
 * @tc.desc: Test ParseFeatureParam
 * @tc.type: FUNC
 * @tc.require: issue#IBZZ8D
 */
HWTEST_F(SubtreeParamParseTest, ParseFeatureParamTest003, TestSize.Level1)
{
    SubtreeParamParse paramParse;  
    FeatureParamMapType paramMapType;
    xmlNode node;
    auto res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(res, ParseErrCode::PARSE_GET_CHILD_FAIL);

    xmlNode attributeNode;
    attributeNode.type = xmlElementType::XML_ATTRIBUTE_NODE;
    node.xmlChildrenNode = &attributeNode;
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(res, ParseErrCode::PARSE_EXEC_SUCCESS);

    xmlNode childNode;
    childNode.type = xmlElementType::XML_ELEMENT_NODE;
    string name = "FeatureMultiParam";
    childNode.name = reinterpret_cast<const xmlChar*>(name.c_str());
    node.xmlChildrenNode = &childNode;
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(res, ParseErrCode::PARSE_INTERNAL_FAIL);

    xmlNode childNode1;
    childNode1.type = xmlElementType::XML_ELEMENT_NODE;
    childNode1.name = reinterpret_cast<const xmlChar*>("SubtreeEnableScene");
    xmlSetProp(&childNode1, (const xmlChar*)("name"), (const xmlChar*)("IsNotNumber"));
    xmlSetProp(&childNode1, (const xmlChar*)("value"), (const xmlChar*)("false"));
    childNode.xmlChildrenNode = &childNode1;
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(res, ParseErrCode::PARSE_INTERNAL_FAIL);

    childNode1.type = xmlElementType::XML_ATTRIBUTE_NODE;
    childNode1.name = reinterpret_cast<const xmlChar*>("SubtreeEnableScene");
    xmlSetProp(&childNode1, (const xmlChar*)("name"), (const xmlChar*)("NoElementNode"));
    xmlSetProp(&childNode1, (const xmlChar*)("value"), (const xmlChar*)("1"));
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(res, ParseErrCode::PARSE_EXEC_SUCCESS);

    childNode1.type = xmlElementType::XML_ELEMENT_NODE;
    childNode1.name = reinterpret_cast<const xmlChar*>("SubtreeEnableScene");
    std::cout << childNode1.name << std::endl;
    xmlSetProp(&childNode1, (const xmlChar*)("name"), (const xmlChar*)("test"));
    xmlSetProp(&childNode1, (const xmlChar*)("value"), (const xmlChar*)("1"));
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_NE(SubtreeParam::GetSubtreeScene()["test"], "1");

    xmlSetProp(&childNode, (const xmlChar*)("name"), (const xmlChar*)("SubtreeEnableScene"));
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(SubtreeParam::GetSubtreeScene()["test"], "1");
}

/**
 * @tc.name: ParseFeatureParamTest
 * @tc.desc: Test ParseFeatureParam
 * @tc.type: FUNC
 * @tc.require: issue#IBZZ8D
 */
HWTEST_F(SubtreeParamParseTest, ParseFeatureParamTest004, TestSize.Level1)
{
    SubtreeParamParse paramParse;  
    FeatureParamMapType paramMapType;
    xmlNode node;
    auto res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(res, ParseErrCode::PARSE_GET_CHILD_FAIL);

    xmlNode childNode;
    childNode.type = xmlElementType::XML_ATTRIBUTE_NODE;
    node.xmlChildrenNode = &childNode;
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(res, ParseErrCode::PARSE_EXEC_SUCCESS);

    xmlNode nextNode;
    nextNode.type = xmlElementType::XML_ELEMENT_NODE;
    string name = "FeatureUnknownParam";
    nextNode.name = reinterpret_cast<const xmlChar*>(name.c_str());
    node.xmlChildrenNode = &nextNode;
    res = paramParse.ParseFeatureParam(paramMapType, node);
    ASSERT_EQ(res, ParseErrCode::PARSE_EXEC_SUCCESS);
}
}