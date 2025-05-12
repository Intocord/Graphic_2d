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

#include "gtest/gtest.h"
#include "foundation/graphic/graphic_2d/rosen/test/render_service/render_service/unittest/pipeline/rs_test_util.h"
#include "surface_buffer_impl.h"
#include "surface_type.h"

#include "feature/capture/rs_surface_capture_task_parallel.h"
#include "feature/hwc/rs_uni_hwc_compute_util.h"
#include "pipeline/hwc/rs_uni_hwc_visitor.h"
#include "pipeline/rs_base_render_node.h"
#include "pipeline/rs_render_node.h"
#include "pipeline/rs_root_render_node.h"
#include "pipeline/rs_surface_render_node.h"
#include "foundation/graphic/graphic_2d/rosen/test/render_service/render_service/unittest/pipeline/mock/mock_meta_date_helper.h"
#include "params/rs_surface_render_params.h"
#include "property/rs_properties_def.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Rosen::DrawableV2;

namespace OHOS::Rosen {
class RSUniHwcComputeUtilTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSUniHwcComputeUtilTest::SetUpTestCase()
{
    RSTestUtil::InitRenderNodeGC();
}
void RSUniHwcComputeUtilTest::TearDownTestCase() {}
void RSUniHwcComputeUtilTest::SetUp() {}
void RSUniHwcComputeUtilTest::TearDown() {}

/*
 * @tc.name: CalcSrcRectByBufferRotationTest_001
 * @tc.desc: Verify function CalcSrcRectByBufferRotation
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSUniHwcComputeUtilTest, CalcSrcRectByBufferRotationTest_001, Function | SmallTest | Level2)
{
    constexpr uint32_t default_frame_width = 800;
    constexpr uint32_t default_frame_height = 600;
    sptr<SurfaceBuffer> surfaceBuffer = SurfaceBuffer::Create();
    surfaceBuffer->SetSurfaceBufferWidth(default_frame_width);
    surfaceBuffer->SetSurfaceBufferHeight(default_frame_height);
    GraphicTransformType consumerTransformType = GraphicTransformType::GRAPHIC_ROTATE_NONE;
    int left = 1;
    int top = 1;
    int width = 1;
    int height = 1;
    Drawing::Rect srcRect(left, top, left + width, top + height);
    Drawing::Rect newSrcRect;
    newSrcRect = RSUniHwcComputeUtil::CalcSrcRectByBufferRotation(*surfaceBuffer, consumerTransformType, srcRect);
    ASSERT_EQ(newSrcRect, srcRect);
}

/*
 * @tc.name: CalcSrcRectByBufferRotationTest_002
 * @tc.desc: Verify function CalcSrcRectByBufferRotation
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSUniHwcComputeUtilTest, CalcSrcRectByBufferRotationTest_002, Function | SmallTest | Level2)
{
    constexpr uint32_t default_frame_width = 800;
    constexpr uint32_t default_frame_height = 600;
    sptr<SurfaceBuffer> surfaceBuffer = SurfaceBuffer::Create();
    surfaceBuffer->SetSurfaceBufferWidth(default_frame_width);
    surfaceBuffer->SetSurfaceBufferHeight(default_frame_height);
    GraphicTransformType consumerTransformType = GraphicTransformType::GRAPHIC_ROTATE_90;
    int left = 1;
    int top = 1;
    int width = 1;
    int height = 1;
    Drawing::Rect srcRect(left, top, left + width, top + height);
    Drawing::Rect newSrcRect;
    newSrcRect = RSUniHwcComputeUtil::CalcSrcRectByBufferRotation(*surfaceBuffer, consumerTransformType, srcRect);
    Drawing::Rect expectedSrcRect(798.0f, 1.0f, 799.0f, 2.0f);
    ASSERT_EQ(newSrcRect, expectedSrcRect);
}

/*
 * @tc.name: CalcSrcRectByBufferRotationTest_003
 * @tc.desc: Verify function CalcSrcRectByBufferRotation
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSUniHwcComputeUtilTest, CalcSrcRectByBufferRotationTest_003, Function | SmallTest | Level2)
{
    constexpr uint32_t default_frame_width = 800;
    constexpr uint32_t default_frame_height = 600;
    sptr<SurfaceBuffer> surfaceBuffer = SurfaceBuffer::Create();
    surfaceBuffer->SetSurfaceBufferWidth(default_frame_width);
    surfaceBuffer->SetSurfaceBufferHeight(default_frame_height);
    GraphicTransformType consumerTransformType = GraphicTransformType::GRAPHIC_ROTATE_180;
    int left = 1;
    int top = 1;
    int width = 1;
    int height = 1;
    Drawing::Rect srcRect(left, top, left + width, top + height);
    Drawing::Rect newSrcRect;
    newSrcRect = RSUniHwcComputeUtil::CalcSrcRectByBufferRotation(*surfaceBuffer, consumerTransformType, srcRect);
    Drawing::Rect expectedSrcRect(798.0f, 598.0f, 799.0f, 599.0f);
    ASSERT_EQ(newSrcRect, expectedSrcRect);
}

/*
 * @tc.name: CalcSrcRectByBufferRotationTest_004
 * @tc.desc: Verify function CalcSrcRectByBufferRotation
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSUniHwcComputeUtilTest, CalcSrcRectByBufferRotationTest_004, Function | SmallTest | Level2)
{
    constexpr uint32_t default_frame_width = 800;
    constexpr uint32_t default_frame_height = 600;
    sptr<SurfaceBuffer> surfaceBuffer = SurfaceBuffer::Create();
    surfaceBuffer->SetSurfaceBufferWidth(default_frame_width);
    surfaceBuffer->SetSurfaceBufferHeight(default_frame_height);
    GraphicTransformType consumerTransformType = GraphicTransformType::GRAPHIC_ROTATE_270;
    int left = 1;
    int top = 1;
    int width = 1;
    int height = 1;
    Drawing::Rect srcRect(left, top, left + width, top + height);
    Drawing::Rect newSrcRect;
    newSrcRect = RSUniHwcComputeUtil::CalcSrcRectByBufferRotation(*surfaceBuffer, consumerTransformType, srcRect);
    Drawing::Rect expectedSrcRect(1.0f, 598.0f, 2.0f, 599.0f);
    ASSERT_EQ(newSrcRect, expectedSrcRect);
}

/*
 * @tc.name: CheckForceHardwareAndUpdateDstRectTest
 * @tc.desc: Verify function CheckForceHardwareAndUpdateDstRect
 * @tc.type: FUNC
 * @tc.require: issuesI9KRF1
 */
HWTEST_F(RSUniHwcComputeUtilTest, CheckForceHardwareAndUpdateDstRectTest, Function | SmallTest | Level2)
{
    NodeId id = 0;
    RSSurfaceRenderNode node(id);
    node.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    RSUniHwcComputeUtil::CheckForceHardwareAndUpdateDstRect(node);
    node.isFixRotationByUser_ = true;
    RSUniHwcComputeUtil::CheckForceHardwareAndUpdateDstRect(node);
    EXPECT_TRUE(node.GetOriginalDstRect().IsEmpty());
}

/*
 * @tc.name: CheckForceHardwareAndUpdateDstRectTest002
 * @tc.desc: Test CheckForceHardwareAndUpdateDstRect without nullptr
 * @tc.type: FUNC
 * @tc.require: issueIAJBBO
 */
HWTEST_F(RSUniHwcComputeUtilTest, CheckForceHardwareAndUpdateDstRectTest002, Function | SmallTest | Level2)
{
    NodeId id = 0;
    RSSurfaceRenderNode node(id);
    node.isFixRotationByUser_ = true;
    node.isInFixedRotation_ = true;
    node.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    node.GetRSSurfaceHandler()->consumer_ = IConsumerSurface::Create();
    RSUniHwcComputeUtil::CheckForceHardwareAndUpdateDstRect(node);
    EXPECT_TRUE(node.GetOriginalDstRect().IsEmpty());
}

/*
 * @tc.name: GetMatrix_001
 * @tc.desc: test GetMatrix with nullptr Node
 * @tc.type: FUNC
 * @tc.require: issueIAVIB4
 */
HWTEST_F(RSUniHwcComputeUtilTest, GetMatrix_001, TestSize.Level2)
{
    std::shared_ptr<RSRenderNode> node = nullptr;
    ASSERT_EQ(node, nullptr);
    ASSERT_EQ(RSUniHwcComputeUtil::GetMatrix(node), std::nullopt);
}

/*
 * @tc.name: GetMatrix_002
 * @tc.desc: test GetMatrix with nullptr boundsGeo_
 * @tc.type: FUNC
 * @tc.require: issueIAVIB4
 */
HWTEST_F(RSUniHwcComputeUtilTest, GetMatrix_002, TestSize.Level2)
{
    NodeId id = 1;
    std::shared_ptr<RSRenderNode> node = std::make_shared<RSRenderNode>(id);
    ASSERT_NE(node, nullptr);
    node->renderContent_->renderProperties_.boundsGeo_ = nullptr;
    ASSERT_EQ(RSUniHwcComputeUtil::GetMatrix(node), std::nullopt);
}

/*
 * @tc.name: GetMatrix_003
 * @tc.desc: test GetMatrix with boundsGeo_
 * @tc.type: FUNC
 * @tc.require: issueIAVIB4
 */
HWTEST_F(RSUniHwcComputeUtilTest, GetMatrix_003, TestSize.Level2)
{
    NodeId id = 1;
    std::shared_ptr<RSRenderNode> node = std::make_shared<RSRenderNode>(id);
    ASSERT_NE(node, nullptr);
    node->renderContent_->renderProperties_.boundsGeo_ = std::make_shared<RSObjAbsGeometry>();
    ASSERT_EQ(RSUniHwcComputeUtil::GetMatrix(node), node->renderContent_->renderProperties_.boundsGeo_->GetMatrix());
}

/*
 * @tc.name: GetMatrix_004
 * @tc.desc: test GetMatrix sandbox hasvalue and parent is nullptr
 * @tc.type: FUNC
 * @tc.require: issueIAVIB4
 */
HWTEST_F(RSUniHwcComputeUtilTest, GetMatrix_004, TestSize.Level2)
{
    NodeId id = 1;
    std::shared_ptr<RSRenderNode> node = std::make_shared<RSRenderNode>(id);
    ASSERT_NE(node, nullptr);
    node->renderContent_->renderProperties_.boundsGeo_ = std::make_shared<RSObjAbsGeometry>();
    node->renderContent_->renderProperties_.sandbox_ = std::make_unique<Sandbox>();
    node->renderContent_->renderProperties_.sandbox_->position_ = std::make_optional<Vector2f>(1.0f, 1.0f);
    ASSERT_EQ(RSUniHwcComputeUtil::GetMatrix(node), std::nullopt);
}

/*
 * @tc.name: GetMatrix_005
 * @tc.desc: test GetMatrix sandbox hasvalue and parent has no geo
 * @tc.type: FUNC
 * @tc.require: issueIAVIB4
 */
HWTEST_F(RSUniHwcComputeUtilTest, GetMatrix_005, TestSize.Level2)
{
    NodeId parentId = 0;
    std::shared_ptr<RSRenderNode> parentNode = std::make_shared<RSRenderNode>(parentId);
    ASSERT_NE(parentNode, nullptr);
    parentNode->renderContent_->renderProperties_.boundsGeo_ = nullptr;
    NodeId id = 1;
    std::shared_ptr<RSRenderNode> node = std::make_shared<RSRenderNode>(id);
    ASSERT_NE(node, nullptr);
    node->renderContent_->renderProperties_.boundsGeo_ = std::make_shared<RSObjAbsGeometry>();
    node->renderContent_->renderProperties_.sandbox_ = std::make_unique<Sandbox>();
    node->renderContent_->renderProperties_.sandbox_->position_ = std::make_optional<Vector2f>(1.0f, 1.0f);
    node->SetParent(parentNode);
    ASSERT_EQ(RSUniHwcComputeUtil::GetMatrix(node), Drawing::Matrix());
}

/*
 * @tc.name: GetMatrix_006
 * @tc.desc: test GetMatrix sandbox hasvalue and parent has geo
 * @tc.type: FUNC
 * @tc.require: issueIAVIB4
 */
HWTEST_F(RSUniHwcComputeUtilTest, GetMatrix_006, TestSize.Level2)
{
    NodeId parentId = 0;
    std::shared_ptr<RSRenderNode> parentNode = std::make_shared<RSRenderNode>(parentId);
    ASSERT_NE(parentNode, nullptr);
    parentNode->renderContent_->renderProperties_.boundsGeo_ = std::make_shared<RSObjAbsGeometry>();
    NodeId id = 1;
    std::shared_ptr<RSRenderNode> node = std::make_shared<RSRenderNode>(id);
    ASSERT_NE(node, nullptr);
    node->renderContent_->renderProperties_.boundsGeo_ = std::make_shared<RSObjAbsGeometry>();
    node->renderContent_->renderProperties_.sandbox_ = std::make_unique<Sandbox>();
    node->renderContent_->renderProperties_.sandbox_->position_ = std::make_optional<Vector2f>(1.0f, 1.0f);
    node->SetParent(parentNode);
    auto invertAbsParentMatrix = Drawing::Matrix();
    parentNode->renderContent_->renderProperties_.boundsGeo_->GetAbsMatrix().Invert(invertAbsParentMatrix);
    auto assertResult = node->renderContent_->renderProperties_.boundsGeo_->GetAbsMatrix();
    assertResult.PostConcat(invertAbsParentMatrix);
    ASSERT_EQ(RSUniHwcComputeUtil::GetMatrix(node), assertResult);
}

/*
 * @tc.name: GetConsumerTransformTest
 * @tc.desc: Verify function GetConsumerTransform
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSUniHwcComputeUtilTest, GetConsumerTransformTest, Function | SmallTest | Level2)
{
    NodeId id = 0;
    RSSurfaceRenderNode node(id);
    node.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    node.GetRSSurfaceHandler()->consumer_ = OHOS::IConsumerSurface::Create();
    auto consumerTransform = RSUniHwcComputeUtil::GetConsumerTransform(node,
        node.GetRSSurfaceHandler()->buffer_.buffer, node.GetRSSurfaceHandler()->consumer_);
    ASSERT_EQ(consumerTransform, GRAPHIC_ROTATE_NONE);
}

/*
 * @tc.name: IsHwcEnabledByGravity
 * @tc.desc: Verify function IsHwcEnabledByGravity
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSUniHwcComputeUtilTest, IsHwcEnabledByGravityTest, Function | SmallTest | Level2)
{
    NodeId id = 0;
    RSSurfaceRenderNode node(id);
    EXPECT_TRUE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::RESIZE));
    EXPECT_TRUE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::TOP_LEFT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::CENTER));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::TOP));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::BOTTOM));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::LEFT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::RIGHT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::TOP_RIGHT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::BOTTOM_LEFT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::BOTTOM_RIGHT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::RESIZE_ASPECT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::RESIZE_ASPECT_TOP_LEFT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::RESIZE_ASPECT_BOTTOM_RIGHT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::RESIZE_ASPECT_FILL));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::RESIZE_ASPECT_FILL_TOP_LEFT));
    EXPECT_FALSE(RSUniHwcComputeUtil::IsHwcEnabledByGravity(node, Gravity::RESIZE_ASPECT_FILL_BOTTOM_RIGHT));
}

/*
 * @tc.name: DealWithNodeGravityOldVersionTest
 * @tc.desc: Verify function DealWithNodeGravity
 * @tc.type: FUNC
 * @tc.require: issuesI9KRF1
 */
HWTEST_F(RSUniHwcComputeUtilTest, DealWithNodeGravityOldVersionTest, Function | SmallTest | Level2)
{
    NodeId id = 0;
    RSSurfaceRenderNode node(id);
    ScreenInfo screenInfo;
    node.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    node.renderContent_->renderProperties_.frameGravity_ = Gravity::RESIZE;
    RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, screenInfo);
    node.renderContent_->renderProperties_.frameGravity_ = Gravity::TOP_LEFT;
    RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, screenInfo);
    node.renderContent_->renderProperties_.frameGravity_ = Gravity::DEFAULT;
    node.renderContent_->renderProperties_.boundsGeo_->SetHeight(-1.0f);
    RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, screenInfo);
    node.renderContent_->renderProperties_.boundsGeo_->SetWidth(-1.0f);
    RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, screenInfo);
    screenInfo.rotation = ScreenRotation::ROTATION_90;
    RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, screenInfo);
    screenInfo.rotation = ScreenRotation::ROTATION_270;
    RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, screenInfo);
    EXPECT_TRUE(screenInfo.width == 0);
}

