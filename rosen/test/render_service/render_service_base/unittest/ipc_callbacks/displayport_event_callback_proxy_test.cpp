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

#include "ipc_callbacks/displayport_event_callback_proxy.h"
#include "mock_iremote_object.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {

class RSDisplayEventCallbackProxyTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSDisplayEventCallbackProxyTest::SetUpTestCase() {}
void RSDisplayEventCallbackProxyTest::TearDownTestCase() {}
void RSDisplayEventCallbackProxyTest::SetUp() {}
void RSDisplayEventCallbackProxyTest::TearDown() {}

/**
 * @tc.name: OnDpEventNotify001
 * @tc.desc: Verify the OnDpEventNotify
 * @tc.type:FUNC
 * @tc.require: issueIB2AHG
 */
HWTEST_F(RSDisplayEventCallbackProxyTest, OnDpEventNotify001, TestSize.Level1)
{
    sptr<MockIRemoteObject> remoteMocker = new MockIRemoteObject();
    ASSERT_TRUE(remoteMocker != nullptr);
    auto rsDisplayEventCallbackProxy = std::make_shared<RSDisplayEventCallbackProxy>(remoteMocker);
    ASSERT_TRUE(rsDisplayEventCallbackProxy != nullptr);
    ScreenId id = 0;
    uint32_t eventId = 100;
    std::vector<int32_t> eventData{1, 2, 3};
    rsDisplayEventCallbackProxy->OnDpEventNotify(id, eventId, eventData);
    ASSERT_EQ(remoteMocker->receivedCode_,
        static_cast<uint32_t>(RSIDisplayportEventCallbackInterfaceCode::ON_DP_EVENT));
}

/**
 * @tc.name: OnDpEventNotify002
 * @tc.desc: Verify the OnDpEventNotify
 * @tc.type:FUNC
 * @tc.require: issueIB2AHG
 */
HWTEST_F(RSDisplayEventCallbackProxyTest, OnDpEventNotify002, TestSize.Level1)
{
    sptr<MockIRemoteObject> remoteMocker = new MockIRemoteObject();
    ASSERT_TRUE(remoteMocker != nullptr);
    remoteMocker->sendRequestResult_ = 1;
    auto rsDisplayEventCallbackProxy = std::make_shared<RSDisplayEventCallbackProxy>(remoteMocker);
    ASSERT_TRUE(rsDisplayEventCallbackProxy != nullptr);
    ScreenId id = 0;
    uint32_t eventId = 100;
    std::vector<int32_t> eventData{1, 2, 3};
    rsDisplayEventCallbackProxy->OnDpEventNotify(id, eventId, eventData);
    ASSERT_EQ(remoteMocker->receivedCode_,
        static_cast<uint32_t>(RSIDisplayportEventCallbackInterfaceCode::ON_DP_EVENT));
}
} // namespace Rosen
} // namespace OHOS
