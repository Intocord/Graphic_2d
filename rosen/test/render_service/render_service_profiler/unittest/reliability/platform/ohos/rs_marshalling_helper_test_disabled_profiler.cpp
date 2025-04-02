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

#include <cstdint>
#include <gtest/gtest.h>
#include <memory>

#include "memory/rs_memory_track.h"
#include "parameters.h"
#include "recording/record_cmd.h"
#include "render_service_profiler/rs_profiler.h"
#include "render_service_profiler/rs_profiler_settings.h"
#include "test_utils.h"

#include "animation/rs_particle_noise_field.h"
#include "animation/rs_render_curve_animation.h"
#include "animation/rs_render_interpolating_spring_animation.h"
#include "animation/rs_render_keyframe_animation.h"
#include "animation/rs_render_particle.h"
#include "animation/rs_render_particle_animation.h"
#include "animation/rs_render_path_animation.h"
#include "animation/rs_render_spring_animation.h"
#include "animation/rs_render_transition.h"
#include "common/rs_color.h"
#include "common/rs_common_def.h"
#include "common/rs_matrix3.h"
#include "common/rs_vector4.h"
#include "modifier/rs_render_modifier.h"
#include "pipeline/rs_draw_cmd.h"
#include "platform/common/rs_log.h"
#include "platform/common/rs_system_properties.h"
#include "render/rs_blur_filter.h"
#include "render/rs_filter.h"
#include "render/rs_gradient_blur_para.h"
#include "render/rs_image.h"
#include "render/rs_image_base.h"
#include "render/rs_light_up_effect_filter.h"
#include "render/rs_mask.h"
#include "render/rs_material_filter.h"
#include "render/rs_motion_blur_filter.h"
#include "render/rs_path.h"
#include "render/rs_pixel_map_shader.h"
#include "render/rs_shader.h"
#include "transaction/rs_ashmem_helper.h"
#include "transaction/rs_marshalling_helper.h"
#include "utils/data.h"

#ifdef ROSEN_OHOS
#include "buffer_utils.h"
#endif
#include "recording/mask_cmd_list.h"

#include "property/rs_properties_def.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class RSMarshallingHelperTest : public testing::Test {
    static bool profilerEnabled_;

public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

bool RSMarshallingHelperTest::profilerEnabled_ = false;

void RSMarshallingHelperTest::SetUpTestCase()
{
    profilerEnabled_ = system::GetBoolParameter("persist.graphic.profiler.enabled", false);
    system::SetParameter("persist.graphic.profiler.enabled", "0");
}
void RSMarshallingHelperTest::TearDownTestCase()
{
    system::SetParameter("persist.graphic.profiler.enabled", profilerEnabled_ ? "1" : "0");
}
void RSMarshallingHelperTest::SetUp() {}
void RSMarshallingHelperTest::TearDown() {}

/**
 * @tc.name: ConsistencyWithSmallData
 * @tc.desc: Verify function marshal, unmarshal and skip is consistent.
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSMarshallingHelperTest, ConsistencyWithSmallData, TestSize.Level1 | Reliability)
{
    EXPECT_FALSE(system::GetBoolParameter("persist.graphic.profiler.enabled", true));
    Parcel parcel;
    // data should be std::shared_ptr<Drawing::Data>
    // because Marshalling working for std::shared_ptr<Drawing::Data>
    auto data = std::make_shared<Drawing::Data>();
    const size_t length = 100;
    const size_t position = 108;

    void* allocated = malloc(length);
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
 * @tc.name: ConsistencyWithMediumData
 * @tc.desc: Verify function marshal, unmarshal and skip is consistent.
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSMarshallingHelperTest, ConsistencyWithMediumData, TestSize.Level1 | Reliability)
{
    EXPECT_FALSE(system::GetBoolParameter("persist.graphic.profiler.enabled", true));
    Parcel parcel;
    // data should be std::shared_ptr<Drawing::Data>
    // because Marshalling working for std::shared_ptr<Drawing::Data>
    auto data = std::make_shared<Drawing::Data>();
    const size_t length = 40'000;
    const size_t position = 36;

    void* allocated = malloc(length);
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
 * @tc.name: ConsistencyWithSmallPixelMapWithoutProfiler
 * @tc.desc: Verify function marshal, unmarshal and skip is consistent.
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSMarshallingHelperTest, ConsistencyWithSmallPixelMapWithoutProfiler, TestSize.Level1)
{
    OHOS::system::SetParameter("persist.graphic.profiler.enabled", "0");

    Media::InitializationOptions options;
    options.size.width = 20;
    options.size.height = 33;
    options.pixelFormat = Media::PixelFormat::RGBA_8888;

    CheckConsistencyWithPixelMap(options, false);
    // Because in unit test can't be missing assertion
    EXPECT_TRUE(true);
}

/**
 * @tc.name: ConsistencyWithMediumPixelMapWithoutProfiler
 * @tc.desc: Verify function marshal, unmarshal and skip is consistent.
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSMarshallingHelperTest, ConsistencyWithMediumPixelMapWithoutProfiler, TestSize.Level1)
{
    OHOS::system::SetParameter("persist.graphic.profiler.enabled", "0");

    Media::InitializationOptions options;
    options.size.width = 860;
    options.size.height = 520;
    options.pixelFormat = Media::PixelFormat::RGBA_8888;

    CheckConsistencyWithPixelMap(options, false);
    // Because in unit test can't be missing assertion
    EXPECT_TRUE(true);
}

/**
 * @tc.name: ConsistencyWithBigPixelMapWithoutProfiler
 * @tc.desc: Verify function marshal, unmarshal and skip is consistent.
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSMarshallingHelperTest, ConsistencyWithBigPixelMapWithoutProfiler, TestSize.Level1)
{
    OHOS::system::SetParameter("persist.graphic.profiler.enabled", "0");

    Media::InitializationOptions options;
    options.size.width = 2123;
    options.size.height = 1987;
    options.pixelFormat = Media::PixelFormat::RGBA_8888;

    CheckConsistencyWithPixelMap(options, false);
    // Because in unit test can't be missing assertion
    EXPECT_TRUE(true);
}

} // namespace Rosen
} // namespace OHOS