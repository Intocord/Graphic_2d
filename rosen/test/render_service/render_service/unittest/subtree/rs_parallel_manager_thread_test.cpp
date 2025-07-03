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
#include <unistd.h>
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
#include "pipeline/main_thread/rs_main_thread.h"
#include "pipeline/rs_render_node_gc.h"
#include "gtest/gtest.h"
#include "drawable/rs_display_render_node_drawable.h"
#include "drawable/rs_surface_render_node_drawable.h"
#include "drawable/rs_canvas_render_node_drawable.h"
#include "pthread.h"
#include <iostream>
#include "pipeline/render_thread/rs_base_render_util.h"
#include "rs_trace.h"
#include "system/rs_system_parameters.h"
#include <parameter.h>
#include <parameters.h>
#include "param/sys_param.h"
#include <mutex>
#include <condition_variable>
#include "pipeline/main_thread/rs_uni_render_visitor.h"
#include "iconsumer_surface.h"
#include "surface.h"
#include "foundation/graphic/graphic_2d/rosen/modules/render_service_base/include/command/rs_canvas_node_command.h"
#include "foundation/graphic/graphic_2d/rosen/modules/render_service_base/include/command/rs_surface_node_command.h"
#include "foundation/graphic/graphic_2d/rosen/modules/render_service_base/include/command/rs_display_node_command.h"
#include "foundation/graphic/graphic_2d_ext/subtree/rs_parallel_macro.h"
#include "foundation/graphic/graphic_2d_ext/subtree/rs_parallel_manager.h"
#include "screen_manager/rs_screen.h"
#include "pipeline/rs_render_node.h"
#include "foundation/graphic/graphic_2d/rosen/modules/render_service_base/include/command/rs_node_command.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Rosen::DrawableV2;

