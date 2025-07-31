/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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

#include <memory>
#include "gtest/gtest.h"
#include "limit_number.h"

#include "pipeline/main_thread/rs_render_service_connection.h"
#include "pipeline/rs_surface_render_node.h"
#include "pipeline/rs_test_util.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RSRenderServiceConnectionTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

    static inline pid_t newPid;
    static inline RSMainThread* mainThread;
    static inline sptr<OHOS::Rosen::RSScreenManager> screenManagerPtr;
    static inline sptr<RSIConnectionToken> token;
    static inline sptr<RSRenderServiceConnectionStub> connectionStub;
    static inline sptr<RSRenderServiceConnectionStub> connectionStub1;
};

void RSRenderServiceConnectionTest::SetUpTestCase()
{
    newPid = getpid();
    screenManagerPtr = impl::RSScreenManager::GetInstance();
    token = new IRemoteStub<RSIConnectionToken>();
    connectionStub =
        new RSRenderServiceConnection(newPid, nullptr, nullptr, screenManagerPtr, token->AsObject(), nullptr);
    mainThread = RSMainThread::Instance();
    connectionStub1 =
        new RSRenderServiceConnection(newPid, nullptr, mainThread, screenManagerPtr, token->AsObject(), nullptr);
}

void RSRenderServiceConnectionTest::TearDownTestCase()
{
    delete token;
    delete connectionStub;
    delete connectionStub1;
    token = nullptr;
    connectionStub = nullptr;
    connectionStub1 = nullptr;
}

void RSRenderServiceConnectionTest::SetUp() {}
void RSRenderServiceConnectionTest::TearDown() {}

/**
 * @tc.name: CreateNodeAndTransactionManager001
 * @tc.desc: Create node and Transaction.
 * @tc.type: FUNC
 * @tc.require:issueI590LM
 */
HWTEST_F(RSRenderServiceConnectionTest, CreateNodeAndTransactionManager001, TestSize.Level1)
{
    RSSurfaceRenderNodeConfig config;
    bool unobscured = false;
    uint64_t surfaceUniqueId = 1;
    uint32_t surfaceQueueSize = 3;
    TransactionCallbackFuncs funcs;
    sptr<RSITransactionCallback> callback = new RSDefaultTransactionCallback(funcs);
    ASSERT_TRUE(callback != nullptr);
    // mainThread_ is nullptr
    ASSERT_NE(connectionStub, nullptr);
    int32_t ret = connectionStub->CreateNodeAndTransactionManager(config, unobscured, surfaceUniqueId, surfaceQueueSize, callback);
    ASSERT_EQ(ret, StatusCode::INVALID_ARGUMENTS);
    // mainThread_ is not nullptr
    ASSERT_NE(connectionStub1, nullptr);
    ret = connectionStub1->CreateNodeAndTransactionManager(config, unobscured, surfaceUniqueId, surfaceQueueSize, callback);
    ASSERT_EQ(ret, StatusCode::SUCCESS);
    delete callback;
    callback = nullptr;
}

/**
 * @tc.name: CreatePixelMapFromSurfaceBuffer001
 * @tc.desc: Create pixelMap from surfaceBuffer.
 * @tc.type: FUNC
 * @tc.require:issueI590LM
 */
HWTEST_F(RSRenderServiceConnectionTest, CreatePixelMapFromSurfaceBuffer001, TestSize.Level1)
{
    sptr<SurfaceBuffer> buffer;
    Rect srcRect = { 0 };
    std::shared_ptr<Media::PixelMap> pixelMap = { 0 };
    ASSERT_NE(connectionStub, nullptr);
    ErrCode ret = connectionStub->CreatePixelMapFromSurfaceBuffer(buffer, srcRect, pixelMap);
    ASSERT_EQ(ret, ERR_OK);
}

/**
 * @tc.name: QueueTransaction001
 * @tc.desc: Queue transaction.
 * @tc.type: FUNC
 * @tc.require:issueI590LM
 */
HWTEST_F(RSRenderServiceConnectionTest, QueueTransaction001, TestSize.Level1)
{
    // mainThread_ is nullptr
    ASSERT_NE(connectionStub, nullptr);
    NodeId id = 0;
    RSTransactionConfig config;
    int32_t ret = connectionStub->QueueTransaction(id, config);
    ASSERT_EQ(ret, StatusCode::INVALID_ARGUMENTS);
    // mainThread_ is not nullptr
    ret = connectionStub1->QueueTransaction(id, config);
    ASSERT_EQ(ret, StatusCode::SUCCESS);
}

/**
 * @tc.name: OnTunnelHandleChange001
 * @tc.desc: OnTunnelHandleChange001
 * @tc.type: FUNC
 * @tc.require:issueI590LM
 */
