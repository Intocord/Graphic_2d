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

#include "gtest/gtest.h"

#include <parameters.h>

#include "drawable/rs_screen_render_node_drawable.h"
#include "feature/uifirst/rs_uifirst_manager.h"
#include "params/rs_screen_render_params.h"
#include "params/rs_render_thread_params.h"
#include "params/rs_surface_render_params.h"
#include "pipeline/rs_display_render_node.h"
#include "pipeline/hardware_thread/rs_hardware_thread.h"
#include "pipeline/render_thread/rs_render_engine.h"
#include "pipeline/render_thread/rs_uni_render_thread.h"
#include "pipeline/render_thread/rs_uni_render_util.h"
#include "pipeline/render_thread/rs_uni_render_virtual_processor.h"
#include "platform/drawing/rs_surface_converter.h"
#include "screen_manager/rs_screen.h"
#include "drawable/rs_surface_render_node_drawable.h"
#include "pipeline/rs_processor_factory.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Rosen::DrawableV2;

namespace OHOS::Rosen {
namespace {
constexpr int32_t DEFAULT_CANVAS_SIZE = 100;
constexpr NodeId DEFAULT_ID = 0xFFFF;
constexpr NodeId DEFAULT_DISPLAY_NODE_ID = 9;
constexpr NodeId DEFAULT_SURFACE_NODE_ID = 10;
constexpr NodeId DEFAULT_RENDER_NODE_ID = 11;
}

class RSScreenRenderNodeDrawableTest : public testing::Test {
public:
    std::shared_ptr<RSDisplayRenderNode> renderNode_;
    std::shared_ptr<RSDisplayRenderNode> mirroredNode_;
    RSRenderNodeDrawableAdapter* drawable_ = nullptr;
    RSRenderNodeDrawableAdapter* mirroredDrawable_ = nullptr;
    RSScreenRenderNodeDrawable* screenDrawable_ = nullptr;
    RSScreenRenderNodeDrawable* mirroredScreenDrawable_ = nullptr;

    std::shared_ptr<Drawing::Canvas> drawingCanvas_ = nullptr;
    std::shared_ptr<Drawing::Canvas> drawingCanvasForMirror_ = nullptr;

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
    RSDisplayNodeConfig config;
    renderNode_ = std::make_shared<RSDisplayRenderNode>(DEFAULT_ID, config);
    mirroredNode_ = std::make_shared<RSDisplayRenderNode>(DEFAULT_ID + 1, config);
    if (!renderNode_ || !mirroredNode_) {
        RS_LOGE("RSScreenRenderNodeDrawableTest: failed to create display node.");
        return;
    }

    drawable_ = RSScreenRenderNodeDrawable::OnGenerate(renderNode_);
    mirroredDrawable_ = RSScreenRenderNodeDrawable::OnGenerate(mirroredNode_);
    if (!drawable_ || !mirroredDrawable_) {
        RS_LOGE("RSScreenRenderNodeDrawableTest: failed to create RSRenderNodeDrawableAdapter.");
        return;
    }

    screenDrawable_ = static_cast<RSScreenRenderNodeDrawable*>(drawable_);
    mirroredScreenDrawable_ = static_cast<RSScreenRenderNodeDrawable*>(mirroredDrawable_);
    if (!screenDrawable_ || !mirroredScreenDrawable_) {
        RS_LOGE("RSScreenRenderNodeDrawableTest: failed to create drawable.");
        return;
    }

    screenDrawable_->renderParams_ = std::make_unique<RSScreenRenderParams>(id);
    mirroredScreenDrawable_->renderParams_ = std::make_unique<RSScreenRenderParams>(id + 1);
    if (!drawable_->renderParams_ || !mirroredDrawable_->renderParams_) {
        RS_LOGE("RSScreenRenderNodeDrawableTest: failed to init render params.");
        return;
    }