/*
 * @tc.name: DealWithNodeGravityOldVersionTest002
 * @tc.desc: Test DealWithNodeGravityOldVersion when buffer is nullptr
 * @tc.type: FUNC
 * @tc.require: issueIAJBBO
 */
HWTEST_F(RSUniHwcComputeUtilTest, DealWithNodeGravityOldVersionTest002, Function | SmallTest | Level2)
{
    NodeId id = 0;
    RSSurfaceRenderNode node(id);
    ScreenInfo screenInfo;
    node.GetRSSurfaceHandler()->buffer_.buffer = nullptr;
    RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, screenInfo);
    EXPECT_TRUE(screenInfo.width == 0);
}

/*
 * @tc.name: DealWithNodeGravityOldVersionTest003
 * @tc.desc: Test DealWithNodeGravityOldVersion when screenInfo.rotation is modify
 * @tc.type: FUNC
 * @tc.require: issueIAKA4Y
 */
HWTEST_F(RSUniHwcComputeUtilTest, DealWithNodeGravityOldVersionTest003, Function | SmallTest | Level2)
{
    Drawing::Matrix matrix = Drawing::Matrix();
    matrix.SetMatrix(1, 2, 3, 4, 5, 6, 7, 8, 9);
    NodeId id = 1;
    RSSurfaceRenderNode node(id);
    node.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    ScreenInfo screenInfo;
    screenInfo.rotation = ScreenRotation::ROTATION_90;
    RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, screenInfo);
    screenInfo.rotation = ScreenRotation::ROTATION_270;
    RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, screenInfo);
    screenInfo.rotation = ScreenRotation::ROTATION_180;
    RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, screenInfo);
    EXPECT_TRUE(screenInfo.width == 0);
}

