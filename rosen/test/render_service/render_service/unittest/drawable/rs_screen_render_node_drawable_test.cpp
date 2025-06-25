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

#include "drawable/rs_screen_render_node_drawable.h"
#include "params/rs_screen_render_params.h"
#include "params/rs_render_thread_params.h"
#include "pipeline/rs_screen_render_node.h"
#include "pipeline/hardware_thread/rs_hardware_thread.h"
#include "pipeline/render_thread/rs_render_engine.h"
#include "pipeline/render_thread/rs_uni_render_thread.h"
#include "pipeline/render_thread/rs_uni_render_util.h"
#include "platform/drawing/rs_surface_converter.h"
#include "screen_manager/rs_screen.h"
#include "pipeline/rs_surface_render_node.h"
#include "drawable/rs_surface_render_node_drawable.h"
#include "rs_trace.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Rosen::DrawableV2;

namespace OHOS::Rosen {
namespace {
constexpr int32_t DEFAULT_CANVAS_SIZE = 100;
constexpr NodeId DEFAULT_ID = 0xFFFF;
constexpr NodeId DEFAULT_SCREEN_NODE_ID = 9;
constexpr NodeId DEFAULT_SURFACE_NODE_ID = 10;
constexpr NodeId DEFAULT_RENDER_NODE_ID = 11;
}

class RSScreenRenderNodeDrawableTest : public testing::Test {
public:
    std::shared_ptr<RSScreenRenderNode> screenNode_;
    RSRenderNodeDrawableAdapter* drawable_ = nullptr;
    RSScreenRenderNodeDrawable* screenDrawable_ = nullptr;

    std::shared_ptr<Drawing::Canvas> drawingCanvas_ = nullptr;

    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

