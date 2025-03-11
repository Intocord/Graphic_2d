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

#include "memory/rs_memory_graphic.h"
#include "platform/common/rs_log.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class RSMemoryGraphicTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSMemoryGraphicTest::SetUpTestCase() {}
void RSMemoryGraphicTest::TearDownTestCase() {}

void RSMemoryGraphicTest::SetUp() {}

void RSMemoryGraphicTest::TearDown() {}

/**
 * @tc.name: GetPidTest001
 * @tc.desc: Verify the GetPid function
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryGraphicTest, GetPidTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest GetPidTest001 start";
    int32_t pid = 123;
    float cpuMemSize = 10.0f;
    float gpuMemSize = 20.0f;
    MemoryGraphic memoryGraphic(pid, cpuMemSize, gpuMemSize);
    EXPECT_EQ(memoryGraphic.GetPid(), pid);
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest GetPidTest001 end";
}

/**
 * @tc.name: GetCpuMemorySizeTest001
 * @tc.desc: Verify the GetCpuMemorySize function
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryGraphicTest, GetCpuMemorySizeTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest GetCpuMemorySizeTest001 start";
    int32_t pid = 123;
    float cpuMemSize = 10.0f;
    float gpuMemSize = 20.0f;
    MemoryGraphic memoryGraphic(pid, cpuMemSize, gpuMemSize);
    EXPECT_EQ(memoryGraphic.GetCpuMemorySize(), cpuMemSize);
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest GetCpuMemorySizeTest001 end";
}

/**
 * @tc.name: GetGpuMemorySizeTest001
 * @tc.desc: Verify the GetGpuMemorySize function
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryGraphicTest, GetGpuMemorySizeTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest GetGpuMemorySizeTest001 start";
    int32_t pid = 123;
    float cpuMemSize = 10.0f;
    float gpuMemSize = 20.0f;
    MemoryGraphic memoryGraphic(pid, cpuMemSize, gpuMemSize);
    EXPECT_EQ(memoryGraphic.GetGpuMemorySize(), gpuMemSize);
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest GetGpuMemorySizeTest001 end";
}

/**
 * @tc.name: GetTotalMemorySizeTest001
 * @tc.desc: Verify the GetTotalMemorySize function
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryGraphicTest, GetTotalMemorySizeTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest GetTotalMemorySizeTest001 start";
    int32_t pid = 123;
    float cpuMemSize = 10.0f;
    float gpuMemSize = 20.0f;
    MemoryGraphic memoryGraphic(pid, cpuMemSize, gpuMemSize);
    EXPECT_EQ(memoryGraphic.GetTotalMemorySize(), cpuMemSize + gpuMemSize);
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest GetTotalMemorySizeTest001 end";
}

/**
 * @tc.name: SetPidTest001
 * @tc.desc: Verify the SetPid function
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryGraphicTest, SetPidTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest SetPidTest001 start";
    int32_t pid = 123;
    float cpuMemSize = 10.0f;
    float gpuMemSize = 20.0f;
    MemoryGraphic memoryGraphic(pid, cpuMemSize, gpuMemSize);
    int32_t newPid = 456;
    memoryGraphic.SetPid(newPid);
    EXPECT_EQ(memoryGraphic.GetPid(), newPid);
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest SetPidTest001 end";
}

/**
 * @tc.name: SetCpuMemorySizeTest001
 * @tc.desc: Verify the SetCpuMemorySize function
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryGraphicTest, SetCpuMemorySizeTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest SetCpuMemorySizeTest001 start";
    int32_t pid = 123;
    float cpuMemSize = 10.0f;
    float gpuMemSize = 20.0f;
    MemoryGraphic memoryGraphic(pid, cpuMemSize, gpuMemSize);
    float newCpuMemSize = 15.0f;
    memoryGraphic.SetCpuMemorySize(newCpuMemSize);
    EXPECT_EQ(memoryGraphic.GetCpuMemorySize(), newCpuMemSize);
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest SetCpuMemorySizeTest001 end";
}

/**
 * @tc.name: SetGpuMemorySizeTest001
 * @tc.desc: Verify the SetGpuMemorySize function
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryGraphicTest, SetGpuMemorySizeTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest SetGpuMemorySizeTest001 start";
    int32_t pid = 123;
    float cpuMemSize = 10.0f;
    float gpuMemSize = 20.0f;
    MemoryGraphic memoryGraphic(pid, cpuMemSize, gpuMemSize);
    float newGpuMemSize = 25.0f;
    memoryGraphic.SetGpuMemorySize(newGpuMemSize);
    EXPECT_EQ(memoryGraphic.GetGpuMemorySize(), newGpuMemSize);
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest SetGpuMemorySizeTest001 end";
}

/**
 * @tc.name: MarshallingTest001
 * @tc.desc: Verify the Marshalling function
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryGraphicTest, MarshallingTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest MarshallingTest001 start";
    int32_t pid = 123;
    float cpuMemSize = 10.0f;
    float gpuMemSize = 20.0f;
    MemoryGraphic memoryGraphic(pid, cpuMemSize, gpuMemSize);
    Parcel parcel;
    bool result = memoryGraphic.Marshalling(parcel);
    EXPECT_TRUE(result);
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest MarshallingTest001 end";
}

/**
 * @tc.name: UnmarshallingTest001
 * @tc.desc: Verify the Unmarshalling function
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryGraphicTest, UnmarshallingTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest UnmarshallingTest001 start";
    int32_t pid = 123;
    float cpuMemSize = 10.0f;
    float gpuMemSize = 20.0f;
    MemoryGraphic memoryGraphic(pid, cpuMemSize, gpuMemSize);
    Parcel parcel;
    memoryGraphic.Marshalling(parcel);
    MemoryGraphic* unmarshalledGraphic = MemoryGraphic::Unmarshalling(parcel);
    EXPECT_NE(unmarshalledGraphic, nullptr);
    if (unmarshalledGraphic != nullptr) {
        EXPECT_EQ(unmarshalledGraphic->GetPid(), pid);
        EXPECT_EQ(unmarshalledGraphic->GetCpuMemorySize(), cpuMemSize);
        EXPECT_EQ(unmarshalledGraphic->GetGpuMemorySize(), gpuMemSize);
        delete unmarshalledGraphic;
    }
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest UnmarshallingTest001 end";
}

/**
 * @tc.name: OperatorPlusEqualTest001
 * @tc.desc: Verify the += operator
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryGraphicTest, OperatorPlusEqualTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest OperatorPlusEqualTest001 start";
    int32_t pid1 = 123;
    float cpuMemSize1 = 10.0f;
    float gpuMemSize1 = 20.0f;
    MemoryGraphic memoryGraphic1(pid1, cpuMemSize1, gpuMemSize1);

    int32_t pid2 = 456;
    float cpuMemSize2 = 5.0f;
    float gpuMemSize2 = 10.0f;
    MemoryGraphic memoryGraphic2(pid2, cpuMemSize2, gpuMemSize2);

    memoryGraphic1 += memoryGraphic2;

    EXPECT_EQ(memoryGraphic1.GetCpuMemorySize(), cpuMemSize1 + cpuMemSize2);
    EXPECT_EQ(memoryGraphic1.GetGpuMemorySize(), gpuMemSize1 + gpuMemSize2);
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest OperatorPlusEqualTest001 end";
}

/**
 * @tc.name: IncreaseCpuMemoryTest001
 * @tc.desc: Verify the IncreaseCpuMemory function
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryGraphicTest, IncreaseCpuMemoryTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest IncreaseCpuMemoryTest001 start";
    int32_t pid = 123;
    float cpuMemSize = 10.0f;
    float gpuMemSize = 20.0f;
    MemoryGraphic memoryGraphic(pid, cpuMemSize, gpuMemSize);
    float increaseSize = 5.0f;
    memoryGraphic.IncreaseCpuMemory(increaseSize);
    EXPECT_EQ(memoryGraphic.GetCpuMemorySize(), cpuMemSize + increaseSize);
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest IncreaseCpuMemoryTest001 end";
}

/**
 * @tc.name: IncreaseGpuMemoryTest001
 * @tc.desc: Verify the IncreaseGpuMemory function
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryGraphicTest, IncreaseGpuMemoryTest001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest IncreaseGpuMemoryTest001 start";
    int32_t pid = 123;
    float cpuMemSize = 10.0f;
    float gpuMemSize = 20.0f;
    MemoryGraphic memoryGraphic(pid, cpuMemSize, gpuMemSize);
    float increaseSize = 5.0f;
    memoryGraphic.IncreaseGpuMemory(increaseSize);
    EXPECT_EQ(memoryGraphic.GetGpuMemorySize(), gpuMemSize + increaseSize);
    GTEST_LOG_(INFO) << "RSMemoryGraphicTest IncreaseGpuMemoryTest001 end";
}

} // namespace Rosen
} // namespace OHOS