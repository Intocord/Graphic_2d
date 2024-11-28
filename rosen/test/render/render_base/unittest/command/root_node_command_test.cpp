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
#include "include/command/rs_root_node_command.h"
#include "include/command/rs_surface_node_command.h"
#include "include/pipeline/rs_surface_render_node.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RootNodeCommandTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RootNodeCommandTest::SetUpTestCase() {}
void RootNodeCommandTest::TearDownTestCase() {}
void RootNodeCommandTest::SetUp() {}
void RootNodeCommandTest::TearDown() {}

/**
 * @tc.name: TestRSRootNodeCommand002
 * @tc.desc: SetEnableRender test.
 * @tc.type: FUNC
 */
HWTEST_F(RootNodeCommandTest, TestRSRootNodeCommand, TestSize.Level1)
{
    RSContext context;
    NodeId id = static_cast<NodeId>(-1);
    bool flag = false;
    RootNodeCommandHelper::SetEnableRender(context, id, flag);
    RootNodeCommandHelper::Create(context, id);
    RootNodeCommandHelper::SetEnableRender(context, id, flag);
    EXPECT_NE(context, nullptr);
}

/**
 * @tc.name: CreateTest
 * @tc.desc: Verify function Create
 * @tc.type:FUNC
 * @tc.require: issueI9P2KH
 */
HWTEST_F(RootNodeCommandTest, CreateTest, TestSize.Level1)
{
    RSContext context;
    RootNodeCommandHelper::Create(context, 1, false);
    EXPECT_NE(context, nullptr);
}

/**
 * @tc.name: TestRSRootNodeCommand003
 * @tc.desc: AttachToUniSurfaceNode test.
 * @tc.type: FUNC
 */
HWTEST_F(RootNodeCommandTest, TestRSRootNodeCommand2, TestSize.Level1)
{
    RSContext context;
    NodeId id = static_cast<NodeId>(-1);
    NodeId surfaceNodeId = static_cast<NodeId>(-2);
    RootNodeCommandHelper::AttachToUniSurfaceNode(context, id, surfaceNodeId);
    RootNodeCommandHelper::Create(context, id);
    SurfaceNodeCommandHelper::Create(context, surfaceNodeId);
    RootNodeCommandHelper::AttachToUniSurfaceNode(context, id, surfaceNodeId);
    EXPECT_NE(context, nullptr);
}

/**
 * @tc.name: TestRSBaseNodeCommand001
 * @tc.desc: AttachRSSurfaceNode test.
 * @tc.type: FUNC
 */
HWTEST_F(RootNodeCommandTest, TestRSRootNodeCommand3, TestSize.Level1)
{
    RSContext context;
    NodeId id = static_cast<NodeId>(-1);
    NodeId surfaceNodeId = static_cast<NodeId>(-2);
    RootNodeCommandHelper::AttachRSSurfaceNode(context, id, surfaceNodeId);
    RootNodeCommandHelper::Create(context, id);
    RootNodeCommandHelper::AttachRSSurfaceNode(context, id, surfaceNodeId);
    EXPECT_NE(context, nullptr);
}

/**
 * @tc.name: TestRSRootNodeCommand004
 * @tc.desc: UpdateSuggestedBufferSize test.
 * @tc.type: FUNC
 */
HWTEST_F(RootNodeCommandTest, TestRSRootNodeCommand4, TestSize.Level1)
{
    RSContext context;
    NodeId id = static_cast<NodeId>(-1);
    int32_t width = static_cast<int32_t>(0);
    int32_t height = static_cast<int32_t>(0);
    RootNodeCommandHelper::UpdateSuggestedBufferSize(context, id, width, height);
    RootNodeCommandHelper::Create(context, id);
    RootNodeCommandHelper::UpdateSuggestedBufferSize(context, id, width, height);
    EXPECT_NE(context, nullptr);
}
} // namespace OHOS::Rosen
