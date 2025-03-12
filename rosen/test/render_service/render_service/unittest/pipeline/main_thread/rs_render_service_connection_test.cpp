/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, Hardware
 * distributed uner the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <gtest/gtest.h>

#include "pipeline/main_thread/rs_main_thread.h"
#include "pipeline/main_thread/rs_render_service.h"
#include "pipeline/main_thread/rs_render_service_connection.h"
#include "screen_manager/rs_screen_manager.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class BufferConsumerTestListener : public ::OHOS::IBufferConsumerListener {
public:
    void OnBufferAvailable() override {}
};

class RSRenderServiceConnectionTest : public testing::Test
{
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

private:
    static sptr<RSRenderService> rs_;
    static sptr<RSIConnectionToken> token_;
    static sptr<RSIRenderServiceConnection> iconn_;
    static RSRenderServiceConnection* conn_;
};

sptr<RSRenderService> RSRenderServiceConnectionTest::rs_ = nullptr;
sptr<RSIConnectionToken> RSRenderServiceConnectionTest::token_ = nullptr;
sptr<RSIRenderServiceConnection> RSRenderServiceConnectionTest::iconn_ = nullptr;
RSRenderServiceConnection* RSRenderServiceConnectionTest::conn_ = nullptr;

void RSRenderServiceConnectionTest::SetUpTestCase()
{
    rs_ = new (std::nothrow)RSRenderService();
    ASSERT_NE(rs_, nullptr);
    rs_->mainThread_ = RSMainThread::Instance();
    rs_->screenManager_ = CreateOrGetScreenManager();
    ASSERT_NE(rs_->mainThread_, nullptr);
    rs_->mainThread_->runner_ = AppExecFwk::EventRunner::Create(true);
    rs_->mainThread_->handler_ =
        std::make_shared<AppExecFwk::EventHandler>(rs_->mainThread_->runner_);
    ASSERT_NE(rs_->mainThread_->handler_, nullptr);
    token_ = new (std::nothrow)IRemoteStub<RSIConnectionToken>();
    ASSERT_NE(token_, nullptr);
    iconn_ = rs_->CreateConnection(token_);
    ASSERT_NE(iconn_, nullptr);
    conn_ = static_cast<RSRenderServiceConnection*>(iconn_.GetRefPtr());
    ASSERT_NE(conn_, nullptr);
}
void RSRenderServiceConnectionTest::TearDownTestCase()
{
    rs_->RemoveConnection(token_);

    rs_ = nullptr;
    token_ = nullptr;
    conn_ = nullptr;
    iconn_ = nullptr;
}
void RSRenderServiceConnectionTest::SetUp() {}
void RSRenderServiceConnectionTest::TearDown() {}

/**
 * @tc.name: RSRenderServiceConnectionTest001
 * @tc.desc: test CleanVirtualScreens
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest001, TestSize.Level1)
{
    conn_->CleanVirtualScreens();
    ASSERT_TRUE(conn_->virtualScreenIds_.empty());
    conn_->mainThread_ = nullptr;
    conn_->CleanVirtualScreens();
    ASSERT_TRUE(conn_->virtualScreenIds_.empty());
}

/**
 * @tc.name: RSRenderServiceConnectionTest002
 * @tc.desc: test CleanRenderNodes
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest002, TestSize.Level1)
{
    conn_->CleanRenderNodes();
    ASSERT_TRUE(conn_->mainThread_ != nullptr);
    conn_->mainThread_ = nullptr;
    conn_->CleanRenderNodes();
}

/**
 * @tc.name: RSRenderServiceConnectionTest003
 * @tc.desc: test CleanFrameRateLinkers
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest003, TestSize.Level1)
{
    conn_->CleanFrameRateLinkers();
    ASSERT_TRUE(conn_->mainThread_ != nullptr);
    conn_->mainThread_ = nullptr;
    conn_->CleanFrameRateLinkers();
}

/**
 * @tc.name: RSRenderServiceConnectionTest004
 * @tc.desc: test CleanFrameRateLinkerExpectedFpsCallbacks
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest004, TestSize.Level1)
{
    conn_->CleanFrameRateLinkerExpectedFpsCallbacks();
    ASSERT_TRUE(conn_->mainThread_ != nullptr);
    conn_->mainThread_ = nullptr;
    conn_->CleanFrameRateLinkerExpectedFpsCallbacks();
}

/**
 * @tc.name: RSRenderServiceConnectionTest005
 * @tc.desc: test CleanAll
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest005, TestSize.Level1)
{
    conn_->CleanAll(false);
    ASSERT_TRUE(conn_->mainThread_ != nullptr);
    conn_->CleanAll(true);
    conn_->mainThread_ = nullptr;
    conn_->CleanAll(true);
}

/**
 * @tc.name: RSRenderServiceConnectionTest006
 * @tc.desc: test OnRemoteDied
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest006, TestSize.Level1)
{
    conn_->connDeathRecipient_->OnRemoteDied(nullptr);
    ASSERT_TRUE(conn_->mainThread_ != nullptr);
    conn_->mainThread_ = nullptr;
    conn_->connDeathRecipient_->OnRemoteDied(nullptr);
}

/**
 * @tc.name: RSRenderServiceConnectionTest007
 * @tc.desc: test CommitTransaction
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest007, TestSize.Level1)
{
    auto data = std::make_unique<RSTransactionData>();
    auto ret = conn_->CommitTransaction(data);
    ASSERT_EQ(ret, ERR_OK);
    conn_->mainThread_ = nullptr;
    ret = conn_->CommitTransaction(data);
    ASSERT_EQ(ret, ERR_INVALID_VALUE);
}

/**
 * @tc.name: RSRenderServiceConnectionTest008
 * @tc.desc: test ExecuteSynchronousTask
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest008, TestSize.Level1)
{
    conn_->ExecuteSynchronousTask(nullptr);
    conn_->ExecuteSynchronousTask(std::make_shared<RSSyncTask>());
    ASSERT_TRUE(conn_->mainThread_ != nullptr);
    conn_->mainThread_ = nullptr;
    ASSERT_TRUE(conn_->mainThread_ == nullptr);
}

/**
 * @tc.name: RSRenderServiceConnectionTest009
 * @tc.desc: test GetUniRenderEnabled
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest009, TestSize.Level1)
{
    auto ret = conn_->GetUniRenderEnabled(res);
    ASSERT_EQ(ret, ERR_OK);
}

/**
 * @tc.name: RSRenderServiceConnectionTest010
 * @tc.desc: test CreateNode(Display)
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest010, TestSize.Level1)
{
    RSDisplayNodeConfig config = {};
    NodeId nodeId = {};
    bool succ = {};
    auto err = conn_->CreateNode(config, nodeId, succ);
    ASSERT_EQ(err, ERR_OK);
    conn_->mainThread_ = nullptr;
    err = conn_->CreateNode(config, nodeId, succ);
    ASSERT_EQ(err, ERR_INVALID_VALUE);
}

/**
 * @tc.name: RSRenderServiceConnectionTest011
 * @tc.desc: test CreateNode(Surface)
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest011, TestSize.Level1)
{
    RSSurfaceRenderNodeConfig config = {};
    bool succ = {};
    auto err = conn_->CreateNode(config, succ);
    ASSERT_EQ(err, ERR_OK);
    conn_->mainThread_ = nullptr;
    err = conn_->CreateNode(config, succ);
    ASSERT_EQ(err, ERR_INVALID_VALUE);
}

/**
 * @tc.name: RSRenderServiceConnectionTest012
 * @tc.desc: test CreateNodeAndSurface
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest012, TestSize.Level1)
{
    RSSurfaceRenderNodeConfig config = {
        .isSync = true,
    };
    sptr<Surface> psurf = nullptr;
    auto err = conn_->CreateNodeAndSurface(config, psurf, true);
    ASSERT_EQ(err, ERR_OK);
    config.isSync = false;
    err = conn_->CreateNodeAndSurface(config, psurf, false);
    ASSERT_EQ(err, ERR_OK);
    conn_->mainThread_ = nullptr;
    err = conn_->CreateNodeAndSurface(config, psurf, false);
    ASSERT_EQ(err, ERR_INVALID_VALUE);
}

/**
 * @tc.name: RSRenderServiceConnectionTest013
 * @tc.desc: test CreateVSyncConnection
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest013, TestSize.Level1)
{
    std::string name;
    NodeId windowNodeId = {};
    uint64_t id = {};
    auto vsyncConn = conn_->CreateVSyncConnection(
        name, nullptr, id, windowNodeId, true);
    ASSERT_EQ(vsyncConn, nullptr);
    vsyncConn = conn_->CreateVSyncConnection(
        name, nullptr, id, windowNodeId, false);
    ASSERT_EQ(vsyncConn, nullptr);
    conn_->mainThread_ = nullptr;
    vsyncConn = conn_->CreateVSyncConnection(
        name, nullptr, id, windowNodeId, false);
    ASSERT_EQ(vsyncConn, nullptr);
}

/**
 * @tc.name: RSRenderServiceConnectionTest014
 * @tc.desc: test GetPixelMapByProcessId
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest014, TestSize.Level1)
{
    std::vector<std::shared_ptr<Media::PixelMap>> ret;
    pid_t pid = {};
    int32_t retCode = {};
    auto err = conn_->GetPixelMapByProcessId(ret, pid, retCode);
    ASSERT_EQ(err, ERR_OK);
    conn_->mainThread_ = nullptr;
    err = conn_->GetPixelMapByProcessId(ret, pid, retCode);
    ASSERT_EQ(err, ERR_INVALID_VALUE);
}

/**
 * @tc.name: RSRenderServiceConnectionTest015
 * @tc.desc: test CreatePixelMapFromSurface
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest015, TestSize.Level1)
{
    auto cSurface = IConsumerSurface::Create();
    ASSERT_NE(cSurface, nullptr);
    sptr<::OHOS::IBufferConsumerListener> listener = new BufferConsumerTestListener();
    cSurface->RegisterConsumerListener(listener);
    sptr<IBufferProducer> producer = cSurface->GetProducer();
    sptr<Surface> pSurface = Surface::CreateSurfaceAsProducer(producer);

    Rect rect = {};
    std::shared_ptr<Media::PixelMap> pixelMap = nullptr;

    auto err = conn_->CreatePixelMapFromSurface(cSurface, rect, pixelMap);
    ASSERT_EQ(err, ERR_OK);
}

/**
 * @tc.name: RSRenderServiceConnectionTest016
 * @tc.desc: test SetFocusAppInfo
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest016, TestSize.Level1)
{
    pid_t pid = {};
    int32_t uid = {};
    std::string bundleName = "test";
    std::string abilityName = "test";
    uint64_t focusId = {};

    auto err = conn_->SetFocusAppInfo(pid, uid, bundleName, abilityName, focusId);
    ASSERT_EQ(err, SUCCESS);
    conn_->mainThread_ = nullptr;
    err = conn_->SetFocusAppInfo(pid, uid, bundleName, abilityName, focusId);
    ASSERT_EQ(err, INVALID_ARGUMENTS);
}

/**
 * @tc.name: RSRenderServiceConnectionTest017
 * @tc.desc: test SetWatermark
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest017, TestSize.Level1)
{
    std::string name = "test";
    std::shared_ptr<Media::PixelMap> pixelMap = nullptr;

    auto err = conn_->SetWatermark(name, pixelMap);
    ASSERT_EQ(err, ERR_OK);
    conn_->mainThread_ = nullptr;
    err = conn_->SetWatermark(name, pixelMap);
    ASSERT_EQ(err, ERR_INVALID_VALUE);
}

/**
 * @tc.name: RSRenderServiceConnectionTest018
 * @tc.desc: test GetDefaultScreenId
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest018, TestSize.Level1)
{
    auto id = conn_->GetDefaultScreenId();
    ASSERT_NE(conn_->screenManager_, nullptr);
    conn_->screenManager_ = nullptr;
    id = conn_->GetDefaultScreenId();
    ASSERT_EQ(id, INVALID_SCREEN_ID);
}

/**
 * @tc.name: RSRenderServiceConnectionTest019
 * @tc.desc: test GetScreenIds
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest019, TestSize.Level1)
{
    auto id = conn_->GetActiveScreenId();
    ASSERT_NE(conn_->screenManager_, nullptr);
    conn_->screenManager_ = nullptr;
    id = conn_->GetActiveScreenId();
    ASSERT_EQ(id, INVALID_SCREEN_ID);
}

/**
 * @tc.name: RSRenderServiceConnectionTest020
 * @tc.desc: test GetScreenIds
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest020, TestSize.Level1)
{
    auto ids = conn_->GetAllScreenIds();
    ASSERT_NE(conn_->screenManager_, nullptr);
    conn_->screenManager_ = nullptr;
    ids = conn_->GetAllScreenIds();
    ASSERT_EQ(ids.size(), 0);
}

/**
 * @tc.name: RSRenderServiceConnectionTest021
 * @tc.desc: test CreateVirtualScreen
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest021, TestSize.Level1)
{
    std::string name = "test";
    uint32_t width = 800u;
    uint32_t height = 600u;
    sptr<Surface> surface;
    ScreenId sid = {};
    int32_t flags = {};
    std::vector<NodeId> whiteList;
    
    auto id = conn_->CreateVirtualScreen(
        name, width, height, surface, sid, flags, whiteList);
    ASSERT_NE(conn_->screenManager_, nullptr);
    conn_->screenManager_ = nullptr;
    id = conn_->CreateVirtualScreen(
        name, width, height, surface, sid, flags, whiteList);
    ASSERT_EQ(id, StatusCode::SCREEN_NOT_FOUND);
}

/**
 * @tc.name: RSRenderServiceConnectionTest022
 * @tc.desc: test SetVirtualScreenBlackList
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest022, TestSize.Level1)
{
    ScreenId sid = {};
    std::vector<NodeId> blackListVector;
    auto id = conn_->SetVirtualScreenBlackList(sid, blackListVector);
    ASSERT_NE(conn_->screenManager_, nullptr);
    blackListVector.emplace_back();
    id = conn_->SetVirtualScreenBlackList(sid, blackListVector);
    ASSERT_NE(conn_->screenManager_, nullptr);
    conn_->screenManager_ = nullptr;
    id = conn_->SetVirtualScreenBlackList(sid, blackListVector);
    ASSERT_EQ(id, StatusCode::SCREEN_NOT_FOUND);
}

/**
 * @tc.name: RSRenderServiceConnectionTest023
 * @tc.desc: test AddVirtualScreenBlackList
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest023, TestSize.Level1)
{
    ScreenId sid = {};
    std::vector<NodeId> blackListVector;
    int32_t repCode = {};
    auto err = conn_->AddVirtualScreenBlackList(sid, blackListVector, repCode);
    ASSERT_EQ(err, ERR_INVALID_VALUE);
    blackListVector.emplace_back();
    err = conn_->AddVirtualScreenBlackList(sid, blackListVector, repCode);
    ASSERT_EQ(err, ERR_OK);
    conn_->screenManager_ = nullptr;
    err = conn_->AddVirtualScreenBlackList(sid, blackListVector, repCode);
    ASSERT_EQ(err, ERR_INVALID_VALUE);
}

/**
 * @tc.name: RSRenderServiceConnectionTest024
 * @tc.desc: test RemoveVirtualScreenBlackList
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest024, TestSize.Level1)
{
    ScreenId sid = {};
    std::vector<NodeId> blackListVector;
    int32_t repCode = {};
    auto err = conn_->AddVirtualScreenBlackList(sid, blackListVector, repCode);
    ASSERT_EQ(err, ERR_INVALID_VALUE);
    blackListVector.emplace_back();
    err = conn_->AddVirtualScreenBlackList(sid, blackListVector, repCode);
    ASSERT_EQ(err, ERR_OK);
    conn_->screenManager_ = nullptr;
    err = conn_->AddVirtualScreenBlackList(sid, blackListVector, repCode);
    ASSERT_EQ(err, ERR_INVALID_VALUE);
}

/**
 * @tc.name: RSRenderServiceConnectionTest025
 * @tc.desc: test SetVirtualScreenSecurityExemptionList
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest025, TestSize.Level1)
{
    ScreenId sid = {};
    std::vector<NodeId> securityExemptionList;
    auto err = conn_->SetVirtualScreenSecurityExemptionList(sid, securityExemptionList);
    ASSERT_NE(conn_->screenManager_, nullptr);
    conn_->screenManager_ = nullptr;
    err = conn_->SetVirtualScreenSecurityExemptionList(sid, securityExemptionList);
    ASSERT_EQ(err, StatusCode::SCREEN_NOT_FOUND);
}

/**
 * @tc.name: RSRenderServiceConnectionTest026
 * @tc.desc: test SetScreenSecurityMask
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest026, TestSize.Level1)
{
    ScreenId sid = {};
    std::shared_ptr<Media::PixelMap> securityMask;
    auto err = conn_->SetScreenSecurityMask(sid, securityMask);
    ASSERT_NE(conn_->screenManager_, nullptr);
    conn_->screenManager_ = nullptr;
    err = conn_->SetScreenSecurityMask(sid, securityMask);
    ASSERT_EQ(err, StatusCode::SCREEN_NOT_FOUND);
}

/**
 * @tc.name: RSRenderServiceConnectionTest027
 * @tc.desc: test SetMirrorScreenVisibleRect
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest027, TestSize.Level1)
{
    ScreenId sid = {};
    Rect rect = {};
    auto err = conn_->SetMirrorScreenVisibleRect(sid, rect, true);
    ASSERT_NE(conn_->screenManager_, nullptr);
    conn_->screenManager_ = nullptr;
    err = conn_->SetMirrorScreenVisibleRect(sid, rect, true);
    ASSERT_EQ(err, StatusCode::SCREEN_NOT_FOUND);
}

/**
 * @tc.name: RSRenderServiceConnectionTest028
 * @tc.desc: test SetCastScreenEnableSkipWindow
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest028, TestSize.Level1)
{
    ScreenId sid = {};
    bool enable = true;
    auto err = conn_->SetCastScreenEnableSkipWindow(sid, enable);
    ASSERT_NE(conn_->screenManager_, nullptr);
    conn_->screenManager_ = nullptr;
    err = conn_->SetCastScreenEnableSkipWindow(sid, enable);
    ASSERT_EQ(err, StatusCode::SCREEN_NOT_FOUND);
}

/**
 * @tc.name: RSRenderServiceConnectionTest029
 * @tc.desc: test SetVirtualScreenSurface
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest029, TestSize.Level1)
{
    ScreenId sid = {};
    sptr<Surface> surf;
    auto err = conn_->SetVirtualScreenSurface(sid, surf);
    ASSERT_NE(conn_->screenManager_, nullptr);
    conn_->screenManager_ = nullptr;
    err = conn_->SetVirtualScreenSurface(sid, surf);
    ASSERT_EQ(err, StatusCode::SCREEN_NOT_FOUND);
}

#ifdef OHOS_BUILD_ENABLE_MAGICCURSOR
/**
 * @tc.name: RSRenderServiceConnectionTest030
 * @tc.desc: test SetPointerColorInversionConfig
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest030, TestSize.Level1)
{
    float darkBuffer = {};
    float brightBuffer = {};
    int64_t interval = 1u;
    int32_t rangeSize = 50;
    auto err = conn_->SetPointerColorInversionConfig(darkBuffer, brightBuffer, interval, rangeSize);
    ASSERT_EQ(err, StatusCode::SUCCESS);
}

/**
 * @tc.name: RSRenderServiceConnectionTest031
 * @tc.desc: test SetPointerColorInversionEnabled
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest031, TestSize.Level1)
{
    auto err = conn_->SetPointerColorInversionEnabled(true);
    ASSERT_EQ(err, StatusCode::SUCCESS);
}

/**
 * @tc.name: RSRenderServiceConnectionTest032
 * @tc.desc: test RegisterPointerLuminanceChangeCallback
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest032, TestSize.Level1)
{
    auto err = conn_->RegisterPointerLuminanceChangeCallback(nullptr);
    ASSERT_EQ(err, StatusCode::INVALID_ARGUMENTS);
    sptr<RSIPointerLuminanceChangeCallback> callback = new RSPointerLuminanceChangeCallbackProxy(nullptr);
    err = conn_->RegisterPointerLuminanceChangeCallback(callback);
    ASSERT_EQ(err, StatusCode::SUCCESS);
}

/**
 * @tc.name: RSRenderServiceConnectionTest033
 * @tc.desc: test UnRegisterPointerLuminanceChangeCallback
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSRenderServiceConnectionTest, RSRenderServiceConnectionTest033, TestSize.Level1)
{
    auto err = conn_->UnRegisterPointerLuminanceChangeCallback();
    ASSERT_EQ(err, StatusCode::SUCCESS);
}
#endif
} // namespace OHOS::Rosen
