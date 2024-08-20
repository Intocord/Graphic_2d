/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "drawing_sampling_options.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace Drawing {
class NativeDrawingSamplingOptionsTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void NativeDrawingSamplingOptionsTest::SetUpTestCase() {}
void NativeDrawingSamplingOptionsTest::TearDownTestCase() {}
void NativeDrawingSamplingOptionsTest::SetUp() {}
void NativeDrawingSamplingOptionsTest::TearDown() {}

/*
 * @tc.name: OH_Drawing_SamplingOptionsCreate
 * @tc.desc: Test OH_Drawing_SamplingOptionsCreate
 * @tc.type: FUNC
 * @tc.require: IAKWZL
 */
HWTEST_F(NativeDrawingSamplingOptionsTest, OH_Drawing_SamplingOptionsCreate, TestSize.Level1)
{
    OH_Drawing_FilterMode fm = FILTER_MODE_NEAREST;
    OH_Drawing_MipmapMode mm = MIPMAP_MODE_NONE;
    OH_Drawing_SamplingOptions* samplingOptions = OH_Drawing_SamplingOptionsCreate(fm, mm);
    ASSERT_TRUE(samplingOptions != nullptr);

    int intValue = 3;
    mm = (OH_Drawing_MipmapMode)intValue;
    samplingOptions = OH_Drawing_SamplingOptionsCreate(fm, mm);
    ASSERT_TRUE(samplingOptions == nullptr);

    int intVal = -1;
    mm = (OH_Drawing_MipmapMode)intVal;
    samplingOptions = OH_Drawing_SamplingOptionsCreate(fm, mm);
    ASSERT_TRUE(samplingOptions == nullptr);
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS