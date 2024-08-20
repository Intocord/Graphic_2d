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
#include "ipc_callbacks/rs_surface_occlusion_change_callback_proxy.h"
#include "mock_iremote_object.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {

class RSSurfaceOcclusionChangeCallbackProxyTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSSurfaceOcclusionChangeCallbackProxyTest::SetUpTestCase() {}
void RSSurfaceOcclusionChangeCallbackProxyTest::TearDownTestCase() {}
void RSSurfaceOcclusionChangeCallbackProxyTest::SetUp() {}
void RSSurfaceOcclusionChangeCallbackProxyTest::TearDown() {}

/**
 * @tc.name: OnSurfaceOcclusionVisibleChanged001
 * @tc.desc: Verify the OnSurfaceOcclusionVisibleChanged
 * @tc.type:FUNC
 */
HWTEST_F(RSSurfaceOcclusionChangeCallbackProxyTest, OnSurfaceOcclusionVisibleChanged001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSSurfaceOcclusionChangeCallbackProxyTest OnSurfaceOcclusionVisibleChanged001 start";
    auto callbackProxy = std::make_shared<RSSurfaceOcclusionChangeCallbackProxy>(nullptr);
    ASSERT_TRUE(callbackProxy != nullptr);
    callbackProxy->OnSurfaceOcclusionVisibleChanged(-1.0);
    GTEST_LOG_(INFO) << "RSSurfaceOcclusionChangeCallbackProxyTest OnSurfaceOcclusionVisibleChanged001 end";
}

/**
 * @tc.name: OnSurfaceOcclusionVisibleChanged002
 * @tc.desc: Verify the OnSurfaceOcclusionVisibleChanged
 * @tc.type:FUNC
 */
HWTEST_F(RSSurfaceOcclusionChangeCallbackProxyTest, OnSurfaceOcclusionVisibleChanged002, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSSurfaceOcclusionChangeCallbackProxyTest OnSurfaceOcclusionVisibleChanged002 start";
    sptr<MockIRemoteObject> remoteMocker = new MockIRemoteObject();
    ASSERT_TRUE(remoteMocker != nullptr);
    auto callbackProxy = std::make_shared<RSSurfaceOcclusionChangeCallbackProxy>(remoteMocker);
    ASSERT_TRUE(callbackProxy != nullptr);
    callbackProxy->OnSurfaceOcclusionVisibleChanged(1.0);
    ASSERT_EQ(remoteMocker->receivedCode_,
        static_cast<uint32_t>(RSISurfaceOcclusionChangeCallbackInterfaceCode::
                              ON_SURFACE_OCCLUSION_VISIBLE_CHANGED));
    GTEST_LOG_(INFO) << "RSSurfaceOcclusionChangeCallbackProxyTest OnSurfaceOcclusionVisibleChanged002 end";
}

/**
 * @tc.name: OnSurfaceOcclusionVisibleChanged003
 * @tc.desc: Verify the OnSurfaceOcclusionVisibleChanged
 * @tc.type:FUNC
 */
HWTEST_F(RSSurfaceOcclusionChangeCallbackProxyTest, OnSurfaceOcclusionVisibleChanged003, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSSurfaceOcclusionChangeCallbackProxyTest OnSurfaceOcclusionVisibleChanged003 start";
    sptr<MockIRemoteObject> remoteMocker = new MockIRemoteObject();
    ASSERT_TRUE(remoteMocker != nullptr);
    remoteMocker->SetErrorStatus(-1);
    auto callbackProxy = std::make_shared<RSSurfaceOcclusionChangeCallbackProxy>(remoteMocker);
    ASSERT_TRUE(callbackProxy != nullptr);
    callbackProxy->OnSurfaceOcclusionVisibleChanged(0);
    GTEST_LOG_(INFO) << "RSSurfaceOcclusionChangeCallbackProxyTest OnSurfaceOcclusionVisibleChanged003 end";
}
} // namespace Rosen
} // namespace OHOS