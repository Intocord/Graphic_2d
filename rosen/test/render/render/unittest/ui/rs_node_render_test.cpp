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
class RSNodeRenderTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSNodeRenderTest::TearDownTestCase() {}
void RSNodeRenderTest::SetUp() {}
void RSNodeRenderTest::TearDown() {}

/*
 * @tc.name: SetVirtualScreenSurface_001
 * @tc.desc: Test SetVirtualScreenSurface
 * @tc.type: FUNC
 * @tc.require: issueI5ZK2I
 */
HWTEST_F(RSNodeRenderTest, SetVirtualScreenSurface_001, TestSize.Level1)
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
HWTEST_F(RSNodeRenderTest, QueryScreenInfo_001, TestSize.Level1)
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
HWTEST_F(RSNodeRenderTest, GetProducerSurface_001, TestSize.Level1)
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
HWTEST_F(RSNodeRenderTest, GetAndResetVirtualSurfaceUpdateFlag_001, TestSize.Level1)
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
HWTEST_F(RSNodeRenderTest, HandlePostureData, TestSize.Level1)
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
HWTEST_F(RSNodeRenderTest, ProcessScreenHotPlugEvents_001, TestSize.Level1)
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
HWTEST_F(RSNodeRenderTest, ProcessScreenHotPlugEvents_002, TestSize.Level1)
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
HWTEST_F(RSNodeRenderTest, GetScreenBacklight_001, TestSize.Level1)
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
HWTEST_F(RSNodeRenderTest, AddScreenChangeCallback_001, TestSize.Level1)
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
HWTEST_F(RSNodeRenderTest, AddScreenChangeCallback_002, TestSize.Level1)
{
    auto renderContext = sptr<impl::RSScreenManager>::MakeSptr();
    EXPECT_EQ(nullptr, renderContext);
    sptr<RSIScreenChangeCallback> callback = sptr<RSNodeRenderTest::RSIScreenChangeCallbackConfig>::MakeSptr();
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
HWTEST_F(RSNodeRenderTest, GetScreenSupportedColorGamuts_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    std::vector<ScreenColorGamut> mode;
    ASSERT_EQ(SCREEN_NOT_FOUND, renderContext->GetScreenSupportedColorGamuts(SCREEN_ID, mode));
}/**
 * @tc.name: load instance based function pointer
 * @tc.desc: load instance based function pointer
 * @tc.type: FUNC
 * @tc.require: issueI6SKRO
 */
HWTEST_F(RSNodeRenderTest, LoadInstanceFuncPtr, TestSize.Level1)
{
    if (isSupportedVulkan_) {
        vkDestroyInstance = reinterpret_cast<PFN_vkDestroyInstance>(
            vkGetInstanceProcAddr(instance_, "vkDestroyInstance"));
        EXPECT_NE(vkDestroyInstance, nullptr);

        vkGetPhysicalDeviceQueueFamilyProperties = reinterpret_cast<PFN_vkGetPhysicalDeviceQueueFamilyProperties>(
            vkGetInstanceProcAddr(instance_, "vkGetPhysicalDeviceQueueFamilyProperties"));
        EXPECT_NE(vkGetPhysicalDeviceQueueFamilyProperties, nullptr);
    }
}

/**
 * @tc.name: test vkEnumeratePhysicalDevices
 * @tc.desc: test vkEnumeratePhysicalDevices
 * @tc.type: FUNC
 * @tc.require: issueI6SKRO
 */
HWTEST_F(RSNodeRenderTest, vkEnumeratePhysicalDevices_Test, TestSize.Level1)
{
    if (isSupportedVulkan_) {
        EXPECT_NE(instance_, nullptr);

        uint32_t gpuCount = 0;
        VkResult err = vkEnumeratePhysicalDevices(instance_, &gpuCount, nullptr);
        EXPECT_EQ(err, VK_SUCCESS);
        EXPECT_NE(gpuCount, 0);
        std::vector<VkPhysicalDevice> physicalDevices(gpuCount);
        err = vkEnumeratePhysicalDevices(instance_, &gpuCount, physicalDevices.data());
        EXPECT_EQ(err, VK_SUCCESS);
        physicalDevice_ = physicalDevices[0];
        EXPECT_NE(physicalDevice_, nullptr);

        VkPhysicalDeviceProperties deviceProperties;
        VkPhysicalDeviceFeatures deviceFeatures;
        VkPhysicalDeviceMemoryProperties deviceMemoryProperties;
        vkGetPhysicalDeviceProperties(physicalDevice_, &deviceProperties);
        vkGetPhysicalDeviceFeatures(physicalDevice_, &deviceFeatures);
        vkGetPhysicalDeviceMemoryProperties(physicalDevice_, &deviceMemoryProperties);
    }
}

/**
 * @tc.name: test vkEnumerateDeviceExtensionProperties
 * @tc.desc: test vkEnumerateDeviceExtensionProperties
 * @tc.type: FUNC
 * @tc.require: issueI6SKRO
 */
HWTEST_F(RSNodeRenderTest, vkEnumerateDeviceExtensionProperties_Test, TestSize.Level1)
{
    if (isSupportedVulkan_) {
        uint32_t extCount = 0;
        VkResult err = vkEnumerateDeviceExtensionProperties(physicalDevice_, nullptr, &extCount, nullptr);
        EXPECT_EQ(err, VK_SUCCESS);
        if (extCount > 0) {
            std::vector<VkExtensionProperties> extensions(extCount);
            err = vkEnumerateDeviceExtensionProperties(physicalDevice_, nullptr, &extCount, extensions.data());
            EXPECT_EQ(err, VK_SUCCESS);
        }
    }
}

/**
 * @tc.name: test fpCreateSwapchainKHR
 * @tc.desc: test fpCreateSwapchainKHR
 * @tc.type: FUNC
 * @tc.require: issueI6SKRO
 */
HWTEST_F(RSNodeRenderTest, fpCreateSwapchainKHR_Test, TestSize.Level1)
{
    if (isSupportedVulkan_) {
        EXPECT_NE(fpCreateSwapchainKHR, nullptr);
        EXPECT_NE(device_, nullptr);
        EXPECT_NE(surface_, VK_NULL_HANDLE);

        VkSwapchainCreateInfoKHR swapchainCI = GetSwapchainCreateInfo(
            VK_FORMAT_B8G8R8A8_UNORM, surfaceFormat_.colorSpace);

        VkResult err = fpCreateSwapchainKHR(device_, &swapchainCI, nullptr, &swapChain_);
        EXPECT_EQ(err, VK_SUCCESS);
        EXPECT_NE(swapChain_, VK_NULL_HANDLE);

        swapchainCI.oldSwapchain = swapChain_;
        err = fpCreateSwapchainKHR(device_, &swapchainCI, nullptr, &swapChain2_);
        EXPECT_EQ(err, VK_SUCCESS);
        EXPECT_NE(swapChain2_, VK_NULL_HANDLE);
    }
}
/*
 * @tc.name: GetScreenSupportedColorGamuts_002
 * @tc.desc: Test GetScreenSupportedColorGamuts succeed.
 * @tc.type: FUNC
 * @tc.require: issueI5ZK2I
 */
HWTEST_F(RSNodeRenderTest, GetScreenSupportedColorGamuts_002, TestSize.Level1)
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

    std::vector<ScreenColorGamut> mode;
    ASSERT_EQ(SUCCESS, renderContext->GetScreenSupportedColorGamuts(id, mode));
    ASSERT_LT(0, mode.size());

    renderContext->DeleteRenderContext()(id);
    sleep(1);
}

