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

#include "feature/occlusion_culling/rs_occlusion_handler.h"
#include "feature/occlusion_culling/rs_occlusion_node.h"
#include "pipeline/rs_render_node.h"
#include "feature_cfg/graphic_feature_param_manager.h"
#include "gtest/gtest.h"

using namespace testing;
using namespace testing::ext;
#define private public
#define protected public

namespace OHOS::Rosen {

class RSOcclusionHandlerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSOcclusionHandlerTest::SetUpTestCase(){}
void RSOcclusionHandlerTest::TearDownTestCase(){}
void RSOcclusionHandlerTest::SetUp() {}
void RSOcclusionHandlerTest::TearDown() {}

/*
 * @tc.name: UpdateOcclusionCullingStatus_001
 * @tc.desc: Test UpdateOcclusionCullingStatus
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSOcclusionHandlerTest, UpdateOcclusionCullingStatus_001, TestSize.Level1)
{
    std::shared_ptr<RSOcclusionHandler> rsOcclusionHandler_ = std::make_shared<RSOcclusionHandler>(0, 0);
    rsOcclusionHandler_->isOcclusionActive_ = true;
    rsOcclusionHandler_->UpdateOcclusionCullingStatus(false, 0);
    ASSERT_FALSE(rsOcclusionHandler_->isOcclusionActive_);
    ASSERT_EQ(0, rsOcclusionHandler_->keyOcclusionNodeId_);

    OcclusionCullingParam::SetIntraAppControlsLevelOcclusionCullingEnable(true);
    rsOcclusionHandler_->UpdateOcclusionCullingStatus(true, 1);
    ASSERT_TRUE(rsOcclusionHandler_->isOcclusionActive_);
    ASSERT_EQ(1, rsOcclusionHandler_->keyOcclusionNodeId_);

    OcclusionCullingParam::SetIntraAppControlsLevelOcclusionCullingEnable(false);
    rsOcclusionHandler_->UpdateOcclusionCullingStatus(true, 1);
    ASSERT_FALSE(rsOcclusionHandler_->isOcclusionActive_);
    ASSERT_EQ(1, rsOcclusionHandler_->keyOcclusionNodeId_);
}

/*
 * @tc.name: TerminateOcclusionProcessing_001
 * @tc.desc: Test TerminateOcclusionProcessing
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSOcclusionHandlerTest, TerminateOcclusionProcessing_001, TestSize.Level1)
{
    std::shared_ptr<RSOcclusionHandler> rsOcclusionHandler_ = std::make_shared<RSOcclusionHandler>(0, 0);
    rsOcclusionHandler_->TerminateOcclusionProcessing();
    ASSERT_FALSE(rsOcclusionHandler_->isOcclusionActive_);
    ASSERT_EQ(0, rsOcclusionHandler_->keyOcclusionNodeId_);
    ASSERT_EQ(0, rsOcclusionHandler_->subTreeSkipPrepareNodes_.size());
    ASSERT_EQ(0, rsOcclusionHandler_->occlusionNodes_.size());
    ASSERT_EQ(nullptr, rsOcclusionHandler_->rootOcclusionNode_);
    ASSERT_EQ(nullptr, rsOcclusionHandler_->rootNode_.lock()); 
}

/*
 * @tc.name: CollectNode_001
 * @tc.desc: Test CollectNode
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSOcclusionHandlerTest, CollectNode_001, TestSize.Level1)
{
    RSRenderNode node = RSRenderNode(0);
    std::shared_ptr<RSOcclusionHandler> rsOcclusionHandler_ = std::make_shared<RSOcclusionHandler>(0, 0);
    // isOcclusionActive_ is false
    rsOcclusionHandler_->isOcclusionActive_ = false;
    rsOcclusionHandler_->CollectNode(node);
    ASSERT_EQ(rsOcclusionHandler_->rootOcclusionNode_,nullptr);
}

/*
 * @tc.name: CollectNode_002
 * @tc.desc: Test CollectNode
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSOcclusionHandlerTest, CollectNode_002, TestSize.Level1)
{
    RSRenderNode node = RSRenderNode(1);
    std::shared_ptr<RSOcclusionHandler> rsOcclusionHandler_ = std::make_shared<RSOcclusionHandler>(0, 0);
    rsOcclusionHandler_->isOcclusionActive_ = true;
    rsOcclusionHandler_->CollectNode(node);
    ASSERT_EQ(rsOcclusionHandler_->rootOcclusionNode_,nullptr);
}

/*
 * @tc.name: CollectNode_003
 * @tc.desc: Test CollectNode
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSOcclusionHandlerTest, CollectNode_003, TestSize.Level1)
{
    RSRenderNode node = RSRenderNode(1);
    node.instanceRootNodeId_ = 1;
    std::shared_ptr<RSOcclusionHandler> rsOcclusionHandler_ = std::make_shared<RSOcclusionHandler>(0, 0);
    // isOcclusionActive_ is true
    rsOcclusionHandler_->isOcclusionActive_ = true;
    rsOcclusionHandler_->rootNodeId_ = 1;
    rsOcclusionHandler_->CollectNode(node);
    EXPECT_EQ(rsOcclusionHandler_->rootOcclusionNode_->id_,1);
}

/*
 * @tc.name: CollectNode_004
 * @tc.desc: Test CollectNode
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSOcclusionHandlerTest, CollectNode_004, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> nodePtr = std::make_shared<RSRenderNode>(1);
    nodePtr->instanceRootNodeId_ = 1;
    std::shared_ptr<RSOcclusionHandler> rsOcclusionHandler_ = std::make_shared<RSOcclusionHandler>(0, 0);
    // isOcclusionActive_ is true
    rsOcclusionHandler_->isOcclusionActive_ = true;
    rsOcclusionHandler_->rootNodeId_ = 1;
    rsOcclusionHandler_->CollectNode(*nodePtr);
    std::shared_ptr<RSRenderNode> nodePtr2 = std::make_shared<RSRenderNode>(2);
    nodePtr2->parent_ = nodePtr;
    nodePtr2->instanceRootNodeId_ = 1;
    rsOcclusionHandler_->CollectNode(*nodePtr2);
    EXPECT_EQ(nodePtr2->GetId(),2);
    EXPECT_NE(rsOcclusionHandler_->occlusionNodes_.find(nodePtr2->GetId()),rsOcclusionHandler_->occlusionNodes_.end());
    EXPECT_EQ(rsOcclusionHandler_->rootOcclusionNode_->id_,1);
    EXPECT_EQ(rsOcclusionHandler_->rootOcclusionNode_->firstChild_->id_,2);
}

/*
 * @tc.name: ProcessOffTreeNodes_001
 * @tc.desc: Test ProcessOffTreeNodes
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSOcclusionHandlerTest, ProcessOffTreeNodes_001, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> nodePtr = std::make_shared<RSRenderNode>(1);
    std::shared_ptr<RSOcclusionHandler> rsOcclusionHandler_ = std::make_shared<RSOcclusionHandler>(0, 0);
    // isOcclusionActive_ is true
    rsOcclusionHandler_->isOcclusionActive_ = true;
    rsOcclusionHandler_->rootNodeId_ = 1;
    rsOcclusionHandler_->CollectNode(*nodePtr);
    std::shared_ptr<RSRenderNode> nodePtr2 = std::make_shared<RSRenderNode>(2);
    nodePtr2->parent_ = nodePtr;
    rsOcclusionHandler_->CollectNode(*nodePtr2);
    std::unordered_set<uint64_t> ids;
    ids.insert(2);
    rsOcclusionHandler_->ProcessOffTreeNodes(ids);
    EXPECT_EQ(rsOcclusionHandler_->occlusionNodes_.find(2),rsOcclusionHandler_->occlusionNodes_.end());
    EXPECT_EQ(rsOcclusionHandler_->occlusionNodes_.size(),1);
}

/*
 * @tc.name: CollectSubTree_001
 * @tc.desc: Test CollectSubTree
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSOcclusionHandlerTest, CollectSubTree_001, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> nodePtr = std::make_shared<RSRenderNode>(1);
    nodePtr->instanceRootNodeId_ = 1;
    std::shared_ptr<RSOcclusionHandler> rsOcclusionHandler_ = std::make_shared<RSOcclusionHandler>(0, 0);
    
    rsOcclusionHandler_->isOcclusionActive_ = false;
    rsOcclusionHandler_->CollectSubTree(*nodePtr,false);
    EXPECT_EQ(rsOcclusionHandler_->occlusionNodes_.size(),0);

    rsOcclusionHandler_->isOcclusionActive_ = true;
    rsOcclusionHandler_->CollectSubTree(*nodePtr,true);
    EXPECT_EQ(rsOcclusionHandler_->occlusionNodes_.size(),0);

    nodePtr->instanceRootNodeId_ = 2;
    rsOcclusionHandler_->CollectSubTree(*nodePtr,false);
    EXPECT_EQ(rsOcclusionHandler_->occlusionNodes_.size(),0);

    nodePtr->instanceRootNodeId_ = 1;
    rsOcclusionHandler_->isOcclusionActive_ = true;
    rsOcclusionHandler_->rootNodeId_ = 1;
    rsOcclusionHandler_->CollectNode(*nodePtr);
    std::shared_ptr<RSRenderNode> nodePtr2 = std::make_shared<RSRenderNode>(2);
    nodePtr2->parent_ = nodePtr;
    nodePtr2->instanceRootNodeId_ = 1;
    rsOcclusionHandler_->CollectSubTree(*nodePtr2,false);
    EXPECT_EQ(rsOcclusionHandler_->occlusionNodes_.size(),2);
    EXPECT_EQ(rsOcclusionHandler_->occlusionNodes_.count(nodePtr2->id_),1);

    auto it = rsOcclusionHandler_->occlusionNodes_.find(nodePtr2->id_);
    if (it != rsOcclusionHandler_->occlusionNodes_.end()) {
        it->second->isSubTreeIgnored_ = false;
        rsOcclusionHandler_->CalculateFrameOcclusion();
        rsOcclusionHandler_->CollectSubTree(*nodePtr2,false);
        EXPECT_NE(rsOcclusionHandler_->subTreeSkipPrepareNodes_.find(nodePtr2->id_),
            rsOcclusionHandler_->subTreeSkipPrepareNodes_.end());
    }
}

/*
 * @tc.name: UpdateChildrenOutOfRectInfo_001
 * @tc.desc: Test UpdateChildrenOutOfRectInfo
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSOcclusionHandlerTest, UpdateChildrenOutOfRectInfo_001, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> nodePtr = std::make_shared<RSRenderNode>(1);
    std::shared_ptr<RSOcclusionHandler> rsOcclusionHandler_ = std::make_shared<RSOcclusionHandler>(0, 0);
    nodePtr->instanceRootNodeId_ = 1;
    rsOcclusionHandler_->isOcclusionActive_ = true;
    rsOcclusionHandler_->rootNodeId_ = 1;
    rsOcclusionHandler_->CollectNode(*nodePtr);
    EXPECT_NE(rsOcclusionHandler_->occlusionNodes_.size(),0);
    auto it = rsOcclusionHandler_->occlusionNodes_.find(nodePtr->id_);
    EXPECT_NE(rsOcclusionHandler_->occlusionNodes_.end(),it);

    rsOcclusionHandler_->UpdateChildrenOutOfRectInfo(*nodePtr);
    EXPECT_FALSE(it->second->hasChildrenOutOfRect_);
}

/*
 * @tc.name: UpdateSkippedSubTreeProp_001
 * @tc.desc: Test UpdateSkippedSubTreeProp
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSOcclusionHandlerTest, UpdateSkippedSubTreeProp_001, TestSize.Level1)
{
    std::shared_ptr<RSRenderNode> nodePtr = std::make_shared<RSRenderNode>(1);
    std::shared_ptr<RSOcclusionHandler> rsOcclusionHandler_ = std::make_shared<RSOcclusionHandler>(0, 0);
    nodePtr->instanceRootNodeId_ = 1;
    rsOcclusionHandler_->isOcclusionActive_ = true;
    rsOcclusionHandler_->rootNodeId_ = 1;
    rsOcclusionHandler_->CollectNode(*nodePtr);
    std::shared_ptr<RSRenderNode> nodePtr2 = std::make_shared<RSRenderNode>(2);
    nodePtr2->parent_ = nodePtr;
    nodePtr2->instanceRootNodeId_ = 1;
    rsOcclusionHandler_->CollectSubTree(*nodePtr2,false);
    EXPECT_EQ(rsOcclusionHandler_->occlusionNodes_.size(), 2);
    EXPECT_EQ(rsOcclusionHandler_->occlusionNodes_.count(nodePtr2->id_), 1);
    auto it = rsOcclusionHandler_->occlusionNodes_.find(nodePtr2->id_);
    it->second->isSubTreeIgnored_ = false;
    rsOcclusionHandler_->CalculateFrameOcclusion();
    rsOcclusionHandler_->CollectSubTree(*nodePtr2,false);
    EXPECT_NE(rsOcclusionHandler_->subTreeSkipPrepareNodes_.find(nodePtr2->id_),
        rsOcclusionHandler_->subTreeSkipPrepareNodes_.end());
    rsOcclusionHandler_->UpdateSkippedSubTreeProp();
    EXPECT_EQ(rsOcclusionHandler_->subTreeSkipPrepareNodes_.size(), 0);
    
}

/*
 * @tc.name: CalculateFrameOcclusion_001
 * @tc.desc: Test CalculateFrameOcclusion
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSOcclusionHandlerTest, CalculateFrameOcclusion_001, TestSize.Level1)
{
    std::shared_ptr<RSOcclusionHandler> rsOcclusionHandler_ = std::make_shared<RSOcclusionHandler>(0, 0);
    rsOcclusionHandler_->isOcclusionActive_ = true;
    rsOcclusionHandler_->CalculateFrameOcclusion();
    EXPECT_EQ(rsOcclusionHandler_->culledNodes_.size(), 0);
}

/*
 * @tc.name: GetRootNodeId_001
 * @tc.desc: Test GetRootNodeId
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSOcclusionHandlerTest, GetRootNodeId_001, TestSize.Level1)
{
    std::shared_ptr<RSOcclusionHandler> rsOcclusionHandler_ = std::make_shared<RSOcclusionHandler>(0, 0);
    EXPECT_EQ(rsOcclusionHandler_->GetRootNodeId(), 0);
}

/*
 * @tc.name: UpdateKeyOcclusionNodeId_001
 * @tc.desc: Test UpdateKeyOcclusionNodeId
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSOcclusionHandlerTest, UpdateKeyOcclusionNodeId_001, TestSize.Level1)
{
    std::shared_ptr<RSOcclusionHandler> rsOcclusionHandler_ = std::make_shared<RSOcclusionHandler>(0, 0);
    rsOcclusionHandler_->UpdateKeyOcclusionNodeId(1);
    EXPECT_EQ(rsOcclusionHandler_->keyOcclusionNodeId_, 1);
}

/*
 * @tc.name: IsOcclusionActive_001
 * @tc.desc: Test IsOcclusionActive
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSOcclusionHandlerTest, IsOcclusionActive_001, TestSize.Level1)
{
    std::shared_ptr<RSOcclusionHandler> rsOcclusionHandler_ = std::make_shared<RSOcclusionHandler>(0, 0);
    rsOcclusionHandler_->isOcclusionActive_ = true;
    EXPECT_EQ(rsOcclusionHandler_->IsOcclusionActive(), true);
}

} 