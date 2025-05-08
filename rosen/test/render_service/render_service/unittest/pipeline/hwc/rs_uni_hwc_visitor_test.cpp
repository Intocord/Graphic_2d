/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, Hardware
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "common/rs_common_hook.h"
#include "gtest/gtest.h"
#include "limit_number.h"
#include "pipeline/rs_test_util.h"
#include "system/rs_system_parameters.h"

#include "pipeline/hwc/rs_uni_hwc_visitor.h"
#include "pipeline/render_thread/rs_uni_render_engine.h"
#include "pipeline/render_thread/rs_uni_render_thread.h"
#include "pipeline/rs_base_render_node.h"
#include "pipeline/rs_context.h"
#include "pipeline/rs_render_node.h"
#include "pipeline/rs_root_render_node.h"
#include "pipeline/rs_surface_render_node.h"
#include "pipeline/main_thread/rs_main_thread.h"
#include "pipeline/rs_uni_render_judgement.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RSUniHwcVisitorTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSUniHwcVisitorTest::SetUpTestCase()
{
    RSTestUtil::InitRenderNodeGC();
}
void RSUniHwcVisitorTest::TearDownTestCase() {}
void RSUniHwcVisitorTest::SetUp()
{
    if (RSUniRenderJudgement::IsUniRender()) {
        auto& uniRenderThread = RSUniRenderThread::Instance();
        uniRenderThread.uniRenderEngine_ = std::make_shared<RSUniRenderEngine>();
    }
}
void RSUniHwcVisitorTest::TearDown() {}

/*
 * @tc.name: UpdateHwcNodeClipRect_001
 * @tc.desc: Test UpdateHwcNodeClipRect
 * @tc.type: FUNC
 * @tc.require: issueIBJ6BZ
 */
