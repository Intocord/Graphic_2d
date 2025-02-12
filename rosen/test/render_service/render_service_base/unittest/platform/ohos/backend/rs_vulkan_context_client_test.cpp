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

#include "platform/ohos/backend/rs_vulkan_context_client.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class RSVulkanContextClientTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSVulkanContextClientTest::SetUpTestCase() {}
void RSVulkanContextClientTest::TearDownTestCase() {}
void RSVulkanContextClientTest::SetUp() {}
void RSVulkanContextClientTest::TearDown() {}

/**
 * @tc.name: CreateDrawingContext001
 * @tc.desc: test results of CreateDrawingContext
 * @tc.type:FUNC
 * @tc.require: issue
 */
HWTEST_F(RSVulkanContextClientTest, CreateDrawingContext001, TestSize.Level2)
{
    RsVulkanContextClient context;
    auto drawingContext = context.CreateDrawingContext(true);
    ASSERT_TRUE(drawingContext != nullptr);

    drawingContext = context.CreateDrawingContext(false);
    ASSERT_TRUE(drawingContext != nullptr);
}

/**
 * @tc.name: GetDrawingContext001
 * @tc.desc: test results of GetDrawingContext
 * @tc.type:FUNC
 * @tc.require: issue
 */
HWTEST_F(RSVulkanContextClientTest, GetDrawingContext001, TestSize.Level2)
{
    RsVulkanContextClient context;
    auto drawingContext = rsVulkanInterface.GetDrawingContext();
    ASSERT_TRUE(drawingContext != nullptr);

    context.drawingContextClient_ = nullptr
    drawingContext = rsVulkanInterface.GetDrawingContext();
    ASSERT_TRUE(drawingContext != nullptr);

}

/**
 * @tc.name: CreateSkiaGetProc001
 * @tc.desc: test results of CreateSkiaGetProc
 * @tc.type:FUNC
 * @tc.require: issue
 */
HWTEST_F(RSVulkanContextClientTest, CreateSkiaGetProc001, TestSize.Level2)
{
    RsVulkanContextClient context;
    auto getProc = context.CreateSkiaGetProc();
    ASSERT_TRUE(getProc != nullptr);
}

/**
 * @tc.name: GetVulkanVersion
 * @tc.desc: test GetVulkanVersion
 * @tc.type:FUNC
 * @tc.require: issue
 */
HWTEST_F(RSVulkanContextClientTest, CreateSkiaGetProc001, TestSize.Level2)
{
    RsVulkanContextClient context;
    auto version = context.GetVulkanVersion();
    ASSERT_EQ(version, std::to_string(VK_API_VERSION_1_2));
}
} // namespace Rosen
} // namespace OHOS