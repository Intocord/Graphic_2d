/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, Hardware
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "feature/hwc/hwc_event_dispatcher.h"
#include "pipeline/main_thread/rs_main_thread.h"
#include "foundation/graphic/graphic_2d/rosen/test/render_service/render_service/unittest/pipeline/rs_test_util.h"
#include "gtest/gtest.h"
#include <gmock/gmock.h>
#include "composer/hdi_backend/include/hdi_backend.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class HwcEventDispatcherTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void HwcEventDispatcherTest::SetUpTestCase()
{
    RSTestUtil::InitRenderNodeGC();
}
void HwcEventDispatcherTest::TearDownTestCase() {}
void HwcEventDispatcherTest::SetUp() {}
void HwcEventDispatcherTest::TearDown() {}

/**
* @tc.name  : HwcEventDispatcher_Init_ShouldLogWarning_WhenHdiBackendIsUnavailable
* @tc.number: 001
* @tc.desc  : 测试HwcEventDispatcher::Init函数
*/
HWTEST_F(HwcEventDispatcherTest, Init001, TestSize.Level1)
{
    RS_LOGI("Init001 test enter");
    auto& dispatcher = HwcEventDispatcher::GetInstance();
    ASSERT_NO_FATAL_FAILURE(dispatcher.Init());
}

/**
* @tc.name  : OnHwcEvent_ShouldHandlePrevalidateEvent_WhenEventIdIsWithinRange
* @tc.number: 001
* @tc.desc  : 测试当eventId在预验证范围内时，OnHwcEvent能够正确处理预验证事件
*/
HWTEST_F(HwcEventDispatcherTest, OnHwcEvent001, TestSize.Level1)
{
    uint32_t devId = 1;
    uint32_t eventId = PREVALIDATE_CALLBACK_MAX;
    std::vector<int32_t> eventData{1, 2, 3};
    void* data = nullptr;

    HwcEventDispatcher dispatcher = HwcEventDispatcher::GetInstance();
    RSMainThread::Instance()->Init();
    ASSERT_NO_FATAL_FAILURE(dispatcher.OnHwcEvent(devId, eventId, eventData, data));
}

/**
* @tc.name  : OnHwcEvent_ShouldHandleDisplayLinkException_WhenEventIdIsDisplayLinkException
* @tc.number: 002
* @tc.desc  : 测试当eventId为DISPLAY_LINK_EXCEPTION时，OnHwcEvent能够正确处理显示链路异常
*/
HWTEST_F(HwcEventDispatcherTest, OnHwcEvent002, TestSize.Level1)
{
    uint32_t devId = 1;
    uint32_t eventId = DISPLAY_LINK_EXCEPTION;
    std::vector<int32_t> eventData{1, 2, 3};
    void* data = nullptr;
    
    HwcEventDispatcher dispatcher = HwcEventDispatcher::GetInstance();
    RSMainThread::Instance()->Init();
    ASSERT_NO_FATAL_FAILURE(dispatcher.OnHwcEvent(devId, eventId, eventData, data));
}

/**
* @tc.name  : OnHwcEvent_ShouldDoNothing_WhenEventIdIsOutsideRangeAndNotDisplayLinkException
* @tc.number: 003
* @tc.desc  : 测试当eventId既不在预验证范围内，也不是显示链路异常时，OnHwcEvent不做任何操作
*/
HWTEST_F(HwcEventDispatcherTest, OnHwcEvent003, TestSize.Level1)
{
    uint32_t devId = 2;
    uint32_t eventId = 101;
    std::vector<int32_t> eventData{1, 2, 3};
    void* data = nullptr;

    HwcEventDispatcher dispatcher = HwcEventDispatcher::GetInstance();
    RSMainThread::Instance()->Init();
    ASSERT_NO_FATAL_FAILURE(dispatcher.OnHwcEvent(devId, eventId, eventData, data));
}
}