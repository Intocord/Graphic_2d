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

#include "memory/rs_memory_flow_control.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {

class RSMemoryFlowControlTDDTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSMemoryFlowControlTDDTest::SetUpTestCase() {}
void RSMemoryFlowControlTDDTest::TearDownTestCase() {}

void RSMemoryFlowControlTDDTest::SetUp() {}

void RSMemoryFlowControlTDDTest::TearDown() {}

/**
 * @tc.name: TestMemoryFlowControlInstance
 * @tc.desc: Verify the singleton instance of MemoryFlowControl
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryFlowControlTDDTest, TestMemoryFlowControlInstance, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryFlowControlTDDTest TestMemoryFlowControlInstance start";
    auto& instance1 = MemoryFlowControl::Instance();
    auto& instance2 = MemoryFlowControl::Instance();
    EXPECT_EQ(&instance1, &instance2);
    GTEST_LOG_(INFO) << "RSMemoryFlowControlTDDTest TestMemoryFlowControlInstance end";
}

/**
 * @tc.name: TestAddAshmemStatisticNormal
 * @tc.desc: Verify the normal case of AddAshmemStatistic
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryFlowControlTDDTest, TestAddAshmemStatisticNormal, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryFlowControlTDDTest TestAddAshmemStatisticNormal start";
    pid_t pid = 1;
    uint32_t bufferSize = 1024;
    auto& memoryFlowControl = MemoryFlowControl::Instance();
    bool result = memoryFlowControl.AddAshmemStatistic(pid, bufferSize);
    EXPECT_TRUE(result);
    GTEST_LOG_(INFO) << "RSMemoryFlowControlTDDTest TestAddAshmemStatisticNormal end";
}

/**
 * @tc.name: TestAddAshmemStatisticZeroPid
 * @tc.desc: Verify AddAshmemStatistic when pid is 0
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryFlowControlTDDTest, TestAddAshmemStatisticZeroPid, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryFlowControlTDDTest TestAddAshmemStatisticZeroPid start";
    pid_t pid = 0;
    uint32_t bufferSize = 1024;
    auto& memoryFlowControl = MemoryFlowControl::Instance();
    bool result = memoryFlowControl.AddAshmemStatistic(pid, bufferSize);
    EXPECT_TRUE(result);
    GTEST_LOG_(INFO) << "RSMemoryFlowControlTDDTest TestAddAshmemStatisticZeroPid end";
}

/**
 * @tc.name: TestAddAshmemStatisticZeroBufferSize
 * @tc.desc: Verify AddAshmemStatistic when bufferSize is 0
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryFlowControlTDDTest, TestAddAshmemStatisticZeroBufferSize, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryFlowControlTDDTest TestAddAshmemStatisticZeroBufferSize start";
    pid_t pid = 1;
    uint32_t bufferSize = 0;
    auto& memoryFlowControl = MemoryFlowControl::Instance();
    bool result = memoryFlowControl.AddAshmemStatistic(pid, bufferSize);
    EXPECT_TRUE(result);
    GTEST_LOG_(INFO) << "RSMemoryFlowControlTDDTest TestAddAshmemStatisticZeroBufferSize end";
}

/**
 * @tc.name: TestAddAshmemStatisticExceedThreshold
 * @tc.desc: Verify AddAshmemStatistic when bufferSize exceeds the threshold
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryFlowControlTDDTest, TestAddAshmemStatisticExceedThreshold, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryFlowControlTDDTest TestAddAshmemStatisticExceedThreshold start";
    pid_t pid = 1;
    uint32_t bufferSize = MemoryFlowControl::GetAshmemFlowControlThreshold() + 1;
    auto& memoryFlowControl = MemoryFlowControl::Instance();
    bool result = memoryFlowControl.AddAshmemStatistic(pid, bufferSize);
    EXPECT_FALSE(result);
    GTEST_LOG_(INFO) << "RSMemoryFlowControlTDDTest TestAddAshmemStatisticExceedThreshold end";
}

/**
 * @tc.name: TestRemoveAshmemStatisticNormal
 * @tc.desc: Verify the normal case of RemoveAshmemStatistic
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryFlowControlTDDTest, TestRemoveAshmemStatisticNormal, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryFlowControlTDDTest TestRemoveAshmemStatisticNormal start";
    pid_t pid = 1;
    uint32_t bufferSize = 1024;
    auto& memoryFlowControl = MemoryFlowControl::Instance();
    memoryFlowControl.AddAshmemStatistic(pid, bufferSize);
    memoryFlowControl.RemoveAshmemStatistic(pid, bufferSize);
    GTEST_LOG_(INFO) << "RSMemoryFlowControlTDDTest TestRemoveAshmemStatisticNormal end";
}

/**
 * @tc.name: TestCheckOverflowAndCreateInstanceNormal
 * @tc.desc: Verify the normal case of CheckOverflowAndCreateInstance
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryFlowControlTDDTest, TestCheckOverflowAndCreateInstanceNormal, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryFlowControlTDDTest TestCheckOverflowAndCreateInstanceNormal start";
    pid_t pid = 1;
    uint32_t size = 1024;
    auto instance = AshmemFlowControlUnit::CheckOverflowAndCreateInstance(pid, size);
    EXPECT_NE(instance, nullptr);
    GTEST_LOG_(INFO) << "RSMemoryFlowControlTDDTest TestCheckOverflowAndCreateInstanceNormal end";
}

/**
 * @tc.name: TestCheckOverflowAndCreateInstanceOverflow
 * @tc.desc: Verify CheckOverflowAndCreateInstance when overflow occurs
 * @tc.type:FUNC
 */
HWTEST_F(RSMemoryFlowControlTDDTest, TestCheckOverflowAndCreateInstanceOverflow, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSMemoryFlowControlTDDTest TestCheckOverflowAndCreateInstanceOverflow start";
    pid_t pid = 1;
    uint32_t size = MemoryFlowControl::GetAshmemFlowControlThreshold() + 1;
    auto instance = AshmemFlowControlUnit::CheckOverflowAndCreateInstance(pid, size);
    EXPECT_EQ(instance, nullptr);
    GTEST_LOG_(INFO) << "RSMemoryFlowControlTDDTest TestCheckOverflowAndCreateInstanceOverflow end";
}

} // namespace Rosen
} // namespace OHOS