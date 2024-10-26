/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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
#include "drawable/rs_display_render_node_drawable.h"

#include "gtest/gtest.h"
#include "limit_number.h"
#include "rs_test_util.h"

#include "drawable/rs_display_render_node_drawable.h"
#include "params/rs_display_render_params.h"
#include "pipeline/round_corner_display/rs_rcd_surface_render_node.h"
#include "pipeline/rs_processor_factory.h"
#include "pipeline/rs_uni_render_engine.h"
#include "pipeline/rs_uni_render_processor.h"
#include "pipeline/rs_render_engine.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RsRenderProcessorTest : public testing::Test {
public:RsRenderProcessorTest
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RsRenderProcessorTest::SetUpTestCase() {}
void RsRenderProcessorTest::TearDownTestCase() {}
void RsRenderProcessorTest::SetUp() {}
void RsRenderProcessorTest::TearDown() {}

/**
 * @tc.name: InitTest
 * @tc.desc: Verify function Init
 * @tc.type:FUNC
 * @tc.require:issuesI9KRF1
 */
HWTEST(RsRenderProcessorTest, InitTest, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    RSDisplayNodeConfig config;
    RSDisplayRenderNode node(1, config);
    auto renderEngine = std::make_shared<RSUniRenderEngine>();
    EXPECT_EQ(renderProcessor->Init(node, 0, 0, 0, renderEngine), false);
}

/**
 * @tc.name: ProcessSurfaceTest
 * @tc.desc: Verify function ProcessSurface
 * @tc.type:FUNC
 * @tc.require:issuesI9KRF1
 */
HWTEST(RsRenderProcessorTest, ProcessSurfaceTest, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    ASSERT_NE(renderProcessor, nullptr);
    RSDisplayNodeConfig config;
    RSDisplayRenderNode node(1, config);
    auto uniRenderEngine = std::make_shared<RSUniRenderEngine>();
    renderProcessor->Init(node, 0, 0, 0, uniRenderEngine);
    // for test
    RSSurfaceRenderNode surfaceNode(2);
    renderProcessor->ProcessSurface(surfaceNode);
}

/**
 * @tc.name: ProcessorInit001
 * @tc.desc: test ProcessorInit func with renderEngine nullptr
 * @tc.type: FUNC
 * @tc.require: issueI6QM6E
 */
HWTEST(RsRenderProcessorTest, ProcessorInit001, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::UNI_RENDER_COMPOSITE);
    RSDisplayNodeConfig config;
    RSDisplayRenderNode node(1, config);
    EXPECT_EQ(processor->Init(node, 0, 0, 0, nullptr), false);
}

/**
 * @tc.name: ProcessSurface001
 * @tc.desc: test ProcessSurface func with invalid layer info
 * @tc.type: FUNC
 * @tc.require: issueI6QM6E
 */
HWTEST(RsRenderProcessorTest, ProcessSurface001, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::UNI_RENDER_COMPOSITE);
    ASSERT_NE(processor, nullptr);
    RSDisplayNodeConfig config;
    RSDisplayRenderNode node(1, config);
    auto uniRenderEngine = std::make_shared<RSUniRenderEngine>();
    processor->Init(node, 0, 0, 0, uniRenderEngine);
    RSSurfaceRenderNode surfaceNode(2);
    processor->ProcessSurface(surfaceNode);
}

/**
 * @tc.name: PostProcessTest
 * @tc.desc: Verify function PostProcess
 * @tc.type:FUNC
 * @tc.require:issuesI9KRF1
 */
HWTEST(RsRenderProcessorTest, PostProcessTest, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    renderProcessor->PostProcess();
    EXPECT_FALSE(renderProcessor->isPhone_);
}

/**
 * @tc.name: ProcessDisplaySurfaceTest
 * @tc.desc: Verify function ProcessDisplaySurface
 * @tc.type:FUNC
 * @tc.require:issuesI9KRF1
 */
