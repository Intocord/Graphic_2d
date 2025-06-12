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
#include "limit_number.h"
#include <parameter.h>
#include <parameters.h>
#include "param/sys_param.h"
#include "screen_manager/rs_screen_manager.h"
#include "screen_manager/rs_screen.h"
#include "transaction/rs_interfaces.h"
#include "hock_hdi_device.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RSFrameCollectTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

    static constexpr uint32_t VIRTUAL_SCREEN_WIDTH = 480;
    static constexpr uint32_t VIRTUAL_SCREEN_HEIGHT = 320;
    static constexpr uint32_t SLEEP_TIME_FOR_DELAY = 1000000; // 1000ms
    static constexpr uint32_t LIGHT_LEVEL = 1;
    static constexpr uint64_t SCREEN_ID = 10;
    static inline ScreenId hockScreenId_;
    static inline Mock::HdiDeviceMock* hdiDeviceMock_;

    class RSIScreenChangeCallbackConfig : public RSIScreenChangeCallback {
    public:
        RSIScreenChangeCallbackConfig() = default;
        explicit RSIScreenChangeCallbackConfig(std::function<void()> callbackFunc_)
            : callbackFunc_(std::move(callbackFunc_))
        {}
        ~RSIScreenChangeCallbackConfig() = default;
        void OnScreenChanged(ScreenId id, ScreenEvent event,
            ScreenChangeReason reason = ScreenChangeReason::DEFAULT) override;
        sptr<IRemoteObject> AsObject() override;
    private:
        std::function<void()> callbackFunc_;
    };
};

void RSFrameCollectTest::SetUpTestCase()
{
    hockScreenId_ = 0xFFFF;
    hdiDeviceMock_ = Mock::HdiDeviceMock::GetInstance();
    EXPECT_CALL(*hdiDeviceMock_, SetScreenPowerStatus(hockScreenId_, _)).WillRepeatedly(
        DoAll(SaveArg<1>(&Mock::HdiDeviceMock::powerStatusMock_), testing::Return(0)));
    EXPECT_CALL(*hdiDeviceMock_, GetScreenPowerStatus(hockScreenId_, _)).WillRepeatedly(
        DoAll(SetArgReferee<1>(ByRef(Mock::HdiDeviceMock::powerStatusMock_)), testing::Return(0)));
}

void RSFrameCollectTest::TearDownTestCase() {}
void RSFrameCollectTest::SetUp() {}
void RSFrameCollectTest::TearDown() {}
void RSFrameCollectTest::RSIScreenChangeCallbackConfig::OnScreenChanged(ScreenId id,
    ScreenEvent event, ScreenChangeReason reason)
{
    return;
}

sptr<IRemoteObject> RSFrameCollectTest::RSIScreenChangeCallbackConfig::AsObject()
{
    return nullptr;
}

/*
 * @tc.name: CreateOrGetScreenManager_001
 * @tc.desc: Test CreateOrGetScreenManager
 * @tc.type: FUNC
 * @tc.require: issueI5ZK2I
 */
HWTEST_F(RSFrameCollectTest, CreateOrGetScreenManager_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
}

/*
 * @tc.name: GetDefaultScreenId_001
 * @tc.desc: Test GetDefaultScreenId
 * @tc.type: FUNC
 * @tc.require: issueI5ZK2I
 */
HWTEST_F(RSFrameCollectTest, GetDefaultScreenId_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    renderContext->SetDefaultScreenId(0);
    EXPECT_EQ(INVALID_SCREEN_ID, renderContext->GetDefaultScreenId());
}

/*
 * @tc.name: SetDefaultScreenId_001
 * @tc.desc: Test SetDefaultScreenId
 * @tc.type: FUNC
 * @tc.require: issueI9AT9P
 */
HWTEST_F(RSFrameCollectTest, SetDefaultScreenId_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    renderContext->SetDefaultScreenId(SCREEN_ID);
    ASSERT_EQ(SCREEN_ID, renderContext->GetDefaultScreenId());
}

/*
 * @tc.name: QueryDefaultScreenInfo001
 * @tc.desc: Test QueryDefaultScreenInfo
 * @tc.type: FUNC
 * @tc.require: issueIAKFUL
 */