/*
 * @tc.name: DealWithNodeGravityOldVersionTest004
 * @tc.desc: Test DealWithNodeGravityOldVersion
 * @tc.type: FUNC
 * @tc.require: issueIAKA4Y
 */
HWTEST_F(RSUniHwcComputeUtilTest, DealWithNodeGravityOldVersionTest004, Function | SmallTest | Level2)
{
    NodeId id = 1;
    RSSurfaceRenderNode node(id);
    node.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    node.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferWidth(1080);
    node.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferHeight(1653);
    node.GetRSSurfaceHandler()->consumer_ = OHOS::IConsumerSurface::Create();
    node.renderContent_->renderProperties_.SetBoundsWidth(1080);
    node.renderContent_->renderProperties_.SetBoundsWidth(1653);
    node.renderContent_->renderProperties_.frameGravity_ = Gravity::CENTER;
    node.SetDstRect({0, 1106, 1080, 1135});
    node.SetSrcRect({0, 0, 1080, 1135});
    node.isFixRotationByUser_ = false;
    Drawing::Matrix totalMatrix = Drawing::Matrix();
    totalMatrix.SetMatrix(1, 0, 0, 0, 1, 1106, 0, 0, 1);
    node.totalMatrix_ = totalMatrix;
    ScreenInfo screenInfo;
    screenInfo.rotation = ScreenRotation::ROTATION_90;
    RSUniHwcComputeUtil::DealWithNodeGravityOldVersion(node, screenInfo);
    RectI expectedDstRect = {0, 1106, 1080, 1135};
    RectI expectedSrcRect = {0, 0, 1080, 1135};
    EXPECT_TRUE(node.GetDstRect() == expectedDstRect);
    EXPECT_TRUE(node.GetSrcRect() == expectedSrcRect);
}

