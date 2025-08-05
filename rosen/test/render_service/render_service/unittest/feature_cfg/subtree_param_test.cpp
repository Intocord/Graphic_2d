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

#include "subtree_param.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS {
namespace Rosen {

class SubtreeParamTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void SubtreeParamTest::SetUpTestCase() {}
void SubtreeParamTest::TearDownTestCase() {}
void SubtreeParamTest::SetUp() {}
void SubtreeParamTest::TearDown() {}

/**
 * @tc.name: SetSubtreeEnable
 * @tc.desc: Verify the SetSubtreeEnable function
 * @tc.type: FUNC
 * @tc.require: #IBOKAG
 */
HWTEST_F(SubtreeParamTest, SetSubtreeEnable, Function | SmallTest | Level1)
{
    SubtreeParam::SetSubtreeEnable(true);
    ASSERT_EQ(SubtreeParam::GetSubtreeEnable(), true);

    SubtreeParam::SetRBPolicyEnabled(true);
    ASSERT_EQ(SubtreeParam::GetRBPolicyEnabled(), true);

    SubtreeParam::SetMultiWinPolicyEnabled(true);
    ASSERT_EQ(SubtreeParam::GetMultiWinPolicyEnabled(), true);

    SubtreeParam::SetMutliWinSurfaceNum(100);
    ASSERT_EQ(SubtreeParam::GetMutliWinSurfaceNum(), 100);

    SubtreeParam::SetRBChildrenWeight(200);
    ASSERT_EQ(SubtreeParam::GetRBChildrenWeight(), 200);

    SubtreeParam::SetRBSubtreeWeight(300);
    ASSERT_EQ(SubtreeParam::GetRBSubtreeWeight(), 300);

    SubtreeParam::SetSubtreeScene("test", "1");
    ASSERT_EQ(SubtreeParam::GetSubtreeScene()["test"], "1");
}
} // namespace Rosen
} // namespace OHOS