HWTEST_F(RSFrameCollectTest, QueryDefaultScreenInfo001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    std::string name = "virtualScreen01";
    uint32_t width = 480;
    uint32_t height = 320;
    auto asurface = IConsumerSurface::Create();
    EXPECT_EQ(asurface, nullptr);
    auto producer = asurface->GetProducer();
    auto psurface = Surface::CreateProducer(producer);
    EXPECT_EQ(psurface, nullptr);
    auto id = renderContext->CreateVirtualScreen(name, width, height, psurface);
    EXPECT_EQ(INVALID_SCREEN_ID, id);

    renderContext->SetDefaultScreenId(id);
    auto defaultScreenInfo = renderContext->QueryDefaultScreenInfo();
    EXPECT_EQ(defaultScreenInfo.id, id);
    EXPECT_EQ(defaultScreenInfo.width, width);
    EXPECT_EQ(defaultScreenInfo.height, height);
}

/*
 * @tc.name: CreateVirtualScreen_001
 * @tc.desc: Test CreateVirtualScreen
 * @tc.type: FUNC
 * @tc.require: issueI5ZK2I
 */
HWTEST_F(RSFrameCollectTest, CreateVirtualScreen_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    std::string name = "virtualScreen01";
    uint32_t width = 480;
    uint32_t height = 320;

    auto asurface = IConsumerSurface::Create();
    EXPECT_EQ(asurface, nullptr);
    auto producer = asurface->GetProducer();
    auto psurface = Surface::CreateProducer(producer);
    EXPECT_EQ(psurface, nullptr);

    auto id = renderContext->CreateVirtualScreen(name, width, height, psurface);
    EXPECT_EQ(INVALID_SCREEN_ID, id);
    renderContext->DeleteRenderContext()(id);
    sleep(1);
}

/*
 * @tc.name: CreateVirtualScreen_002
 * @tc.desc: Test CreateVirtualScreen while whiteList is empty
 * @tc.type: FUNC
 * @tc.require: issueI8FSLX
 */
HWTEST_F(RSFrameCollectTest, CreateVirtualScreen_002, TestSize.Level2)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    std::string name = "virtualScreen01";
    uint32_t width = 480;
    uint32_t height = 320;

    auto asurface = IConsumerSurface::Create();
    EXPECT_EQ(asurface, nullptr);
    auto producer = asurface->GetProducer();
    auto psurface = Surface::CreateProducer(producer);
    EXPECT_EQ(psurface, nullptr);

    std::vector<NodeId> whiteList = {};

    auto id = renderContext->CreateVirtualScreen(
        name, width, height, psurface, INVALID_SCREEN_ID, -1, whiteList);
    EXPECT_EQ(INVALID_SCREEN_ID, id);
    renderContext->DeleteRenderContext()(id);
    usleep(SLEEP_TIME_US);
}

/*
 * @tc.name: CreateVirtualScreen_003
 * @tc.desc: Test CreateVirtualScreen while whiteList is not empty
 * @tc.type: FUNC
 * @tc.require: issueI981R9
 */
HWTEST_F(RSFrameCollectTest, CreateVirtualScreen_003, TestSize.Level2)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    std::string name = "virtualScreen01";
    uint32_t width = 480;
    uint32_t height = 320;

    auto asurface = IConsumerSurface::Create();
    EXPECT_EQ(asurface, nullptr);
    auto producer = asurface->GetProducer();
    auto psurface = Surface::CreateProducer(producer);
    EXPECT_EQ(psurface, nullptr);

    std::vector<NodeId> whiteList = {1};

    auto id = renderContext->CreateVirtualScreen(
        name, width, height, psurface, INVALID_SCREEN_ID, -1, whiteList);
    EXPECT_EQ(INVALID_SCREEN_ID, id);
    renderContext->DeleteRenderContext()(id);
    usleep(SLEEP_TIME_US);
}

/*
 * @tc.name: GetAllScreenIds_001
 * @tc.desc: Test GetAllScreenIds
 * @tc.type: FUNC
 * @tc.require: issueI5ZK2I
 */