/*
 * @tc.name: DealWithNodeGravityTest
 * @tc.desc: Verify function DealWithNodeGravity
 * @tc.type: FUNC
 * @tc.require: issuesI9KRF1
 */
HWTEST_F(RSUniHwcComputeUtilTest, DealWithNodeGravityTest, Function | SmallTest | Level2)
{
    Drawing::Matrix matrix = Drawing::Matrix();
    matrix.SetMatrix(1, 2, 3, 4, 5, 6, 7, 8, 9);
    NodeId id = 0;
    RSSurfaceRenderNode node(id);
    ScreenInfo screenInfo;
    node.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    node.renderContent_->renderProperties_.frameGravity_ = Gravity::RESIZE;
    RSUniHwcComputeUtil::DealWithNodeGravity(node, matrix);
    node.renderContent_->renderProperties_.frameGravity_ = Gravity::TOP_LEFT;
    RSUniHwcComputeUtil::DealWithNodeGravity(node, matrix);
    node.renderContent_->renderProperties_.frameGravity_ = Gravity::DEFAULT;
    node.renderContent_->renderProperties_.boundsGeo_->SetHeight(-1.0f);
    RSUniHwcComputeUtil::DealWithNodeGravity(node, matrix);
    node.renderContent_->renderProperties_.boundsGeo_->SetWidth(-1.0f);
    RSUniHwcComputeUtil::DealWithNodeGravity(node, matrix);
    screenInfo.rotation = ScreenRotation::ROTATION_90;
    RSUniHwcComputeUtil::DealWithNodeGravity(node, matrix);
    screenInfo.rotation = ScreenRotation::ROTATION_270;
    RSUniHwcComputeUtil::DealWithNodeGravity(node, matrix);
    EXPECT_TRUE(screenInfo.width == 0);
}