HWTEST(RsRenderProcessorTest, ProcessDisplaySurfaceTest, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    constexpr NodeId nodeId = TestSrc::limitNumber::Uint64[0];
    RSDisplayNodeConfig config;
    RSDisplayRenderNode node(nodeId, config);
    renderProcessor->ProcessDisplaySurface(node);
    EXPECT_FALSE(renderProcessor->uniComposerAdapter_->CreateLayer(node));
}

/**
 * @tc.name: ProcessRcdSurfaceTest
 * @tc.desc: Verify function ProcessRcdSurface
 * @tc.type:FUNC
 * @tc.require:issuesI9KRF1
 */
HWTEST(RsRenderProcessorTest, ProcessRcdSurfaceTest, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    constexpr NodeId nodeId = TestSrc::limitNumber::Uint64[0];
    RCDSurfaceType type = RCDSurfaceType::INVALID;
    RSRcdSurfaceRenderNode node(nodeId, type);
    renderProcessor->ProcessRcdSurface(node);
    EXPECT_FALSE(renderProcessor->uniComposerAdapter_->CreateLayer(node));
}

/**
 * @tc.name: CreateLayerTest
 * @tc.desc: Verify function CreateLayer
 * @tc.type:FUNC
 * @tc.require:issuesI9KRF1
 */
HWTEST(RsRenderProcessorTest, CreateLayerTest, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    HdiBackend hdiBackend;
    auto output = std::make_shared<HdiOutput>(1);
    renderProcessor->uniComposerAdapter_->hdiBackend_ = &hdiBackend;
    renderProcessor->uniComposerAdapter_->output_ = output;
    RSSurfaceRenderNode node(0);
    auto iConsumerSurface = IConsumerSurface::Create();
    node.GetRSSurfaceHandler()->SetConsumer(iConsumerSurface);
    RSSurfaceRenderParams params(0);
    RSLayerInfo layerInfo;
    sptr<SurfaceBuffer> bufferTest = OHOS::SurfaceBuffer::Create();
    sptr<SurfaceBuffer> preBufferTest = OHOS::SurfaceBuffer::Create();
    params.SetBuffer(bufferTest, {});
    params.SetPreBuffer(preBufferTest);
    layerInfo.zOrder = 0;
    params.SetLayerInfo(layerInfo);
    renderProcessor->CreateLayer(node, params);
    EXPECT_FALSE(renderProcessor->isPhone_);
}

/**
 * @tc.name: InitForRenderThread001
 * @tc.desc: Test RsRenderProcessorTest.InitForRenderThread when renderEngine is nullptr
 * @tc.type:FUNC
 * @tc.require: issueIAJ1RT
 */
HWTEST(RsRenderProcessorTest, InitForRenderThread001, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    NodeId nodeId = 1;
    auto node = std::make_shared<RSRenderNode>(nodeId);
    DrawableV2::RSDisplayRenderNodeDrawable drawable(node);
    drawable.renderParams_ = std::make_unique<RSRenderParams>(nodeId);
    ASSERT_NE(drawable.renderParams_, nullptr);
    ScreenId mirroredId = 1;

    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    ASSERT_NE(renderProcessor, nullptr);
    renderProcessor->InitForRenderThread(drawable, mirroredId, nullptr);
}

/**
 * @tc.name: InitForRenderThread002
 * @tc.desc: Test RsRenderProcessorTest.InitForRenderThread with not nullptr
 * @tc.type:FUNC
 * @tc.require: issueIAJ1RT
 */
HWTEST(RsRenderProcessorTest, InitForRenderThread002, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }

    NodeId nodeId = 1;
    auto node = std::make_shared<RSRenderNode>(nodeId);
    DrawableV2::RSDisplayRenderNodeDrawable drawable(node);
    drawable.renderParams_ = nullptr;
    ASSERT_EQ(drawable.renderParams_, nullptr);
    ScreenId mirroredId = 1;
    auto renderEngine = std::make_shared<RSRenderEngine>();
    ASSERT_NE(renderEngine, nullptr);
    
    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    ASSERT_NE(renderProcessor, nullptr);
    renderProcessor->InitForRenderThread(drawable, mirroredId, renderEngine);
}

