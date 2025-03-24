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

#include "parameters.h"
#include "render_service_profiler/rs_profiler_settings.h"

#include "transaction/rs_marshalling_helper.h"
#include "utils/data.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class RSMarshallingHelperWithProfilerTest : public testing::Test {
    static bool profilerEnabled_;
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

bool RSMarshallingHelperWithProfilerTest::profilerEnabled_ = false;

void RSMarshallingHelperWithProfilerTest::SetUpTestCase()
{
    profilerEnabled_ = system::GetBoolParameter("persist.graphic.profiler.enabled", false);
    system::SetParameter("persist.graphic.profiler.enabled", "1");
}

void RSMarshallingHelperWithProfilerTest::TearDownTestCase()
{
    system::SetParameter("persist.graphic.profiler.enabled", profilerEnabled_ ? "1" : "0");
}
void RSMarshallingHelperWithProfilerTest::SetUp() {}
void RSMarshallingHelperWithProfilerTest::TearDown() {}

/**
 * @tc.name: ConsistencyWithSmallDataWithProfiler
 * @tc.desc: Verify function marshal, unmarshal and skip is consistent.
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSMarshallingHelperWithProfilerTest, ConsistencyWithSmallData, TestSize.Level1)
{
    EXPECT_TRUE(system::GetBoolParameter("persist.graphic.profiler.enabled", false));
    Parcel parcel;
    // data should be std::shared_ptr<Drawing::Data>
    // because Marshalling working for std::shared_ptr<Drawing::Data>
    auto data = std::make_shared<Drawing::Data>();
    const size_t length = 100;
    const size_t position = 108;

    void *allocated = malloc(length);
    EXPECT_TRUE(data->BuildFromMalloc(allocated, length));
    // Read and Write Position should be zero
    EXPECT_EQ(parcel.GetReadPosition(), 0);
    EXPECT_EQ(parcel.GetWritePosition(), 0);

    EXPECT_TRUE(RSMarshallingHelper::Marshalling(parcel, data));
    // Read should be zero and Write Position should be X
    EXPECT_EQ(parcel.GetReadPosition(), 0);
    EXPECT_EQ(parcel.GetWritePosition(), position);
    
    EXPECT_TRUE(RSMarshallingHelper::Unmarshalling(parcel, data));
    // Read and Write Position should be X
    EXPECT_EQ(parcel.GetReadPosition(), position);
    EXPECT_EQ(parcel.GetWritePosition(), position);
    parcel.FlushBuffer();

    // Read and Write Position should be zero
    EXPECT_EQ(parcel.GetReadPosition(), 0);
    EXPECT_EQ(parcel.GetWritePosition(), 0);

    EXPECT_TRUE(RSMarshallingHelper::Marshalling(parcel, data));
    // Read should be zero and Write Position should be X
    EXPECT_EQ(parcel.GetReadPosition(), 0);
    EXPECT_EQ(parcel.GetWritePosition(), position);

    EXPECT_TRUE(RSMarshallingHelper::SkipData(parcel));
    // Read and Write Position should be X
    EXPECT_EQ(parcel.GetReadPosition(), position);
    EXPECT_EQ(parcel.GetWritePosition(), position);
    parcel.FlushBuffer();

    EXPECT_TRUE(RSMarshallingHelper::Marshalling(parcel, data));
    // Read should be zero and Write Position should be X
    EXPECT_EQ(parcel.GetReadPosition(), 0);
    EXPECT_EQ(parcel.GetWritePosition(), position);

    parcel.SkipBytes(sizeof(int32_t));
    EXPECT_TRUE(RSMarshallingHelper::SkipFromParcel(parcel, data->GetSize()));
    // Read and Write Position should be X
    EXPECT_EQ(parcel.GetReadPosition(), position);
    EXPECT_EQ(parcel.GetWritePosition(), position);
    parcel.FlushBuffer();
}
 
/**
 * @tc.name: ConsistencyWithMediumDataWithProfiler
 * @tc.desc: Verify function marshal, unmarshal and skip is consistent.
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSMarshallingHelperWithProfilerTest, ConsistencyWithMediumData, TestSize.Level1)
{
    EXPECT_TRUE(system::GetBoolParameter("persist.graphic.profiler.enabled", false));
    Parcel parcel;
    // data should be std::shared_ptr<Drawing::Data>
    // because Marshalling working for std::shared_ptr<Drawing::Data>
    auto data = std::make_shared<Drawing::Data>();
    const size_t length = 40'000;
    const size_t position = 44;

    void *allocated = malloc(length);
    EXPECT_TRUE(data->BuildFromMalloc(allocated, length));
    // Read and Write Position should be zero
    EXPECT_EQ(parcel.GetReadPosition(), 0);
    EXPECT_EQ(parcel.GetWritePosition(), 0);

    EXPECT_TRUE(RSMarshallingHelper::Marshalling(parcel, data));
    // Read should be zero and Write Position should be X
    EXPECT_EQ(parcel.GetReadPosition(), 0);
    EXPECT_EQ(parcel.GetWritePosition(), position);
    
    EXPECT_TRUE(RSMarshallingHelper::Unmarshalling(parcel, data));
    // Read and Write Position should be X
    EXPECT_EQ(parcel.GetReadPosition(), position);
    EXPECT_EQ(parcel.GetWritePosition(), position);
    parcel.FlushBuffer();

    // Read and Write Position should be zero
    EXPECT_EQ(parcel.GetReadPosition(), 0);
    EXPECT_EQ(parcel.GetWritePosition(), 0);

    EXPECT_TRUE(RSMarshallingHelper::Marshalling(parcel, data));
    // Read should be zero and Write Position should be X
    EXPECT_EQ(parcel.GetReadPosition(), 0);
    EXPECT_EQ(parcel.GetWritePosition(), position);

    EXPECT_TRUE(RSMarshallingHelper::SkipData(parcel));
    // Read and Write Position should be X
    EXPECT_EQ(parcel.GetReadPosition(), position);
    EXPECT_EQ(parcel.GetWritePosition(), position);
    parcel.FlushBuffer();

    EXPECT_TRUE(RSMarshallingHelper::Marshalling(parcel, data));
    // Read should be zero and Write Position should be X
    EXPECT_EQ(parcel.GetReadPosition(), 0);
    EXPECT_EQ(parcel.GetWritePosition(), position);

    parcel.SkipBytes(sizeof(int32_t));
    EXPECT_TRUE(RSMarshallingHelper::SkipFromParcel(parcel, data->GetSize()));
    // Read and Write Position should be X
    EXPECT_EQ(parcel.GetReadPosition(), position);
    EXPECT_EQ(parcel.GetWritePosition(), position);
    parcel.FlushBuffer();
}

} // namespace Rosen
} // namespace OHOS