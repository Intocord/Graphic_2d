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

#include "common/rs_common_def.h"
#include "gtest/gtest.h"
#include "feature/drm/rs_drm_util.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RSDrmUtilTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSDrmUtilTest::SetUpTestCase() {}
void RSDrmUtilTest::TearDownTestCase() {}
void RSDrmUtilTest::SetUp() {}
void RSDrmUtilTest::TearDown() {}

/**
 * @tc.name: DRMCreateLayer
 * @tc.desc: Test DRMCreateLayer
 * @tc.type: FUNC
 * @tc.require: issueI6QM6E
 */
HWTEST_F(RSDrmUtilTest, DRMCreateLayerTest, TestSize.Level1)
{
    auto processor = RSProcessorFactory::CreateProcessor(params->GetCompositeType());
    auto node = RSTestUtil::CreateSurfaceNodeWithBuffer();
    if (node->GetRSSurfaceHandler() == nullptr) {
        return;
    }
    auto buffer = node->GetRSSurfaceHandler()->GetBuffer();
    if (buffer == nullptr || buffer->GetBufferHandle() == nullptr) {
        return;
    }
    node->SetIsOnTheTree(false);
    HdrStatus ret = RSHdrUtil::CheckIsHdrSurface(*node);
    ASSERT_EQ(ret, HdrStatus::NO_HDR);
    node->SetIsOnTheTree(true);
    ret = RSHdrUtil::CheckIsHdrSurface(*node);
    ASSERT_EQ(ret, HdrStatus::NO_HDR);
}


/**
 * @tc.name: DRMCreateLayer
 * @tc.desc: Test DRMCreateLayer
 * @tc.type: FUNC
 * @tc.require: #IAX2SN
 */
HWTEST_F(RSDisplayRenderNodeDrawableTest, DRMCreateLayerTest, TestSize.Level1)
{
    // ASSERT_NE(renderNode_, nullptr);
    // ASSERT_NE(displayDrawable_, nullptr);
    // ASSERT_NE(displayDrawable_->renderParams_, nullptr);

    // auto params = static_cast<RSDisplayRenderParams*>(displayDrawable_->GetRenderParams().get());
    // ASSERT_NE(params, nullptr);
    auto processor = RSProcessorFactory::CreateProcessor(RSDisplayRenderNode::CompositeType::
        HARDWARE_COMPOSITE);
    ASSERT_NE(processor, nullptr);
    Drawing::Matrix canvasMatrix;
    RSDrmUtil::DRMCreateLayer(processor, canvasMatrix);

    NodeId id = 1;
    auto rsSurfaceNode = std::make_shared<RSSurfaceRenderNode>(id);
    auto drawableAdapter = RSRenderNodeDrawableAdapter::OnGenerate(rsSurfaceNode);
    params->hardwareEnabledDrawables_.push_back(drawableAdapter);
    ASSERT_TRUE(params->GetHardwareEnabledDrawables().size() != 0);

    RSDrmUtil::DRMCreateLayer(processor, canvasMatrix);
}
} // namespace OHOS::Rosen