/**
 * @tc.name: ProcessDisplaySurfaceForRenderThread003
 * @tc.desc: Test RsRenderProcessorTest.ProcessDisplaySurfaceForRenderThread when Fingerprint_ is false
 * @tc.type:FUNC
 * @tc.require: issueIAJ1RT
 */
HWTEST(RsRenderProcessorTest, ProcessDisplaySurfaceForRenderThread003, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    NodeId nodeId = 1;
    auto node = std::make_shared<RSRenderNode>(nodeId);
    DrawableV2::RSDisplayRenderNodeDrawable drawable(node);
    drawable.renderParams_= std::make_unique<RSRenderParams>(0);

    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    ASSERT_NE(renderProcessor, nullptr);
    auto output = std::make_shared<HdiOutput>(1);
    ASSERT_NE(output, nullptr);
    renderProcessor->uniComposerAdapter_->output_ = output;
    renderProcessor->ProcessDisplaySurfaceForRenderThread(drawable);
}

/**
 * @tc.name: ProcessDisplaySurfaceForRenderThread004
 * @tc.desc: Test RsRenderProcessorTest.ProcessDisplaySurfaceForRenderThread when Fingerprint_ is true
 * @tc.type:FUNC
 * @tc.require: issueIAJ1RT
 */
HWTEST(RsRenderProcessorTest, ProcessDisplaySurfaceForRenderThread004, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    NodeId nodeId = 1;
    auto node = std::make_shared<RSRenderNode>(nodeId);
    DrawableV2::RSDisplayRenderNodeDrawable drawable(node);
    drawable.renderParams_= std::make_unique<RSRenderParams>(0);
    drawable.renderParams_->SetFingerprint(true);
    drawable.surfaceHandler_ = std::make_shared<RSSurfaceHandler>(0);
    ASSERT_NE(drawable.surfaceHandler_, nullptr);
    
    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    ASSERT_NE(renderProcessor, nullptr);
    auto output = std::make_shared<HdiOutput>(1);
    ASSERT_NE(output, nullptr);
    renderProcessor->uniComposerAdapter_->output_ = output;
    renderProcessor->ProcessDisplaySurfaceForRenderThread(drawable);
}

/**
 * @tc.name: ProcessSurfaceForRenderThread001
 * @tc.desc: Test RsRenderProcessorTest.ProcessSurfaceForRenderThread with not nullptr
 * @tc.type:FUNC
 * @tc.require: issueIAIT5Z
 */
HWTEST(RsRenderProcessorTest, ProcessSurfaceForRenderThread001, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    NodeId id = 0;
    auto node = std::make_shared<RSSurfaceRenderNode>(id);
    ASSERT_NE(node, nullptr);
    auto surfaceDrawable = std::make_shared<DrawableV2::RSSurfaceRenderNodeDrawable>(node);
    ASSERT_NE(surfaceDrawable, nullptr);
    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    ASSERT_NE(renderProcessor, nullptr);
    renderProcessor->ProcessSurfaceForRenderThread(*surfaceDrawable);
}

/**
 * @tc.name: ProcessDisplaySurfaceForRenderThread001
 * @tc.desc: Test RsRenderProcessorTest.ProcessDisplaySurfaceForRenderThread when layer is nullptr
 * @tc.type:FUNC
 * @tc.require: issueIAJ1RT
 */
HWTEST(RsRenderProcessorTest, ProcessDisplaySurfaceForRenderThread001, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    NodeId nodeId = 1;
    auto node = std::make_shared<RSRenderNode>(nodeId);
    DrawableV2::RSDisplayRenderNodeDrawable drawable(node);
    
    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    ASSERT_NE(renderProcessor, nullptr);
    renderProcessor->ProcessDisplaySurfaceForRenderThread(drawable);
}

/**
 * @tc.name: ProcessDisplaySurfaceForRenderThread002
 * @tc.desc: Test RsRenderProcessorTest.ProcessDisplaySurfaceForRenderThread when params is nullptr
 * @tc.type:FUNC
 * @tc.require: issueIAJ1RT
 */
