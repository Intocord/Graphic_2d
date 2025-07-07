/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "gtest/gtest.h"

#include <parameters.h>

#include "render_thread/rs_render_thread_visitor.h"
#include "pipeline/rs_canvas_render_node.h"
#include "drawable/rs_canvas_render_node_drawable.h"
#include "drawable/rs_misc_drawable.h"
#include "drawable/rs_render_node_drawable.h"
#include "pipeline/rs_paint_filter_canvas.h"

#include "./rs_parallel_manager.h"
#include "./policy/rs_parallel_multiwin_policy.h"
#include "./policy/rs_parallel_rb_policy.h"
#include "rs_parallel_macro.h"
#include "pipeline/rs_render_node_gc.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Rosen::DrawableV2;

namespace OHOS::Rosen {
namespace {
constexpr NodeId DEFAULT_ID = 1;
}
// static RsVulkanContext singleton {};
static auto &singleton = RsVulkanContext::GetSingleton();
class RSParallelManagerTest : public testing::Test {
public:
    static inline NodeId id = DEFAULT_ID;
    std::shared_ptr<RSCanvasRenderNode> canvas1 = nullptr;
    std::shared_ptr<RSCanvasRenderNode> canvas2 = nullptr;
    std::shared_ptr<RSRenderNode> renderNode = nullptr;
    std::shared_ptr<RSDisplayRenderNode> displayRenderNode = nullptr;
    std::shared_ptr<RSPaintFilterCanvas> rsPaintFilterCanvas = nullptr;
    std::unique_ptr<RSScreenRenderParams> renderParams_ = nullptr;
    RSDisplayRenderNodeDrawable *displayRenderNodeDrawable = nullptr;
    std::shared_ptr<RSSurfaceRenderNode> rsSurfaceRenderNode = nullptr;
    std::shared_ptr<RSRenderNodeDrawable> renderNodeDrawable = nullptr;
    Drawing::Canvas g_Canvas;
    std::shared_ptr<Drawing::GPUContext> gpuContext = nullptr;
    std::shared_ptr<Drawing::Surface> g_surface = nullptr;
    inline std::shared_ptr<Drawing::Surface> CreateDrawingSurface(int width, int height);
    void CreateTree();
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSParallelManagerTest::SetUpTestCase()
{
#ifdef RS_ENABLE_VK
    RsVulkanContext::SetRecyclable(false);
#endif
}

void RSParallelManagerTest::TearDownTestCase()
{
    singleton.protectedDrawingContextMap_.clear();
    singleton.drawingContextMap_.clear();
    RSParallelManager::Singleton().policyPool_.clear();
    RSParallelManager::Singleton().stagingPolicy_ = nullptr;
    RSParallelManager::Singleton().workingPolicy_ = nullptr;
}

void RSParallelManagerTest::SetUp()
{
    GTEST_LOG_(INFO) << "SetUp" << std::endl;
    renderNode = std::make_shared<RSRenderNode>(id);
    ASSERT_NE(renderNode, nullptr);

    RSDisplayNodeConfig config;
    displayRenderNode = std::make_shared<RSDisplayRenderNode>(id, config);
    ASSERT_NE(displayRenderNode, nullptr);

    rsPaintFilterCanvas = std::make_shared<RSPaintFilterCanvas>(&g_Canvas);
    ASSERT_NE(rsPaintFilterCanvas, nullptr);

    renderParams_ = std::make_unique<RSScreenRenderParams>(id);
    ASSERT_NE(renderParams_, nullptr);

    displayRenderNodeDrawable =
        static_cast<RSDisplayRenderNodeDrawable *>(RSDisplayRenderNodeDrawable::OnGenerate(displayRenderNode));
    ASSERT_NE(displayRenderNodeDrawable, nullptr);

    RSSurfaceRenderNodeConfig Sconfig;
    Sconfig.name = "photos0";
    rsSurfaceRenderNode = std::make_shared<RSSurfaceRenderNode>(Sconfig);
    ASSERT_NE(rsSurfaceRenderNode, nullptr);

    renderNodeDrawable =
        std::static_pointer_cast<RSRenderNodeDrawable>(DrawableV2::RSRenderNodeDrawableAdapter::OnGenerate(renderNode));
    ASSERT_NE(renderNodeDrawable, nullptr);
    RSRenderNodeGC &node = RSRenderNodeGC::Instance();
    RSParallelManager::Singleton().Reset(rsPaintFilterCanvas, renderParams_.get(), displayRenderNodeDrawable, true, 120);
    RSParallelManager::Singleton().historyPolicy_ = RB_POLICY;

    auto renderThreadParams = std::make_unique<RSRenderThreadParams>();
    RSRenderThreadParamsManager::Instance().SetRSRenderThreadParams(move(renderThreadParams));

    GTEST_LOG_(INFO) << "SetUp end" << std::endl;
}

void RSParallelManagerTest::TearDown()
{
    GTEST_LOG_(INFO) << "TearDown" << std::endl;
    RSParallelManager::Singleton().WaitUntilSubTreeFinish(rsPaintFilterCanvas);
    RSParallelManager::Singleton().noSubtreeParallelFrameCount_ = 0;
    canvas1 = nullptr;
    canvas2 = nullptr;
    renderNode = nullptr;
    displayRenderNode = nullptr;
    rsPaintFilterCanvas = nullptr;
    renderParams_ = nullptr;
    displayRenderNodeDrawable = nullptr;
    rsSurfaceRenderNode = nullptr;
    renderNodeDrawable = nullptr;
    GTEST_LOG_(INFO) << "TearDown end" << std::endl;
}

inline std::shared_ptr<Drawing::Surface> RSParallelManagerTest::CreateDrawingSurface(int width, int height)
{
    auto drawingContext = singleton.CreateDrawingContext();
    gpuContext = drawingContext;
    Drawing::ImageInfo info = Drawing::ImageInfo{
        width, height, Drawing::ColorType::COLORTYPE_RGBA_8888, Drawing::AlphaType::ALPHATYPE_PREMUL};
    drawingContext = nullptr;
    return Drawing::Surface::MakeRenderTarget(gpuContext.get(), false, info);
}

void RSParallelManagerTest::CreateTree()
{
    bool ret = true;
    canvas1 = std::make_shared<RSCanvasRenderNode>(2);
    canvas2 = std::make_shared<RSCanvasRenderNode>(3);
    canvas1->ResetRepaintBoundaryInfo();
    canvas2->ResetRepaintBoundaryInfo();
    auto fullChildrenList = std::make_shared<std::vector<std::shared_ptr<RSRenderNode>>>();
    auto fullChildrenList2 = std::make_shared<std::vector<std::shared_ptr<RSRenderNode>>>();
    for (int i = 4; i < 10; i++) {
        auto canvas = std::make_shared<RSCanvasRenderNode>(i);
        canvas1->AddChild(canvas);
        canvas2->AddChild(canvas);
        fullChildrenList->emplace_back(canvas);
        fullChildrenList2->emplace_back(canvas);
    }

    canvas1->fullChildrenList_ = std::move(fullChildrenList);
    canvas2->fullChildrenList_ = std::move(fullChildrenList2);
    EXPECT_TRUE(!canvas1->GetSortedChildren()->empty());
    EXPECT_TRUE(!canvas2->GetSortedChildren()->empty());
    canvas1->MarkRepaintBoundary(true);
    canvas2->MarkRepaintBoundary(true);
    canvas1->repaintBoundaryWeight_ = 60;
    canvas2->repaintBoundaryWeight_ = 60;

    auto canvasFullChildrenList = std::make_shared<std::vector<std::shared_ptr<RSRenderNode>>>();
    canvasFullChildrenList->emplace_back(canvas1);
    canvasFullChildrenList->emplace_back(canvas2);
    rsSurfaceRenderNode->fullChildrenList_ = std::move(canvasFullChildrenList);

    displayRenderNode->GetAllMainAndLeashSurfaces().push_back(rsSurfaceRenderNode);

    displayRenderNode->AddChild(rsSurfaceRenderNode);
    rsSurfaceRenderNode->AddChild(canvas1);
    rsSurfaceRenderNode->AddChild(canvas2);
    canvas1->renderDrawable_ = renderNodeDrawable;
    canvas2->renderDrawable_ = renderNodeDrawable;
    rsSurfaceRenderNode->renderDrawable_ = renderNodeDrawable;

    canvas1->UpdateSubTreeParallelNodes();
    canvas2->UpdateSubTreeParallelNodes();
    rsSurfaceRenderNode->MergeSubtreeParallelNodes(*canvas1);
    rsSurfaceRenderNode->MergeSubtreeParallelNodes(*canvas2);
    displayRenderNode->MergeSubtreeParallelNodes(*rsSurfaceRenderNode);
    auto &nodeMap = RSMainThread::Instance()->GetContext().GetMutableNodeMap();
    nodeMap.renderNodeMap_.clear();
    ret = nodeMap.RegisterRenderNode(canvas1);
    ASSERT_EQ(ret, true);
    ret = nodeMap.RegisterRenderNode(canvas2);
    ASSERT_EQ(ret, true);
}

/**
 * @tc.name: HitPolicy
 * @tc.desc: test subtree HitPolicy
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSParallelManagerTest, HitPolicy, TestSize.Level1)
{
    RSParallelManager::Singleton().gpuApiTypeIsDDGR_ = false;
    int ret = RSParallelManager::Singleton().HitPolicy(*displayRenderNode);
    ASSERT_EQ(ret, 0);

    RSParallelManager::Singleton().gpuApiTypeIsDDGR_ = true;
    RSParallelManager::Singleton().historyPolicy_ = INVALID_POLICY;
    ret = RSParallelManager::Singleton().HitPolicy(*displayRenderNode);
    ASSERT_EQ(ret, 0);

    RSParallelManager::Singleton().historyPolicy_ = RB_POLICY;
    ret = RSParallelManager::Singleton().HitPolicy(*displayRenderNode);
    ASSERT_EQ(ret, 0);

    CreateTree();
    canvas1->repaintBoundaryWeight_ = 0;
    canvas2->repaintBoundaryWeight_ = 0;
    ret = RSParallelManager::Singleton().HitPolicy(*displayRenderNode);
    ASSERT_EQ(ret, 0);

    canvas1->repaintBoundaryWeight_ = 7;
    canvas2->repaintBoundaryWeight_ = 7;
    ret = RSParallelManager::Singleton().HitPolicy(*displayRenderNode);
    ASSERT_EQ(ret, 0);

    canvas1->repaintBoundaryWeight_ = 60;
    canvas2->repaintBoundaryWeight_ = 60;
    canvas1->SetDrawingCacheType(RSDrawingCacheType::FORCED_CACHE);
    canvas2->SetDrawingCacheType(RSDrawingCacheType::FORCED_CACHE);
    ret = RSParallelManager::Singleton().HitPolicy(*displayRenderNode);
    ASSERT_EQ(ret, 0);

    canvas1->SetDrawingCacheType(RSDrawingCacheType::DISABLED_CACHE);
    canvas2->SetDrawingCacheType(RSDrawingCacheType::DISABLED_CACHE);
    ret = RSParallelManager::Singleton().HitPolicy(*displayRenderNode);
    ASSERT_EQ(ret, 0);
}

/**
 * @tc.name: Sync
 * @tc.desc: test subtree Sync
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSParallelManagerTest, Sync, TestSize.Level1)
{
    RSParallelManager::Singleton().gpuApiTypeIsDDGR_ = false;
    int ret = RSParallelManager::Singleton().Sync();
    ASSERT_EQ(ret, 0);

    RSParallelManager::Singleton().gpuApiTypeIsDDGR_ = true;
    RSParallelManager::Singleton().stagingPolicy_ = nullptr;
    RSParallelManager::Singleton().needSync_ = true;
    ret = RSParallelManager::Singleton().Sync();
    ASSERT_EQ(ret, 0);

    auto rbPolicy = std::make_shared<RSParallelRBPolicy>();
    RSParallelManager::Singleton().stagingPolicy_ = std::dynamic_pointer_cast<RSParallelPolicy>(rbPolicy);
    ret = RSParallelManager::Singleton().Sync();
    ASSERT_EQ(ret, 0);
}

/**
 * @tc.name: OnDrawDisplayNodeDrawable
 * @tc.desc: test subtree OnDrawDisplayNodeDrawable
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSParallelManagerTest, OnDrawDisplayNodeDrawable, TestSize.Level1)
{
    int ret = true;
    RSDisplayDrawable *drawable = nullptr;

    ret = RSParallelManager::Singleton().OnDrawDisplayNodeDrawable(drawable, rsPaintFilterCanvas, renderParams_.get());
    ASSERT_EQ(ret, false);

    RSParallelManager::Singleton().gpuApiTypeIsDDGR_ = false;
    ret = RSParallelManager::Singleton().OnDrawDisplayNodeDrawable(
        displayRenderNodeDrawable, rsPaintFilterCanvas, renderParams_.get());
    ASSERT_EQ(ret, false);

    RSParallelManager::Singleton().gpuApiTypeIsDDGR_ = true;
    RSParallelManager::Singleton().noSubtreeParallelFrameCount_ = 8;
    ret = RSParallelManager::Singleton().OnDrawDisplayNodeDrawable(
        displayRenderNodeDrawable, rsPaintFilterCanvas, renderParams_.get());
    ASSERT_EQ(ret, false);

    CreateTree();
    RSParallelManager::Singleton().historyPolicy_ = RB_POLICY;
    RSParallelManager::Singleton().HitPolicy(*displayRenderNode);
    RSParallelManager::Singleton().Sync();
    RSParallelManager::Singleton().state_ = RSParallelManager::FrameType::PARALLEL;
    ret = RSParallelManager::Singleton().OnDrawDisplayNodeDrawable(
        displayRenderNodeDrawable, rsPaintFilterCanvas, renderParams_.get());
    ASSERT_EQ(ret, true);

    RSParallelManager::Singleton().WaitUntilSubTreeFinish(rsPaintFilterCanvas);
}

/**
 * @tc.name: OnDrawNodeDrawable
 * @tc.desc: test subtree OnDrawNodeDrawable
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSParallelManagerTest, OnDrawNodeDrawable, TestSize.Level1)
{
    int ret = true;
    Drawing::Rect bounds = Drawing::Rect(0, 0, 0, 0);
    RSRenderNodeDrawable *drawable = nullptr;
    auto canvas = static_cast<Drawing::Canvas *>(rsPaintFilterCanvas.get());
    ret = RSParallelManager::Singleton().OnDrawNodeDrawable(*canvas, bounds, drawable);
    ASSERT_EQ(ret, false);

    RSParallelManager::Singleton().state_ = RSParallelManager::FrameType::SERIAL;
    ret = RSParallelManager::Singleton().OnDrawNodeDrawable(*canvas, bounds, renderNodeDrawable.get());
    ASSERT_EQ(ret, false);

    RSParallelManager::Singleton().state_ = RSParallelManager::FrameType::PARALLEL;
    rsPaintFilterCanvas->SetIsParallelCanvas(true);
    renderNodeDrawable->SetSubTreeParallel(true);

    CreateTree();
    RSParallelManager::Singleton().historyPolicy_ = RB_POLICY;
    RSParallelManager::Singleton().HitPolicy(*displayRenderNode);
    RSParallelManager::Singleton().Sync();
    rsPaintFilterCanvas->canvas_->gpuContext_ = std::make_shared<Drawing::GPUContext>();

    ret = RSParallelManager::Singleton().OnDrawNodeDrawable(*canvas, bounds, renderNodeDrawable.get());
    ASSERT_EQ(ret, true);
    RSParallelManager::Singleton().WaitUntilSubTreeFinish(rsPaintFilterCanvas);
}

/**
 * @tc.name: WaitUntilSubTreeFinish
 * @tc.desc: test subtree WaitUntilSubTreeFinish
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSParallelManagerTest, WaitUntilSubTreeFinish, TestSize.Level1)
{
    std::shared_ptr<RSPaintFilterCanvas> canvas = nullptr;
    RSParallelManager::Singleton().WaitUntilSubTreeFinish(rsPaintFilterCanvas);

    RSParallelManager::Singleton().state_ = RSParallelManager::FrameType::SERIAL;
    RSParallelManager::Singleton().WaitUntilSubTreeFinish(rsPaintFilterCanvas);
    RSParallelManager::Singleton().state_ = RSParallelManager::FrameType::PARALLEL;
    RSParallelManager::Singleton().workingPolicy_ = std::make_shared<RSParallelRBPolicy>();
    RSParallelManager::Singleton().WaitUntilSubTreeFinish(rsPaintFilterCanvas);
}

/**
 * @tc.name: Clear
 * @tc.desc: test subtree Clear
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSParallelManagerTest, Clear, TestSize.Level1)
{
    RSParallelManager::Singleton().gpuApiTypeIsDDGR_ = false;

    RSParallelManager::Singleton().gpuApiTypeIsDDGR_ = true;
    auto rbPolicy = std::make_shared<RSParallelRBPolicy>();
    rbPolicy->executorManager_->executorCnt = 3;
    RSParallelManager::Singleton().workingPolicy_ = std::dynamic_pointer_cast<RSParallelPolicy>(rbPolicy);

}

/**
 * @tc.name: OnQuickDraw002
 * @tc.desc: test subtree OnQuickDraw002
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSParallelManagerTest, OnQuickDraw002, TestSize.Level1)
{
    int ret = 0;
    Drawing::Region region;
    g_surface = CreateDrawingSurface(500, 500);
    ASSERT_NE(g_surface.get(), nullptr);
    auto pCanvas = std::make_shared<RSPaintFilterCanvas>(g_surface.get());
    pCanvas->PushDirtyRegion(region);
    auto canvas = std::dynamic_pointer_cast<Drawing::Canvas>(pCanvas);
    pCanvas->SetIsParallelCanvas(true);

    Drawing::Rect bounds = Drawing::Rect(0, 0, 0, 0);
    RSParallelManager::Singleton().state_ = RSParallelManager::FrameType::PARALLEL;
    renderNodeDrawable->SetSubTreeParallel(true);
    CreateTree();
    RSParallelManager::Singleton().historyPolicy_ = RB_POLICY;
    RSParallelManager::Singleton().HitPolicy(*displayRenderNode);
    RSParallelManager::Singleton().Sync();
    pCanvas->SetWeakSurface(g_surface);
    ret = RSParallelManager::Singleton().OnDrawDisplayNodeDrawable(
        displayRenderNodeDrawable, rsPaintFilterCanvas, renderParams_.get());
    ASSERT_EQ(ret, true);
    RSParallelManager::Singleton().OnQuickDraw(renderNodeDrawable.get(), *canvas);
    RSParallelManager::Singleton().OnQuickDraw(renderNodeDrawable.get(), *canvas);
    ret = RSParallelManager::Singleton().OnDrawNodeDrawable(*canvas, bounds, renderNodeDrawable.get());
    ASSERT_EQ(ret, true);
    RSParallelManager::Singleton().WaitUntilSubTreeFinish(pCanvas);

    RSParallelManager::Singleton().state_ = RSParallelManager::FrameType::PARALLEL;
    pCanvas->SetIsParallelCanvas(true);
    RSParallelManager::Singleton().HitPolicy(*displayRenderNode);
    RSParallelManager::Singleton().Sync();
    ret = RSParallelManager::Singleton().OnDrawDisplayNodeDrawable(
        displayRenderNodeDrawable, rsPaintFilterCanvas, renderParams_.get());
    ASSERT_EQ(ret, true);
    RSParallelManager::Singleton().OnQuickDraw(renderNodeDrawable.get(), *canvas);
    ret = RSParallelManager::Singleton().OnDrawNodeDrawable(*canvas, bounds, renderNodeDrawable.get());
    ASSERT_EQ(ret, true);
    RSParallelManager::Singleton().noSubtreeParallelFrameCount_ = 8;
    RSParallelManager::Singleton().WaitUntilSubTreeFinish(pCanvas);
    gpuContext = nullptr;
    g_surface = nullptr;
}

/**
 * @tc.name: OnQuickDraw
 * @tc.desc: test subtree OnQuickDraw
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSParallelManagerTest, OnQuickDraw, TestSize.Level1)
{
    RSRenderNodeDrawable *drawable = nullptr;
    RSParallelManager::Singleton().OnQuickDraw(drawable, *rsPaintFilterCanvas);

    RSParallelManager::Singleton().workingPolicy_ = nullptr;
    RSParallelManager::Singleton().OnQuickDraw(renderNodeDrawable.get(), *rsPaintFilterCanvas);

    RSParallelManager::Singleton().workingPolicy_ = std::make_shared<RSParallelRBPolicy>();
    ASSERT_NE(RSParallelManager::Singleton().workingPolicy_, nullptr);
    RSParallelManager::Singleton().OnQuickDraw(renderNodeDrawable.get(), *rsPaintFilterCanvas);

    RSParallelManager::Singleton().state_ = RSParallelManager::FrameType::PARALLEL;
    rsPaintFilterCanvas->SetQuickDraw(true);
    renderNodeDrawable->SetSubTreeParallel(true);
    RSParallelManager::Singleton().OnQuickDraw(renderNodeDrawable.get(), *rsPaintFilterCanvas);

    rsPaintFilterCanvas->SetIsParallelCanvas(false);
    CreateTree();
    RSParallelManager::Singleton().historyPolicy_ = RB_POLICY;
    RSParallelManager::Singleton().HitPolicy(*displayRenderNode);
    RSParallelManager::Singleton().Sync();

    RSParallelManager::Singleton().OnQuickDraw(renderNodeDrawable.get(), *rsPaintFilterCanvas);
    RSParallelManager::Singleton().WaitUntilSubTreeFinish(rsPaintFilterCanvas);
}

/**
 * @tc.name: Reset
 * @tc.desc: test subtree Reset
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSParallelManagerTest, Reset, TestSize.Level1)
{
    std::shared_ptr<RSPaintFilterCanvas> tmpCanvas = nullptr;
    RSParallelManager::Singleton().Reset(tmpCanvas, renderParams_.get(), displayRenderNodeDrawable, true, 120);
    RSParallelManager::Singleton().workingPolicy_ = std::make_shared<RSParallelRBPolicy>();
    RSParallelManager::Singleton().Reset(rsPaintFilterCanvas, renderParams_.get(), displayRenderNodeDrawable, false, 120);
    ASSERT_EQ(RSParallelManager::Singleton().state_, RSParallelManager::FrameType::PARALLEL);
}

/**
 * @tc.name: CheckIsParallelFrame
 * @tc.desc: test subtree CheckIsParallelFrame
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSParallelManagerTest, CheckIsParallelFrame, TestSize.Level1)
{
    int ret = true;
    RSParallelManager::Singleton().state_ = RSParallelManager::FrameType::PARALLEL;
    // ret = RSParallelManager::Singleton().CheckIsParallelFrame();
    // ASSERT_EQ(ret, true);
}

}  // namespace OHOS::Rosen