HWTEST_F(RSUniHwcVisitorTest, UpdateHwcNodeClipRect_001, Function | SmallTest | Level2)
{
    NodeId id = 0;
    auto leashWindowNode = std::make_shared<RSSurfaceRenderNode>(id);
    leashWindowNode->InitRenderParams();
    leashWindowNode->renderContent_->renderProperties_.boundsGeo_->SetRect(-10, 10, 20, 30);
    leashWindowNode->SetSurfaceNodeType(RSSurfaceNodeType::LEASH_WINDOW_NODE);
    leashWindowNode->SetDstRect({10, 10, 450, 400});
    Drawing::Matrix leashWindowMatrix = Drawing::Matrix();
    leashWindowMatrix.SetMatrix(1.f, 0.f, 50.f, 0.f, 1.f, 0.f, 0.f, 0.f, 1.f);
    leashWindowNode->renderContent_->renderProperties_.boundsGeo_->ConcatMatrix(leashWindowMatrix);
    auto rootNode = std::make_shared<RSRootRenderNode>(++id);
    rootNode->InitRenderParams();
    rootNode->renderContent_->renderProperties_.boundsGeo_->SetRect(-10, 10, 20 ,30);
    rootNode->renderContent_->renderProperties_.clipToBounds_ = true;
    rootNode->renderContent_->renderProperties_.clipToFrame_ = true;
    auto canvasNode1 = std::make_shared<RSCanvasRenderNode>(++id);
    canvasNode1->InitRenderParams();
    canvasNode1->renderContent_->renderProperties_.boundsGeo_->SetRect(0, 10, 20, 30);
    canvasNode1->renderContent_->renderProperties_.clipToBounds_ = true;
    auto canvasNode2 = std::make_shared<RSCanvasRenderNode>(++id);
    canvasNode2->InitRenderParams();
    canvasNode2->renderContent_->renderProperties_.boundsGeo_->SetRect(-10, 10, 20, 30);
    canvasNode2->renderContent_->renderProperties_.clipToBounds_ = true;
    auto surfaceNode = std::make_shared<RSSurfaceRenderNode>(++id);
    surfaceNode->InitRenderParams();
    surfaceNode->renderContent_->renderProperties_.frameGravity_ = Gravity::RESIZE;
    Drawing::Matrix surfaceMatrix = Drawing::Matrix();
    surfaceMatrix.SetMatrix(1.f, 0.f, 0.f, 0.f, 1.f, 100.f, 0.f, 0.f, 1.f);
    surfaceNode->renderContent_->renderProperties_.boundsGeo_->ConcatMatrix(surfaceMatrix);
    surfaceNode->renderContent_->renderProperties_.boundsGeo_->SetRect(-10, 10, 20, 10);
    surfaceNode->renderContent_->renderProperties_.clipToBounds_ = true;
    surfaceNode->renderContent_->renderProperties_.clipToFrame_ = true;
    surfaceNode->GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    surfaceNode->GetRSSurfaceHandler()->buffer_.buffer->
        SetSurfaceBufferTransform(GraphicTransformType::GRAPHIC_ROTATE_NONE);
    surfaceNode->GetRSSurfaceHandler()->buffer_.buffer->
        SetSurfaceBufferScalingMode(ScalingMode::SCALING_MODE_SCALE_TO_WINDOW);
    surfaceNode->GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferWidth(1080);
    surfaceNode->GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferHeight(1653);
    surfaceNode->GetRSSurfaceHandler()->consumer_ = OHOS::IConsumerSurface::Create();
    surfaceNode->isFixRotationByUser_ = false;
    surfaceNode->SetIsOnTheTree(true);
    surfaceNode->SetCalcRectInPrepare(false);
    surfaceNode->SetSurfaceNodeType(RSSurfaceNodeType::SELF_DRAWING_NODE);
    surfaceNode->isHardwareEnabledNode_ = true;
    leashWindowNode->childHardwareEnabledNodes_.emplace_back(surfaceNode);
    leashWindowNode->AddChild(rootNode);
    rootNode->AddChild(canvasNode1);
    canvasNode1->AddChild(canvasNode2);
    canvasNode2->AddChild(surfaceNode);
    auto rsUniRenderVisitor = std::make_shared<RSUniRenderVisitor>();
    rsUniRenderVisitor->curSurfaceNode_ = leashWindowNode;
    rsUniRenderVisitor->prepareClipRect_ = RectI(0, 0, 1000, 1000);
    auto rsUniHwcVisitor = std::make_shared<RSUniHwcVisitor>(*rsUniRenderVisitor);
    RectI clipRect;
    rsUniHwcVisitor->UpdateHwcNodeClipRect(leashWindowNode, clipRect, *rootNode);
    RectI expectedClipRect = {0, 0, 1000, 1000};
    ASSERT_EQ(clipRect, expectedClipRect);
}

/*
 * @tc.name: FindRootAndUpdateMatrix_001
 * @tc.desc: Test FindRootAndUpdateMatrix
 * @tc.type: FUNC
 * @tc.require: issueIBJ6BZ
 */