HWTEST(RsRenderProcessorTest, ProcessDisplaySurfaceForRenderThread002, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    NodeId nodeId = 1;
    auto node = std::make_shared<RSRenderNode>(nodeId);
    DrawableV2::RSDisplayRenderNodeDrawable drawable(node);
    drawable.renderParams_= nullptr;
    
    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    ASSERT_NE(renderProcessor, nullptr);
    auto output = std::make_shared<HdiOutput>(1);
    renderProcessor->uniComposerAdapter_->output_ = output;
    renderProcessor->ProcessDisplaySurfaceForRenderThread(drawable);
}

/**
 * @tc.name: CreateLayerForRenderThread001
 * @tc.desc: Test RsRenderProcessorTest.CreateLayerForRenderThread with nullptr
 * @tc.type:FUNC
 * @tc.require: issueIAIT5Z
 */
HWTEST(RsRenderProcessorTest, CreateLayerForRenderThread001, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    NodeId id = 0;
    auto node = std::make_shared<RSSurfaceRenderNode>(id);
    ASSERT_NE(node, nullptr);
    auto surfaceDrawable = std::make_shared<DrawableV2::RSSurfaceRenderNodeDrawable>(node);
    ASSERT_NE(surfaceDrawable, nullptr);

    surfaceDrawable->renderParams_ = nullptr;
    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    ASSERT_NE(renderProcessor, nullptr);
    renderProcessor->CreateLayerForRenderThread(*surfaceDrawable);
    surfaceDrawable->renderParams_= std::make_unique<RSRenderParams>(0);
    renderProcessor->CreateLayerForRenderThread(*surfaceDrawable);
}

/**
 * @tc.name: CreateLayerForRenderThread002
 * @tc.desc: Test RsRenderProcessorTest.CreateLayerForRenderThread with not nullptr
 * @tc.type:FUNC
 * @tc.require: issueIAIT5Z
 */
HWTEST(RsRenderProcessorTest, CreateLayerForRenderThread002, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    RSSurfaceRenderParams params(0);
    sptr<SurfaceBuffer> bufferTest = OHOS::SurfaceBuffer::Create();
    params.SetBuffer(bufferTest, {});
    NodeId id = 1;
    auto node = std::make_shared<RSSurfaceRenderNode>(id);
    ASSERT_NE(node, nullptr);
    auto surfaceDrawable = std::make_shared<DrawableV2::RSSurfaceRenderNodeDrawable>(node);
    ASSERT_EQ(surfaceDrawable->renderParams_, nullptr);
    surfaceDrawable->renderParams_ = std::make_unique<RSRenderParams>(1);

    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    ASSERT_NE(renderProcessor, nullptr);
    renderProcessor->CreateLayerForRenderThread(*surfaceDrawable);
}

/**
 * @tc.name: GetForceClientForDRM01
 * @tc.desc: Test RsRenderProcessorTest.GetForceClientForDRM
 * @tc.type:FUNC
 * @tc.require: issueIAIT5Z
 */
HWTEST(RsRenderProcessorTest, GetForceClientForDRM01, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    ASSERT_NE(renderProcessor, nullptr);
    RSSurfaceRenderParams params(0);
    params.isProtectedLayer_ = false;
    ASSERT_FALSE(renderProcessor->GetForceClientForDRM(params));
}

/**
 * @tc.name: GetForceClientForDRM02
 * @tc.desc: Test RsRenderProcessorTest.GetForceClientForDRM
 * @tc.type:FUNC
 * @tc.require: issueIAIT5Z
 */
HWTEST(RsRenderProcessorTest, GetForceClientForDRM02, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    ASSERT_NE(renderProcessor, nullptr);
    RSSurfaceRenderParams params(0);
    params.isProtectedLayer_ = true;
    params.animateState_ = true;
    ASSERT_TRUE(renderProcessor->GetForceClientForDRM(params));
}

/**
 * @tc.name: GetForceClientForDRM03
 * @tc.desc: Test RsRenderProcessorTest.GetForceClientForDRM
 * @tc.type:FUNC
 * @tc.require: issueIAIT5Z
 */