    // generate canvas for screenDrawable_
    drawingCanvas_ = std::make_unique<Drawing::Canvas>(DEFAULT_CANVAS_SIZE, DEFAULT_CANVAS_SIZE);
    if (drawingCanvas_) {
        screenDrawable_->curCanvas_ = std::make_shared<RSPaintFilterCanvas>(drawingCanvas_.get());
    }
    // generate canvas for mirroredScreenDrawable_
    drawingCanvasForMirror_ = std::make_unique<Drawing::Canvas>(DEFAULT_CANVAS_SIZE, DEFAULT_CANVAS_SIZE);
    if (drawingCanvasForMirror_) {
        mirroredScreenDrawable_->curCanvas_ = std::make_shared<RSPaintFilterCanvas>(drawingCanvasForMirror_.get());
    }
}

void RSScreenRenderNodeDrawableTest::TearDown() {}

/**
 * @tc.name: OnGenerate
 * @tc.desc: Test OnGenerate method
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, OnGenerate, TestSize.Level1)
{
    RSDisplayNodeConfig config;
    NodeId id = 1;
    auto displayNode = std::make_shared<RSDisplayRenderNode>(id, config);
    auto drawable = RSScreenRenderNodeDrawable::OnGenerate(displayNode);
    ASSERT_NE(drawable, nullptr);
}

/**
 * @tc.name: RenderOverDraw_Disabled
 * @tc.desc: Test RenderOverDraw when overdraw is disabled
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, RenderOverDraw_Disabled, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto& uniParam = RSUniRenderThread::Instance().GetRSRenderThreadParams();
    if (!uniParam) {
        RSUniRenderThread::Instance().Sync(std::make_unique<RSRenderThreadParams>());
    }
    if (uniParam) {
        uniParam->isOverDrawEnabled_ = false;
    }
    screenDrawable_->RenderOverDraw();
}

/**
 * @tc.name: RenderOverDraw_NullCanvas
 * @tc.desc: Test RenderOverDraw when curCanvas_ is nullptr
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, RenderOverDraw_NullCanvas, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    screenDrawable_->curCanvas_ = nullptr;
    screenDrawable_->RenderOverDraw();
}

/**
 * @tc.name: RenderOverDraw_Enabled
 * @tc.desc: Test RenderOverDraw when overdraw is enabled but no gpu context
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, RenderOverDraw_Enabled, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto& uniParam = RSUniRenderThread::Instance().GetRSRenderThreadParams();
    if (!uniParam) {
        RSUniRenderThread::Instance().Sync(std::make_unique<RSRenderThreadParams>());
    }
    if (uniParam) {
        uniParam->isOverDrawEnabled_ = true;
    }
    screenDrawable_->RenderOverDraw();
    // Should not crash even without GPU context
}

/**
 * @tc.name: PostClearMemoryTask
 * @tc.desc: Test PostClearMemoryTask
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, PostClearMemoryTask, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    screenDrawable_->PostClearMemoryTask();
}

/**
 * @tc.name: SetScreenNodeSkipFlag_True
 * @tc.desc: Test SetScreenNodeSkipFlag with true flag
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, SetScreenNodeSkipFlag_True, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    RSRenderThreadParams params;
    screenDrawable_->SetScreenNodeSkipFlag(params, true);
}
/**
 * @tc.name: SetScreenNodeSkipFlag_False
 * @tc.desc: Test SetScreenNodeSkipFlag with false flag
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, SetScreenNodeSkipFlag_False, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    RSRenderThreadParams params;
    screenDrawable_->SetScreenNodeSkipFlag(params, false);
}
/**
 * @tc.name: CheckFilterCacheFullyCovered_Transparent
 * @tc.desc: Test CheckFilterCacheFullyCovered with transparent surface
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, CheckFilterCacheFullyCovered_Transparent, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    RSSurfaceRenderParams surfaceParams(DEFAULT_SURFACE_NODE_ID);
    surfaceParams.isTransparent_ = true;
    RectI screenRect(0, 0, 100, 100);
    RSScreenRenderNodeDrawable::CheckFilterCacheFullyCovered(surfaceParams, screenRect);
    EXPECT_FALSE(surfaceParams.GetFilterCacheFullyCovered());
}

/**
 * @tc.name: CheckFilterCacheFullyCovered_Opaque
 * @tc.desc: Test CheckFilterCacheFullyCovered with opaque surface
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, CheckFilterCacheFullyCovered_Opaque, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    RSSurfaceRenderParams surfaceParams(DEFAULT_SURFACE_NODE_ID);
    surfaceParams.isTransparent_ = false;
    RectI screenRect(0, 0, 100, 100);
    RSScreenRenderNodeDrawable::CheckFilterCacheFullyCovered(surfaceParams, screenRect);
    EXPECT_FALSE(surfaceParams.GetFilterCacheFullyCovered());
}

/**
 * @tc.name: CheckFilterCacheFullyCovered_Rotating
 * @tc.desc: Test CheckFilterCacheFullyCovered with rotating surface
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, CheckFilterCacheFullyCovered_Rotating, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    RSSurfaceRenderParams surfaceParams(DEFAULT_SURFACE_NODE_ID);
    surfaceParams.isTransparent_ = true;
    surfaceParams.isRotating_ = true;
    RectI screenRect(0, 0, 100, 100);
    RSScreenRenderNodeDrawable::CheckFilterCacheFullyCovered(surfaceParams, screenRect);
    EXPECT_FALSE(surfaceParams.GetFilterCacheFullyCovered());
}

/**
 * @tc.name: CheckAndUpdateFilterCacheOcclusion
 * @tc.desc: Test CheckAndUpdateFilterCacheOcclusion
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, CheckAndUpdateFilterCacheOcclusion, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    ScreenInfo screenInfo;
    screenInfo.width = 100;
    screenInfo.height = 100;
    RSScreenRenderNodeDrawable::CheckAndUpdateFilterCacheOcclusion(*params, screenInfo);
}
/**
 * @tc.name: GetBufferAge
 * @tc.desc: Test GetBufferAge
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, GetBufferAge, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    int32_t age = screenDrawable_->GetBufferAge();
    EXPECT_EQ(age, 0); // Should return 0 when expandRenderFrame_ is nullptr
}

/**
 * @tc.name: SetDamageRegion
 * @tc.desc: Test SetDamageRegion
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, SetDamageRegion, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    std::vector<RectI> rects = {RectI(0, 0, 10, 10), RectI(10, 10, 20, 20)};
    screenDrawable_->SetDamageRegion(rects);
}
/**
 * @tc.name: SetDamageRegion_Empty
 * @tc.desc: Test SetDamageRegion with empty vector
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, SetDamageRegion_Empty, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    std::vector<RectI> rects;
    screenDrawable_->SetDamageRegion(rects);
}
/**
 * @tc.name: PrepareHdrDraw
 * @tc.desc: Test PrepareHdrDraw
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, PrepareHdrDraw, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    screenDrawable_->curCanvas_ = std::make_shared<RSPaintFilterCanvas>(drawingCanvas_.get());
    screenDrawable_->PrepareHdrDraw(100, 100);
}
/**
 * @tc.name: PrepareHdrDraw_InvalidSize
 * @tc.desc: Test PrepareHdrDraw with invalid size
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, PrepareHdrDraw_InvalidSize, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    screenDrawable_->curCanvas_ = std::make_shared<RSPaintFilterCanvas>(drawingCanvas_.get());
    screenDrawable_->PrepareHdrDraw(0, 0);
}
/**
 * @tc.name: FinishHdrDraw
 * @tc.desc: Test FinishHdrDraw
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, FinishHdrDraw, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    Drawing::Brush brush;
    screenDrawable_->FinishHdrDraw(brush, 1.0f);
}
/**
 * @tc.name: FinishHdrDraw_DifferentRatio
 * @tc.desc: Test FinishHdrDraw with different brightness ratio
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, FinishHdrDraw_DifferentRatio, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    Drawing::Brush brush;
    screenDrawable_->FinishHdrDraw(brush, 0.5f);
}
/**
 * @tc.name: EnablescRGBForP3AndUiFirst_SRGB
 * @tc.desc: Test EnablescRGBForP3AndUiFirst with SRGB
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, EnablescRGBForP3AndUiFirst_SRGB, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    bool result = screenDrawable_->EnablescRGBForP3AndUiFirst(GRAPHIC_COLOR_GAMUT_SRGB);
}
/**
 * @tc.name: EnablescRGBForP3AndUiFirst_P3
 * @tc.desc: Test EnablescRGBForP3AndUiFirst with P3
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, EnablescRGBForP3AndUiFirst_P3, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    bool result = screenDrawable_->EnablescRGBForP3AndUiFirst(GRAPHIC_COLOR_GAMUT_DISPLAY_P3);
}
/**
 * @tc.name: PrepareOffscreenRender_InvalidSize
 * @tc.desc: Test PrepareOffscreenRender with invalid screen size
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, PrepareOffscreenRender_InvalidSize, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    ScreenInfo& screenInfo = params->screenInfo_;
    screenInfo.width = 0;
    screenInfo.height = 0;
    screenDrawable_->PrepareOffscreenRender(*screenDrawable_, false, false);
}
/**
 * @tc.name: PrepareOffscreenRender_ValidSize
 * @tc.desc: Test PrepareOffscreenRender with valid screen size
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, PrepareOffscreenRender_ValidSize, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    ScreenInfo& screenInfo = params->screenInfo_;
    screenInfo.width = 100;
    screenInfo.height = 100;
    screenDrawable_->curCanvas_ = std::make_shared<RSPaintFilterCanvas>(drawingCanvas_.get());
    screenDrawable_->PrepareOffscreenRender(*screenDrawable_, false, false);
}
/**
 * @tc.name: PrepareOffscreenRender_NullSurface
 * @tc.desc: Test PrepareOffscreenRender when current surface is null
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, PrepareOffscreenRender_NullSurface, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    ScreenInfo& screenInfo = params->screenInfo_;
    screenInfo.width = 100;
    screenInfo.height = 100;
    
    // Create canvas without surface
    auto drawingCanvas = std::make_unique<Drawing::Canvas>(100, 100);
    screenDrawable_->curCanvas_ = std::make_shared<RSPaintFilterCanvas>(drawingCanvas.get());
    screenDrawable_->PrepareOffscreenRender(*screenDrawable_, false, false);
}
/**
 * @tc.name: MakeBrightnessAdjustmentShader
 * @tc.desc: Test MakeBrightnessAdjustmentShader
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, MakeBrightnessAdjustmentShader, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto image = std::make_shared<Drawing::Image>();
    Drawing::SamplingOptions sampling;
    auto shader = screenDrawable_->MakeBrightnessAdjustmentShader(image, sampling, 0.8f);
    // shader may be nullptr, should not crash
}

/**
 * @tc.name: MakeBrightnessAdjustmentShader_NullImage
 * @tc.desc: Test MakeBrightnessAdjustmentShader with null image
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, MakeBrightnessAdjustmentShader_NullImage, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    std::shared_ptr<Drawing::Image> image = nullptr;
    Drawing::SamplingOptions sampling;
    auto shader = screenDrawable_->MakeBrightnessAdjustmentShader(image, sampling, 1.0f);
    // Should handle null image gracefully
}

/**
 * @tc.name: FinishOffscreenRender_NullBackup
 * @tc.desc: Test FinishOffscreenRender when canvasBackup_ is null
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, FinishOffscreenRender_NullBackup, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    Drawing::SamplingOptions sampling;
    screenDrawable_->FinishOffscreenRender(sampling, false, 1.0f);
    // Should complete without crash when canvasBackup_ is null
}

/**
 * @tc.name: FinishOffscreenRender_NullOffscreenSurface
 * @tc.desc: Test FinishOffscreenRender when offscreenSurface_ is null
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, FinishOffscreenRender_NullOffscreenSurface, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    screenDrawable_->canvasBackup_ = std::make_shared<RSPaintFilterCanvas>(drawingCanvas_.get());
    screenDrawable_->offscreenSurface_ = nullptr;
    Drawing::SamplingOptions sampling;
    screenDrawable_->FinishOffscreenRender(sampling, false, 1.0f);
    // Should complete without crash when offscreenSurface_ is null
}

/**
 * @tc.name: UpdateSurfaceDrawRegion
 * @tc.desc: Test UpdateSurfaceDrawRegion
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, UpdateSurfaceDrawRegion, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto canvas = std::make_shared<RSPaintFilterCanvas>(drawingCanvas_.get());
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    screenDrawable_->UpdateSurfaceDrawRegion(canvas, params);
}
/**
 * @tc.name: UpdateSurfaceDrawRegion_WithSurfaces
 * @tc.desc: Test UpdateSurfaceDrawRegion with surface drawables
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, UpdateSurfaceDrawRegion_WithSurfaces, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    auto canvas = std::make_shared<RSPaintFilterCanvas>(drawingCanvas_.get());
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    
    // Create surface drawable
    auto surfaceNode = std::make_shared<RSSurfaceRenderNode>(DEFAULT_SURFACE_NODE_ID);
    auto surfaceDrawable = RSRenderNodeDrawableAdapter::OnGenerate(surfaceNode);
    std::vector<std::shared_ptr<RSRenderNodeDrawableAdapter>> allSurfaces = {surfaceDrawable};
    params->SetAllMainAndLeashSurfaceDrawables(allSurfaces);
    
    screenDrawable_->UpdateSurfaceDrawRegion(canvas, params);
}
/**
 * @tc.name: SkipFrameByInterval_InvalidParams
 * @tc.desc: Test SkipFrameByInterval with invalid parameters
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, SkipFrameByInterval_InvalidParams, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    // Test with refreshRate = 0
    bool result = screenDrawable_->SkipFrameByInterval(0, 2);
    EXPECT_FALSE(result);
    
    // Test with skipFrameInterval = 0
    result = screenDrawable_->SkipFrameByInterval(60, 0);
    EXPECT_FALSE(result);
    
    // Test with skipFrameInterval = 1
    result = screenDrawable_->SkipFrameByInterval(60, 1);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: SkipFrameByInterval_ValidParams
 * @tc.desc: Test SkipFrameByInterval with valid parameters
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, SkipFrameByInterval_ValidParams, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    // First call should return false and set lastRefreshTime_
    bool result = screenDrawable_->SkipFrameByInterval(60, 2);
    EXPECT_FALSE(result);
    
    // Immediate second call should return true (skip)
    result = screenDrawable_->SkipFrameByInterval(60, 2);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: SkipFrameByRefreshRate_InvalidParams
 * @tc.desc: Test SkipFrameByRefreshRate with invalid parameters
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, SkipFrameByRefreshRate_InvalidParams, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    // Test with refreshRate = 0
    bool result = screenDrawable_->SkipFrameByRefreshRate(0, 30);
    EXPECT_FALSE(result);
    
    // Test with expectedRefreshRate = 0
    result = screenDrawable_->SkipFrameByRefreshRate(60, 0);
    EXPECT_FALSE(result);
    
    // Test with same refresh rates
    result = screenDrawable_->SkipFrameByRefreshRate(60, 60);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: SkipFrameByRefreshRate_ValidParams
 * @tc.desc: Test SkipFrameByRefreshRate with valid parameters
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, SkipFrameByRefreshRate_ValidParams, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    // Reset lastRefreshTime_
    screenDrawable_->lastRefreshTime_ = 0;
    
    // First call should return false and set lastRefreshTime_
    bool result = screenDrawable_->SkipFrameByRefreshRate(60, 30);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: SkipFrame_ByInterval
 * @tc.desc: Test SkipFrame with SKIP_FRAME_BY_INTERVAL strategy
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, SkipFrame_ByInterval, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    ScreenInfo screenInfo;
    screenInfo.skipFrameStrategy = SKIP_FRAME_BY_INTERVAL;
    screenInfo.skipFrameInterval = 2;
    
    bool result = screenDrawable_->SkipFrame(60, screenInfo);
}
/**
 * @tc.name: SkipFrame_ByRefreshRate
 * @tc.desc: Test SkipFrame with SKIP_FRAME_BY_REFRESH_RATE strategy
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, SkipFrame_ByRefreshRate, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    ScreenInfo screenInfo;
    screenInfo.skipFrameStrategy = SKIP_FRAME_BY_REFRESH_RATE;
    screenInfo.expectedRefreshRate = 30;
    
    bool result = screenDrawable_->SkipFrame(60, screenInfo);
}
/**
 * @tc.name: SkipFrame_DefaultStrategy
 * @tc.desc: Test SkipFrame with default strategy
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, SkipFrame_DefaultStrategy, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    ScreenInfo screenInfo;
    screenInfo.skipFrameStrategy = static_cast<SkipFrameStrategy>(999); // Invalid strategy
    
    bool result = screenDrawable_->SkipFrame(60, screenInfo);
    EXPECT_FALSE(result); // Should return false for unknown strategy
}

/**
 * @tc.name: HardCursorCreateLayer_NullParams
 * @tc.desc: Test HardCursorCreateLayer when uniParam is null
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, HardCursorCreateLayer_NullParams, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    // Clear uniParam
    RSUniRenderThread::Instance().renderThreadParams_ = nullptr;
    
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::HARDWARE_COMPOSITE);
    bool result = screenDrawable_->HardCursorCreateLayer(processor);
    EXPECT_FALSE(result);
    
    // Restore uniParam
    RSUniRenderThread::Instance().Sync(std::make_unique<RSRenderThreadParams>());
}

/**
 * @tc.name: HardCursorCreateLayer_EmptyDrawables
 * @tc.desc: Test HardCursorCreateLayer when hardCursorDrawables is empty
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, HardCursorCreateLayer_EmptyDrawables, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    auto& uniParam = RSUniRenderThread::Instance().GetRSRenderThreadParams();
    if (!uniParam) {
        RSUniRenderThread::Instance().Sync(std::make_unique<RSRenderThreadParams>());
    }
    
    // Clear hardCursorDrawables
    uniParam->hardCursorDrawableMap_.clear();
    
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::HARDWARE_COMPOSITE);
    bool result = screenDrawable_->HardCursorCreateLayer(processor);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: DrawCurtainScreen_Off
 * @tc.desc: Test DrawCurtainScreen when curtain screen is off
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, DrawCurtainScreen_Off, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    // Ensure curtain screen is off
    auto& uniParam = RSUniRenderThread::Instance().GetRSRenderThreadParams();
    if (!uniParam) {
        RSUniRenderThread::Instance().Sync(std::make_unique<RSRenderThreadParams>());
    }
    if (uniParam) {
        uniParam->isCurtainScreenOn_ = false;
    }
    
    screenDrawable_->DrawCurtainScreen();
}
/**
 * @tc.name: DrawCurtainScreen_NullCanvas
 * @tc.desc: Test DrawCurtainScreen when curCanvas_ is null
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, DrawCurtainScreen_NullCanvas, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    screenDrawable_->curCanvas_ = nullptr;
    screenDrawable_->DrawCurtainScreen();
}
/**
 * @tc.name: ClearTransparentBeforeSaveLayer_NullBackup
 * @tc.desc: Test ClearTransparentBeforeSaveLayer when canvasBackup_ is null
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, ClearTransparentBeforeSaveLayer_NullBackup, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    screenDrawable_->canvasBackup_ = nullptr;
    screenDrawable_->ClearTransparentBeforeSaveLayer();
}
/**
 * @tc.name: ClearTransparentBeforeSaveLayer_NullRenderParams
 * @tc.desc: Test ClearTransparentBeforeSaveLayer when renderParams is null
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, ClearTransparentBeforeSaveLayer_NullRenderParams, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    screenDrawable_->canvasBackup_ = std::make_shared<RSPaintFilterCanvas>(drawingCanvas_.get());
    screenDrawable_->renderParams_ = nullptr;
    screenDrawable_->ClearTransparentBeforeSaveLayer();
}
/**
 * @tc.name: ClearTransparentBeforeSaveLayer_ValidParams
 * @tc.desc: Test ClearTransparentBeforeSaveLayer with valid parameters
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, ClearTransparentBeforeSaveLayer_ValidParams, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    screenDrawable_->canvasBackup_ = std::make_shared<RSPaintFilterCanvas>(drawingCanvas_.get());
    
    // Initialize uniParam
    auto& uniParam = RSUniRenderThread::Instance().GetRSRenderThreadParams();
    if (!uniParam) {
        RSUniRenderThread::Instance().Sync(std::make_unique<RSRenderThreadParams>());
    }
    
    screenDrawable_->ClearTransparentBeforeSaveLayer();
}
/**
 * @tc.name: RequestFrame_NullRenderEngine
 * @tc.desc: Test RequestFrame when render engine is null
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, RequestFrame_NullRenderEngine, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    
    // Ensure render engine is null
    RSUniRenderThread::Instance().uniRenderEngine_ = nullptr;
    
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::HARDWARE_COMPOSITE);
    auto renderFrame = screenDrawable_->RequestFrame(*params, processor);
    EXPECT_EQ(renderFrame, nullptr);
}

/**
 * @tc.name: CheckScreenNodeSkip_HasChildCrossNode
 * @tc.desc: Test CheckScreenNodeSkip when has child cross node
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, CheckScreenNodeSkip_HasChildCrossNode, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    
    // Set has child cross node
    params->hasChildCrossNode_ = true;
    params->isMirrorScreen_ = false;
    
    auto& uniParam = RSUniRenderThread::Instance().GetRSRenderThreadParams();
    if (!uniParam) {
        RSUniRenderThread::Instance().Sync(std::make_unique<RSRenderThreadParams>());
    }
    if (uniParam) {
        uniParam->crossNodeOffScreenRenderDebugType_ = CrossNodeOffScreenRenderDebugType::ENABLED;
    }
    
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::HARDWARE_COMPOSITE);
    bool result = screenDrawable_->CheckScreenNodeSkip(*params, processor);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: CheckScreenNodeSkip_DirtyFrame
 * @tc.desc: Test CheckScreenNodeSkip when frame is dirty
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, CheckScreenNodeSkip_DirtyFrame, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    
    // Set dirty flag
    RSMainThread::Instance()->SetDirtyFlag(true);
    
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::HARDWARE_COMPOSITE);
    bool result = screenDrawable_->CheckScreenNodeSkip(*params, processor);
    EXPECT_FALSE(result);
    
    // Reset dirty flag
    RSMainThread::Instance()->SetDirtyFlag(false);
}

/**
 * @tc.name: CheckScreenNodeSkip_HDRStatusChanged
 * @tc.desc: Test CheckScreenNodeSkip when HDR status changed
 * @tc.type: FUNC
 * @tc.require: issue
 */
HWTEST_F(RSScreenRenderNodeDrawableTest, CheckScreenNodeSkip_HDRStatusChanged, TestSize.Level1)
{
    ASSERT_NE(screenDrawable_, nullptr);
    
    auto params = static_cast<RSScreenRenderParams*>(screenDrawable_->GetRenderParams().get());
    ASSERT_NE(params, nullptr);
    
    // Set HDR status changed
    params->isHDRStatusChanged_ = true;
    
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::HARDWARE_COMPOSITE);
    bool result = screenDrawable_->CheckScreenNodeSkip(*params, processor);
    EXPECT_FALSE(result);
}

} // namespace OHOS::Rosen