/*
 * @tc.name: DealWithNodeGravityTest002
 * @tc.desc: Test DealWithNodeGravity when buffer is nullptr
 * @tc.type: FUNC
 * @tc.require: issueIAJBBO
 */
HWTEST_F(RSUniHwcComputeUtilTest, DealWithNodeGravityTest002, Function | SmallTest | Level2)
{
    Drawing::Matrix matrix = Drawing::Matrix();
    matrix.SetMatrix(1, 2, 3, 4, 5, 6, 7, 8, 9);
    NodeId id = 0;
    RSSurfaceRenderNode node(id);
    ScreenInfo screenInfo;
    node.GetRSSurfaceHandler()->buffer_.buffer = nullptr;
    RSUniHwcComputeUtil::DealWithNodeGravity(node, matrix);
    EXPECT_TRUE(screenInfo.width == 0);
}

/*
 * @tc.name: DealWithNodeGravityTest003
 * @tc.desc: Test DealWithNodeGravity when screenInfo.rotation is modify
 * @tc.type: FUNC
 * @tc.require: issueIAKA4Y
 */
HWTEST_F(RSUniHwcComputeUtilTest, DealWithNodeGravityTest003, Function | SmallTest | Level2)
{
    Drawing::Matrix matrix = Drawing::Matrix();
    matrix.SetMatrix(1, 2, 3, 4, 5, 6, 7, 8, 9);
    NodeId id = 1;
    RSSurfaceRenderNode node(id);
    node.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    ScreenInfo screenInfo;
    screenInfo.rotation = ScreenRotation::ROTATION_90;
    RSUniHwcComputeUtil::DealWithNodeGravity(node, matrix);
    screenInfo.rotation = ScreenRotation::ROTATION_270;
    RSUniHwcComputeUtil::DealWithNodeGravity(node, matrix);
    screenInfo.rotation = ScreenRotation::ROTATION_180;
    RSUniHwcComputeUtil::DealWithNodeGravity(node, matrix);
    EXPECT_TRUE(screenInfo.width == 0);
}

