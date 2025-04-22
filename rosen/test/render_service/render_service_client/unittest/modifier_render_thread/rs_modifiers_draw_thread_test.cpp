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

#include "gtest/gtest.h"
#include "modifier_render_thread/rs_modifiers_draw_thread.h"
#include "platform/ohos/backend/rs_vulkan_context_client.h"
#include "render_context/shader_cache.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RSModifiersDrawThreadTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSModifiersDrawThreadTest::SetUpTestCase() {}
void RSModifiersDrawThreadTest::TearDownTestCase() {}
void RSModifiersDrawThreadTest::SetUp() {}
void RSModifiersDrawThreadTest::TearDown() {}

/**
 * @tc.name: GetInstanceTest001
 * @tc.desc: test results of Instance
 * @tc.type: FUNC
 * @tc.require: issueIBWDR2
 */

HWTEST_F(RSModifiersDrawThreadTest, GetInstanceTest001, TestSize.Level1)
{
    ASSERT_EQ(&RSModifiersDrawThread::Instance(), &RSModifiersDrawThread::Instance());
}

/**
 * @tc.name: SetCacheDir001
 * @tc.desc: test results of SetCacheDir
 * @tc.type: FUNC
 * @tc.require: issueIBWDR2
 */

HWTEST_F(RSModifiersDrawThreadTest, SetCacheDir001, TestSize.Level1)
{
    const std::string shaderCacheDir_ = "/path/shadercachedir";
    RSModifiersDrawThread::Instance().SetCacheDir(shaderCacheDir_);
    ASSERT_NE(ShaderCache::Instance().filePath_.find(shaderCacheDir_), std::string::npos);
}

/**
 * @tc.name: Start001
 * @tc.desc: test results of Start
 * @tc.type: FUNC
 * @tc.require: issueIBWDR2
 */

HWTEST_F(RSModifiersDrawThreadTest, Start001, TestSize.Level1)
{
    RSModifiersDrawThread::Instance()::Start();
    ASSERT_TRUE(RSModifiersDrawThread::Instance().isStarted_);
    RSModifiersDrawThread::Instance()::Start();
    ASSERT_TRUE(RSModifiersDrawThread::Instance().isStarted_);
    ASSERT_NE(nullptr, RSModifiersDrawThread::Instance().runner_);
}

/**
 * @tc.name: PostTask001
 * @tc.desc: test results of PostTask
 * @tc.type: FUNC
 * @tc.require: issueIBWDR2
 */

HWTEST_F(RSModifiersDrawThreadTest, PostTask001, TestSize.Level1)
{
    RSModifiersDrawThread::Instance()::PostTask([]() {});
    ASSERT_EQ(RSModifiersDrawThread::Instance().isStarted_, true);
}

/**
 * @tc.name: PostTask002
 * @tc.desc: test results of PostTask
 * @tc.type: FUNC
 * @tc.require: issueIBWDR2
 */

HWTEST_F(RSModifiersDrawThreadTest, PostTask002, TestSize.Level1)
{
    RSModifiersDrawThread::Instance().Start();
    RSModifiersDrawThread::Instance().PostTask([]() {});
    ASSERT_NE(RSModifiersDrawThread::Instance().handler_, nullptr);
}

/**
 * @tc.name: ScheduleTask001
 * @tc.desc: test results of ScheduleTask
 * @tc.type: FUNC
 * @tc.require: issueIBWDR2
 */

HWTEST_F(RSModifiersDrawThreadTest, ScheduleTask001, TestSize.Level1)
{
    auto task = []() { /* some task */};
    auto future = RSModifiersDrawThread::Instance().ScheduleTask(task);
    ASSERT_EQ(future.valid(), true);
}