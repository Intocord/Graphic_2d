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

#include "dirty_region/rs_gpu_dirty_collector.h"
#include "pipeline/rs_surface_render_node.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Rosen {

namespace {
const RectI DEFAULT_RECT = {0, 0, 100, 100};
const RectI DEFAULT_ALIGNED_RECT = {0, 0, 128, 128};
}
class RSGpuDirtyCollectorTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSGpuDirtyCollectorTest::SetUpTestCase() {}
void RSGpuDirtyCollectorTest::TearDownTestCase() {}
void RSGpuDirtyCollectorTest::SetUp() {}
void RSGpuDirtyCollectorTest::TearDown() {}

/**
 * @tc.name: GpuDirtyRegionCompute001
 * @tc.desc: Test FilterDirtyRegionInfo can be collected and synced.
 * @tc.type:FUNC
 * @tc.require: issuesICA3L1
 */
HWTEST_F(RSGpuDirtyCollectorTest, GpuDirtyRegionCompute001, TestSize.Level1)
{
    auto buffer = SurfaceBuffer::Create();
    RSGpuDirtyCollector::GpuDirtyRegionCompute(buffer);
}
} // namespace OHOS::Rosen