/*
 * @tc.name: DealWithNodeGravityTest004
 * @tc.desc: Test DealWithNodeGravity when a component totalMatrix/bound/frame changed
 * @tc.type: FUNC
 * @tc.require: issueIBJ6BZ
 */
HWTEST_F(RSUniHwcComputeUtilTest, DealWithNodeGravityTest004, Function | SmallTest | Level2)
{
    NodeId id = 1;
    RSSurfaceRenderNode node1(id);
    node1.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    node1.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferTransform(GraphicTransformType::GRAPHIC_ROTATE_NONE);
    node1.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferWidth(1080);
    node1.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferHeight(1653);
    node1.GetRSSurfaceHandler()->consumer_ = OHOS::IConsumerSurface::Create();
    node1.renderContent_->renderProperties_.SetBoundsWidth(1080);
    node1.renderContent_->renderProperties_.SetBoundsHeight(1653);
    node1.renderContent_->renderProperties_.frameGravity_ = Gravity::TOP_LEFT;
    node1.SetDstRect({0, 1106, 1080, 1135});
    node1.SetSrcRect({0, 0, 1080, 1135});
    node1.isFixRotationByUser_ = false;
    Drawing::Matrix totalMatrix = Drawing::Matrix();
    totalMatrix.SetMatrix(1, 0, 0, 0, 1, 1106, 0, 0, 1);
    ScreenInfo screenInfo;
    screenInfo.rotation = ScreenRotation::ROTATION_90;
    RSUniHwcComputeUtil::DealWithNodeGravity(node1, totalMatrix);
    RectI expectedDstRect = {0, 1106, 1080, 1135};
    RectI expectedSrcRect = {0, 0, 1080, 1135};
    EXPECT_TRUE(node1.GetDstRect() == expectedDstRect);
    EXPECT_TRUE(node1.GetSrcRect() == expectedSrcRect);

    id = 2;
    RSSurfaceRenderNode node2(id);
    node2.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    node2.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferTransform(GraphicTransformType::GRAPHIC_ROTATE_NONE);
    node2.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferWidth(1080);
    node2.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferHeight(1647);
    node2.GetRSSurfaceHandler()->consumer_ = OHOS::IConsumerSurface::Create();
    node2.renderContent_->renderProperties_.SetBoundsWidth(1080);
    node2.renderContent_->renderProperties_.SetBoundsHeight(1647);
    node2.renderContent_->renderProperties_.frameGravity_ = Gravity::TOP_LEFT;
    node2.SetDstRect({873, 75, 358, 699});
    node2.SetSrcRect({0, 0, 1080, 554});
    node2.isFixRotationByUser_ = false;
    totalMatrix.SetMatrix(0.0f, 0.646842, 873.114075, -0.646842, 0.0f, 774.0f, 0.0f, 0.0f, 1.0f);
    screenInfo.rotation = ScreenRotation::ROTATION_180;
    RSUniHwcComputeUtil::DealWithNodeGravity(node2, totalMatrix);
    expectedDstRect = {873, 75, 358, 699};
    expectedSrcRect = {0, 0, 1080, 554};
    EXPECT_TRUE(node2.GetDstRect() == expectedDstRect);
    EXPECT_TRUE(node2.GetSrcRect() == expectedSrcRect);
}

/*
 * @tc.name: DealWithNodeGravityTest005
 * @tc.desc: Test DealWithNodeGravity
 * @tc.type: FUNC
 * @tc.require: issueIBJ6BZ
 */
HWTEST_F(RSUniHwcComputeUtilTest, DealWithNodeGravityTest005, Function | SmallTest | Level2)
{
    NodeId id = 1;
    RSSurfaceRenderNode node(id);
    Drawing::Matrix totalMatrix;
    node.SetDstRect({0, 0, 100, 100});
    node.surfaceHandler_ = nullptr;
    RSUniHwcComputeUtil::DealWithNodeGravity(node, totalMatrix);
    RectI expectedDstRect = {0, 0, 100, 100};
    EXPECT_TRUE(node.GetDstRect() == expectedDstRect);
}

/*
 * @tc.name: DealWithNodeGravityTest006
 * @tc.desc: Test DealWithNodeGravity
 * @tc.type: FUNC
 * @tc.require: issueIBJ6BZ
 */