namespace OHOS::Rosen {
namespace {
constexpr NodeId DEFAULT_ID = 1;
static constexpr int64_t NANO = 1000000000LL;
int get_current_time_ms(void)
{
    int ret;
    struct timeval time;

    ret = gettimeofday(&time, nullptr);
    if (ret < 0) {
        return ret;
    }

    return static_cast<int>(time.tv_sec * 1000 + time.tv_usec / 1000);
}
}  // namespace
class RSParallelManagerThreadTest : public testing::Test {
public:
    inline std::shared_ptr<Drawing::Surface> CreateDrawingSurface(int width, int height);
    void CreateTree();
    void DestroyTree();
    void threadInit();
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

public:
    NodeId id = DEFAULT_ID;
    std::shared_ptr<RSDisplayRenderNode> displayRenderNode = nullptr;
    std::shared_ptr<RSSurfaceRenderNode> rsSurfaceRenderNode = nullptr;
    std::shared_ptr<RSRenderNodeDrawable> renderNodeDrawable = nullptr;
    std::shared_ptr<Drawing::GPUContext> gpuContext = nullptr;
    std::shared_ptr<Drawing::Surface> g_surface = nullptr;
    std::shared_ptr<AppExecFwk::EventRunner> runner_ = nullptr;
    std::shared_ptr<AppExecFwk::EventHandler> handler_ = nullptr;
};

void RSParallelManagerThreadTest::SetUpTestCase()
{}
void RSParallelManagerThreadTest::TearDownTestCase()
{}
void RSParallelManagerThreadTest::SetUp()
{
    auto renderNode = std::make_shared<RSRenderNode>(id);
    ASSERT_NE(renderNode, nullptr);

    RSDisplayNodeConfig config;
    displayRenderNode = std::make_shared<RSDisplayRenderNode>(id, config);
    ASSERT_NE(displayRenderNode, nullptr);

    RSSurfaceRenderNodeConfig Sconfig;
    Sconfig.name = "photos0";
    rsSurfaceRenderNode = std::make_shared<RSSurfaceRenderNode>(Sconfig);
    ASSERT_NE(rsSurfaceRenderNode, nullptr);

    renderNodeDrawable =
        std::static_pointer_cast<RSRenderNodeDrawable>(DrawableV2::RSRenderNodeDrawableAdapter::OnGenerate(renderNode));
    ASSERT_NE(renderNodeDrawable, nullptr);

    threadInit();
}
void RSParallelManagerThreadTest::TearDown()
{
    runner_ = nullptr;
    handler_ = nullptr;
    displayRenderNode = nullptr;
    rsSurfaceRenderNode = nullptr;
    renderNodeDrawable = nullptr;
    gpuContext = nullptr;
}

inline std::shared_ptr<Drawing::Surface> RSParallelManagerThreadTest::CreateDrawingSurface(int width, int height)
{
    auto drawingContext = RsVulkanContext::GetSingleton().CreateDrawingContext();
    gpuContext = drawingContext;
    Drawing::ImageInfo info = Drawing::ImageInfo{
        width, height, Drawing::ColorType::COLORTYPE_RGBA_8888, Drawing::AlphaType::ALPHATYPE_PREMUL};
    return Drawing::Surface::MakeRenderTarget(gpuContext.get(), false, info);
}

void RSParallelManagerThreadTest::CreateTree()
{
    auto canvas1 = std::make_shared<RSCanvasRenderNode>(2);
    auto canvas2 = std::make_shared<RSCanvasRenderNode>(3);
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
    canvas1->repaintBoundaryWeight_ = 6;
    canvas2->repaintBoundaryWeight_ = 6;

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
    nodeMap.RegisterRenderNode(canvas1);
    nodeMap.RegisterRenderNode(canvas2);
}

void RSParallelManagerThreadTest::DestroyTree()
{
    rsSurfaceRenderNode->renderDrawable_ = nullptr;
    rsSurfaceRenderNode->ClearChildren();
    displayRenderNode->GetAllMainAndLeashSurfaces().clear();
    displayRenderNode->ClearChildren();
    rsSurfaceRenderNode->fullChildrenList_ = nullptr;
}

void RSParallelManagerThreadTest::threadInit()
{
    runner_ = AppExecFwk::EventRunner::Create("RSParallelManagerThreadTest");
    handler_ = std::make_shared<AppExecFwk::EventHandler>(runner_);
    ASSERT_NE(handler_, nullptr);
    RSRenderNodeGC &node = RSRenderNodeGC::Instance();
}

// HWTEST_F(RSParallelManagerThreadTest, subtreeParallelFailTest, TestSize.Level1)
// {
//     auto runner_new = AppExecFwk::EventRunner::Create("RSParallelManagerThreadTest2");
//     auto handler_new = std::make_shared<AppExecFwk::EventHandler>(runner_);

//     g_surface = CreateDrawingSurface(500, 500);
//     ASSERT_NE(g_surface.get(), nullptr);
//     auto tmp = std::make_shared<RSPaintFilterCanvas>(g_surface.get());

//     Drawing::Rect bounds = Drawing::Rect(0, 0, 0, 0);

//     auto displayDrawable =
//         static_cast<RSDisplayRenderNodeDrawable *>(RSDisplayRenderNodeDrawable::OnGenerate(displayRenderNode));
//     ASSERT_NE(displayDrawable, nullptr);

//     auto renderParams_ = std::make_unique<RSScreenRenderParams>(id);
//     ASSERT_NE(renderParams_, nullptr);

//     int time;
//     for (int i = 0; i < 5; i++) {
//         time = get_current_time_ms();
//         CreateTree();
//         RSUniRenderVisitor visitor;
//         visitor.QuickPrepareDisplayRenderNode(*displayRenderNode);
//         RSParallelManager::Singleton().HitPolicy(*displayRenderNode);
//         RSTaskMessage::RSTask task = [&, this]() -> void {
//             RSParallelManager::Singleton().Sync();
//             RSParallelManager::Singleton().Reset(tmp, renderParams_.get(), displayDrawable, true);
//             RSParallelManager::Singleton().OnQuickDraw(renderNodeDrawable.get(), *tmp);
//             bool ret = RSParallelManager::Singleton().OnDrawNodeDrawable(*tmp, bounds, renderNodeDrawable.get());
//             ASSERT_EQ(ret, true);
//             RSParallelManager::Singleton().WaitUntilSubTreeFinish(tmp);
//             gpuContext->FlushAndSubmit();
//             return;
//         };
//         handler_->PostTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
//         handler_new->PostTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
//         int time2 = get_current_time_ms() - time;
//         if (time2 <= 8) {
//             usleep(1000 * (8 - time2));
//         } else {
//             GTEST_LOG_(INFO) << "Running time greater than 8ms" << std::endl;
//         }
//     }
//     RSParallelManager::Singleton().WaitUntilSubTreeFinish(tmp);
// }

// HWTEST_F(RSParallelManagerThreadTest, subtreeParallelTest, TestSize.Level1)
// {
//     g_surface = CreateDrawingSurface(500, 500);
//     ASSERT_NE(g_surface.get(), nullptr);
//     auto tmp = std::make_shared<RSPaintFilterCanvas>(g_surface.get());

//     Drawing::Rect bounds = Drawing::Rect(0, 0, 0, 0);

//     auto renderParams_ = std::make_unique<RSScreenRenderParams>(id);
//     ASSERT_NE(renderParams_, nullptr);

//     auto displayDrawable =
//         static_cast<RSDisplayRenderNodeDrawable *>(RSDisplayRenderNodeDrawable::OnGenerate(displayRenderNode));
//     ASSERT_NE(displayDrawable, nullptr);

//     int time;
//     for (int i = 0; i < 5; i++) {
//         time = get_current_time_ms();
//         CreateTree();
//         RSParallelManager::Singleton().HitPolicy(*displayRenderNode);
//         RSTaskMessage::RSTask task = [&, this]() -> void {
//             RSParallelManager::Singleton().Sync();
//             RSParallelManager::Singleton().Reset(tmp, renderParams_.get(), displayDrawable, true);
//             RSParallelManager::Singleton().OnQuickDraw(renderNodeDrawable.get(), *tmp);
//             bool ret = RSParallelManager::Singleton().OnDrawNodeDrawable(*tmp, bounds, renderNodeDrawable.get());
//             ASSERT_EQ(ret, true);
//             RSParallelManager::Singleton().WaitUntilSubTreeFinish(tmp);
//             gpuContext->FlushAndSubmit();
//             return;
//         };
//         handler_->PostTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
//         int time2 = get_current_time_ms() - time;
//         if (time2 <= 8) {
//             usleep(1000 * (8 - time2));
//         } else {
//             GTEST_LOG_(INFO) << "Running time greater than 8ms" << std::endl;
//         }
//     }

//     RSParallelManager::Singleton().WaitUntilSubTreeFinish(tmp);
// }

static inline int64_t GetNanoSeconds()
{
    struct timespec ts {};
    clock_gettime(CLOCK_REALTIME, &ts);
    return ts.tv_sec * NANO + ts.tv_nsec;
}
class NodeBuilder {
public:
    virtual ~NodeBuilder() {}
    virtual void Build(RSContext& context, NodeId id, std::shared_ptr<RSRenderNode> parent) {}
protected:
    virtual void BuildMore() {}
    bool m_isStaticCached;
};

class SurfaceNodeBuilder : public NodeBuilder {
public:
    SurfaceNodeBuilder(bool isUiFirst):m_IsUiFirst(isUiFirst) { }

