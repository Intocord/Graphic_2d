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

#include "ipc_callbacks/surface_capture_callback_proxy.h"
#include "mock_iremote_object.h"
#include "render/rs_pixel_map_util.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RSSurfaceCaptureCallbackProxyTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSSurfaceCaptureCallbackProxyTest::SetUpTestCase() {}
void RSSurfaceCaptureCallbackProxyTest::TearDownTestCase() {}
void RSSurfaceCaptureCallbackProxyTest::SetUp() {}
void RSSurfaceCaptureCallbackProxyTest::TearDown() {}

/**
 * @tc.name: OnSurfaceCapture001
 * @tc.desc: Verify function OnSurfaceCapture
 * @tc.type:FUNC
 */
HWTEST_F(RSSurfaceCaptureCallbackProxyTest, OnSurfaceCapture001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSSurfaceCaptureCallbackProxyTest OnSurfaceCapture001 start";
    sptr<MockIRemoteObject> remoteObject = new MockIRemoteObject();
    ASSERT_NE(remoteObject, nullptr);
    remoteObject->sendRequestResult_ = 1;
    auto surfaceCaptureCallbackProxy = std::make_shared<RSSurfaceCaptureCallbackProxy>(remoteObject);
    ASSERT_NE(surfaceCaptureCallbackProxy, nullptr);

    Media::InitializationOptions opts;
    opts.size.width = 200;
    opts.size.height = 300;
    std::shared_ptr<Media::PixelMap> pixelMap = Media::PixelMap::Create(opts);
    surfaceCaptureCallbackProxy->OnSurfaceCapture(1, pixelMap.get());
    GTEST_LOG_(INFO) << "RSSurfaceCaptureCallbackProxyTest OnSurfaceCapture001 end";
}

/**
 * @tc.name: OnSurfaceCapture002
 * @tc.desc: Verify function OnSurfaceCapture with nulltpr PixelMap
 * @tc.type:FUNC
 */
HWTEST_F(RSSurfaceCaptureCallbackProxyTest, OnSurfaceCapture002, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSSurfaceCaptureCallbackProxyTest OnSurfaceCapture002 start";
    sptr<MockIRemoteObject> remoteObject = new MockIRemoteObject();
    ASSERT_NE(remoteObject, nullptr);
    auto surfaceCaptureCallbackProxy = std::make_shared<RSSurfaceCaptureCallbackProxy>(remoteObject);
    ASSERT_NE(surfaceCaptureCallbackProxy, nullptr);
    surfaceCaptureCallbackProxy->OnSurfaceCapture(1, nullptr);
    GTEST_LOG_(INFO) << "RSSurfaceCaptureCallbackProxyTest OnSurfaceCapture002 end";
}

/**
 * @tc.name: OnSurfaceCapture003
 * @tc.desc: Verify function OnSurfaceCapture with nulltpr PixelMap
 * @tc.type:FUNC
 */
HWTEST_F(RSSurfaceCaptureCallbackProxyTest, OnSurfaceCapture003, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSSurfaceCaptureCallbackProxyTest OnSurfaceCapture003 start";
    sptr<MockIRemoteObject> remoteObject = new MockIRemoteObject();
    ASSERT_NE(remoteObject, nullptr);
    auto surfaceCaptureCallbackProxy = std::make_shared<RSSurfaceCaptureCallbackProxy>(nullptr);
    ASSERT_NE(surfaceCaptureCallbackProxy, nullptr);
    surfaceCaptureCallbackProxy->OnSurfaceCapture(1, nullptr);
    GTEST_LOG_(INFO) << "RSSurfaceCaptureCallbackProxyTest OnSurfaceCapture003 end";
}

} // namespace OHOS::Rosen
