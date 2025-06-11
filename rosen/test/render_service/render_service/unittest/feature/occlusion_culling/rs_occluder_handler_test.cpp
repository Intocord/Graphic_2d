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

#include "feature/occlusion_culling/rs_occluder_handler.h"
#include "gtest/gtest.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RSOccluderHandlerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
private:
    std::shared_ptr<RSOccluderHandler> rsOccluderHandler_;
};

void RSOccluderHandlerTest::SetUpTestCase()
{
    rsOccluderHandler_ = std::make_shared<RSOccluderHandler>();
}
void RSOccluderHandlerTest::TearDownTestCase()
{
    rsOccluderHandler_ = nullptr;
}
void RSOccluderHandlerTest::SetUp() {}
void RSOccluderHandlerTest::TearDown() {}

/**
 * @tc.name: CollectNodeForOcclusion001
 * @tc.desc: test RSOccluderHandlerTest.CollectNodeForOcclusion001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSOccluderHandlerTest, CollectNodeForOcclusion001, TestSize.Level1)
{
    std::shared_ptr<RSOccluderHandler> rsOccluderHandler = std::make_shared<RSOccluderHandler>();
    RSRenderNode node = new RSRenderNode(0);
    rsOccluderHandler->CollectNodeForOcclusion(node);
    EXPECT_TRUE(rsOccluderHandler->rootNode_ == nullptr);
    rsOccluderHandler->isOccluderStart_ = true;
    rsOccluderHandler->isCollectNode_ = true;
    rsOccluderHandler->CollectNodeForOcclusion(node);
    EXPECT_TRUE(rsOccluderHandler->rootNode_ == nullptr);
    rsOccluderHandler->focusNodeId_ = node.GetInstanceRootNodeId();
    rsOccluderHandler->CollectNodeForOcclusion(node);
    EXPECT_TRUE(rsOccluderHandler->rootNode_ != nullptr);
    rsOccluderHandler = nullptr;
}

/**
 * @tc.name: SetScreen001
 * @tc.desc: test RSOccluderHandlerTest.SetScreen001
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSOccluderHandlerTest, SetScreen001, TestSize.Level1)
{
    std::shared_ptr<RSOccluderHandler> rsOccluderHandler = std::make_shared<RSOccluderHandler>();
    RSRenderNode node = new RSRenderNode(0);
    ScreenInfo screenInfo;
    rsOccluderHandler->SetScreen(screenInfo, true);
    EXPECT_TRUE(rsOccluderHandler->isCollectNode_ == false);
    rsOccluderHandler->isOccluderStart_ = true;
    ScreenInfo screenInfo;
    screenInfo.id = 0;
    rsOccluderHandler->SetScreen(screenInfo, true);
    rsOccluderHandler->SetScreen(screenInfo, false);
    EXPECT_TRUE(rsOccluderHandler->isCollectNode_ == true);
}
} // namespace OHOS::Rosen