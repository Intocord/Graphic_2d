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

#include "ipc_callbacks/rs_transaction_callback_stub.h"
#include "mock_iremote_object.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {

class RSTransactionCallbackStubMock : public RSTransactionCallbackStub {
public:
    RSTransactionCallbackStubMock() = default;
    virtual ~RSTransactionCallbackStubMock() = default;

    GSError OnCompleted(const OnCompletedRet& ret) override { return GSERROR_OK; };
    GSError GoBackground(uint64_t queueId) override { return GSERROR_OK; };
    GSError OnDropBuffers(const OnDropBuffersRet& ret) override { return GSERROR_OK; };
    GSError SetDefaultWidthAndHeight(const OnSetDefaultWidthAndHeightRet& ret) override { return GSERROR_OK; };
    GSError OnSurfaceDump(OnSurfaceDumpRet& ret) override { return GSERROR_OK; };
};

class RSTransactionCallbackStubTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSTransactionCallbackStubTest::SetUpTestCase() {}
void RSTransactionCallbackStubTest::TearDownTestCase() {}
void RSTransactionCallbackStubTest::SetUp() {}
void RSTransactionCallbackStubTest::TearDown() {}

/**
 * @tc.name: OnRemoteRequest001
 * @tc.desc: Verify the OnRemoteRequest001
 * @tc.type:FUNC
 * @tc.require: issueIC9LLT
 */
HWTEST_F(RSTransactionCallbackStubTest, OnRemoteRequest001, TestSize.Level1)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    uint32_t code = static_cast<uint32_t>(RSITransactionCallbackInterfaceCode::ON_COMPLETED);
    auto stub = std::make_shared<RSTransactionCallbackStubMock>();
    int ret = stub->OnRemoteRequest(code, data, reply, option);
    ASSERT_EQ(ret, GSERROR_OK);
}
} // namespace Rosen
} // namespace OHOS