HWTEST_F(RSUniHwcComputeUtilTest, DealWithNodeGravityTest006, Function | SmallTest | Level2)
{
    NodeId id = 1;
    RSSurfaceRenderNode node(id);
    Drawing::Matrix totalMatrix;
    node.SetDstRect({0, 0, 100, 100});
    node.GetRSSurfaceHandler()->buffer_.buffer = nullptr;
    node.GetRSSurfaceHandler()->consumer_ = OHOS::IConsumerSurface::Create();
    RSUniHwcComputeUtil::DealWithNodeGravity(node, totalMatrix);
    RectI expectedDstRect = {0, 0, 100, 100};
    EXPECT_TRUE(node.GetDstRect() == expectedDstRect);
}

/*
 * @tc.name: DealWithNodeGravityTest007
 * @tc.desc: Test DealWithNodeGravity
 * @tc.type: FUNC
 * @tc.require: issueIBJ6BZ
 */
HWTEST_F(RSUniHwcComputeUtilTest, DealWithNodeGravityTest007, Function | SmallTest | Level2)
{
    NodeId id = 1;
    RSSurfaceRenderNode node(id);
    Drawing::Matrix totalMatrix;
    node.SetDstRect({0, 0, 100, 100});
    node.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    node.GetRSSurfaceHandler()->consumer_ = nullptr;
    RSUniHwcComputeUtil::DealWithNodeGravity(node, totalMatrix);
    RectI expectedDstRect = {0, 0, 100, 100};
    EXPECT_TRUE(node.GetDstRect() == expectedDstRect);
}

/*
 * @tc.name: DealWithNodeGravityTest008
 * @tc.desc: Test DealWithNodeGravity
 * @tc.type: FUNC
 * @tc.require: issueIBJ6BZ
 */
HWTEST_F(RSUniHwcComputeUtilTest, DealWithNodeGravityTest008, Function | SmallTest | Level2)
{
    NodeId id = 1;
    RSSurfaceRenderNode node(id);
    Drawing::Matrix totalMatrix;
    node.SetDstRect({0, 0, 100, 100});
    node.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create()
    node.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferWidth(1080);
    node.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferHeight(1647);
    node.GetRSSurfaceHandler()->consumer_ = OHOS::IConsumerSurface::Create();
    node.renderContent_->renderProperties_.SetBoundsWidth(1080);
    node.renderContent_->renderProperties_.SetBoundsHeight(1647);
    node.renderContent_->renderProperties_.frameGravity_ = Gravity::RESIZE;
    node.SetDstRect({0, 0, 100, 100});
    RSUniHwcComputeUtil::DealWithNodeGravity(node, totalMatrix);
    RectI expectedDstRect = {0, 0, 100, 100};
    EXPECT_TRUE(node.GetDstRect() == expectedDstRect);
}

/*
 * @tc.name: DealWithNodeGravityTest009
 * @tc.desc: Test DealWithNodeGravity
 * @tc.type: FUNC
 * @tc.require: issueIBJ6BZ
 */
HWTEST_F(RSUniHwcComputeUtilTest, DealWithNodeGravityTest009, Function | SmallTest | Level2)
{
    NodeId id = 1;
    RSSurfaceRenderNode node1(id);
    node1.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    node1.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferTransform(GraphicTransformType::GRAPHIC_ROTATE_90);
    node1.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferWidth(1080);
    node1.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferHeight(1653);
    node1.GetRSSurfaceHandler()->consumer_ = OHOS::IconsumerSurface::Create();
    node1.renderContent_->renderProperties_.SetBoundsWidth(1080);
    node1.renderContent_->renderProperties_.SetBoundsHeight(1653);
    node1.renderContent_->renderProperties_.frameGravity_ = Gravity::TOP_LEFT;
    node1.SetDstRect({0, 1106, 1080, 1135});
    node1.SetSrcRect({0, 0, 1080, 1135});
    node1.isFixRotationByUser_ = false;
    Drawing::Matrix totalMatrix = Drawing::Matrix();
    totalMatrix.SetMatrix(1, 0, 0, 0, 1, 1106, 0, 0, 1);
    ScreenInfo screenInfo;
    screenInfo.rotation = ScreenRotation::ROTATION_90;
    RSUniHwcComputeUtil::DealWithNodeGravity(node1, totalMatrix);
    RectI expectedDstRect = {0, 1106, 1080, 1080};
    RectI expectedDstRect = {0, 0, 1080, 1080};
    EXPECT_TRUE(node1.GetDstRect() == expectedDstRect);
    EXPECT_TRUE(node1.GetSrcRect() == expectedSrcRect);

    RSSurfaceRenderNode node2(++id);
    node2.GetRSSurfaceHandler()->buffer_.buffer = OHOS::SurfaceBuffer::Create();
    node2.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferTransform(GraphicTransformType::GRAPHIC_ROTATE_270);
    node2.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferWidth(1080);
    node2.GetRSSurfaceHandler()->buffer_.buffer->SetSurfaceBufferHeight(1653);
    node2.GetRSSurfaceHandler()->consumer_ = OHOS::IconsumerSurface::Create();
    node2.renderContent_->renderProperties_.SetBoundsWidth(1080);
    node2.renderContent_->renderProperties_.SetBoundsHeight(1653);
    node2.renderContent_->renderProperties_.frameGravity_ = Gravity::TOP_LEFT;
    node2.SetDstRect({0, 1106, 1080, 1135});
    node2.SetSrcRect({0, 0, 1080, 1135});
    node2.isFixRotationByUser_ = false;
    totalMatrix.SetMatrix(1, 0, 0, 0, 1, 1106, 0, 0, 1);
    screenInfo.rotation = ScreenRotation::ROTATION_180;
    RSUniHwcComputeUtil::DealWithNodeGravity(node2, totalMatrix);
    expectedDstRect = {0, 1106, 1080, 1080};
    expectedDstRect = {0, 573, 1080, 1080};
    EXPECT_TRUE(node1.GetDstRect() == expectedDstRect);
    EXPECT_TRUE(node1.GetSrcRect() == expectedSrcRect);
}

