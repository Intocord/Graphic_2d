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
#include "rs_test_util.h"
#include "pipeline/rs_pointer_drawing_manager.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
constexpr RSPointerDrawingManager::BoundParam BOUNDTEMP = {1.0f, 2.0f, 3.0f, 4.0f};
class RSPointerDrawingManagerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSPointerDrawingManagerTest::SetUpTestCase() {}
void RSPointerDrawingManagerTest::TearDownTestCase() {}
void RSPointerDrawingManagerTest::SetUp() {}
void RSPointerDrawingManagerTest::TearDown() {}

/**
 * @tc.name: SetIsPointerEnableHwcTest
 * @tc.desc: Test SetIsPointerEnableHwc and GetIsPointerEnableHwc
 * @tc.type: FUNC
 * @tc.require: issueIAY2PW
 */
HWTEST_F(RSPointerDrawingManagerTest, SetIsPointerEnableHwcTest, TestSize.Level1)
{
    RSPointerDrawingManager::Instance().SetIsPointerEnableHwc(true);
    EXPECT_EQ(RSPointerDrawingManager::Instance().GetIsPointerEnableHwc(), true);
    RSPointerDrawingManager::Instance().SetIsPointerEnableHwc(false);
    EXPECT_EQ(RSPointerDrawingManager::Instance().GetIsPointerEnableHwc(), false);
}

/**
 * @tc.name: SetIsPointerCanSkipFrameTest
 * @tc.desc: Test SetIsPointerCanSkipFrame, GetIsPointerCanSkipFrame and IsPointerCanSkipFrameCompareChange
 * @tc.type: FUNC
 * @tc.require: issueIAY2PW
 */
HWTEST_F(RSPointerDrawingManagerTest, SetIsPointerCanSkipFrameTest, TestSize.Level1)
{
    RSPointerDrawingManager::Instance().SetIsPointerCanSkipFrame(true);
    EXPECT_EQ(RSPointerDrawingManager::Instance().GetIsPointerCanSkipFrame(), true);
    RSPointerDrawingManager::Instance().SetIsPointerCanSkipFrame(false);
    EXPECT_EQ(RSPointerDrawingManager::Instance().GetIsPointerCanSkipFrame(), false);
    RSPointerDrawingManager::Instance().IsPointerCanSkipFrameCompareChange(false, true);
    EXPECT_EQ(RSPointerDrawingManager::Instance().GetIsPointerCanSkipFrame(), true);
}

/**
 * @tc.name: SetRsNodeIdTest
 * @tc.desc: Test SetRsNodeId and GetRsNodeId
 * @tc.type: FUNC
 * @tc.require: issueIAY2PW
 */
HWTEST_F(RSPointerDrawingManagerTest, SetRsNodeIdTest, TestSize.Level1)
{
    RSPointerDrawingManager::Instance().SetRsNodeId(1);
    EXPECT_EQ(RSPointerDrawingManager::Instance().GetRsNodeId(), 1);
    RSPointerDrawingManager::Instance().SetRsNodeId(99);
    EXPECT_EQ(RSPointerDrawingManager::Instance().GetRsNodeId(), 99);
}

/**
 * @tc.name: SetBoundHasUpdateTest
 * @tc.desc: Test SetBoundHasUpdate, GetBoundHasUpdate and BoundHasUpdateCompareChange
 * @tc.type: FUNC
 * @tc.require: issueIAY2PW
 */
HWTEST_F(RSPointerDrawingManagerTest, SetBoundHasUpdateTest, TestSize.Level1)
{
    RSPointerDrawingManager::Instance().SetBoundHasUpdate(true);
    EXPECT_EQ(RSPointerDrawingManager::Instance().GetBoundHasUpdate(), true);
    RSPointerDrawingManager::Instance().SetBoundHasUpdate(false);
    EXPECT_EQ(RSPointerDrawingManager::Instance().GetBoundHasUpdate(), false);
    RSPointerDrawingManager::Instance().BoundHasUpdateCompareChange(false, true);
    EXPECT_EQ(RSPointerDrawingManager::Instance().GetBoundHasUpdate(), true);
}

/**
 * @tc.name: SetBoundTest
 * @tc.desc: Test SetBound and GetBound
 * @tc.type: FUNC
 * @tc.require: issueIAY2PW
 */
HWTEST_F(RSPointerDrawingManagerTest, SetBoundTest, TestSize.Level1)
{
    RSPointerDrawingManager::Instance().SetBound(BOUNDTEMP);
    EXPECT_EQ(RSPointerDrawingManager::Instance().GetBound().x, BOUNDTEMP.x);
    EXPECT_EQ(RSPointerDrawingManager::Instance().GetBound().y, BOUNDTEMP.y);
    EXPECT_EQ(RSPointerDrawingManager::Instance().GetBound().z, BOUNDTEMP.z);
    EXPECT_EQ(RSPointerDrawingManager::Instance().GetBound().w, BOUNDTEMP.w);
}

/**
 * @tc.name: UpdatePointerInfoTest
 * @tc.desc: Test UpdatePointerInfo
 * @tc.type: FUNC
 * @tc.require: issueIAY2PW
 */
HWTEST_F(RSPointerDrawingManagerTest, UpdatePointerInfoTest, TestSize.Level1)
{
    auto surfaceNode = RSTestUtil::CreateSurfaceNode();
    ASSERT_NE(surfaceNode, nullptr);

    auto node = surfaceNode->ReinterpretCastTo<RSRenderNode>();
    node->GetMutableRenderProperties().SetBounds({BOUNDTEMP.x, BOUNDTEMP.y, BOUNDTEMP.z, BOUNDTEMP.w});
    EXPECT_EQ(node->GetMutableRenderProperties().GetBounds().x_, BOUNDTEMP.x);
    EXPECT_EQ(node->GetMutableRenderProperties().GetBounds().y_, BOUNDTEMP.y);
    EXPECT_EQ(node->GetMutableRenderProperties().GetBounds().z_, BOUNDTEMP.z);
    EXPECT_EQ(node->GetMutableRenderProperties().GetBounds().w_, BOUNDTEMP.w);
}
} // namespace OHOS::Rosen