    static inline NodeId id = DEFAULT_ID;
};

void RSScreenRenderNodeDrawableTest::SetUpTestCase()
{
#ifdef RS_ENABLE_VK
    RsVulkanContext::SetRecyclable(false);
#endif
}

void RSScreenRenderNodeDrawableTest::TearDownTestCase() {}

void RSScreenRenderNodeDrawableTest::SetUp()
{
    RSScreenNodeConfig config;
    screenNode_ = std::make_shared<RSScreenRenderNode>(DEFAULT_ID, config);
    if (!screenNode_) {
        RS_LOGE("RSScreenRenderNodeDrawableTest: failed to create screen node.");
        return;
    }

    drawable_ = RSScreenRenderNodeDrawable::OnGenerate(screenNode_);
    if (!drawable_) {
        RS_LOGE("RSScreenRenderNodeDrawableTest: failed to create RSRenderNodeDrawableAdapter.");
        return;
    }

    screenDrawable_ = static_cast<RSScreenRenderNodeDrawable*>(drawable_);
    if (!screenDrawable_) {
        RS_LOGE("RSScreenRenderNodeDrawableTest: failed to create drawable.");
        return;
    }

    screenDrawable_->renderParams_ = std::make_unique<RSScreenRenderParams>(id);
    if (!drawable_->renderParams_) {
        RS_LOGE("RSScreenRenderNodeDrawableTest: failed to init render params.");
        return;
    }

    // generate canvas for screenDrawable_
    drawingCanvas_ = std::make_unique<Drawing::Canvas>(DEFAULT_CANVAS_SIZE, DEFAULT_CANVAS_SIZE);
    if (drawingCanvas_) {
        screenDrawable_->curCanvas_ = std::make_shared<RSPaintFilterCanvas>(drawingCanvas_.get());
    }
}

void RSScreenRenderNodeDrawableTest::TearDown() {}

/**
 * @tc.name: CreateScreenRenderNodeDrawableTest
 * @tc.desc: Test If ScreenRenderNodeDrawable Can Be Created
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, CreateScreenRenderNodeDrawable, TestSize.Level1)
{
    RSScreenNodeConfig config;
    NodeId id = 1;
    auto screenNode = std::make_shared<RSScreenRenderNode>(id, config);
    auto drawable = RSScreenRenderNodeDrawable::OnGenerate(screenNode);
    ASSERT_NE(drawable, nullptr);
}

/**
 * @tc.name: RectVectorToStringTest001
 * @tc.desc: Test RectVectorToString with empty vector
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, RectVectorToStringTest001, TestSize.Level1)
{
    std::vector<RectI> emptyRects;
    std::string result = RectVectorToString(emptyRects);
    EXPECT_EQ(result, "");
}

/**
 * @tc.name: RectVectorToStringTest002
 * @tc.desc: Test RectVectorToString with non-empty vector
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, RectVectorToStringTest002, TestSize.Level1)
{
    std::vector<RectI> rects;
    rects.emplace_back(0, 0, 10, 10);
    rects.emplace_back(20, 20, 30, 30);
    std::string result = RectVectorToString(rects);
    EXPECT_FALSE(result.empty());
    EXPECT_TRUE(result.find("0") != std::string::npos);
}

/**
 * @tc.name: GetFlippedRegionTest001
 * @tc.desc: Test GetFlippedRegion with empty rects
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, GetFlippedRegionTest001, TestSize.Level1)
{
    std::vector<RectI> emptyRects;
    ScreenInfo screenInfo;
    screenInfo.width = 100;
    screenInfo.height = 100;
    
    Drawing::Region region = GetFlippedRegion(emptyRects, screenInfo);
    EXPECT_TRUE(region.IsEmpty());
}

/**
 * @tc.name: GetFlippedRegionTest002
 * @tc.desc: Test GetFlippedRegion with non-empty rects
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, GetFlippedRegionTest002, TestSize.Level1)
{
    std::vector<RectI> rects;
    rects.emplace_back(0, 0, 10, 10);
    rects.emplace_back(20, 20, 30, 30);
    
    ScreenInfo screenInfo;
    screenInfo.width = 100;
    screenInfo.height = 100;
    
    Drawing::Region region = GetFlippedRegion(rects, screenInfo);
    EXPECT_FALSE(region.IsEmpty());
}

/**
 * @tc.name: GetFlippedRegionTest003
 * @tc.desc: Test GetFlippedRegion with Vulkan API type
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, GetFlippedRegionTest003, TestSize.Level1)
{
#ifdef RS_ENABLE_VK
    auto originalApiType = RSSystemProperties::GetGpuApiType();
    RSSystemProperties::SetGpuApiType(GpuApiType::VULKAN);
    
    std::vector<RectI> rects;
    rects.emplace_back(0, 0, 10, 10);
    
    ScreenInfo screenInfo;
    screenInfo.width = 100;
    screenInfo.height = 100;
    
    Drawing::Region region = GetFlippedRegion(rects, screenInfo);
    EXPECT_FALSE(region.IsEmpty());
    
    RSSystemProperties::SetGpuApiType(originalApiType);
#endif
}

/**
 * @tc.name: GetFlippedRegionTest004
 * @tc.desc: Test GetFlippedRegion with DDGR API type
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, GetFlippedRegionTest004, TestSize.Level1)
{
#ifdef RS_ENABLE_VK
    auto originalApiType = RSSystemProperties::GetGpuApiType();
    RSSystemProperties::SetGpuApiType(GpuApiType::DDGR);
    
    std::vector<RectI> rects;
    rects.emplace_back(0, 0, 10, 10);
    
    ScreenInfo screenInfo;
    screenInfo.width = 100;
    screenInfo.height = 100;
    
    Drawing::Region region = GetFlippedRegion(rects, screenInfo);
    EXPECT_FALSE(region.IsEmpty());
    
    RSSystemProperties::SetGpuApiType(originalApiType);
#endif
}

/**
 * @tc.name: DoScreenRcdTaskTest001
 * @tc.desc: Test DoScreenRcdTask with null processor
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, DoScreenRcdTaskTest001, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    
    std::shared_ptr<RSProcessor> nullProcessor = nullptr;
    DoScreenRcdTask(*params, nullProcessor);
    // Should return early without crash
}

/**
 * @tc.name: DoScreenRcdTaskTest002
 * @tc.desc: Test DoScreenRcdTask with invalid screen state
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, DoScreenRcdTaskTest002, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::HARDWARE_COMPOSITE);
    params->screenInfo_.state = ScreenState::HDI_OUTPUT_DISABLE;
    
    DoScreenRcdTask(*params, processor);
    // Should return early due to invalid state
}

/**
 * @tc.name: DoScreenRcdTaskTest003
 * @tc.desc: Test DoScreenRcdTask with valid state and empty drawables
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, DoScreenRcdTaskTest003, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::HARDWARE_COMPOSITE);
    params->screenInfo_.state = ScreenState::HDI_OUTPUT_ENABLE;
    
    DoScreenRcdTask(*params, processor);
    // Should complete without crash
}

/**
 * @tc.name: RequestFrameTest001
 * @tc.desc: Test RequestFrame with null render engine
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, RequestFrameTest001, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::HARDWARE_COMPOSITE);
    
    // Backup original render engine
    auto originalEngine = RSUniRenderThread::Instance().GetRenderEngine();
    RSUniRenderThread::Instance().uniRenderEngine_ = nullptr;
    
    auto renderFrame = screenDrawable_->RequestFrame(*params, processor);
    EXPECT_EQ(renderFrame, nullptr);
    
    // Restore original render engine
    RSUniRenderThread::Instance().uniRenderEngine_ = originalEngine;
}

/**
 * @tc.name: RequestFrameTest002
 * @tc.desc: Test RequestFrame with processor init failed
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, RequestFrameTest002, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    
    std::shared_ptr<RSProcessor> nullProcessor = nullptr;
    auto renderFrame = screenDrawable_->RequestFrame(*params, nullProcessor);
    EXPECT_EQ(renderFrame, nullptr);
}

/**
 * @tc.name: RequestFrameTest003
 * @tc.desc: Test RequestFrame with HEBC disabled
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, RequestFrameTest003, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    
    // Set HEBC status to NOT_USE_HEBC
    RSAncoManager::Instance()->SetAncoHebcStatus(AncoHebcStatus::NOT_USE_HEBC);
    
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::HARDWARE_COMPOSITE);
    if (RSUniRenderThread::Instance().GetRenderEngine()) {
        auto renderFrame = screenDrawable_->RequestFrame(*params, processor);
        // Frame may be null due to other conditions, but HEBC logic should be tested
    }
    
    // Reset HEBC status
    RSAncoManager::Instance()->SetAncoHebcStatus(AncoHebcStatus::INITIAL);
}

/**
 * @tc.name: ClipRegionTest001
 * @tc.desc: Test ClipRegion with empty region
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, ClipRegionTest001, TestSize.Level1)
{
    Drawing::Canvas canvas(100, 100);
    Drawing::Region emptyRegion;
    
    ClipRegion(canvas, emptyRegion);
    // Should clip to empty rect without crash
}

/**
 * @tc.name: ClipRegionTest002
 * @tc.desc: Test ClipRegion with rect region
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, ClipRegionTest002, TestSize.Level1)
{
    Drawing::Canvas canvas(100, 100);
    Drawing::Region region;
    region.SetRect(Drawing::RectI(0, 0, 50, 50));
    
    ClipRegion(canvas, region);
    // Should clip to rect region without crash
}

/**
 * @tc.name: ClipRegionTest003
 * @tc.desc: Test ClipRegion with complex region and Vulkan
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, ClipRegionTest003, TestSize.Level1)
{
    Drawing::Canvas canvas(100, 100);
    Drawing::Region region;
    region.SetRect(Drawing::RectI(0, 0, 50, 50));
    Drawing::Region region2;
    region2.SetRect(Drawing::RectI(25, 25, 75, 75));
    region.Op(region2, Drawing::RegionOp::UNION);
    
#ifdef RS_ENABLE_VK
    auto originalApiType = RSSystemProperties::GetGpuApiType();
    RSSystemProperties::SetGpuApiType(GpuApiType::VULKAN);
    
    ClipRegion(canvas, region);
    
    RSSystemProperties::SetGpuApiType(originalApiType);
#else
    ClipRegion(canvas, region);
#endif
    // Should handle complex region clipping
}

/**
 * @tc.name: ClipRegionTest004
 * @tc.desc: Test ClipRegion with no clear flag
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, ClipRegionTest004, TestSize.Level1)
{
    Drawing::Canvas canvas(100, 100);
    Drawing::Region region;
    region.SetRect(Drawing::RectI(0, 0, 50, 50));
    
    ClipRegion(canvas, region, false);
    // Should clip without clearing
}

/**
 * @tc.name: HardCursorCreateLayerTest001
 * @tc.desc: Test HardCursorCreateLayer with null uniParam
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, HardCursorCreateLayerTest001, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    // Backup and clear uniParam
    auto originalParams = RSUniRenderThread::Instance().GetRSRenderThreadParams();
    RSRenderThreadParamsManager::Instance().renderThreadParams_ = nullptr;
    
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::HARDWARE_COMPOSITE);
    bool result = screenDrawable_->HardCursorCreateLayer(processor);
    EXPECT_FALSE(result);
    
    // Restore uniParam
    RSRenderThreadParamsManager::Instance().renderThreadParams_ = std::move(originalParams);
}

/**
 * @tc.name: HardCursorCreateLayerTest002
 * @tc.desc: Test HardCursorCreateLayer with empty hardCursorDrawables
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, HardCursorCreateLayerTest002, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    if (!RSUniRenderThread::Instance().GetRSRenderThreadParams()) {
        RSUniRenderThread::Instance().Sync(std::make_unique<RSRenderThreadParams>());
    }
    
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::HARDWARE_COMPOSITE);
    bool result = screenDrawable_->HardCursorCreateLayer(processor);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: HardCursorCreateLayerTest003
 * @tc.desc: Test HardCursorCreateLayer with valid cursor drawable
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, HardCursorCreateLayerTest003, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    if (!RSUniRenderThread::Instance().GetRSRenderThreadParams()) {
        RSUniRenderThread::Instance().Sync(std::make_unique<RSRenderThreadParams>());
    }
    
    // Create a surface node for hard cursor
    NodeId cursorNodeId = 1001;
    auto surfaceNode = std::make_shared<RSSurfaceRenderNode>(cursorNodeId);
    auto surfaceDrawable = RSRenderNodeDrawableAdapter::OnGenerate(surfaceNode);
    
    // Add to hard cursor drawables
    RSUniRenderThread::Instance().GetRSRenderThreadParams()->hardCursorDrawableMap_[screenDrawable_->GetId()] = 
        std::make_tuple(screenDrawable_->GetId(), cursorNodeId, surfaceDrawable);
    
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::HARDWARE_COMPOSITE);
    bool result = screenDrawable_->HardCursorCreateLayer(processor);
    EXPECT_FALSE(result); // Will be false due to no render params
    
    // Clean up
    RSUniRenderThread::Instance().GetRSRenderThreadParams()->hardCursorDrawableMap_.clear();
}

/**
 * @tc.name: RenderOverDrawTest001
 * @tc.desc: Test RenderOverDraw with disabled feature
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, RenderOverDrawTest001, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    if (!RSUniRenderThread::Instance().GetRSRenderThreadParams()) {
        RSUniRenderThread::Instance().Sync(std::make_unique<RSRenderThreadParams>());
    }
    
    RSUniRenderThread::Instance().GetRSRenderThreadParams()->isOverDrawEnabled_ = false;
    screenDrawable_->RenderOverDraw();
    // Should return early without crash
}

/**
 * @tc.name: RenderOverDrawTest002
 * @tc.desc: Test RenderOverDraw with null canvas
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, RenderOverDrawTest002, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    if (!RSUniRenderThread::Instance().GetRSRenderThreadParams()) {
        RSUniRenderThread::Instance().Sync(std::make_unique<RSRenderThreadParams>());
    }
    
    RSUniRenderThread::Instance().GetRSRenderThreadParams()->isOverDrawEnabled_ = true;
    screenDrawable_->curCanvas_ = nullptr;
    
    screenDrawable_->RenderOverDraw();
    // Should return early due to null canvas
}

/**
 * @tc.name: RenderOverDrawTest003
 * @tc.desc: Test RenderOverDraw with enabled feature and valid canvas
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, RenderOverDrawTest003, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    if (!RSUniRenderThread::Instance().GetRSRenderThreadParams()) {
        RSUniRenderThread::Instance().Sync(std::make_unique<RSRenderThreadParams>());
    }
    
    RSUniRenderThread::Instance().GetRSRenderThreadParams()->isOverDrawEnabled_ = true;
    ASSERT_NE(screenDrawable_->curCanvas_, nullptr);
    
    screenDrawable_->RenderOverDraw();
    // Should execute overdraw logic without crash
}

/**
 * @tc.name: IsForceCommitTest001
 * @tc.desc: Test IsForceCommit with different force commit reasons
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, IsForceCommitTest001, TestSize.Level1)
{
    // Test with no force commit reason
    uint32_t reason = 0;
    bool result = IsForceCommit(reason, false, false);
    EXPECT_FALSE(result);
    
    // Test with HWC update reason and needForceUpdateHwcNode true
    reason = ForceCommitReason::FORCED_BY_HWC_UPDATE;
    result = IsForceCommit(reason, true, false);
    EXPECT_TRUE(result);
    
    // Test with HWC update reason and needForceUpdateHwcNode false
    result = IsForceCommit(reason, false, false);
    EXPECT_FALSE(result);
    
    // Test with pointer window reason and no hard cursor
    reason = ForceCommitReason::FORCED_BY_POINTER_WINDOW;
    result = IsForceCommit(reason, false, false);
    EXPECT_TRUE(result);
    
    // Test with pointer window reason and hard cursor
    result = IsForceCommit(reason, false, true);
    EXPECT_FALSE(result);
    
    // Test with other reasons
    reason = ForceCommitReason::FORCED_BY_UI_UPDATE;
    result = IsForceCommit(reason, false, false);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: CheckScreenNodeSkipTest001
 * @tc.desc: Test CheckScreenNodeSkip with cross node conditions
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, CheckScreenNodeSkipTest001, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    
    if (!RSUniRenderThread::Instance().GetRSRenderThreadParams()) {
        RSUniRenderThread::Instance().Sync(std::make_unique<RSRenderThreadParams>());
    }
    
    params->hasChildCrossNode_ = true;
    params->isMirrorScreen_ = false;
    RSUniRenderThread::Instance().GetRSRenderThreadParams()->crossNodeOffScreenRenderDebugType_ = 
        CrossNodeOffScreenRenderDebugType::ENABLED;
    
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::HARDWARE_COMPOSITE);
    bool result = screenDrawable_->CheckScreenNodeSkip(*params, processor);
    EXPECT_FALSE(result); // Should not skip due to cross node conditions
}

/**
 * @tc.name: CheckScreenNodeSkipTest002
 * @tc.desc: Test CheckScreenNodeSkip with dirty conditions
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, CheckScreenNodeSkipTest002, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    
    screenDrawable_->GetSyncDirtyManager()->SetCurrentFrameDirtyRegion(RectI(0, 0, 10, 10));
    
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::HARDWARE_COMPOSITE);
    bool result = screenDrawable_->CheckScreenNodeSkip(*params, processor);
    EXPECT_FALSE(result); // Should not skip due to dirty region
}

/**
 * @tc.name: CheckScreenNodeSkipTest003
 * @tc.desc: Test CheckScreenNodeSkip with HDR status change
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, CheckScreenNodeSkipTest003, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    
    params->isHDRStatusChanged_ = true;
    
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::HARDWARE_COMPOSITE);
    bool result = screenDrawable_->CheckScreenNodeSkip(*params, processor);
    EXPECT_FALSE(result); // Should not skip due to HDR status change
}

/**
 * @tc.name: PostClearMemoryTaskTest001
 * @tc.desc: Test PostClearMemoryTask
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, PostClearMemoryTaskTest001, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    // Test when default clear memory is finished
    RSUniRenderThread::Instance().SetDefaultClearMemoryFinished(true);
    screenDrawable_->PostClearMemoryTask();
    
    // Test when default clear memory is not finished
    RSUniRenderThread::Instance().SetDefaultClearMemoryFinished(false);
    screenDrawable_->PostClearMemoryTask();
    // Should complete without crash
}

/**
 * @tc.name: SetScreenNodeSkipFlagTest001
 * @tc.desc: Test SetScreenNodeSkipFlag
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, SetScreenNodeSkipFlagTest001, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    if (!RSUniRenderThread::Instance().GetRSRenderThreadParams()) {
        RSUniRenderThread::Instance().Sync(std::make_unique<RSRenderThreadParams>());
    }
    
    auto& uniParam = *RSUniRenderThread::Instance().GetRSRenderThreadParams();
    
    // Test setting from false to true
    screenDrawable_->isScreenNodeSkip_ = false;
    screenDrawable_->SetScreenNodeSkipFlag(uniParam, true);
    EXPECT_TRUE(screenDrawable_->isScreenNodeSkip_);
    EXPECT_TRUE(screenDrawable_->isScreenNodeSkipStatusChanged_);
    
    // Test setting same value
    screenDrawable_->SetScreenNodeSkipFlag(uniParam, true);
    EXPECT_TRUE(screenDrawable_->isScreenNodeSkip_);
    EXPECT_FALSE(screenDrawable_->isScreenNodeSkipStatusChanged_);
}

/**
 * @tc.name: CheckFilterCacheFullyCoveredTest001
 * @tc.desc: Test CheckFilterCacheFullyCovered with transparent surface
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, CheckFilterCacheFullyCoveredTest001, TestSize.Level1)
{
    auto surfaceParams = std::make_unique<RSSurfaceRenderParams>(DEFAULT_SURFACE_NODE_ID);
    ASSERT_NE(surfaceParams, nullptr);
    
    RectI screenRect{0, 0, 100, 100};
    
    // Test with transparent surface
    surfaceParams->isTransparent_ = false;
    RSScreenRenderNodeDrawable::CheckFilterCacheFullyCovered(*surfaceParams, screenRect);
    EXPECT_FALSE(surfaceParams->GetFilterCacheFullyCovered());
    
    // Test with rotating surface
    surfaceParams->isTransparent_ = true;
    surfaceParams->isRotating_ = true;
    RSScreenRenderNodeDrawable::CheckFilterCacheFullyCovered(*surfaceParams, screenRect);
    EXPECT_FALSE(surfaceParams->GetFilterCacheFullyCovered());
}

/**
 * @tc.name: CheckFilterCacheFullyCoveredTest002
 * @tc.desc: Test CheckFilterCacheFullyCovered with filter children
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, CheckFilterCacheFullyCoveredTest002, TestSize.Level1)
{
    auto surfaceParams = std::make_unique<RSSurfaceRenderParams>(DEFAULT_SURFACE_NODE_ID);
    ASSERT_NE(surfaceParams, nullptr);
    
    RectI screenRect{0, 0, 100, 100};
    
    surfaceParams->isTransparent_ = true;
    surfaceParams->isRotating_ = false;
    surfaceParams->visibleFilterChild_ = {DEFAULT_RENDER_NODE_ID};
    
    // Create filter node drawable
    std::shared_ptr<RSRenderNode> renderNode = std::make_shared<RSRenderNode>(DEFAULT_RENDER_NODE_ID);
    auto renderDrawableAdapter = RSRenderNodeDrawableAdapter::OnGenerate(renderNode);
    renderDrawableAdapter->renderParams_ = std::make_unique<RSRenderParams>(DEFAULT_RENDER_NODE_ID);
    renderDrawableAdapter->renderParams_->SetHasBlurFilter(true);
    renderDrawableAdapter->renderParams_->SetGlobalAlpha(1.0f);
    
    RSScreenRenderNodeDrawable::CheckFilterCacheFullyCovered(*surfaceParams, screenRect);
    // Should complete without crash
}

/**
 * @tc.name: CheckAndUpdateFilterCacheOcclusionTest001
 * @tc.desc: Test CheckAndUpdateFilterCacheOcclusion with disabled feature
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, CheckAndUpdateFilterCacheOcclusionTest001, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    
    ScreenInfo screenInfo;
    screenInfo.width = 100;
    screenInfo.height = 100;
    
    // Test with disabled filter cache occlusion
    bool originalEnabled = RSSystemParameters::GetFilterCacheOcculusionEnabled();
    RSSystemParameters::SetFilterCacheOcculusionEnabled(false);
    
    RSScreenRenderNodeDrawable::CheckAndUpdateFilterCacheOcclusion(*params, screenInfo);
    // Should return early
    
    RSSystemParameters::SetFilterCacheOcculusionEnabled(originalEnabled);
}

/**
 * @tc.name: CheckAndUpdateFilterCacheOcclusionTest002
 * @tc.desc: Test CheckAndUpdateFilterCacheOcclusion with surface drawables
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, CheckAndUpdateFilterCacheOcclusionTest002, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    
    ScreenInfo screenInfo;
    screenInfo.width = 100;
    screenInfo.height = 100;
    
    // Create surface drawable
    std::shared_ptr<RSSurfaceRenderNode> surfaceNode = std::make_shared<RSSurfaceRenderNode>(DEFAULT_SURFACE_NODE_ID);
    auto surfaceDrawableAdapter = RSRenderNodeDrawableAdapter::OnGenerate(surfaceNode);
    
    vector<std::shared_ptr<RSRenderNodeDrawableAdapter>> allSurfaceDrawable{surfaceDrawableAdapter};
    params->SetAllMainAndLeashSurfaceDrawables(allSurfaceDrawable);
    
    RSScreenRenderNodeDrawable::CheckAndUpdateFilterCacheOcclusion(*params, screenInfo);
    // Should complete without crash
}

/**
 * @tc.name: GetBufferAgeTest001
 * @tc.desc: Test GetBufferAge with null expandRenderFrame
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, GetBufferAgeTest001, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    screenDrawable_->expandRenderFrame_ = nullptr;
    int32_t age = screenDrawable_->GetBufferAge();
    EXPECT_EQ(age, 0);
}

/**
 * @tc.name: GetBufferAgeTest002
 * @tc.desc: Test GetBufferAge with valid expandRenderFrame
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, GetBufferAgeTest002, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    // Create a mock render frame
    screenDrawable_->expandRenderFrame_ = std::make_unique<RSRenderFrame>(nullptr, nullptr);
    int32_t age = screenDrawable_->GetBufferAge();
    // Should return the buffer age from render frame
}

/**
 * @tc.name: SetDamageRegionTest001
 * @tc.desc: Test SetDamageRegion with null expandRenderFrame
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, SetDamageRegionTest001, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    screenDrawable_->expandRenderFrame_ = nullptr;
    std::vector<RectI> rects;
    rects.emplace_back(0, 0, 10, 10);
    
    screenDrawable_->SetDamageRegion(rects);
    // Should return early without crash
}

/**
 * @tc.name: SetDamageRegionTest002
 * @tc.desc: Test SetDamageRegion with valid expandRenderFrame
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, SetDamageRegionTest002, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    // Create a mock render frame
    screenDrawable_->expandRenderFrame_ = std::make_unique<RSRenderFrame>(nullptr, nullptr);
    std::vector<RectI> rects;
    rects.emplace_back(0, 0, 10, 10);
    rects.emplace_back(20, 20, 30, 30);
    
    screenDrawable_->SetDamageRegion(rects);
    // Should set damage region on render frame
}

}
</rewritten_file> 