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

#include <gtest/gtest.h>

#include "command/rs_canvas_node_command.h"
#include "command/rs_node_command.h"
#include "command/rs_root_node_command.h"
#include "common/rs_common_def.h"
#include "modifier/rs_modifier_type.h"
#include "pipeline/rs_paint_filter_canvas.h"
#include "platform/ohos/rs_modifiers_draw.h"
#include "transaction/rs_transaction_data.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class RSModifiersDrawTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSModifiersDrawTest::SetUpTestCase() {}
void RSModifiersDrawTest::TearDownTestCase() {}
void RSModifiersDrawTest::SetUp() {}
void RSModifiersDrawTest::TearDown() {}

/**
 * @tc.name: DmaMemAllocTest001
 * @tc.desc: test results of DmaMemAlloc
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, DmaMemAllocTest001, TestSize.Level1)
{
    auto pixelMap = std::make_unique<Media::PixelMap>();
    int32_t width = 100;
    int32_t height = 100;
    auto result = RSModifiersDraw::DmaMemAlloc(width, height, pixelMap);
    ASSERT_NE(result, nullptr);
}

/**
 * @tc.name: DmaMemAllocTest002
 * @tc.desc: test results of DmaMemAlloc
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, DmaMemAllocTest002, TestSize.Level1)
{
    auto pixelMap = std::make_unique<Media::PixelMap>();
    int32_t width = 0;
    int32_t height = 0;
    auto result = RSModifiersDraw::DmaMemAlloc(width, height, pixelMap);
    ASSERT_EQ(result, nullptr);
}

/**
 * @tc.name: CreateSurfaceFromGpuContextTest001
 * @tc.desc: test results of CreateSurfaceFromGpuContext
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, CreateSurfaceFromGpuContextTest001, TestSize.Level1)
{
    auto pixelMap = std::make_unique<Media::PixelMap>();
    int32_t width = 100;
    int32_t height = 100;
    auto result = RSModifiersDraw::CreateSurfaceFromGpuContext(pixelMap, width, height);
    ASSERT_NE(result, nullptr);
}

/**
 * @tc.name: CreateSurfaceFromGpuContextTest002
 * @tc.desc: test results of CreateSurfaceFromGpuContext
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, CreateSurfaceFromGpuContextTest002, TestSize.Level1)
{
    auto pixelMap = std::make_unique<Media::PixelMap>();
    int32_t width = 0;
    int32_t height = 0;
    auto result = RSModifiersDraw::CreateSurfaceFromGpuContext(pixelMap, width, height);
    ASSERT_EQ(result, nullptr);
}

/**
 * @tc.name: CreateSurfaceFromCpuContextTest001
 * @tc.desc: test results of CreateSurfaceFromCpuContext
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, CreateSurfaceFromCpuContextTest001, TestSize.Level1)
{
    int32_t width = 100;
    int32_t height = 100;
    auto pixelMap = RSModifiersDraw::CreatePixelMap(width, height);
    auto result = RSModifiersDraw::CreateSurfaceFromCpuContext(pixelMap);
    ASSERT_NE(result, nullptr);
}

/**
 * @tc.name: CreateSurfaceFromCpuContextTest002
 * @tc.desc: test results of CreateSurfaceFromCpuContext
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, CreateSurfaceFromCpuContextTest002, TestSize.Level1)
{
    auto pixelMap = std::make_unique<Media::PixelMap>();
    auto result = RSModifiersDraw::CreateSurfaceFromCpuContext(pixelMap);
    ASSERT_EQ(result, nullptr);
}

/**
 * @tc.name: CreateSurfaceTest001
 * @tc.desc: test results of CreateSurface
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, CreateSurfaceTest001, TestSize.Level1)
{
    auto pixelMap = std::make_unique<Media::PixelMap>();
    int32_t width = 100;
    int32_t height = 100;
    auto result = RSModifiersDraw::CreateSurface(pixelMap, width, height);
    ASSERT_NE(result, nullptr);
}

/**
 * @tc.name: CreateSurfaceTest002
 * @tc.desc: test results of CreateSurface
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, CreateSurfaceTest002, TestSize.Level1)
{
    auto pixelMap = std::make_unique<Media::PixelMap>();
    int32_t width = 0;
    int32_t height = 0;
    auto result = RSModifiersDraw::CreateSurface(pixelMap, width, height);
    ASSERT_EQ(result, nullptr);
}

/**
 * @tc.name: PlaybackTest
 * @tc.desc: test results of Playback
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, PlaybackTest, TestSize.Level1)
{
    NodeId nodeId = 1;
    int32_t width = 100;
    int32_t height = 100;
    RSModifiersDraw::ResetSurfaceByNodeId(width, height, nodeId, false);
    auto surfaceEntry = RSModifiersDraw::GetSurfaceEntryByNodeId(nodeId);
    auto surface = surfaceEntry.surface;
    auto cmdList = std::make_shared<Drawing::DrawCmdList>();
    RSModifiersDraw::Playback(surface, cmdList, true);
    RSModifiersDraw::RemoveSurfaceByNodeId(nodeId, false);
    surfaceEntry = RSModifiersDraw::GetSurfaceEntryByNodeId(nodeId);
    ASSERT_EQ(surfaceEntry.surface, nullptr);
    ASSERT_EQ(surfaceEntry.pixelMap, nullptr);
}

/**
 * @tc.name: AddPixelMapDrawOpTest
 * @tc.desc: test results of AddPixelMapDrawOp
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, AddPixelMapDrawOpTest, TestSize.Level1)
{
    auto cmdList = std::make_shared<Drawing::DrawCmdList>();
    auto pixelMap = std::make_shared<Media::PixelMap>();
    int32_t width = 100;
    int32_t height = 100;
    RSModifiersDraw::AddPixelMapDrawOp(cmdList, pixelMap, width, height, false);
    ASSERT_NE(cmdList, nullptr);
}

/**
 * @tc.name: InvalidateSurfaceCacheTest001
 * @tc.desc: test results of InvalidateSurfaceCache
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, InvalidateSurfaceCacheTest001, TestSize.Level1)
{
    auto pixelMap = std::make_shared<Media::PixelMap>();
    RSModifiersDraw::InvalidateSurfaceCache(pixelMap);
    ASSERT_NE(pixelMap, nullptr);
}

/**
 * @tc.name: InvalidateSurfaceCacheTest002
 * @tc.desc: test results of InvalidateSurfaceCache
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, InvalidateSurfaceCacheTest002, TestSize.Level1)
{
    std::shared_ptr<Media::PixelMap> pixelMap = nullptr;
    RSModifiersDraw::InvalidateSurfaceCache(pixelMap);
    ASSERT_EQ(pixelMap, nullptr);
}

/**
 * @tc.name: ConvertCmdListForCanvasTest
 * @tc.desc: test results of ConvertCmdListForCanvas
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, ConvertCmdListForCanvasTest, TestSize.Level1)
{
    NodeId nodeId = 1;
    int32_t width = 100;
    int32_t height = 100;
    auto cmdList = std::make_shared<Drawing::DrawCmdList>(width, height);
    RSModifiersDraw::ConvertCmdListForCanvas(cmdList, nodeId);
    ASSERT_NE(cmdList, nullptr);
}

/**
 * @tc.name: ConvertCmdListTest
 * @tc.desc: test results of ConvertCmdList
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, ConvertCmdListTest, TestSize.Level1)
{
    int32_t width = 100;
    int32_t height = 100;
    auto cmdList = std::make_shared<Drawing::DrawCmdList>(width, height);
    RSModifiersDraw::ConvertCmdList(cmdList);
    ASSERT_NE(cmdList, nullptr);
}

/**
 * @tc.name: TargetCommadTest001
 * @tc.desc: test results of TargetCommad
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, TargetCommadTest001, TestSize.Level1)
{
    NodeId nodeId = 1;
    auto cmdList = std::make_shared<Drawing::DrawCmdList>();
    cmdList->SetHybridRenderType(Drawing::DrawCmdList::HybridRenderType::CANVAS);
    uint64_t propertyId = 1;
    auto type = PropertyUpdateType::UPDATE_TYPE_OVERWRITE;
    auto command = std::make_unique<RSUpdatePropertyDrawCmdList>(nodeId, cmdList, propertyId, type);
    ASSERT_TRUE(RSModifiersDraw::TargetCommad(Drawing::DrawCmdList::HybridRenderType::SVG, command->GetType(),
        command->GetSubType(), false));
    ASSERT_TRUE(RSModifiersDraw::TargetCommad(Drawing::DrawCmdList::HybridRenderType::CANVAS, command->GetType(),
        command->GetSubType(), true));
}

/**
 * @tc.name: TargetCommadTest002
 * @tc.desc: test results of TargetCommad
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, TargetCommadTest002, TestSize.Level1)
{
    NodeId nodeId = 1;
    auto cmdList = std::make_shared<Drawing::DrawCmdList>();
    cmdList->SetHybridRenderType(Drawing::DrawCmdList::HybridRenderType::CANVAS);
    auto type = RSModifierType::CONTENT_STYLE;
    auto command = std::make_unique<RSCanvasNodeUpdateRecording>(nodeId, cmdList, static_cast<uint16_t>(type));
    ASSERT_TRUE(RSModifiersDraw::TargetCommad(Drawing::DrawCmdList::HybridRenderType::SVG, command->GetType(),
        command->GetSubType(), false));
}

/**
 * @tc.name: ConvertTransactionTest001
 * @tc.desc: test results of ConvertTransaction
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, ConvertTransactionTest001, TestSize.Level1)
{
    NodeId nodeId = 1;
    auto type = RSModifierType::CONTENT_STYLE;
    auto cmdList = std::make_shared<Drawing::DrawCmdList>();
    cmdList->SetHybridRenderType(Drawing::DrawCmdList::HybridRenderType::CANVAS);
    auto command = std::make_unique<RSCanvasNodeUpdateRecording>(nodeId, cmdList, static_cast<uint16_t>(type));
    auto transactionData = std::make_unique<RSTransactionData>();
    transactionData->AddCommand(std::move(command), nodeId, FollowType::NONE);
    RSModifiersDraw::ConvertTransaction(transactionData);
    ASSERT_NE(transactionData, nullptr);
}

/**
 * @tc.name: ConvertTransactionTest002
 * @tc.desc: test results of ConvertTransaction
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, ConvertTransactionTest002, TestSize.Level1)
{
    NodeId nodeId = 1;
    auto type = RSModifierType::CONTENT_STYLE;
    auto cmdList = std::make_shared<Drawing::DrawCmdList>();
    cmdList->SetHybridRenderType(Drawing::DrawCmdList::HybridRenderType::TEXT);
    auto command = std::make_unique<RSCanvasNodeUpdateRecording>(nodeId, cmdList, static_cast<uint16_t>(type));
    auto transactionData = std::make_unique<RSTransactionData>();
    transactionData->AddCommand(std::move(command), nodeId, FollowType::NONE);
    RSModifiersDraw::ConvertTransaction(transactionData);
    ASSERT_NE(transactionData, nullptr);
}

/**
 * @tc.name: CreatePixelMapTest001
 * @tc.desc: test results of CreatePixelMap
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, CreatePixelMapTest001, TestSize.Level1)
{
    int32_t width = 100;
    int32_t height = 100;
    auto pixelMap = RSModifiersDraw::CreatePixelMap(width, height);
    ASSERT_NE(pixelMap, nullptr);
}

/**
 * @tc.name: CreatePixelMapTest002
 * @tc.desc: test results of CreatePixelMap
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, CreatePixelMapTest002, TestSize.Level1)
{
    int32_t width = 0;
    int32_t height = 0;
    auto pixelMap = RSModifiersDraw::CreatePixelMap(width, height);
    ASSERT_EQ(pixelMap, nullptr);
}

/**
 * @tc.name: GetSurfaceEntryByNodeIdTest001
 * @tc.desc: test results of GetSurfaceEntryByNodeId
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, GetSurfaceEntryByNodeIdTest001, TestSize.Level1)
{
    NodeId nodeId = 1;
    auto surface = std::make_shared<Drawing::Surface>();
    auto pixelMap = std::make_shared<Media::PixelMap>();
    RSModifiersDraw::SurfaceEntry surfaceEntry { .surface = surface, .pixelMap = pixelMap };
    RSModifiersDraw::surfaceEntryMap_.emplace(nodeId, surfaceEntry);
    auto result = RSModifiersDraw::GetSurfaceEntryByNodeId(nodeId);
    ASSERT_NE(result.surface, nullptr);
    ASSERT_NE(result.pixelMap, nullptr);
    RSModifiersDraw::RemoveSurfaceByNodeId(nodeId, false);
    auto result2 = RSModifiersDraw::GetSurfaceEntryByNodeId(nodeId);
    ASSERT_EQ(result2.surface, nullptr);
    ASSERT_EQ(result2.pixelMap, nullptr);
}

/**
 * @tc.name: GetSurfaceEntryByNodeIdTest002
 * @tc.desc: test results of GetSurfaceEntryByNodeId
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, GetSurfaceEntryByNodeIdTest002, TestSize.Level1)
{
    NodeId nodeId = 1;
    auto result = RSModifiersDraw::GetSurfaceEntryByNodeId(nodeId);
    ASSERT_EQ(result.surface, nullptr);
    ASSERT_EQ(result.pixelMap, nullptr);
}

/**
 * @tc.name: GetPixelMapByNodeIdTest001
 * @tc.desc: test results of GetPixelMapByNodeId
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, GetPixelMapByNodeIdTest001, TestSize.Level1)
{
    NodeId nodeId = 1;
    int32_t width = 100;
    int32_t height = 100;
    RSModifiersDraw::ResetSurfaceByNodeId(width, height, nodeId, false);
    auto result = RSModifiersDraw::GetPixelMapByNodeId(nodeId);
    ASSERT_NE(result, nullptr);
    RSModifiersDraw::RemoveSurfaceByNodeId(nodeId, false);
    result = RSModifiersDraw::GetPixelMapByNodeId(nodeId);
    ASSERT_EQ(result, nullptr);
}

/**
 * @tc.name: GetPixelMapByNodeIdTest002
 * @tc.desc: test results of GetPixelMapByNodeId
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, GetPixelMapByNodeIdTest002, TestSize.Level1)
{
    NodeId nodeId = 1;
    auto result = RSModifiersDraw::GetPixelMapByNodeId(nodeId);
    ASSERT_EQ(result, nullptr);
}

/**
 * @tc.name: RemoveSurfaceByNodeIdTest001
 * @tc.desc: test results of RemoveSurfaceByNodeId
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, RemoveSurfaceByNodeIdTest001, TestSize.Level1)
{
    NodeId nodeId = 1;
    auto surface = std::make_shared<Drawing::Surface>();
    auto pixelMap = std::make_shared<Media::PixelMap>();
    RSModifiersDraw::SurfaceEntry surfaceEntry { .surface = surface, .pixelMap = pixelMap };
    RSModifiersDraw::surfaceEntryMap_.emplace(nodeId, surfaceEntry);
    auto result = RSModifiersDraw::GetSurfaceEntryByNodeId(nodeId);
    ASSERT_NE(result.surface, nullptr);
    bool postTask = false;
    RSModifiersDraw::RemoveSurfaceByNodeId(nodeId, postTask);
    auto result2 = RSModifiersDraw::GetSurfaceEntryByNodeId(nodeId);
    ASSERT_EQ(result2.surface, nullptr);
}

/**
 * @tc.name: RemoveSurfaceByNodeIdTest002
 * @tc.desc: test results of RemoveSurfaceByNodeId
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, RemoveSurfaceByNodeIdTest002, TestSize.Level1)
{
    NodeId nodeId = 1;
    auto surface = std::make_shared<Drawing::Surface>();
    auto pixelMap = std::make_shared<Media::PixelMap>();
    RSModifiersDraw::SurfaceEntry surfaceEntry { .surface = surface, .pixelMap = pixelMap };
    RSModifiersDraw::surfaceEntryMap_.emplace(nodeId, surfaceEntry);
    auto result = RSModifiersDraw::GetSurfaceEntryByNodeId(nodeId);
    ASSERT_NE(result.surface, nullptr);
    bool postTask = true;
    RSModifiersDraw::RemoveSurfaceByNodeId(nodeId, postTask);
    usleep(200 * 1000);
    result = RSModifiersDraw::GetSurfaceEntryByNodeId(nodeId);
    ASSERT_EQ(result.surface, nullptr);
}

/**
 * @tc.name: ResetSurfaceByNodeIdTest001
 * @tc.desc: test results of ResetSurfaceByNodeId
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, ResetSurfaceByNodeIdTest001, TestSize.Level1)
{
    NodeId nodeId = 1;
    int32_t width = 100;
    int32_t height = 100;
    bool postTask = false;
    ASSERT_TRUE(RSModifiersDraw::ResetSurfaceByNodeId(width, height, nodeId, postTask));
    auto result = RSModifiersDraw::GetSurfaceEntryByNodeId(nodeId);
    ASSERT_NE(result.surface, nullptr);
    ASSERT_NE(result.pixelMap, nullptr);
    RSModifiersDraw::RemoveSurfaceByNodeId(nodeId, false);
    result = RSModifiersDraw::GetSurfaceEntryByNodeId(nodeId);
    ASSERT_EQ(result.surface, nullptr);
    ASSERT_EQ(result.pixelMap, nullptr);
}

/**
 * @tc.name: ResetSurfaceByNodeIdTest002
 * @tc.desc: test results of ResetSurfaceByNodeId
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSModifiersDrawTest, ResetSurfaceByNodeIdTest002, TestSize.Level1)
{
    NodeId nodeId = 1;
    int32_t width = 0;
    int32_t height = 0;
    bool postTask = false;
    ASSERT_FALSE(RSModifiersDraw::ResetSurfaceByNodeId(width, height, nodeId, postTask));
}
} // namespace Rosen
} // namespace OHOS