HWTEST_F(RSUniHwcVisitorTest, FindRootAndUpdateMatrix_001, Function | SmallTest | Level2)
{
    NodeId id = 0;
    auto leashWindowNode = std::make_shared<RSSurfaceRenderNode>(id);
    leashWindowNode->InitRenderParams();
    leashWindowNode->renderContent_->renderProperties_.boundsGeo_->SetRect(-10, 10, 20, 30);
    leashWindowNode->SetSurfaceNodeType(RSSurfaceNodeType::LEASH_WINDOW_NODE);
    leashWindowNode->SetDstRect({10, 10, 450, 400});
    Drawing::Matrix leashWindowMatrix = Drawing::Matrix();
    leashWindowMatrix.SetMatrix(1.f, 0.f, 50.f, 0.f, 1.f, 0.f, 0.f, 0.f, 1.f);
    leashWindowNode->renderContent_->renderProperties_.boundsGeo_->ConcatMatrix(leashWindowMatrix);
    auto rootNode = std::make_shared<RSRootRenderNode>(++id);
    rootNode->InitRenderParams();
    rootNode->renderContent_->renderProperties_.boundsGeo_->SetRect(-10, 10, 20 ,30);
    rootNode->renderContent_->renderProperties_.clipToBounds_ = true;
    rootNode->renderContent_->renderProperties_.clipToFrame_ = true;
    auto canvasNode1 = std::make_shared<RSCanvasRenderNode>(++id);
    canvasNode1->InitRenderParams();
    canvasNode1->renderContent_->renderProperties_.boundsGeo_->SetRect(0, 10, 20, 30);
    canvasNode1->renderContent_->renderProperties_.clipToBounds_ = true;
    auto canvasNode2 = std::make_shared<RSCanvasRenderNode>(++id);
    canvasNode2->InitRenderParams();
    canvasNode2->renderContent_->renderProperties_.boundsGeo_->SetRect(-10, 10, 20, 30);
    canvasNode2->renderContent_->renderProperties_.clipToBounds_ = true;
    auto surfaceNode = std::make_shared<RSSurfaceRenderNode>(++id);
    surfaceNode->InitRenderParams();
    surfaceNode->renderContent_->renderProperties_.frameGravity_ = Gravity::RESIZE;
    Drawing::Matrix surfaceMatrix = Drawing::Matrix();
    surfaceMatrix.SetMatrix(1.f, 0.f, 0.f, 0.f, 1.f, 100.f, 0.f, 0.f, 1.f);
    surfaceNode->renderContent_->renderProperties_.boundsGeo_->ConcatMatrix(surfaceMatrix);
    surfaceNode->renderContent_->renderProperties_.boundsGeo_->SetRect(-10, 10, 20, 10);
    surfaceNode->renderContent_->renderProperties_.clipToBounds_ = true;
    surfaceNode->renderContent_->renderProperties_.clipToFrame_ = true;
    surfaceNode->GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    surfaceNode->GetRSSurfaceHandler()->buffer_.buffer->
        SetSurfaceBufferTransform(GraphicTransformType::GRAPHIC_ROTATE_NONE);
    surfaceNode->GetRSSurfaceHandler()->buffer_.buffer->
        SetSurfaceBufferScalingMode(ScalingMode::SCALING_MODE_SCALE_TO_WINDOW);
    surfaceNode->GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferWidth(1080);
    surfaceNode->GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferHeight(1653);
    surfaceNode->GetRSSurfaceHandler()->consumer_ = OHOS::IConsumerSurface::Create();
    surfaceNode->isFixRotationByUser_ = false;
    surfaceNode->SetIsOnTheTree(true);
    surfaceNode->SetCalcRectInPrepare(false);
    surfaceNode->SetSurfaceNodeType(RSSurfaceNodeType::SELF_DRAWING_NODE);
    surfaceNode->isHardwareEnabledNode_ = true;
    leashWindowNode->childHardwareEnabledNodes_.emplace_back(surfaceNode);
    leashWindowNode->AddChild(rootNode);
    rootNode->AddChild(canvasNode1);
    canvasNode1->AddChild(canvasNode2);
    canvasNode2->AddChild(surfaceNode);
    auto rsUniRenderVisitor = std::make_shared<RSUniRenderVisitor>();
    rsUniRenderVisitor->curSurfaceNode_ = leashWindowNode;
    rsUniRenderVisitor->prepareClipRect_ = RectI(0, 0, 1000, 1000);
    auto rsUniHwcVisitor = std::make_shared<RSUniHwcVisitor>(*rsUniRenderVisitor);
    Drawing::Matrix matrix = Drawing::Matrix();
    auto rsRenderNode = std::static_pointer_cast<RSRenderNode>(surfaceNode);
    auto result = rsUniHwcVisitor->FindRootAndUpdateMatrix(rsRenderNode, matrix, *rootNode);
    EXPECT_TRUE(result);
}
} // namespace OHOS::Rosen