    void Build(RSContext& context, NodeId id, std::shared_ptr<RSRenderNode> parent) override  {
        SurfaceNodeCommandHelper::CreateWithConfig(context, id, "photos", 4, SurfaceWindowType::DEFAULT_WINDOW);
        auto currentSurfaceNode = context.GetMutableNodeMap().GetRenderNode<RSSurfaceRenderNode>(id);
        ASSERT_NE(currentSurfaceNode, nullptr);
        currentSurfaceNode->InitRenderParams();
        currentSurfaceNode->GetMutableRenderProperties().SetBounds({300, 300, 300, 0});
        currentSurfaceNode->SetSurfaceNodeType(RSSurfaceNodeType::LEASH_WINDOW_NODE);
        if(m_IsUiFirst) {
            currentSurfaceNode->SetSubThreadAssignable(true);
        }
        parent->AddChild(currentSurfaceNode);
    }
private:
    bool m_IsUiFirst;
};

class CanvasNodeBuilder :  public NodeBuilder {
public:
    CanvasNodeBuilder(bool isRB, bool typeModify, bool isLeafNode = false, const Vector4f& bounds = {300,300,300,0} ):
     m_IsRB(isRB), m_TypeModify(typeModify), m_IsLeafNode(isLeafNode), m_bounds(bounds) {

    }

    void Build(RSContext& context, NodeId id, std::shared_ptr<RSRenderNode> parent) override  {
        RSCanvasNodeCommandHelper::Create(context, static_cast<NodeId>(id), false);
        auto currentCanvasNode = context.GetMutableNodeMap().GetRenderNode<RSCanvasRenderNode>(id);
        ASSERT_NE(currentCanvasNode, nullptr);
        currentCanvasNode->GetMutableRenderProperties().SetBounds(m_bounds);
        if(m_IsRB || (m_IsLeafNode && id%2)) {
            currentCanvasNode->MarkRepaintBoundary(true);
        } 
        if(m_TypeModify) {
            RSNodeCommandHelper::MarkNodeGroup(context, id, true, true, false);
        }
        if(m_IsLeafNode) {
            currentCanvasNode->drawCmdListNeedSync_ = false;
            currentCanvasNode->UpdateDisplayList();
        }

        parent->AddChild(currentCanvasNode);
       // std::cout << "currentCanvasNode = " << currentCanvasNode.get() << " id = " << id << std::endl;
    }

private:
    bool m_IsRB;
    bool m_TypeModify;
    bool m_IsLeafNode;
    Vector4f m_bounds;
};

class RSParallelManagerDemoTest : public testing::Test {

public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
    void GenerateRBTestTree(int canvasNum, std::shared_ptr<NodeBuilder> surfaceBuilder, 
        std::shared_ptr<NodeBuilder> canvasBuilder, std::shared_ptr<NodeBuilder> canvasFinallyBuilder);
    void DistroyRBTestTree(int canvasNum = NODE_NUMBER);

protected:
    void Prepare(int SubTreeNodeNum = CANVASNODENUM);
    std::shared_ptr<DrawableV2::RSCanvasRenderNodeDrawable> GetParallelNodeDrawable(
        const std::shared_ptr<RSDisplayRenderNode> &display);
    void SyncNode();
    using TestFun = std::function<void(std::shared_ptr<RSRenderNode>)>;
    void ModifyTree(TestFun &&test);
    inline std::shared_ptr<Drawing::Surface> CreateDrawingSurface(int width, int height)
    {
        // auto drawingContext = RsVulkanContext::GetSingleton().CreateDrawingContext();
        // gpuContext = drawingContext;
        Drawing::ImageInfo info = Drawing::ImageInfo{
            width, height, Drawing::ColorType::COLORTYPE_RGBA_8888, Drawing::AlphaType::ALPHATYPE_PREMUL};
        return Drawing::Surface::MakeRenderTarget(uniRenderThread.GetRenderEngine()->GetRenderContext()->GetDrGPUContext(), false, info);
    }

protected:
    static constexpr NodeId CANVASNODENUM = 5;
    static constexpr NodeId DISPLAY_NODE_ID = 1uLL;
    static constexpr NodeId SURFACE_NODE_ID = DISPLAY_NODE_ID + 1;
    static constexpr NodeId CANVAS_NODE_ID = SURFACE_NODE_ID + CANVASNODENUM;
    static constexpr NodeId CURRENT_NODE_ID = CANVAS_NODE_ID + CANVASNODENUM;
    static constexpr NodeId NODE_NUMBER = 101;
    static constexpr int LEVEL_NODES = CURRENT_NODE_ID + 1;