HWTEST_F(RSRenderServiceConnectionTest, OnTunnelHandleChange001, TestSize.Level1)
{
    // mainThread_ is nullptr
    ASSERT_NE(connectionStub, nullptr);
    NodeId id = 0;
    sptr<SurfaceTunnelHandle> handle;
    int32_t ret = connectionStub->OnTunnelHandleChange(id, handle);
    ASSERT_EQ(ret, StatusCode::INVALID_ARGUMENTS);
    // mainThread_ is not nullptr
    ASSERT_NE(connectionStub1, nullptr);
    ret = connectionStub1->OnTunnelHandleChange(id, handle);
    ASSERT_EQ(ret, StatusCode::SUCCESS);
}

/**
 * @tc.name: OnGoBackground001
 * @tc.desc: OnGoBackground001
 * @tc.type: FUNC
 * @tc.require:issueI590LM
 */
HWTEST_F(RSRenderServiceConnectionTest, OnGoBackground001, TestSize.Level1)
{
    // mainThread_ is nullptr
    ASSERT_NE(connectionStub, nullptr);
    NodeId id = 0;
    int32_t ret = connectionStub->OnGoBackground(id);
    ASSERT_EQ(ret, StatusCode::INVALID_ARGUMENTS);
    // mainThread_ is not nullptr
    ASSERT_NE(connectionStub1, nullptr);
    ret = connectionStub1->OnGoBackground(id);
    ASSERT_EQ(ret, StatusCode::SUCCESS);
}

/**
 * @tc.name: OnCleanCache001
 * @tc.desc: OnCleanCache001
 * @tc.type: FUNC
 * @tc.require:issueI590LM
 */
HWTEST_F(RSRenderServiceConnectionTest, OnCleanCache001, TestSize.Level1)
{
    // mainThread_ is nullptr
    ASSERT_NE(connectionStub, nullptr);
    NodeId id = 0;
    int32_t ret = connectionStub->OnCleanCache(id);
    ASSERT_EQ(ret, StatusCode::INVALID_ARGUMENTS);
    // mainThread_ is not nullptr
    ASSERT_NE(connectionStub1, nullptr);
    ret = connectionStub1->OnCleanCache(id);
    ASSERT_EQ(ret, StatusCode::SUCCESS);
}

/**
 * @tc.name: OnTransformChange001
 * @tc.desc: OnTransformChange001
 * @tc.type: FUNC
 * @tc.require:issueI590LM
 */
HWTEST_F(RSRenderServiceConnectionTest, OnTransformChange001, TestSize.Level1)
{
    // mainThread_ is nullptr
    ASSERT_NE(connectionStub, nullptr);
    NodeId id = 0;
    int32_t ret = connectionStub->OnTransformChange(id);
    ASSERT_EQ(ret, StatusCode::INVALID_ARGUMENTS);
    // mainThread_ is not nullptr
    ASSERT_NE(connectionStub1, nullptr);
    ret = connectionStub1->OnTransformChange(id);
    ASSERT_EQ(ret, StatusCode::SUCCESS);
}

/**
 * @tc.name: UpdateTransactionConfig001
 * @tc.desc: UpdateTransactionConfig001
 * @tc.type: FUNC
 * @tc.require:issueI590LM
 */
HWTEST_F(RSRenderServiceConnectionTest, UpdateTransactionConfig001, TestSize.Level1)
{
    // mainThread_ is nullptr
    ASSERT_NE(connectionStub, nullptr);
    NodeId id = 0;
    RSTransactionManagerConfig config;
    int32_t ret = connectionStub->UpdateTransactionConfig(id, config);
    ASSERT_EQ(ret, StatusCode::INVALID_ARGUMENTS);
    // mainThread_ is not nullptr
    ASSERT_NE(connectionStub1, nullptr);
    ret = connectionStub1->OnTransformChange(id);
    ASSERT_EQ(ret, StatusCode::SUCCESS);
}

/**
 * @tc.name: OnDeleteBuffer001
 * @tc.desc: OnDeleteBuffer001
 * @tc.type: FUNC
 * @tc.require:issueI590LM
 */
HWTEST_F(RSRenderServiceConnectionTest, OnDeleteBuffer001, TestSize.Level1)
{
    // mainThread_ is nullptr
    ASSERT_NE(connectionStub, nullptr);
    NodeId id = 0;
    uint32_t bufferSeqNum = 3;
    bool isForUniRedraw = true;
    int32_t ret = connectionStub->OnDeleteBuffer(id, bufferSeqNum, isForUniRedraw);
    ASSERT_EQ(ret, StatusCode::SUCCESS);
    // mainThread_ is not nullptr
    ASSERT_NE(connectionStub1, nullptr);
    ret = connectionStub->OnDeleteBuffer(id, bufferSeqNum, isForUniRedraw);
    ASSERT_EQ(ret, StatusCode::SUCCESS);
}
}