/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
#include "gfx/fps_info/rs_surface_fps_manager.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RSSurfaceFpsManagerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSSurfaceFpsManagerTest::SetUpTestCase() {}
void RSSurfaceFpsManagerTest::TearDownTestCase() {}
void RSSurfaceFpsManagerTest::SetUp() {}
void RSSurfaceFpsManagerTest::TearDown() {}

/**
 * @tc.name: RegisterAndUnregister
 * @tc.desc:
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSSurfaceFpsManagerTest, RegisterAndUnregister, TestSize.Level1)
{
    RSSurfaceFpsManager& surfaceFpsManager = RSSurfaceFpsManager::GetInstance();
    NodeId id = 1000;
    std::string name = "surfacefps0";
    surfaceFpsManager.Register(id, name);
    size_t size = 1;
    EXPECT_EQ(size, surfaceFpsManager.GetSurfaceFpsMap().size());
    surfaceFpsManager.Unregister(id);
    size = 0;
    EXPECT_EQ(size, surfaceFpsManager.GetSurfaceFpsMap().size());
}

/**
 * @tc.name: GetSurfaceFps
 * @tc.desc:
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSSurfaceFpsManagerTest, GetSurfaceFps, TestSize.Level1)
{
    RSSurfaceFpsManager& surfaceFpsManager = RSSurfaceFpsManager::GetInstance();
    NodeId id = 1000;
    std::string name = "surfacefps0";
    NodeId uid = 1001;
    std::string uname = "surfacefps1";
    surfaceFpsManager.Register(id, name);
    EXPECT_NE(nullptr, surfaceFpsManager.GetSurfaceFps(id));
    EXPECT_EQ(nullptr, surfaceFpsManager.GetSurfaceFps(uid));
    EXPECT_NE(nullptr, surfaceFpsManager.GetSurfaceFps(name));
    EXPECT_EQ(nullptr, surfaceFpsManager.GetSurfaceFps(uname));
    surfaceFpsManager.Unregister(id);
}

/**
 * @tc.name: RecordPresentTime
 * @tc.desc:
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSSurfaceFpsManagerTest, RecordPresentTime, TestSize.Level1)
{
    RSSurfaceFpsManager& surfaceFpsManager = RSSurfaceFpsManager::GetInstance();
    NodeId id = 1000;
    std::string name = "surfacefps0";
    uint64_t timestamp = 3972254991579;
    NodeId uid = 1001;
    uint32_t seqNum = 0;
    surfaceFpsManager.Register(id, name);
    EXPECT_TRUE(surfaceFpsManager.RecordPresentTime(id, timestamp, seqNum));
    EXPECT_FALSE(surfaceFpsManager.RecordPresentTime(uid, timestamp, seqNum));
    surfaceFpsManager.Unregister(id);
}
}