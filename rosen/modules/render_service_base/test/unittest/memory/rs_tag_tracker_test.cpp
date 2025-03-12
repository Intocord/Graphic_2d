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

#include "memory/rs_tag_tracker.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class RSTagTrackerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSTagTrackerTest::SetUpTestCase() {}
void RSTagTrackerTest::TearDownTestCase() {}

void RSTagTrackerTest::SetUp() {}

void RSTagTrackerTest::TearDown() {}

/**
 * @tc.name: RSTagTrackerConstructorTest001
 * @tc.desc: Verify the constructor RSTagTracker(Drawing::GPUContext* gpuContext, RSTagTracker::TAGTYPE tagType)
 * @tc.type:FUNC
 */
HWTEST_F(RSTagTrackerTest, RSTagTrackerConstructorTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSTagTrackerTest RSTagTrackerConstructorTest001 start";
    Drawing::GPUContext* gpuContext = nullptr;
    RSTagTracker::TAGTYPE tagType = RSTagTracker::TAG_DRAW_SURFACENODE;
    RSTagTracker tracker(gpuContext, tagType);
    EXPECT_EQ(tracker.gpuContext_, gpuContext);
    GTEST_LOG_(INFO) << "RSTagTrackerTest RSTagTrackerConstructorTest001 end";
}

/**
 * @tc.name: RSTagTrackerConstructorTest002
 * @tc.desc: Verify the constructor RSTagTracker(Drawing::GPUContext* gpuContext, NodeId nodeId,
 *                                          RSTagTracker::TAGTYPE tagType, const std::string& name)
 * @tc.type:FUNC
 */
HWTEST_F(RSTagTrackerTest, RSTagTrackerConstructorTest002, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSTagTrackerTest RSTagTrackerConstructorTest002 start";
    Drawing::GPUContext* gpuContext = nullptr;
    NodeId nodeId = 1;
    RSTagTracker::TAGTYPE tagType = RSTagTracker::TAG_DRAW_SURFACENODE;
    std::string name = "test_name";
    RSTagTracker tracker(gpuContext, nodeId, tagType, name);
    EXPECT_EQ(tracker.gpuContext_, gpuContext);
    GTEST_LOG_(INFO) << "RSTagTrackerTest RSTagTrackerConstructorTest002 end";
}

/**
 * @tc.name: RSTagTrackerConstructorTest003
 * @tc.desc: Verify the constructor RSTagTracker(Drawing::GPUContext* gpuContext, Drawing::GPUResourceTag& tag)
 * @tc.type:FUNC
 */
HWTEST_F(RSTagTrackerTest, RSTagTrackerConstructorTest003, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSTagTrackerTest RSTagTrackerConstructorTest003 start";
    Drawing::GPUContext* gpuContext = nullptr;
    Drawing::GPUResourceTag tag(0, 0, 0, RSTagTracker::TAG_DRAW_SURFACENODE, "test_tag");
    RSTagTracker tracker(gpuContext, tag);
    EXPECT_EQ(tracker.gpuContext_, gpuContext);
    GTEST_LOG_(INFO) << "RSTagTrackerTest RSTagTrackerConstructorTest003 end";
}

/**
 * @tc.name: UpdateReleaseResourceEnabledTest001
 * @tc.desc: Verify the function UpdateReleaseResourceEnabled
 * @tc.type:FUNC
 */
HWTEST_F(RSTagTrackerTest, UpdateReleaseResourceEnabledTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSTagTrackerTest UpdateReleaseResourceEnabledTest001 start";
    bool releaseResEnabled = false;
    RSTagTracker::UpdateReleaseResourceEnabled(releaseResEnabled);
    EXPECT_EQ(RSTagTracker::g_releaseResourceEnabled_, releaseResEnabled);
    GTEST_LOG_(INFO) << "RSTagTrackerTest UpdateReleaseResourceEnabledTest001 end";
}

/**
 * @tc.name: TagType2StringTest001
 * @tc.desc: Verify the function TagType2String
 * @tc.type:FUNC
 */
HWTEST_F(RSTagTrackerTest, TagType2StringTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSTagTrackerTest TagType2StringTest001 start";
    RSTagTracker::TAGTYPE tagType = RSTagTracker::TAG_DRAW_SURFACENODE;
    std::string result = RSTagTracker::TagType2String(tagType);
    EXPECT_EQ(result, "draw_surface_node");
    GTEST_LOG_(INFO) << "RSTagTrackerTest TagType2StringTest001 end";
}

/**
 * @tc.name: SetTagEndTest001
 * @tc.desc: Verify the function SetTagEnd
 * @tc.type:FUNC
 */
HWTEST_F(RSTagTrackerTest, SetTagEndTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSTagTrackerTest SetTagEndTest001 start";
    Drawing::GPUContext* gpuContext = nullptr;
    RSTagTracker::TAGTYPE tagType = RSTagTracker::TAG_DRAW_SURFACENODE;
    RSTagTracker tracker(gpuContext, tagType);
    tracker.SetTagEnd();
    EXPECT_TRUE(tracker.isSetTagEnd_);
    GTEST_LOG_(INFO) << "RSTagTrackerTest SetTagEndTest001 end";
}

} // namespace Rosen
} // namespace OHOS