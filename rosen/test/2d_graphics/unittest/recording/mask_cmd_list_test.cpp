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

#include "gtest/gtest.h"

#include "recording/mask_cmd_list.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace Drawing {
class MaskCmdListTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void MaskCmdListTest::SetUpTestCase() {}
void MaskCmdListTest::TearDownTestCase() {}
void MaskCmdListTest::SetUp() {}
void MaskCmdListTest::TearDown() {}

/**
 * @tc.name: MaskCmdList001
 * @tc.desc: Test the BuildFromData function.
 * @tc.type: FUNC
 * @tc.require: IAKWZL
 */
HWTEST_F(MaskCmdListTest, MaskCmdList001, TestSize.Level1)
{
    auto cmdList = std::make_shared<MaskCmdList>();
    int array[] = { 1, 2, 3, 4, 5 };
    size_t arraySize = sizeof(array) / sizeof(array[0]);
    CmdListData data;
    data.first = static_cast<const void*>(array);
    data.second = arraySize;
    ASSERT_TRUE(cmdList->CreateFromData(data, true));
    ASSERT_TRUE(cmdList->CreateFromData(data, false));
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS