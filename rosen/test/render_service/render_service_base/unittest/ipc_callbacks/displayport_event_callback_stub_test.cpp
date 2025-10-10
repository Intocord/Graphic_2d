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

#include "ipc_callbacks/displayport_event_callback_stub.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RSDisplayportEventCallbackStubMock : public RSDisplayportEventCallbackStub {
public:
    RSDisplayportEventCallbackStubMock() = default;
    virtual ~RSDisplayportEventCallbackStubMock() = default;
    void OnDpEventNotify(ScreenId id, uint32_t eventid, const std::vector<int32_t>& eventData) override {};
};

class RSDisplayportEventCallbackTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSDisplayportEventCallbackTest::SetUpTestCase() {}
void RSDisplayportEventCallbackTest::TearDownTestCase() {}
void RSDisplayportEventCallbackTest::SetUp() {}
void RSDisplayportEventCallbackTest::TearDown() {}

/**
 * @tc.name: OnRemoteRequest001
 * @tc.desc: Verify function OnRemoteRequest
 * @tc.type:FUNC
 * @tc.require: issueIAKP5Y
 */
HWTEST_F(RSDisplayportEventCallbackTest, OnRemoteRequest001, TestSize.Level1)
{
    RSDisplayportEventCallbackStubMock stub;

    // case 1: invalid descriptor
    {
        std::u16string desc = u"";
        MessageParcel data;
        data.WriteInterfaceToken(desc);
        MessageParcel reply;
        MessageOption option;
        uint32_t code = static_cast<uint32_t>(RSIDisplayportEventCallbackInterfaceCode::ON_DP_EVENT);
        ASSERT_EQ(stub.OnRemoteRequest(code, data, reply, option), ERR_INVALID_STATE);
    }

    // case 2: invalid code
    {
        uint32_t code = 12345;
        MessageParcel data;
        data.WriteInterfaceToken(RSIDisplayportEventCallback::GetDescriptor());
        MessageParcel reply;
        MessageOption option;
        ASSERT_EQ(stub.OnRemoteRequest(code, data, reply, option), IPC_STUB_UNKNOW_TRANS_ERR);
    }

    // case 3: screen id not int64
    {
        MessageParcel data;
        data.WriteInterfaceToken(RSIDisplayportEventCallback::GetDescriptor());
        data.WriteBool(true);
        MessageParcel reply;
        MessageOption option;
        uint32_t code = static_cast<uint32_t>(RSIDisplayportEventCallbackInterfaceCode::ON_DP_EVENT);
        ASSERT_EQ(stub.OnRemoteRequest(code, data, reply, option), ERR_INVALID_DATA);
    }
}

/**
 * @tc.name: OnRemoteRequest002
 * @tc.desc: Verify function OnRemoteRequest
 * @tc.type:FUNC
 * @tc.require: issueIAKP5Y
 */
HWTEST_F(RSDisplayportEventCallbackTest, OnRemoteRequest002, TestSize.Level1)
{
    RSDisplayportEventCallbackStubMock stub;

    // case 3: event id not int32
    {
        MessageParcel data;
        data.WriteInterfaceToken(RSIDisplayportEventCallback::GetDescriptor());
        data.WriteUint64(0);
        data.WriteBool(true);
        MessageParcel reply;
        MessageOption option;
        uint32_t code = static_cast<uint32_t>(RSIDisplayportEventCallbackInterfaceCode::ON_DP_EVENT);
        ASSERT_EQ(stub.OnRemoteRequest(code, data, reply, option), ERR_INVALID_DATA);
    }

    // case 4: event data not int32vector
    {
        MessageParcel data;
        data.WriteInterfaceToken(RSIDisplayportEventCallback::GetDescriptor());
        data.WriteUint64(0);
        data.WriteUint32(100);
        data.WriteBool(true);
        MessageParcel reply;
        MessageOption option;
        uint32_t code = static_cast<uint32_t>(RSIDisplayportEventCallbackInterfaceCode::ON_DP_EVENT);
        ASSERT_EQ(stub.OnRemoteRequest(code, data, reply, option), ERR_INVALID_DATA);
    }

    // case 5: error none
    {
        MessageParcel data;
        data.WriteInterfaceToken(RSIDisplayportEventCallback::GetDescriptor());
        data.WriteUint64(0);
        data.WriteUint32(100);
        std::vector<int32_t> eventData{0, 1};
        data.WriteInt32Vector(eventData);
        MessageParcel reply;
        MessageOption option;
        uint32_t code = static_cast<uint32_t>(RSIDisplayportEventCallbackInterfaceCode::ON_DP_EVENT);
        ASSERT_EQ(stub.OnRemoteRequest(code, data, reply, option), ERR_NONE);
    }
}

/**
 * @tc.name: OnRemoteRequest003
 * @tc.desc: Verify function OnRemoteRequest
 * @tc.type:FUNC
 * @tc.require: issueIAKP5Y
 */
HWTEST_F(RSDisplayportEventCallbackTest, OnRemoteRequest003, TestSize.Level1)
{
    RSDisplayportEventCallbackStubMock stub;

    // case 1: read event id error
    {
        MessageParcel data;
        data.WriteInterfaceToken(RSIDisplayportEventCallback::GetDescriptor());
        data.WriteUint64(1);
        data.WriteFloat(1.0f);
        data.WriteUint32(100);
        MessageParcel reply;
        MessageOption option;
        uint32_t code = static_cast<uint32_t>(RSIDisplayportEventCallbackInterfaceCode::ON_DP_EVENT);
        ASSERT_EQ(stub.OnRemoteRequest(code, data, reply, option), ERR_INVALID_DATA);
    }

    // case 2: vectorint32 null
    {
        MessageParcel data;
        data.WriteInterfaceToken(RSIDisplayportEventCallback::GetDescriptor());
        data.WriteUint64(1);
        data.WriteUint32(100);
        std::vector<int32_t> eventData;
        data.WriteInt32Vector(eventData);
        MessageParcel reply;
        MessageOption option;
        uint32_t code = static_cast<uint32_t>(RSIDisplayportEventCallbackInterfaceCode::ON_DP_EVENT);
        ASSERT_EQ(stub.OnRemoteRequest(code, data, reply, option), ERR_INVALID_DATA);
    }
}
} // namespace OHOS::Rosen