    std::shared_ptr<RSDisplayRenderNode> displayNode = nullptr;
    std::unique_ptr<RSRenderThreadParams> renderThreadParams_ = nullptr;
    inline static std::shared_ptr<Drawing::GPUContext> gpuContext = nullptr;
    inline static RSUniRenderThread &uniRenderThread = RSUniRenderThread::Instance();
};

void RSParallelManagerDemoTest::SetUpTestCase()
{
#ifdef RS_ENABLE_VK
    RsVulkanContext::SetRecyclable(false);
#endif
    system::SetParameter("persist.sys.graphic.GpuApitype", "2");
    system::SetParameter("persist.sys.graphic.subtreeParallelEnable", "1");
    system::SetParameter("persist.sys.graphic.subtreeUnrestrictedStatus", "1");

    uniRenderThread.uniRenderEngine_ = std::make_shared<RSUniRenderEngine>();
    ASSERT_NE(uniRenderThread.uniRenderEngine_, nullptr);
    uniRenderThread.uniRenderEngine_->Init();
    gpuContext = uniRenderThread.GetRenderEngine()->GetRenderContext()->GetSharedDrGPUContext();
    uniRenderThread.runner_ = AppExecFwk::EventRunner::Create("RSUniRenderThreadDemoTest");
    ASSERT_NE(uniRenderThread.runner_, nullptr);
    uniRenderThread.handler_ = std::make_shared<AppExecFwk::EventHandler>(uniRenderThread.runner_);
    // auto &hgmCore = HgmCore::Instance();
    // hgmCore.hgmFrameRateMgr_ = std::make_unique<HgmFrameRateManager>();
    // runner_ = AppExecFwk::EventRunner::Create("RSUniRenderThreadDemoTest");
    // handler_ = std::make_shared<AppExecFwk::EventHandler>(runner_);
    // ASSERT_NE(handler_, nullptr);
    std::string str = "com.huawei.hmos.photos";
    RSMainThread::Instance()->SetFocusAppInfo(-1, -1, str, str, -1);
    
}

void RSParallelManagerDemoTest::TearDownTestCase()
{
    gpuContext = nullptr;
#if defined(RS_ENABLE_VK)
    uniRenderThread.GetRenderEngine()->GetRenderContext()->AbandonContext();
    uniRenderThread.GetRenderEngine()->GetRenderContext()->drGPUContext_->ReleaseResourcesAndAbandonContext();
    uniRenderThread.GetRenderEngine()->GetRenderContext()->drGPUContext_ = nullptr;
#endif
    singleton.protectedDrawingContextMap_.clear();
    singleton.drawingContextMap_.clear();
    sleep(25);  // wait 25s ensure async task is executed.
}

void RSParallelManagerDemoTest::SetUp()
{
    renderThreadParams_ = std::make_unique<RSRenderThreadParams>();
    ASSERT_NE(renderThreadParams_, nullptr);
    renderThreadParams_->SetContext(RSMainThread::Instance()->GetContext().shared_from_this());
    renderThreadParams_->SetOcclusionEnabled(true);
}

void RSParallelManagerDemoTest::TearDown()
{
    displayNode = nullptr;
    renderThreadParams_ = nullptr;
}

void RSParallelManagerDemoTest::DistroyRBTestTree(int canvasNum)
{
    auto clear = [&](std::shared_ptr<RSRenderNode> node) {
        node->ClearChildren();
        node->RemoveFromTree();
        RSMainThread::Instance()->GetContext().GetMutableNodeMap().UnregisterRenderNode(node->GetId());
    };
    ModifyTree(clear);
}

// surface下面直接挂canvas不行？
void RSParallelManagerDemoTest::GenerateRBTestTree(int canvasNum, std::shared_ptr<NodeBuilder> surfaceBuilder, 
std::shared_ptr<NodeBuilder> canvasBuilder, std::shared_ptr<NodeBuilder> canvasFinallyBuilder)
{
    RSContext &context = RSMainThread::Instance()->GetContext();
    RSDisplayNodeConfig config;
    // Display Node
    DisplayNodeCommandHelper::Create(context, DISPLAY_NODE_ID, config);
    displayNode = context.GetMutableNodeMap().GetRenderNode<RSDisplayRenderNode>(DISPLAY_NODE_ID);
    ASSERT_NE(displayNode, nullptr);
    displayNode->InitRenderParams();
    displayNode->GetMutableRenderProperties().SetBounds({1000, 1000, 1000, 0});

    for (NodeId currentId = SURFACE_NODE_ID, nodeId = CANVAS_NODE_ID; currentId < CANVAS_NODE_ID; ++currentId) {
        surfaceBuilder->Build(context, currentId, displayNode);
        auto currentSurfaceNode = context.GetMutableNodeMap().GetRenderNode<RSSurfaceRenderNode>(currentId);
        canvasBuilder->Build(context, nodeId, currentSurfaceNode);
        auto currentCanvasNode = context.GetMutableNodeMap().GetRenderNode<RSCanvasRenderNode>(nodeId);
        ++nodeId;

        // canvas node
        int count = 0;
        for (NodeId canvasNodeId = CURRENT_NODE_ID; count < canvasNum; ++canvasNodeId, ++count) {
            NodeId tmpNodeId = canvasNodeId + canvasNum * (nodeId - CANVAS_NODE_ID);
            canvasFinallyBuilder->Build(context, tmpNodeId, currentCanvasNode);
        }
        currentCanvasNode->drawCmdListNeedSync_ = false;
        currentCanvasNode->UpdateDisplayList();
        currentCanvasNode->GenerateFullChildrenList();
        std::cout << "CanvasNode size = " << currentCanvasNode->GetChildrenCount() << std::endl;
        ASSERT_EQ(canvasNum, currentCanvasNode->GetChildrenCount());
        currentSurfaceNode->GenerateFullChildrenList();
        currentSurfaceNode->drawCmdListNeedSync_ = false;
        currentSurfaceNode->UpdateDisplayList();
    }
    displayNode->GenerateFullChildrenList();
    std::cout << "currentSurfaceNode size = " << displayNode->GetChildrenCount() << std::endl;
    ASSERT_EQ(CANVAS_NODE_ID - SURFACE_NODE_ID, displayNode->GetChildrenCount());
    displayNode->drawCmdListNeedSync_ = false;
    displayNode->UpdateDisplayList();
}

void RSParallelManagerDemoTest::Prepare(int subTreeNodeNum)
{
    auto visitor = std::make_shared<RSUniRenderVisitor>();
    visitor->SetProcessorRenderEngine(uniRenderThread.GetRenderEngine());
    visitor->SetUniRenderThreadParam(renderThreadParams_);
    {
        {
            visitor->screenManager_ = CreateOrGetScreenManager();
            ASSERT_NE(visitor->screenManager_, nullptr);
            ScreenId screenId = 0;
            auto rsScreen = std::make_shared<OHOS::Rosen::impl::RSScreen>(
                screenId, false, HdiOutput::CreateHdiOutput(screenId), nullptr);
            rsScreen->screenType_ = EXTERNAL_TYPE_SCREEN;
            visitor->screenManager_->MockHdiScreenConnected(rsScreen);
            displayNode->screenId_ = screenId;
            visitor->curDisplayNode_ = displayNode;
            visitor->CheckMergeDisplayDirtyByRoundCornerDisplay();
            auto start = GetNanoSeconds();
            displayNode->SetSubTreeDirty(true);
            visitor->QuickPrepareDisplayRenderNode(*displayNode);
            ASSERT_EQ(displayNode->GetSubtreeParallelNodes().size(), subTreeNodeNum);
            std::cout << "displayNode->GetSubtreeParallelNodes().size() = "
                      << displayNode->GetSubtreeParallelNodes().size() << std::endl;
            std::cout << "displayNode->GetRepaintBoundaryWeight() = " << displayNode->GetRepaintBoundaryWeight()
                      << std::endl;
            auto itr = displayNode->GetSubtreeParallelNodes().begin();
            while (itr != displayNode->GetSubtreeParallelNodes().end()) {
                std::cout << "RB node id  = " << *itr << std::endl;
                std::shared_ptr<RSRenderNode> parallelNode =
                    RSMainThread::Instance()->GetContext().GetMutableNodeMap().GetRenderNode<RSCanvasRenderNode>(*itr);
                std::cout << "parallelNode->GetRepaintBoundaryWeight() = " << parallelNode->GetRepaintBoundaryWeight()
                          << std::endl;
                ++itr;
            }
            auto end = GetNanoSeconds();
            std::cout << 1.0 * (end - start) / NANO * 1000 << "ms" << std::endl;
        }
        // visitor->renderEngine_->ResetCurrentContext();
    }
}

std::shared_ptr<DrawableV2::RSCanvasRenderNodeDrawable> RSParallelManagerDemoTest::GetParallelNodeDrawable(
    const std::shared_ptr<RSDisplayRenderNode> &display)
{
    NodeId parallelNodeId = *(display->GetSubtreeParallelNodes().begin());
    std::shared_ptr<RSRenderNode> parallelNode =
        RSMainThread::Instance()->GetContext().GetMutableNodeMap().GetRenderNode<RSCanvasRenderNode>(parallelNodeId);

    return std::static_pointer_cast<DrawableV2::RSCanvasRenderNodeDrawable>(
        DrawableV2::RSRenderNodeDrawableAdapter::OnGenerate(parallelNode));
}

void RSParallelManagerDemoTest::ModifyTree(TestFun &&test)
{
    for (auto &surface : *(displayNode->GetChildren())) {
        if (!surface) {
            continue;
        }
        for (auto &canvas : *(surface->GetChildren())) {
            if (!canvas) {
                continue;
            }

            for (auto &itr : *(canvas->GetChildren())) {
                if (!itr) {
                    continue;
                }
                test(itr);
            }
            test(canvas);
        }
        test(surface);
    }
    test(displayNode);
}

void RSParallelManagerDemoTest::SyncNode()
{
    auto sync = [&](std::shared_ptr<RSRenderNode> node) { node->Sync(); };
    ModifyTree(sync);
    uniRenderThread.Sync(std::move(renderThreadParams_));
    RSParallelManager::Singleton().Sync();
}

HWTEST_F(RSParallelManagerDemoTest, RSParallelTest_Prepare_canvas_is_not_RB, TestSize.Level1)
{
    int canvasNum = NODE_NUMBER;
    std::shared_ptr<NodeBuilder> surfaceBuilder = std::make_shared<SurfaceNodeBuilder>(false);
    std::shared_ptr<NodeBuilder> canvasBuilder  = std::make_shared<CanvasNodeBuilder>(false, false);
    std::shared_ptr<NodeBuilder> canvasFinallyBuilder  = std::make_shared<CanvasNodeBuilder>(true, false, true);
    GenerateRBTestTree(canvasNum, surfaceBuilder, canvasBuilder, canvasFinallyBuilder);
    Prepare(0);
    DistroyRBTestTree(canvasNum);
}

HWTEST_F(RSParallelManagerDemoTest, RSParallelTest_Prepare_all_children_not_RB, TestSize.Level1)
{
    int canvasNum = NODE_NUMBER;
    std::shared_ptr<NodeBuilder> surfaceBuilder = std::make_shared<SurfaceNodeBuilder>(false);
    std::shared_ptr<NodeBuilder> canvasBuilder  = std::make_shared<CanvasNodeBuilder>(true, false);
    std::shared_ptr<NodeBuilder> canvasFinallyBuilder  = std::make_shared<CanvasNodeBuilder>(false, false, true);
    GenerateRBTestTree(canvasNum, surfaceBuilder, canvasBuilder, canvasFinallyBuilder);
    Prepare(0);
    DistroyRBTestTree(canvasNum);
}

HWTEST_F(RSParallelManagerDemoTest, RSParallelTest_Prepare_CanvasNum_Less_5, TestSize.Level1)
{
    int canvasNum = 4;
    std::shared_ptr<NodeBuilder> surfaceBuilder = std::make_shared<SurfaceNodeBuilder>(false);
    std::shared_ptr<NodeBuilder> canvasBuilder  = std::make_shared<CanvasNodeBuilder>(true, false);
    std::shared_ptr<NodeBuilder> canvasFinallyBuilder  = std::make_shared<CanvasNodeBuilder>(true, false, true);
    GenerateRBTestTree(canvasNum, surfaceBuilder, canvasBuilder, canvasFinallyBuilder);
    Prepare(0);
    DistroyRBTestTree(canvasNum);
}

HWTEST_F(RSParallelManagerDemoTest, RSParallelTest_Prepare_Cache_Type_Modified, TestSize.Level1)
{
    int canvasNum = NODE_NUMBER;
    std::shared_ptr<NodeBuilder> surfaceBuilder = std::make_shared<SurfaceNodeBuilder>(false);
    std::shared_ptr<NodeBuilder> canvasBuilder  = std::make_shared<CanvasNodeBuilder>(true, false);
    std::shared_ptr<NodeBuilder> canvasFinallyBuilder  = std::make_shared<CanvasNodeBuilder>(true, true, true);
    GenerateRBTestTree(canvasNum, surfaceBuilder, canvasBuilder, canvasFinallyBuilder);
    Prepare(0);
    DistroyRBTestTree(canvasNum);
}

HWTEST_F(RSParallelManagerDemoTest, RSParallelTest_Prepare_Surface_is_Uifirst, TestSize.Level1)
{
    int canvasNum = NODE_NUMBER;
    std::shared_ptr<NodeBuilder> surfaceBuilder = std::make_shared<SurfaceNodeBuilder>(true);
    std::shared_ptr<NodeBuilder> canvasBuilder  = std::make_shared<CanvasNodeBuilder>(true, false);
    std::shared_ptr<NodeBuilder> canvasFinallyBuilder  = std::make_shared<CanvasNodeBuilder>(true, false, true);
    GenerateRBTestTree(canvasNum, surfaceBuilder, canvasBuilder, canvasFinallyBuilder);
    Prepare(0);
    DistroyRBTestTree(canvasNum);
}

HWTEST_F(RSParallelManagerDemoTest, RSParallelTest_Prepare, TestSize.Level1)
{
    int canvasNum = NODE_NUMBER;
    std::shared_ptr<NodeBuilder> surfaceBuilder = std::make_shared<SurfaceNodeBuilder>(false);
    std::shared_ptr<NodeBuilder> canvasBuilder  = std::make_shared<CanvasNodeBuilder>(true, false);
    std::shared_ptr<NodeBuilder> canvasFinallyBuilder  = std::make_shared<CanvasNodeBuilder>(true, false, true);
    GenerateRBTestTree(canvasNum, surfaceBuilder, canvasBuilder, canvasFinallyBuilder);
    Prepare();
    DistroyRBTestTree();
}


HWTEST_F(RSParallelManagerDemoTest, RSParallelTest_Process_weight_less_50, TestSize.Level1)
{
    int canvasNum = 10;
    std::shared_ptr<NodeBuilder> surfaceBuilder = std::make_shared<SurfaceNodeBuilder>(false);
    std::shared_ptr<NodeBuilder> canvasBuilder  = std::make_shared<CanvasNodeBuilder>(true, false);
    std::shared_ptr<NodeBuilder> canvasFinallyBuilder  = std::make_shared<CanvasNodeBuilder>(true, false, true);
    GenerateRBTestTree(canvasNum, surfaceBuilder, canvasBuilder, canvasFinallyBuilder);
    Prepare();
    // sync
    SyncNode();
    
    Drawing::Rect bounds = Drawing::Rect(1000, 1000, 1000, 0);
    auto displayDrawable = std::static_pointer_cast<DrawableV2::RSDisplayRenderNodeDrawable>(
        DrawableV2::RSRenderNodeDrawableAdapter::OnGenerate(displayNode));
    ASSERT_NE(displayDrawable, nullptr);

    const auto &renderParams = displayDrawable->GetRenderParams();
    ASSERT_NE(renderParams, nullptr);

    auto displayRenderParams = static_cast<RSScreenRenderParams *>(renderParams.get());
    ASSERT_NE(displayRenderParams, nullptr);
    auto g_surface = CreateDrawingSurface(1000,1000);
    ASSERT_NE(g_surface.get(), nullptr);
    auto canvas = std::make_shared<RSPaintFilterCanvas>(g_surface.get());
    ASSERT_NE(canvas, nullptr);
    canvas->SetWeakSurface(g_surface);
    std::unique_ptr<RSRenderThreadParams> renderThreadParams = std::make_unique<RSRenderThreadParams>();
    RSRenderThreadParamsManager::Instance().SetRSRenderThreadParams(std::move(renderThreadParams));
    auto &uniParam = RSRenderThreadParamsManager::Instance().GetRSRenderThreadParams();
    ASSERT_NE(uniParam, nullptr);

    // process
    uniRenderThread.WaitUntilDisplayNodeBufferReleased(*displayDrawable);
    uint32_t refreshRate = 120;
    RSParallelManager::Singleton().Reset(canvas, displayRenderParams, displayDrawable.get(), false, refreshRate);
    bool ret =
        RSParallelManager::Singleton().OnDrawDisplayNodeDrawable(displayDrawable.get(), canvas, displayRenderParams);
    ASSERT_FALSE(ret);
    gpuContext->FlushAndSubmit();
    auto renderNodeDrawable = GetParallelNodeDrawable(displayNode);
    ASSERT_FALSE(renderNodeDrawable->GetSubTreeParallel());
    
    DistroyRBTestTree(canvasNum);
}

HWTEST_F(RSParallelManagerDemoTest, RSParallelTest_Process, TestSize.Level1)
{
    int canvasNum = NODE_NUMBER;
    std::shared_ptr<NodeBuilder> surfaceBuilder = std::make_shared<SurfaceNodeBuilder>(false);
    std::shared_ptr<NodeBuilder> canvasBuilder  = std::make_shared<CanvasNodeBuilder>(true, false);
    std::shared_ptr<NodeBuilder> canvasFinallyBuilder  = std::make_shared<CanvasNodeBuilder>(true, false, true);
    GenerateRBTestTree(canvasNum, surfaceBuilder, canvasBuilder, canvasFinallyBuilder);
    
    // prepare
    Prepare();
    ASSERT_NE(displayNode, nullptr);
    RSParallelManager::Singleton().HitPolicy(*displayNode);

    // sync
    SyncNode();

    Drawing::Rect bounds = Drawing::Rect(1000, 1000, 1000, 0);
    auto displayDrawable = std::static_pointer_cast<DrawableV2::RSDisplayRenderNodeDrawable>(
        DrawableV2::RSRenderNodeDrawableAdapter::OnGenerate(displayNode));
    ASSERT_NE(displayDrawable, nullptr);

    const auto &renderParams = displayDrawable->GetRenderParams();
    ASSERT_NE(renderParams, nullptr);

    auto displayRenderParams = static_cast<RSScreenRenderParams *>(renderParams.get());
    ASSERT_NE(displayRenderParams, nullptr);
    auto g_surface = CreateDrawingSurface(1000,1000);
    ASSERT_NE(g_surface.get(), nullptr);
    auto canvas = std::make_shared<RSPaintFilterCanvas>(g_surface.get());
    ASSERT_NE(canvas, nullptr);
    canvas->SetWeakSurface(g_surface);
    std::unique_ptr<RSRenderThreadParams> renderThreadParams = std::make_unique<RSRenderThreadParams>();
    RSRenderThreadParamsManager::Instance().SetRSRenderThreadParams(std::move(renderThreadParams));
    auto &uniParam = RSRenderThreadParamsManager::Instance().GetRSRenderThreadParams();
    ASSERT_NE(uniParam, nullptr);

    // process
    uniRenderThread.WaitUntilDisplayNodeBufferReleased(*displayDrawable);
    uint32_t refreshRate = 120;
    RSParallelManager::Singleton().Reset(canvas, displayRenderParams, displayDrawable.get(), false, refreshRate);
    bool ret =
        RSParallelManager::Singleton().OnDrawDisplayNodeDrawable(displayDrawable.get(), canvas, displayRenderParams);
    ASSERT_TRUE(ret);

    auto renderNodeDrawable = GetParallelNodeDrawable(displayNode);
    ASSERT_TRUE(renderNodeDrawable->GetSubTreeParallel());
    RSParallelManager::Singleton().WaitUntilSubTreeFinish(canvas);
    gpuContext->FlushAndSubmit();
    RSParallelManager::Singleton().WaitUntilSubTreeFinish(canvas);
    DistroyRBTestTree();
}

HWTEST_F(RSParallelManagerDemoTest, RSParallelTest_Not_Parallel_When_Not_UifirstIdle, TestSize.Level1)
{
    int canvasNum = NODE_NUMBER;
    std::shared_ptr<NodeBuilder> surfaceBuilder = std::make_shared<SurfaceNodeBuilder>(false);
    std::shared_ptr<NodeBuilder> canvasBuilder  = std::make_shared<CanvasNodeBuilder>(true, false);
    std::shared_ptr<NodeBuilder> canvasFinallyBuilder  = std::make_shared<CanvasNodeBuilder>(true, false, true);
    GenerateRBTestTree(canvasNum, surfaceBuilder, canvasBuilder, canvasFinallyBuilder);
    
    // prepare
    Prepare();
    ASSERT_NE(displayNode, nullptr);
    RSParallelManager::Singleton().HitPolicy(*displayNode);

    // sync
    SyncNode();

    Drawing::Rect bounds = Drawing::Rect(1000, 1000, 1000, 0);
    auto displayDrawable = std::static_pointer_cast<DrawableV2::RSDisplayRenderNodeDrawable>(
        DrawableV2::RSRenderNodeDrawableAdapter::OnGenerate(displayNode));
    ASSERT_NE(displayDrawable, nullptr);

    const auto &renderParams = displayDrawable->GetRenderParams();
    ASSERT_NE(renderParams, nullptr);

    auto displayRenderParams = static_cast<RSScreenRenderParams *>(renderParams.get());
    ASSERT_NE(displayRenderParams, nullptr);

    auto& curAllSurfaces = displayRenderParams->GetAllMainAndLeashSurfaceDrawables();
    for (auto surface : curAllSurfaces) {
        auto* surfaceParams = static_cast<RSSurfaceRenderParams*>(surface->GetRenderParams().get());
        surfaceParams->SetUifirstNodeEnableParam(MultiThreadCacheType::NONFOCUS_WINDOW);
    }

    auto g_surface = CreateDrawingSurface(1000,1000);
    ASSERT_NE(g_surface.get(), nullptr);
    auto canvas = std::make_shared<RSPaintFilterCanvas>(g_surface.get());
    ASSERT_NE(canvas, nullptr);
    canvas->SetWeakSurface(g_surface);
    std::unique_ptr<RSRenderThreadParams> renderThreadParams = std::make_unique<RSRenderThreadParams>();
    RSRenderThreadParamsManager::Instance().SetRSRenderThreadParams(std::move(renderThreadParams));
    auto &uniParam = RSRenderThreadParamsManager::Instance().GetRSRenderThreadParams();
    ASSERT_NE(uniParam, nullptr);

    // process
    uint32_t refreshRate = 120;
    uniRenderThread.WaitUntilDisplayNodeBufferReleased(*displayDrawable);
    RSParallelManager::Singleton().Reset(canvas, displayRenderParams, displayDrawable.get(), true, refreshRate);
    bool ret =
        RSParallelManager::Singleton().OnDrawDisplayNodeDrawable(displayDrawable.get(), canvas, displayRenderParams);
    ASSERT_TRUE(ret);

    auto renderNodeDrawable = GetParallelNodeDrawable(displayNode);
    ASSERT_TRUE(renderNodeDrawable->GetSubTreeParallel());
    RSParallelManager::Singleton().WaitUntilSubTreeFinish(canvas);
    gpuContext->FlushAndSubmit();
    uniRenderThread.WaitUntilDisplayNodeBufferReleased(*displayDrawable);
    RSParallelManager::Singleton().WaitUntilSubTreeFinish(canvas);
    DistroyRBTestTree();
}

// HWTEST_F(RSParallelManagerDemoTest, RSParallelTest_Process_With_MultiThread, TestSize.Level1)
// {
//     GenerateRBTestTree();
//     // prepare
//     Prepare();
//     ASSERT_NE(displayNode, nullptr);
//     RSParallelManager::Singleton().HitPolicy(*displayNode);

//     // sync
//     SyncNode();

//     auto displayDrawable = std::static_pointer_cast<DrawableV2::RSDisplayRenderNodeDrawable>(
//         DrawableV2::RSRenderNodeDrawableAdapter::OnGenerate(displayNode));
//     ASSERT_NE(displayDrawable, nullptr);

//     const auto &renderParams = displayDrawable->GetRenderParams();
//     ASSERT_NE(renderParams, nullptr);

//     auto displayRenderParams = static_cast<RSScreenRenderParams *>(renderParams.get());
//     ASSERT_NE(renderParams, nullptr);

//     auto g_surface = CreateDrawingSurface(1000,1000);
//     ASSERT_NE(g_surface.get(), nullptr);

//     auto canvas = std::make_shared<RSPaintFilterCanvas>(g_surface.get());
//     canvas->SetWeakSurface(g_surface);

//     std::unique_ptr<RSRenderThreadParams> renderThreadParams = std::make_unique<RSRenderThreadParams>();
//     RSRenderThreadParamsManager::Instance().SetRSRenderThreadParams(std::move(renderThreadParams));
//     auto &uniParam = RSRenderThreadParamsManager::Instance().GetRSRenderThreadParams();
//     ASSERT_NE(uniParam, nullptr);

//     auto renderNodeDrawable = GetParallelNodeDrawable(displayNode);
//     ASSERT_TRUE(renderNodeDrawable->GetSubTreeParallel());

//     RSParallelManager::Singleton().HitPolicy(*displayNode);
//     Drawing::Rect bounds = Drawing::Rect(1000, 1000, 1000, 0);
//     for (int i = 0; i < 5; i++) {
//         int time = get_current_time_ms();
//         RSTaskMessage::RSTask task = [&]() -> void {
//             RSParallelManager::Singleton().Sync();
//             RSParallelManager::Singleton().Reset(canvas, displayRenderParams, displayDrawable.get(), false);
//             bool ret = RSParallelManager::Singleton().OnDrawDisplayNodeDrawable(
//                 displayDrawable.get(), canvas, displayRenderParams);
//             ASSERT_TRUE(ret);
//             RSParallelManager::Singleton().WaitUntilSubTreeFinish(canvas);
//             uniRenderThread.GetRenderEngine()->GetRenderContext()->GetDrGPUContext()->FlushAndSubmit();
//             return;
//         };

//         handler_->PostTask(task, AppExecFwk::EventQueue::Priority::IMMEDIATE);
//         int time2 = get_current_time_ms() - time;
//         if (time2 <= 8) {
//             usleep(1000 * (8 - time2));
//         } else {
//             GTEST_LOG_(INFO) << "Running time greater than 8ms" << std::endl;
//         }
//     }
//     RSParallelManager::Singleton().WaitUntilSubTreeFinish(canvas);
//     DistroyRBTestTree();
// }

}  // namespace OHOS::Rosen
