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

#include "memory/rs_memory_snapshot.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {

class RSMemorySnapshotTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSMemorySnapshotTest::SetUpTestCase() {}
void RSMemorySnapshotTest::TearDownTestCase() {}

void RSMemorySnapshotTest::SetUp() {}

void RSMemorySnapshotTest::TearDown() {}

/**
 * @tc.name: AddCpuMemoryTest001
 * @tc.desc: Verify the AddCpuMemory function
 * @tc.type:FUNC
 */
HWTEST_F(RSMemorySnapshotTest, AddCpuMemoryTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemorySnapshotTest AddCpuMemoryTest001 start";
    pid_t pid = 123;
    size_t size = 1024;
    auto& memorySnapshot = MemorySnapshot::Instance();
    memorySnapshot.AddCpuMemory(pid, size);

    MemorySnapshotInfo info;
    bool found = memorySnapshot.GetMemorySnapshotInfoByPid(pid, info);
    EXPECT_TRUE(found);
    EXPECT_EQ(info.cpuMemory, size);

    GTEST_LOG_(INFO) << "RSMemorySnapshotTest AddCpuMemoryTest001 end";
}

/**
 * @tc.name: RemoveCpuMemoryTest001
 * @tc.desc: Verify the RemoveCpuMemory function
 * @tc.type:FUNC
 */
HWTEST_F(RSMemorySnapshotTest, RemoveCpuMemoryTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemorySnapshotTest RemoveCpuMemoryTest001 start";
    pid_t pid = 123;
    size_t size = 1024;
    auto& memorySnapshot = MemorySnapshot::Instance();
    memorySnapshot.AddCpuMemory(pid, size);
    memorySnapshot.RemoveCpuMemory(pid, size);

    MemorySnapshotInfo info;
    bool found = memorySnapshot.GetMemorySnapshotInfoByPid(pid, info);
    EXPECT_TRUE(found);
    EXPECT_EQ(info.cpuMemory, 0);

    GTEST_LOG_(INFO) << "RSMemorySnapshotTest RemoveCpuMemoryTest001 end";
}

/**
 * @tc.name: GetMemorySnapshotInfoByPidTest001
 * @tc.desc: Verify the GetMemorySnapshotInfoByPid function
 * @tc.type:FUNC
 */
HWTEST_F(RSMemorySnapshotTest, GetMemorySnapshotInfoByPidTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemorySnapshotTest GetMemorySnapshotInfoByPidTest001 start";
    pid_t pid = 123;
    size_t size = 1024;
    auto& memorySnapshot = MemorySnapshot::Instance();
    memorySnapshot.AddCpuMemory(pid, size);

    MemorySnapshotInfo info;
    bool found = memorySnapshot.GetMemorySnapshotInfoByPid(pid, info);
    EXPECT_TRUE(found);
    EXPECT_EQ(info.cpuMemory, size);

    GTEST_LOG_(INFO) << "RSMemorySnapshotTest GetMemorySnapshotInfoByPidTest001 end";
}

} // namespace Rosen
} // namespace OHOS