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

#include "single_frame_composition_param.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS {
namespace Rosen {

class SingleFrameCompositionParamTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void SingleFrameCompositionParamTest::SetUpTestCase() {}
void SingleFrameCompositionParamTest::TearDownTestCase() {}
void SingleFrameCompositionParamTest::SetUp() {}
void SingleFrameCompositionParamTest::TearDown() {}

/**
 * @tc.name: SetSingleFrameCompositionEnable
 * @tc.desc: Verify the SetSingleFrameCompositionEnable function
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(SingleFrameCompositionParamTest, SetSingleFrameCompositionEnable, Function | SmallTest | Level1)
{
    SingleFrameCompositionParam singleFrameCompositionParam;
    ASSERT_TRUE(singleFrameCompositionParam.isSingleFrameCompositionEnable_);
    singleFrameCompositionParam.SetSingleFrameCompositionEnable(false);
    ASSERT_FALSE(singleFrameCompositionParam.isSingleFrameCompositionEnable_);
}

/**
 * @tc.name: IsSingleFrameCompositionEnable
 * @tc.desc: Verify the IsSingleFrameCompositionEnable function
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(SingleFrameCompositionParamTest, IsSingleFrameCompositionEnable, Function | SmallTest | Level1)
{
    SingleFrameCompositionParam singleFrameCompositionParam;
    ASSERT_TRUE(singleFrameCompositionParam.IsSurfaceWatermarkEnable());
    singleFrameCompositionParam.isSingleFrameCompositionEnable_ = false;
    ASSERT_FALSE(singleFrameCompositionParam.IsSurfaceWatermarkEnable());
}
} // namespace Rosen
} // namespace OHOS