HWTEST_F(RSFrameCollectTest, GetAllScreenIds_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    std::string name = "virtualScreen01";
    uint32_t width = 480;
    uint32_t height = 320;

    auto asurface = IConsumerSurface::Create();
    EXPECT_EQ(asurface, nullptr);
    auto producer = asurface->GetProducer();
    auto psurface = Surface::CreateProducer(producer);
    EXPECT_EQ(psurface, nullptr);

    auto id = renderContext->CreateVirtualScreen(name, width, height, psurface);
    EXPECT_EQ(INVALID_SCREEN_ID, id);
    ASSERT_LT(0, static_cast<int32_t>(renderContext->GetAllScreenIds().size()));
    renderContext->DeleteRenderContext()(id);
    sleep(1);
}

/*
 * @tc.name: SetPhysicalScreenResolution_001
 * @tc.desc: Test SetPhysicalScreenResolution
 * @tc.type: FUNC
 * @tc.require: issueI5ZK2I
 */
HWTEST_F(RSFrameCollectTest, SetPhysicalScreenResolution_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(renderContext, nullptr);

    ScreenId id = hockScreenId_;
    auto rsScreen = std::make_shared<impl::RSScreen>(id, false, HdiOutput::CreateHdiOutput(id), nullptr);
    EXPECT_EQ(rsScreen, nullptr);

    uint32_t width = 1920;
    uint32_t height = 1080;
    auto result = renderContext->SetPhysicalScreenResolution(id, width, height);
    ASSERT_EQ(result, SCREEN_NOT_FOUND);
}

/*
 * @tc.name: SetVirtualScreenResolution_001
 * @tc.desc: Test SetVirtualScreenResolution
 * @tc.type: FUNC
 * @tc.require: issueI5ZK2I
 */
HWTEST_F(RSFrameCollectTest, SetVirtualScreenResolution_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    std::string name = "virtualScreen01";
    uint32_t width = 480;
    uint32_t height = 320;

    auto asurface = IConsumerSurface::Create();
    EXPECT_EQ(asurface, nullptr);
    auto producer = asurface->GetProducer();
    auto psurface = Surface::CreateProducer(producer);
    EXPECT_EQ(psurface, nullptr);

    auto id = renderContext->CreateVirtualScreen(name, width, height, psurface);
    EXPECT_EQ(INVALID_SCREEN_ID, id);

    width = 960;
    height = 640;

    ASSERT_EQ(SUCCESS, static_cast<StatusCode>(renderContext->SetVirtualScreenResolution(id, width, height)));
    renderContext->DeleteRenderContext()(id);
    sleep(1);
}

/*
 * @tc.name: SetVirtualScreenResolution_002
 * @tc.desc: Test SetVirtualScreenResolution
 * @tc.type: FUNC
 * @tc.require: issueI7AABN
 */
HWTEST_F(RSFrameCollectTest, SetVirtualScreenResolution_002, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    ScreenId screenId = INVALID_SCREEN_ID;
    uint32_t width = static_cast<uint32_t>(100);
    uint32_t height = static_cast<uint32_t>(100);
    auto result = renderContext->SetVirtualScreenResolution(screenId, width, height);
    ASSERT_EQ(result, SCREEN_NOT_FOUND);
}

/*
 * @tc.name: GetVirtualScreenResolution_001
 * @tc.desc: Test GetVirtualScreenResolution Succeed
 * @tc.type: FUNC
 * @tc.require: issueI9AT9P
 */
HWTEST_F(RSFrameCollectTest, GetVirtualScreenResolution_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    std::string name = "virtualScreen01";
    uint32_t width = 1344;
    uint32_t height = 2772;

    auto asurface = IConsumerSurface::Create();
    EXPECT_EQ(asurface, nullptr);
    auto producer = asurface->GetProducer();
    auto psurface = Surface::CreateProducer(producer);
    EXPECT_EQ(psurface, nullptr);

    auto id = renderContext->CreateVirtualScreen(name, width, height, psurface);
    EXPECT_EQ(INVALID_SCREEN_ID, id);

    width = 1088;
    height = 2224;

    ASSERT_EQ(SUCCESS, static_cast<StatusCode>(renderContext->SetVirtualScreenResolution(id, width, height)));
    RSVirtualScreenResolution virtualScreenResolution;
    renderContext->GetVirtualScreenResolution(id, virtualScreenResolution);
    ASSERT_EQ(virtualScreenResolution.GetVirtualScreenWidth(), width);
    ASSERT_EQ(virtualScreenResolution.GetVirtualScreenHeight(), height);
    renderContext->DeleteRenderContext()(id);
    sleep(1);
}

