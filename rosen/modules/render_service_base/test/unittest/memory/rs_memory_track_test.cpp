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

#include "memory/rs_memory_track.h"
#include "platform/common/rs_log.h"
#include "memory/rs_dfx_string.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {

class RSMemoryTrackTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSMemoryTrackTest::SetUpTestCase() {}
void RSMemoryTrackTest::TearDownTestCase() {}

void RSMemoryTrackTest::SetUp() {}

void RSMemoryTrackTest::TearDown() {}

/**
 * @tc.name: InstanceTest
 * @tc.desc: Verify the Instance function of MemoryTrack
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryTrackTest, InstanceTest, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryTrackTest InstanceTest start";
    MemoryTrack& instance1 = MemoryTrack::Instance();
    MemoryTrack& instance2 = MemoryTrack::Instance();
    EXPECT_EQ(&instance1, &instance2);
    GTEST_LOG_(INFO) << "RSMemoryTrackTest InstanceTest end";
}

/**
 * @tc.name: AddNodeRecordTest
 * @tc.desc: Verify the AddNodeRecord function
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryTrackTest, AddNodeRecordTest, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryTrackTest AddNodeRecordTest start";
    MemoryTrack& memoryTrack = MemoryTrack::Instance();
    NodeId id = 1;
    MemoryInfo info;
    info.size = 1024;
    info.pid = 123;
    info.nid = 456;
    info.uid = 789;
    info.type = MEMORY_TYPE::MEM_PIXELMAP;
    memoryTrack.AddNodeRecord(id, info);

    const auto& memNodeMap = memoryTrack.GetMemNodeMap();
    EXPECT_EQ(memNodeMap.size(), 1);
    EXPECT_EQ(memNodeMap.at(id).size, info.size);

    GTEST_LOG_(INFO) << "RSMemoryTrackTest AddNodeRecordTest end";
}

/**
 * @tc.name: RemoveNodeRecordTest
 * @tc.desc: Verify the RemoveNodeRecord function
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryTrackTest, RemoveNodeRecordTest, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryTrackTest RemoveNodeRecordTest start";
    MemoryTrack& memoryTrack = MemoryTrack::Instance();
    NodeId id = 1;
    MemoryInfo info;
    info.size = 1024;
    info.pid = 123;
    info.nid = 456;
    info.uid = 789;
    info.type = MEMORY_TYPE::MEM_PIXELMAP;
    memoryTrack.AddNodeRecord(id, info);

    memoryTrack.RemoveNodeRecord(id);
    const auto& memNodeMap = memoryTrack.GetMemNodeMap();
    EXPECT_EQ(memNodeMap.find(id), memNodeMap.end());

    GTEST_LOG_(INFO) << "RSMemoryTrackTest RemoveNodeRecordTest end";
}

/**
 * @tc.name: GenerateDetailTest
 * @tc.desc: Verify the GenerateDetail function
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryTrackTest, GenerateDetailTest, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryTrackTest GenerateDetailTest start";
    MemoryTrack memoryTrack;
    MemoryInfo info;
    info.size = 1024;
    info.pid = 123;
    info.nid = 456;
    info.uid = 789;
    info.type = MEMORY_TYPE::MEM_PIXELMAP;
    uint64_t wId = 1;
    std::string wName = "TestWindow";
    RectI nFrame;
    std::string detail = memoryTrack.GenerateDetail(info, wId, wName, nFrame);
    EXPECT_FALSE(detail.empty());

    GTEST_LOG_(INFO) << "RSMemoryTrackTest GenerateDetailTest end";
}
} // namespace Rosen
} // namespace OHOS