HWTEST(RsRenderProcessorTest, GetForceClientForDRM03, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    ASSERT_NE(renderProcessor, nullptr);
    RSSurfaceRenderParams params(0);
    params.isProtectedLayer_ = true;
    params.animateState_ = false;
    ASSERT_FALSE(renderProcessor->GetForceClientForDRM(params));
    // set totalMatrix to 30 degrees
    params.totalMatrix_.PostRotate(30.0f);
    ASSERT_TRUE(renderProcessor->GetForceClientForDRM(params));
}

/**
 * @tc.name: GetForceClientForDRM04
 * @tc.desc: Test RsRenderProcessorTest.GetForceClientForDRM
 * @tc.type:FUNC
 * @tc.require: issueIAIT5Z
 */
HWTEST(RsRenderProcessorTest, GetForceClientForDRM04, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    ASSERT_NE(renderProcessor, nullptr);
    RSSurfaceRenderParams params(0);
    params.isProtectedLayer_ = true;
    params.animateState_ = false;
    RSDisplayNodeConfig config;
    NodeId id = 1;
    auto node = std::make_shared<RSDisplayRenderNode>(id, config);
    std::shared_ptr<DrawableV2::RSDisplayRenderNodeDrawable> displayDrawable(
        static_cast<DrawableV2::RSDisplayRenderNodeDrawable*>(
        DrawableV2::RSDisplayRenderNodeDrawable::OnGenerate(node)));
    ASSERT_NE(displayDrawable, nullptr);
    params.ancestorDisplayDrawable_ = displayDrawable;
    displayDrawable->renderParams_ = std::make_unique<RSDisplayRenderParams>(id);
    ASSERT_NE(displayDrawable->GetRenderParams(), nullptr);
    ASSERT_FALSE(renderProcessor->GetForceClientForDRM(params));
}

/**
 * @tc.name: CreateUIFirstLayer001
 * @tc.desc: Test RsRenderProcessorTest.CreateUIFirstLayer while params is null
 * @tc.type:FUNC
 * @tc.require: issueIAIT5Z
 */
HWTEST(RsRenderProcessorTest, CreateUIFirstLayer001, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    RSSurfaceRenderParams params(0);
    NodeId id = 1;
    auto node = std::make_shared<RSSurfaceRenderNode>(id);
    ASSERT_NE(node, nullptr);
    auto surfaceDrawable = std::make_shared<DrawableV2::RSSurfaceRenderNodeDrawable>(node);
    ASSERT_NE(surfaceDrawable, nullptr);
    surfaceDrawable->surfaceHandlerUiFirst_ = std::make_shared<RSSurfaceHandler>(0);
    ASSERT_NE(surfaceDrawable->surfaceHandlerUiFirst_, nullptr);

    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    ASSERT_NE(renderProcessor, nullptr);
    renderProcessor->CreateUIFirstLayer(*surfaceDrawable, params);
}

/**
 * @tc.name: CreateUIFirstLayer002
 * @tc.desc: Test RsRenderProcessorTest.CreateUIFirstLayer when params has Buffer
 * @tc.type:FUNC
 * @tc.require: issueIAIT5Z
 */
HWTEST(RsRenderProcessorTest, CreateUIFirstLayer002, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    RSSurfaceRenderParams params(0);
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    params.SetBuffer(buffer, {});
    NodeId id = 1;
    auto node = std::make_shared<RSSurfaceRenderNode>(id);
    ASSERT_NE(node, nullptr);
    auto surfaceDrawable = std::make_shared<DrawableV2::RSSurfaceRenderNodeDrawable>(node);
    ASSERT_NE(surfaceDrawable, nullptr);
    surfaceDrawable->surfaceHandlerUiFirst_ = std::make_shared<RSSurfaceHandler>(0);
    ASSERT_NE(surfaceDrawable->surfaceHandlerUiFirst_, nullptr);

    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    ASSERT_NE(renderProcessor, nullptr);
    renderProcessor->CreateUIFirstLayer(*surfaceDrawable, params);
}