/*
 * @tc.name: IntersectRect_001
 * @tc.desc: Test IntersectRect
 * @tc.type: FUNC
 * @tc.require: issueIBJ6BZ
 */
HWTEST_F(RSUniHwcComputeUtilTest, IntersectRect_001, Function | SmallTest | Level2)
{
    Drawing::Rect rectf1(1.f, 2.f, 3.f ,4.f);
    Drawing::Rect rectf2;
    RSUniHwcComputeUtil::IntersectRect(rectf1, rectf2);
    EXPECT_EQ(0.f, rectf1.GetLeft());
    EXPECT_EQ(0.f, rectf1.GetTop());
    EXPECT_EQ(0.f, rectf1.GetRight());
    EXPECT_EQ(0.f, rectf1.GetBottom());
}

/*
 * @tc.name: IntersectRect_002
 * @tc.desc: Test IntersectRect
 * @tc.type: FUNC
 * @tc.require: issueIBJ6BZ
 */
HWTEST_F(RSUniHwcComputeUtilTest, IntersectRect_002, Function | SmallTest | Level2)
{
    Drawing::Rect rectf1(1.f, 2.f, 3.f ,4.f);
    Drawing::Rect rectf2(1.f, 2.f, 3.f ,4.f);
    RSUniHwcComputeUtil::IntersectRect(rectf1, rectf2);
    EXPECT_EQ(1.f, rectf1.GetLeft());
    EXPECT_EQ(2.f, rectf1.GetTop());
    EXPECT_EQ(3.f, rectf1.GetRight());
    EXPECT_EQ(4.f, rectf1.GetBottom());
}

/*
 * @tc.name: IsBlendNeedBackground_001
 * @tc.desc: Test IsBlendNeedBackground
 * @tc.type: FUNC
 * @tc.require: issueIBJ6BZ
 */
HWTEST_F(RSUniHwcComputeUtilTest, IsBlendNeedBackground_001, Function | SmallTest | Level2)
{
    NodeId id = 0;
    RSRenderNode node(id);
    node.renderContent_->renderProperties_.needHwcFilter_ = true;
    EXPECT_TRUE(RSUniHwcComputeUtil::IsBlendNeedBackground(node));

    node.renderContent_->renderProperties_.needHwcFilter_ = false;
    node.GetHwcRecorder().SetBlendWithBackground(true);
    EXPECT_TRUE(RSUniHwcComputeUtil::IsBlendNeedBackground(node));
}

/*
 * @tc.name: IsBlendNeedChildNode_001
 * @tc.desc: Test IsBlendNeedChildNode
 * @tc.type: FUNC
 * @tc.require: issueIBJ6BZ
 */
HWTEST_F(RSUniHwcComputeUtilTest, IsBlendNeedChildNode_001, Function | SmallTest | Level2)
{
    NodeId id = 0;
    RSRenderNode node(id);
    int shadowColorStrategy = SHADOW_COLOR_STRATEGY::COLOR_STRATEGY_AVERAGE;
    node.renderContent_->renderProperties_.SetShadowColorStrategy(shadowColorStrategy);
    EXPECT_TRUE(RSUniHwcComputeUtil::IsBlendNeedChildNode(node));
}

/*
 * @tc.name: UpdateHwcNodeProperty_001
 * @tc.desc: Test UpdateHwcNodeProperty
 * @tc.type: FUNC
 * @tc.require: issueIBJ6BZ
 */
HWTEST_F(RSUniHwcComputeUtilTest, UpdateHwcNodeProperty_001, Function | SmallTest | Level2)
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
    RSUniHwcComputeUtil::UpdateHwcNodeProperty(surfaceNode);
    ASSERT_TRUE(surfaceNode->IsHardwareEnabledType());
}
} // namespace OHOS::Rosen