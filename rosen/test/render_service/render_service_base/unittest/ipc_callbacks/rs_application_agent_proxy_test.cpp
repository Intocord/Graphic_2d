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
#include "ipc_callbacks/rs_application_agent_proxy.h"
#include "mock_iremote_object.h"
#include "transaction/rs_transaction_data.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {

class RSApplicationAgentProxyTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSApplicationAgentProxyTest::SetUpTestCase() {}
void RSApplicationAgentProxyTest::TearDownTestCase() {}
void RSApplicationAgentProxyTest::SetUp() {}
void RSApplicationAgentProxyTest::TearDown() {}

/**
 * @tc.name: OnTransaction001
 * @tc.desc: Verify the OnTransaction
 * @tc.type:FUNC
 */
HWTEST_F(RSApplicationAgentProxyTest, OnTransaction001, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSApplicationAgentProxyTest OnTransaction001 start";
    auto callbackProxy = std::make_shared<RSApplicationAgentProxy>(nullptr);
    ASSERT_TRUE(callbackProxy != nullptr);
    auto transactionData = std::make_shared<RSTransactionData>();
    callbackProxy->OnTransaction(transactionData);
    GTEST_LOG_(INFO) << "RSApplicationAgentProxyTest OnTransaction001 end";
}

/**
 * @tc.name: OnTransaction002
 * @tc.desc: Verify the OnTransaction
 * @tc.type:FUNC
 */
HWTEST_F(RSApplicationAgentProxyTest, OnTransaction002, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSApplicationAgentProxyTest OnTransaction002 start";
    sptr<MockIRemoteObject> remoteMocker = new MockIRemoteObject();
    ASSERT_TRUE(remoteMocker != nullptr);
    auto callbackProxy = std::make_shared<RSApplicationAgentProxy>(remoteMocker);
    ASSERT_TRUE(callbackProxy != nullptr);
    auto transactionData = std::make_shared<RSTransactionData>();
    callbackProxy->OnTransaction(transactionData);
    ASSERT_EQ(remoteMocker->receivedCode_,
        static_cast<uint32_t>(IApplicationAgentInterfaceCode::COMMIT_TRANSACTION));
    GTEST_LOG_(INFO) << "RSApplicationAgentProxyTest OnTransaction002 end";
}

/**
 * @tc.name: OnTransaction003
 * @tc.desc: Verify the OnTransaction
 * @tc.type:FUNC
 */
HWTEST_F(RSApplicationAgentProxyTest, OnTransaction003, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSApplicationAgentProxyTest OnTransaction003 start";
    sptr<MockIRemoteObject> remoteMocker = new MockIRemoteObject();
    ASSERT_TRUE(remoteMocker != nullptr);
    remoteMocker->SetErrorStatus(-1);
    auto callbackProxy = std::make_shared<RSApplicationAgentProxy>(remoteMocker);
    ASSERT_TRUE(callbackProxy != nullptr);
    auto transactionData = std::make_shared<RSTransactionData>();
    callbackProxy->OnTransaction(transactionData);
    GTEST_LOG_(INFO) << "RSApplicationAgentProxyTest OnTransaction003 end";
}

/**
 * @tc.name: OnTransaction004
 * @tc.desc: Verify the OnTransaction
 * @tc.type:FUNC
 */
HWTEST_F(RSApplicationAgentProxyTest, OnTransaction004, TestSize.Level1)
{
    GTEST_LOG_(INFO) << "RSApplicationAgentProxyTest OnTransaction004 start";
    sptr<MockIRemoteObject> remoteMocker = new MockIRemoteObject();
    ASSERT_TRUE(remoteMocker != nullptr);
    auto callbackProxy = std::make_shared<RSApplicationAgentProxy>(remoteMocker);
    ASSERT_TRUE(callbackProxy != nullptr);
    std::shared_ptr<RSTransactionData> transactionData = nullptr;
    callbackProxy->OnTransaction(transactionData);
    GTEST_LOG_(INFO) << "RSApplicationAgentProxyTest OnTransaction004 end";
}
} // namespace Rosen
} // namespace OHOS