/**
 * @tc.name: ProcessLayerSetCropRect1
 * @tc.desc: Test RsRenderProcessorTest.ProcessLayerSetCropRect when params has Buffer
 * @tc.type:FUNC
 * @tc.require: issueIAIT5Z
 */
HWTEST(RsRenderProcessorTest, ProcessLayerSetCropRect1, TestSize.Level1)
{
    if (!RSUniRenderJudgement::IsUniRender()) {
        return;
    }
    RSSurfaceRenderParams params(0);
    sptr<SurfaceBuffer> buffer = OHOS::SurfaceBuffer::Create();
    params.SetBuffer(buffer, {});

    auto renderProcessor = std::make_shared<RSUniRenderProcessor>();
    ASSERT_NE(renderProcessor, nullptr);

    LayerInfoPtr layerInfoPtr = HdiLayerInfo::CreateHdiLayerInfo();
    auto layerInfo = params.layerInfo_;

    layerInfo.srcRect.x = 1;
    ASSERT_EQ(layerInfo.srcRect.x, 1);
    layerInfo.transformType = GraphicTransformType::GRAPHIC_ROTATE_NONE;
    renderProcessor->ProcessLayerSetCropRect(layerInfoPtr, layerInfo, buffer);

    layerInfo.transformType = GraphicTransformType::GRAPHIC_FLIP_H;
    renderProcessor->ProcessLayerSetCropRect(layerInfoPtr, layerInfo, buffer);

    layerInfo.transformType = GraphicTransformType::GRAPHIC_FLIP_H_ROT180;
    renderProcessor->ProcessLayerSetCropRect(layerInfoPtr, layerInfo, buffer);

    layerInfo.srcRect.x = 0;
    ASSERT_EQ(layerInfo.srcRect.x, 0);
    layerInfo.dstRect.x = 10000;
    layerInfo.dstRect.w = 10000;

    layerInfo.transformType = GraphicTransformType::GRAPHIC_ROTATE_NONE;
    renderProcessor->ProcessLayerSetCropRect(layerInfoPtr, layerInfo, buffer);

    layerInfo.transformType = GraphicTransformType::GRAPHIC_FLIP_H;
    renderProcessor->ProcessLayerSetCropRect(layerInfoPtr, layerInfo, buffer);

    layerInfo.transformType = GraphicTransformType::GRAPHIC_FLIP_H_ROT180;
    renderProcessor->ProcessLayerSetCropRect(layerInfoPtr, layerInfo, buffer);

    // case 1. Vertical direction.
    layerInfo.srcRect.y = 1;
    layerInfo.transformType = GraphicTransformType::GRAPHIC_ROTATE_NONE;
    renderProcessor->ProcessLayerSetCropRect(layerInfoPtr, layerInfo, buffer);

    layerInfo.transformType = GraphicTransformType::GRAPHIC_FLIP_V;
    renderProcessor->ProcessLayerSetCropRect(layerInfoPtr, layerInfo, buffer);

    layerInfo.transformType = GraphicTransformType::GRAPHIC_FLIP_V_ROT180;
    renderProcessor->ProcessLayerSetCropRect(layerInfoPtr, layerInfo, buffer);

    // case 2. Vertical direction.
    layerInfo.srcRect.y = 0;
    ASSERT_EQ(layerInfo.srcRect.y, 0);
    layerInfo.dstRect.y = 10000;
    layerInfo.dstRect.h = 10000;

    layerInfo.transformType = GraphicTransformType::GRAPHIC_ROTATE_NONE;
    renderProcessor->ProcessLayerSetCropRect(layerInfoPtr, layerInfo, buffer);

    layerInfo.transformType = GraphicTransformType::GRAPHIC_FLIP_V;
    renderProcessor->ProcessLayerSetCropRect(layerInfoPtr, layerInfo, buffer);

    layerInfo.transformType = GraphicTransformType::GRAPHIC_FLIP_V_ROT180;
    renderProcessor->ProcessLayerSetCropRect(layerInfoPtr, layerInfo, buffer);
}
}