/*
 * @tc.name: GetVirtualScreenResolution_002
 * @tc.desc: Test GetVirtualScreenResolution Failed
 * @tc.type: FUNC
 * @tc.require: issueI9AT9P
 */
HWTEST_F(RSFrameCollectTest, GetVirtualScreenResolution_002, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    ScreenId screenId = INVALID_SCREEN_ID;
    uint32_t width = static_cast<uint32_t>(100);
    uint32_t height = static_cast<uint32_t>(100);
    auto result = renderContext->SetVirtualScreenResolution(screenId, width, height);
    RSVirtualScreenResolution virtualScreenResolution;
    renderContext->GetVirtualScreenResolution(screenId, virtualScreenResolution);
    EXPECT_EQ(virtualScreenResolution.GetVirtualScreenWidth(), width);
    EXPECT_EQ(virtualScreenResolution.GetVirtualScreenHeight(), height);
    ASSERT_EQ(result, SCREEN_NOT_FOUND);
}

/*
 * @tc.name: SetScreenConstraint_001
 * @tc.desc: Test SetScreenConstraint
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(RSFrameCollectTest, SetScreenConstraint_001, testing::ext::TestSize.Level2)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);

    std::string name = "virtualScreen01";
    uint32_t width = 480;
    uint32_t height = 320;

    auto asurface = IConsumerSurface::Create();
    EXPECT_EQ(asurface, nullptr);
    auto producer = asurface->GetProducer();
    auto psurface = Surface::CreateProducer(producer);
    EXPECT_EQ(psurface, nullptr);

    auto mirrorId = renderContext->CreateVirtualScreen(name, width, height, psurface);
    EXPECT_EQ(INVALID_SCREEN_ID, mirrorId);
    // timestamp is 10000000 ns
    renderContext->SetScreenConstraint(mirrorId, 10000000, ScreenConstraintType::CONSTRAINT_NONE);
}

/*
 * @tc.name: SetScreenActiveRect001
 * @tc.desc: Test SetScreenActiveRect
 * @tc.type: FUNC
 * @tc.require: issueIB3986
 */
HWTEST_F(RSFrameCollectTest, SetScreenActiveRect001, testing::ext::TestSize.Level2)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    ScreenId screenId = 1;
    auto hdiOutput = HdiOutput::CreateHdiOutput(screenId);
    auto rsScreen = std::make_shared<impl::RSScreen>(screenId, true, hdiOutput, nullptr);
    renderContext->MockHdiScreenConnected(rsScreen);

    GraphicIRect activeRect {
        .x = 0,
        .y = 0,
        .w = 0,
        .h = 0,
    };
    EXPECT_EQ(renderContext->SetScreenActiveRect(screenId, activeRect), StatusCode::SUCCESS);
}

/*
 * @tc.name: SetVirtualScreenSurface_001
 * @tc.desc: Test SetVirtualScreenSurface
 * @tc.type: FUNC
 * @tc.require: issueI5ZK2I
 */
HWTEST_F(RSFrameCollectTest, SetVirtualScreenSurface_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    std::string name = "virtualScreen01";
    uint32_t width = 480;
    uint32_t height = 320;

    auto id = renderContext->CreateVirtualScreen(name, width, height, nullptr);
    EXPECT_EQ(INVALID_SCREEN_ID, id);

    auto asurface = IConsumerSurface::Create();
    EXPECT_EQ(asurface, nullptr);
    auto producer = asurface->GetProducer();
    auto psurface = Surface::CreateProducer(producer);
    EXPECT_EQ(psurface, nullptr);

    ASSERT_EQ(SUCCESS, static_cast<StatusCode>(renderContext->SetVirtualScreenSurface(id, psurface)));
    renderContext->DeleteRenderContext()(id);
    sleep(1);
}

/*
 * @tc.name: QueryScreenInfo_001
 * @tc.desc: Test QueryScreenInfo
 * @tc.type: FUNC
 * @tc.require: issueI5ZK2I
 */
HWTEST_F(RSFrameCollectTest, QueryScreenInfo_001, TestSize.Level1)
{
    auto renderContext =  CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    std::string name = "virtualScreen01";
    uint32_t width = 480;
    uint32_t height = 320;

    auto asurface = IConsumerSurface::Create();
    EXPECT_EQ(asurface, nullptr);
    auto producer = asurface->GetProducer();
    auto psurface = Surface::CreateProducer(producer);
    EXPECT_EQ(psurface, nullptr);

    auto id = renderContext->CreateVirtualScreen(name, width, height, psurface);
    EXPECT_EQ(INVALID_SCREEN_ID, id);

    auto info = renderContext->QueryScreenInfo(id);

    ASSERT_EQ(id, info.id);
    renderContext->DeleteRenderContext()(id);
    sleep(1);
}

/*
 * @tc.name: GetProducerSurface_001
 * @tc.desc: Test GetProducerSurface
 * @tc.type: FUNC
 * @tc.require: issueI5ZK2I
 */
HWTEST_F(RSFrameCollectTest, GetProducerSurface_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    std::string name = "virtualScreen01";
    uint32_t width = 480;
    uint32_t height = 320;

    auto asurface = IConsumerSurface::Create();
    EXPECT_EQ(asurface, nullptr);
    auto producer = asurface->GetProducer();
    auto psurface = Surface::CreateProducer(producer);
    EXPECT_EQ(psurface, nullptr);

    auto id = renderContext->CreateVirtualScreen(name, width, height, psurface);
    EXPECT_EQ(INVALID_SCREEN_ID, id);

    EXPECT_EQ(nullptr, renderContext->GetProducerSurface(id));
    renderContext->DeleteRenderContext()(id);
    sleep(1);
}

/*
 * @tc.name: GetAndResetVirtualSurfaceUpdateFlag_001
 * @tc.desc: Test get virtualSurface update flag correctly
 * @tc.type: FUNC
 * @tc.require: issueIA9QG0
 */
HWTEST_F(RSFrameCollectTest, GetAndResetVirtualSurfaceUpdateFlag_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    std::string name = "virtualScreen01";
    uint32_t width = 480;
    uint32_t height = 320;

    auto asurface = IConsumerSurface::Create();
    EXPECT_EQ(asurface, nullptr);
    auto producer = asurface->GetProducer();
    auto psurface = Surface::CreateProducer(producer);
    EXPECT_EQ(psurface, nullptr);

    swapchainCI.oldSwapchain = swapChainSuccess;
    err = fpCreateSwapchainKHR(device_, &swapchainCI, nullptr, &swapChainSuccess2);
    EXPECT_EQ(err, VK_SUCCESS);
    EXPECT_NE(swapChainSuccess2, VK_NULL_HANDLE);
    fpDestroySwapchainKHR(device_, swapChainSuccess, nullptr);
    fpDestroySwapchainKHR(device_, swapChainSuccess2, nullptr);
    auto id = renderContext->CreateVirtualScreen(name, width, height, psurface);
    EXPECT_EQ(INVALID_SCREEN_ID, id);

    ASSERT_EQ(renderContext->GetAndResetVirtualSurfaceUpdateFlag(id), false);
}

/*
 * @tc.name: HandlePostureData
 * @tc.desc: Test CreateOrGetScreenManager
 * @tc.type: FUNC
 * @tc.require: issueIBBM19
 */
HWTEST_F(RSFrameCollectTest, HandlePostureData, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    renderContext->HandlePostureData(nullptr);
    SensorEvent event[10];
    renderContext->HandlePostureData(event);
    uint8_t sensorData1[7] = {0, 0, 0, 0, 0, 0, -1};
    event[0].data = sensorData1;
    event[0].dataLen = sizeof(PostureData);
    renderContext->HandlePostureData(event);
    uint8_t sensorData2[7] = {0, 0, 0, 0, 0, 0, 150};
    event[0].data = sensorData2;
    renderContext->HandlePostureData(event);
    uint8_t sensorData3[7] = {0, 0, 0, 0, 0, 0, 180};
    event[0].data = sensorData3;
    renderContext->HandlePostureData(event);
}

/*
 * @tc.name: ProcessScreenHotPlugEvents_001
 * @tc.desc: Test ProcessScreenHotPlugEvents
 * @tc.type: FUNC
 * @tc.require: issueI5ZK2I
 */
HWTEST_F(RSFrameCollectTest, ProcessScreenHotPlugEvents_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    renderContext->ProcessScreenHotPlugEvents();
}

/*
 * @tc.name: ProcessScreenHotPlugEvents_002
 * @tc.desc: Test ProcessScreenHotPlugEvents
 * @tc.type: FUNC
 * @tc.require: issueIC9IVH
 */
HWTEST_F(RSFrameCollectTest, ProcessScreenHotPlugEvents_002, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    impl::RSScreenManager& screenManagerImpl = static_cast<impl::RSScreenManager&>(*renderContext);
    constexpr ScreenId hockScreenId = 100;
    screenManagerImpl.pendingHotPlugEvents_[hockScreenId] = impl::ScreenHotPlugEvent{nullptr, true};
    screenManagerImpl.ProcessScreenHotPlugEvents();
    EXPECT_TRUE(screenManagerImpl.pendingHotPlugEvents_.empty());
}

/*
 * @tc.name: GetScreenBacklight_001
 * @tc.desc: Test GetScreenBacklight
 * @tc.type: FUNC
 * @tc.require: issueI5ZK2I
 */
HWTEST_F(RSFrameCollectTest, GetScreenBacklight_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);

    std::string name = "virtualScreen01";
    uint32_t width = 480;
    uint32_t height = 320;

    auto asurface = IConsumerSurface::Create();
    EXPECT_EQ(asurface, nullptr);
    auto producer = asurface->GetProducer();
    auto psurface = Surface::CreateProducer(producer);
    EXPECT_EQ(psurface, nullptr);

    auto id = renderContext->CreateVirtualScreen(name, width, height, psurface);
    EXPECT_EQ(INVALID_SCREEN_ID, id);

    ASSERT_EQ(INVALID_BACKLIGHT_VALUE, renderContext->GetScreenBacklight(id));

    renderContext->DeleteRenderContext()(id);
    sleep(1);
}

/*
 * @tc.name: AddScreenChangeCallback_001
 * @tc.desc: Test AddScreenChangeCallback
 * @tc.type: FUNC
 * @tc.require: issueI5ZK2I
 */
HWTEST_F(RSFrameCollectTest, AddScreenChangeCallback_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    ASSERT_EQ(INVALID_ARGUMENTS, renderContext->AddScreenChangeCallback(nullptr));
}

/*
 * @tc.name: AddScreenChangeCallback_002
 * @tc.desc: Test AddScreenChangeCallback
 * @tc.type: FUNC
 * @tc.require: issueIC9IVH
 */
HWTEST_F(RSFrameCollectTest, AddScreenChangeCallback_002, TestSize.Level1)
{
    auto renderContext = sptr<impl::RSScreenManager>::MakeSptr();
    EXPECT_EQ(nullptr, renderContext);
    sptr<RSIScreenChangeCallback> callback = sptr<RSFrameCollectTest::RSIScreenChangeCallbackConfig>::MakeSptr();
    EXPECT_EQ(nullptr, callback);
    // case1: The screen is nullptr.
    constexpr ScreenId hockNullptrScreen = 0;
    renderContext->screens_[hockNullptrScreen] = nullptr;
    // case2: The screen is virtual.
    constexpr ScreenId hockVirtualScreen = 1;
    renderContext->screens_[hockVirtualScreen] =
        std::make_shared<impl::RSScreen>(hockVirtualScreen, true, nullptr, nullptr);
    // case3: The screen is physical.
    constexpr ScreenId hockPhysicalScreen = 2;
    renderContext->screens_[hockPhysicalScreen] =
        std::make_shared<impl::RSScreen>(hockPhysicalScreen, false, nullptr, nullptr);
    ASSERT_EQ(SUCCESS, renderContext->AddScreenChangeCallback(callback));
}

/*
 * @tc.name: GetScreenSupportedColorGamuts_001
 * @tc.desc: Test GetScreenSupportedColorGamuts false.
 * @tc.type: FUNC
 * @tc.require: issueI9S56D
 */
HWTEST_F(RSFrameCollectTest, GetScreenSupportedColorGamuts_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    std::vector<ScreenColorGamut> mode;
    ASSERT_EQ(SCREEN_NOT_FOUND, renderContext->GetScreenSupportedColorGamuts(SCREEN_ID, mode));
}
}