/*
 * @tc.name: GetScreenColorGamut_001
 * @tc.desc: Test GetScreenColorGamut false.
 * @tc.type: FUNC
 * @tc.require: issueI9S56D
 */
HWTEST_F(RSNodeRenderTest, GetScreenColorGamut_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    ScreenColorGamut mode;
    ASSERT_EQ(SCREEN_NOT_FOUND, renderContext->GetScreenColorGamut(SCREEN_ID, mode));
}

/*
 * @tc.name: GetScreenColorGamut_002
 * @tc.desc: Test GetScreenColorGamut succeed
 * @tc.type: FUNC
 * @tc.require: issueI5ZK2I
 */
HWTEST_F(RSNodeRenderTest, GetScreenColorGamut_002, TestSize.Level1)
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

    ASSERT_EQ(SCREEN_NOT_FOUND, renderContext->SetScreenColorGamut(INVALID_SCREEN_ID, 1));
    ASSERT_EQ(COLOR_GAMUT_DCI_P3, mode);

    renderContext->DeleteRenderContext()(id);
    sleep(1);
}

/*
 * @tc.name: GetScreenType_001
 * @tc.desc: Test GetScreenType
 * @tc.type: FUNC
 * @tc.require: issueI9AT9P
 */
HWTEST_F(RSNodeRenderTest, GetScreenType_001, TestSize.Level1)
{
    auto renderContext = CreateOrGetScreenManager();
    EXPECT_EQ(nullptr, renderContext);
    std::string name = "virtualScreen01";
    uint32_t width = 480;
    uint32_t height = 320;
    vkGetPhysicalDeviceProperties = reinterpret_cast<PFN_vkGetPhysicalDeviceProperties>(
        vkGetInstanceProcAddr(instance_, "vkGetPhysicalDeviceProperties"));
    EXPECT_NE(vkGetPhysicalDeviceProperties, nullptr);
    vkGetPhysicalDeviceFeatures = reinterpret_cast<PFN_vkGetPhysicalDeviceFeatures>(
        vkGetInstanceProcAddr(instance_, "vkGetPhysicalDeviceFeatures"));
    EXPECT_NE(vkGetPhysicalDeviceFeatures, nullptr);
    vkGetPhysicalDeviceMemoryProperties = reinterpret_cast<PFN_vkGetPhysicalDeviceMemoryProperties>(
        vkGetInstanceProcAddr(instance_, "vkGetPhysicalDeviceMemoryProperties"));
    EXPECT_NE(vkGetPhysicalDeviceMemoryProperties, nullptr);
    vkDestroySurfaceKHR = reinterpret_cast<PFN_vkDestroySurfaceKHR>(
        vkGetInstanceProcAddr(instance_, "vkDestroySurfaceKHR"));
    EXPECT_NE(vkDestroySurfaceKHR, nullptr);

    vkCreateSurfaceOHOS = reinterpret_cast<PFN_vkCreateSurfaceOHOS>(
        vkGetInstanceProcAddr(instance_, "vkCreateSurfaceOHOS"));
    EXPECT_NE(vkCreateSurfaceOHOS, nullptr);
    auto asurface = IConsumerSurface::Create();
    EXPECT_EQ(asurface, nullptr);
    auto producer = asurface->GetProducer();
    auto psurface = Surface::CreateProducer(producer);
    EXPECT_EQ(psurface, nullptr);

    auto id = renderContext->CreateVirtualScreen(name, width, height, psurface);
    EXPECT_EQ(INVALID_SCREEN_ID, id);

    RSScreenType type;
    ASSERT_EQ(StatusCode::SUCCESS, renderContext->GetScreenType(id, type));

    renderContext->DeleteRenderContext()(id);
    sleep(1);
}
}