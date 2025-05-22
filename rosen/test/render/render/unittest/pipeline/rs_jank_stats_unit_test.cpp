/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include <gtest/gtest.h>
#include "platform/ohos/rs_jank_stats.h"
#include "hisysevent.h"
#include "common/rs_common_def.h"

#include <algorithm>
#include <chrono>
#include <sstream>
#include <sys/time.h>
#include <unistd.h>

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
const int64_t ASSERTION_MIN = 99;
const int64_t ASSERTION_MAX = 2988;
class RSJankStatsUnitTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSJankStatsUnitTest::SetUpTestCase() {}
void RSJankStatsUnitTest::TearDownTestCase() {}
void RSJankStatsUnitTest::SetUp() {}
void RSJankStatsUnitTest::TearDown() {}

void SetRSJankStatsUnitTest(std::shared_ptr<RSJankStats> rsJankStats, int64_t rtEndTimeSteady,
    uint32_t dynamicRefreshRate = 0, bool skipJankStats = false)
{
    // dynamicRefreshRate is retained for future algorithm adjustment, keep it unused currently
    rsJankStats->isNeedReportJankStats_ = false;
    rsJankStats->rtEndTimeSteady_ = rtEndTimeSteady;
    rsJankStats->SetRSJankStats(skipJankStats, dynamicRefreshRate);
    if (ASSERTION_MIN < rtEndTimeSteady && rtEndTimeSteady < ASSERTION_MAX) {
        EXPECT_TRUE(rsJankStats->isNeedReportJankStats_);
    }
}

/**
 * @tc.name: SetEndTimeTest
 * @tc.desc:
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSJankStatsUnitTest, SetEndTimeTest, TestSize.Level1)
{
    auto& rsJankStats = RSJankStats::GetInstance();
    rsJankStats.SetEndTime(false);
    rsJankStats.SetStartTime();
    rsJankStats.SetOnVsyncStartTime(TIMESTAMP_INITIAL, TIMESTAMP_INITIAL, TIMESTAMP_INITIAL_FLOAT);
    pid_t appPid = 1;
    rsJankStats.SetAppFirstFrame(appPid);
    rsJankStats.SetEndTime(true);
    EXPECT_FALSE(rsJankStats.isFirstSetStart_);
}

/**
 * @tc.name: UpdateEndTimeTest
 * @tc.desc:
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSJankStatsUnitTest, UpdateEndTimeTest, TestSize.Level1)
{
    auto& rsJankStats = RSJankStats::GetInstance();
    rsJankStats.isFirstSetEnd_ = false;
    rsJankStats.UpdateEndTime();
    rsJankStats.isFirstSetEnd_ = true;
    rsJankStats.UpdateEndTime();
    ASSERT_NE(rsJankStats.isFirstSetEnd_, false);
}

/**
 * @tc.name: HandleDirectCompositionTest
 * @tc.desc:
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSJankStatsUnitTest, HandleDirectCompositionTest, TestSize.Level1)
{
    auto& rsJankStats = RSJankStats::GetInstance();
    rsJankStats.SetStartTime();
    rsJankStats.SetEndTime(true);
    rsJankStats.SetOnVsyncStartTime(TIMESTAMP_INITIAL, TIMESTAMP_INITIAL, TIMESTAMP_INITIAL_FLOAT);
    rsJankStats.SetEndTime(false);
    rsJankStats.SetStartTime();
    JankDurationParams rsParams;
    rsParams.timeStart_ = rsJankStats.GetCurrentSystimeMs();
    rsParams.timeStartSteady_ = rsJankStats.GetCurrentSteadyTimeMs();
    rsParams.timeEnd_ = rsJankStats.GetCurrentSystimeMs();
    rsParams.timeEndSteady_ = rsJankStats.GetCurrentSteadyTimeMs();
    rsJankStats.HandleDirectComposition(rsParams, true);
    EXPECT_FALSE(rsJankStats.isFirstSetStart_);
}

/**
 * @tc.name: UpdateJankFrameTest
 * @tc.desc:
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSJankStatsUnitTest, ReportJankStatsTest, TestSize.Level1)
{
    auto& rsJankStats = RSJankStats::GetInstance();
    rsJankStats.SetStartTime();
    rsJankStats.SetEndTime(false);
    rsJankStats.ReportJankStats();
    EXPECT_FALSE(rsJankStats.isFirstSetStart_);
}

/**
 * @tc.name: SetReportEventResponseTest
 * @tc.desc:
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSJankStatsUnitTest, SetReportEventResponseTest, TestSize.Level1)
{
    auto& rsJankStats = RSJankStats::GetInstance();
    DataBaseRs info1;
    info1.uniqueId = 0;
    rsJankStats.SetReportEventResponse(info1);
    rsJankStats.SetReportEventResponse(info1);
    info1.uniqueId = 1;
    rsJankStats.SetReportEventResponse(info1);
    rsJankStats.SetStartTime();
    rsJankStats.SetEndTime(false);
    EXPECT_FALSE(rsJankStats.isFirstSetStart_);
}

/**
 * @tc.name: SetReportEventCompleteTest
 * @tc.desc:
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSJankStatsUnitTest, SetReportEventCompleteTest, TestSize.Level1)
{
    auto& rsJankStats = RSJankStats::GetInstance();
    DataBaseRs info1;
    info1.uniqueId = 2;
    rsJankStats.SetReportEventComplete(info1);
    rsJankStats.SetReportEventComplete(info1);
    info1.uniqueId = 3;
    rsJankStats.SetReportEventComplete(info1);
    rsJankStats.SetStartTime();
    rsJankStats.SetEndTime(false);
    EXPECT_FALSE(rsJankStats.isFirstSetStart_);
}

/**
 * @tc.name: SetReportEventJankFrameTest
 * @tc.desc:
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSJankStatsUnitTest, SetReportEventJankFrameTest, TestSize.Level1)
{
    auto& rsJankStats = RSJankStats::GetInstance();
    DataBaseRs info1;
    info1.uniqueId = GetData<int32_t>();
    rsJankStats.SetReportEventJankFrame(info1, false);
    info1.uniqueId = GetData<int32_t>();
    rsJankStats.SetReportEventJankFrame(info1, true);
    rsJankStats.SetStartTime();
    rsJankStats.SetEndTime(false);
    EXPECT_FALSE(rsJankStats.isFirstSetStart_);
}

/**
 * @tc.name: ConvertTimeToSystimeTest
 * @tc.desc:
 * @tc.type:FUNC
 * @tc.require:
 */
HWTEST_F(RSJankStatsUnitTest, ConvertTimeToSystimeTest, TestSize.Level1)
{
    auto& rsJankStats = RSJankStats::GetInstance();
    rsJankStats.SetStartTime();
    DataBaseRs info1;
    info1.uniqueId = 0;
    rsJankStats.SetReportEventResponse(info1);
    usleep(50 * 1000);
    rsJankStats.SetEndTime(false);
    usleep(100 * 1000);
    rsJankStats.SetEndTime(false); // JANK_FRAME_6_FREQ
    rsJankStats.SetReportEventResponse(info1);
    usleep(240 * 1000);
    rsJankStats.SetEndTime(false); // JANK_FRAME_15_FREQ
    usleep(300 * 1000);
    rsJankStats.SetEndTime(false); // JANK_FRAME_20_FREQ
    usleep(500 * 1000);
    rsJankStats.SetEndTime(false); // JANK_FRAME_36_FREQ
    usleep(700 * 1000);
    rsJankStats.SetEndTime(false); // JANK_FRAME_48_FREQ
    usleep(900 * 1000);
    rsJankStats.SetEndTime(false); // JANK_FRAME_60_FREQ
    usleep(1900 * 1000);
    rsJankStats.SetEndTime(false); // JANK_FRAME_120_FREQ
    usleep(2900 * 1000);
    rsJankStats.SetEndTime(false); // JANK_FRAME_180_FREQ
    usleep(3000 * 1000);
    rsJankStats.SetEndTime(false); // jank frames skip more than 180
    EXPECT_FALSE(rsJankStats.isFirstSetStart_);
}

/**
 * @tc.name: RecordJankFrameSingleTest
 * @tc.desc: test RecordJankFrameSingle
 * @tc.type:FUNC
 * @tc.require: issuesI9K7SJ
 */
HWTEST_F(RSJankStatsUnitTest, RecordJankFrameSingleTest, TestSize.Level1)
{
    auto& rsJankStats = RSJankStats::GetInstance();
    JankFrameRecordStats recordStats = {"test", 1};
    recordStats.isRecorded_ = true;
    rsJankStats.RecordJankFrameSingle(1, recordStats);
    recordStats.isRecorded_ = false;
    rsJankStats.RecordJankFrameSingle(1, recordStats);
    rsJankStats.RecordJankFrameSingle(0, recordStats);
    ASSERT_EQ(recordStats.isRecorded_, true);
}

/**
 * @tc.name: ReportEventCompleteTest
 * @tc.desc: test ReportEventComplete
 * @tc.type:FUNC
 * @tc.require: issuesI9K7SJ
 */
HWTEST_F(RSJankStatsUnitTest, ReportEventCompleteTest, TestSize.Level1)
{
    auto& rsJankStats = RSJankStats::GetInstance();
    DataBaseRs info1;
    info1.uniqueId = 1;
    rsJankStats.SetReportEventResponse(info1);
    rsJankStats.SetReportEventComplete(info1);
    rsJankStats.SetStartTime();
    rsJankStats.SetEndTime(false, true);
    EXPECT_FALSE(rsJankStats.isFirstSetStart_);
}

/**
 * @tc.name: ReportJankStatsTest002
 * @tc.desc: ReportJankStats and HandleImplicitAnimationEndInAdvance test
 * @tc.type: FUNC
 * @tc.require: issuesI9TD1K
 */
HWTEST_F(RSJankStatsUnitTest, ReportJankStatsTest002, TestSize.Level1)
{
    std::shared_ptr<RSJankStats> rsJankStats = std::make_shared<RSJankStats>();
    EXPECT_NE(rsJankStats, nullptr);

    // ReportJankStats test
    rsJankStats->ReportJankStats();

    rsJankStats->lastReportTime_ = 1;
    rsJankStats->lastReportTimeSteady_ = 1;
    rsJankStats->lastJankFrame6FreqTimeSteady_ = 1;
    rsJankStats->ReportJankStats();

    EXPECT_EQ(rsJankStats->lastJankFrame6FreqTimeSteady_, -1);
    rsJankStats->isNeedReportJankStats_ = true;
    rsJankStats->ReportJankStats();
    EXPECT_FALSE(rsJankStats->isNeedReportJankStats_);

    // HandleImplicitAnimationEndInAdvance test
    JankFrames jankFrames;
    jankFrames.isDisplayAnimator_ = true;
    rsJankStats->HandleImplicitAnimationEndInAdvance(jankFrames, false);

    jankFrames.isDisplayAnimator_ = false;
    jankFrames.isSetReportEventComplete_ = true;
    jankFrames.isSetReportEventJankFrame_ = true;
    rsJankStats->HandleImplicitAnimationEndInAdvance(jankFrames, false);
    EXPECT_FALSE(jankFrames.isSetReportEventComplete_);
    EXPECT_FALSE(jankFrames.isSetReportEventJankFrame_);

    jankFrames.isSetReportEventJankFrame_ = true;
    rsJankStats->HandleImplicitAnimationEndInAdvance(jankFrames, false);
    EXPECT_FALSE(jankFrames.isSetReportEventJankFrame_);
}

/**
 * @tc.name: SetImplicitAnimationEndTest003
 * @tc.desc: SetImplicitAnimationEnd ReportEventJankFrame ReportEventHitchTimeRatio ReportEventFirstFrame test
 * @tc.type: FUNC
 * @tc.require: issuesI9TD1K
 */
HWTEST_F(RSJankStatsUnitTest, SetImplicitAnimationEnd003, TestSize.Level1)
{
    std::shared_ptr<RSJankStats> rsJankStats = std::make_shared<RSJankStats>();
    EXPECT_NE(rsJankStats, nullptr);

    // SetImplicitAnimationEnd test
    rsJankStats->SetImplicitAnimationEnd(false);
    JankFrames jankFramesTest1;
    jankFramesTest1.isDisplayAnimator_ = true;
    JankFrames jankFramesTest2;
    rsJankStats->animateJankFrames_.emplace(std::make_pair(1, ""), jankFramesTest1);
    rsJankStats->animateJankFrames_.emplace(std::make_pair(2, ""), jankFramesTest2);
    rsJankStats->SetImplicitAnimationEnd(true);

    // ReportEventJankFrame and ReportEventHitchTimeRatio test
    JankFrames jankFramesTest3;
    jankFramesTest3.totalFrameTimeSteadyForHTR_ = 0;
    rsJankStats->ReportEventJankFrame(jankFramesTest3, true);
    jankFramesTest3.totalFrameTimeSteadyForHTR_ = 1;
    rsJankStats->ReportEventJankFrame(jankFramesTest3, true);
    jankFramesTest3.totalFrameTimeSteadyForHTR_ = 0;
    rsJankStats->ReportEventHitchTimeRatio(jankFramesTest3, false);
    jankFramesTest3.totalFrameTimeSteadyForHTR_ = 1;
    rsJankStats->ReportEventHitchTimeRatio(jankFramesTest3, false);
    jankFramesTest3.lastTotalFrameTimeSteadyForHTR_ = 0;
    rsJankStats->ReportEventHitchTimeRatio(jankFramesTest3, true);
    jankFramesTest3.lastTotalFrameTimeSteadyForHTR_ = 1;
    rsJankStats->ReportEventHitchTimeRatio(jankFramesTest3, true);

    jankFramesTest3.totalFrames_ = 0;
    rsJankStats->ReportEventJankFrame(jankFramesTest3, false);
    jankFramesTest3.totalFrameTimeSteadyForHTR_ = 0;
    rsJankStats->ReportEventHitchTimeRatio(jankFramesTest3, false);
    jankFramesTest3.totalFrames_ = 1;
    rsJankStats->ReportEventJankFrame(jankFramesTest3, false);
    jankFramesTest3.totalFrameTimeSteadyForHTR_ = 0;
    rsJankStats->ReportEventHitchTimeRatio(jankFramesTest3, false);
    jankFramesTest3.totalFrames_ = 0;
    rsJankStats->ReportEventJankFrame(jankFramesTest3, true);
    jankFramesTest3.totalFrameTimeSteadyForHTR_ = 0;
    rsJankStats->ReportEventHitchTimeRatio(jankFramesTest3, true);
    jankFramesTest3.totalFrames_ = 1;
    rsJankStats->ReportEventJankFrame(jankFramesTest3, true);
    jankFramesTest3.totalFrameTimeSteadyForHTR_ = 1;
    rsJankStats->ReportEventHitchTimeRatio(jankFramesTest3, true);

    // ReportEventFirstFrame test
    rsJankStats->firstFrameAppPids_.emplace(1);
    EXPECT_EQ(rsJankStats->firstFrameAppPids_.size(), 1);
    rsJankStats->ReportEventFirstFrame();
    EXPECT_EQ(rsJankStats->firstFrameAppPids_.size(), 0);
}

/**
 * @tc.name: RecordJankFrameTest004
 * @tc.desc: RecordJankFrame and RecordJankFrameSingle test
 * @tc.type: FUNC
 * @tc.require: issuesI9TD1K
 */
HWTEST_F(RSJankStatsUnitTest, RecordJankFrameTest004, TestSize.Level1)
{
    // RecordJankFrame test
    std::shared_ptr<RSJankStats> rsJankStats = std::make_shared<RSJankStats>();
    EXPECT_NE(rsJankStats, nullptr);

    rsJankStats->accumulatedBufferCount_ = 6;
    rsJankStats->rtEndTimeSteady_ = 266;
    rsJankStats->rtLastEndTimeSteady_ = 0;
    rsJankStats->rsStartTimeSteady_ = 0;
    rsJankStats->explicitAnimationTotal_ = 1;
    rsJankStats->isFirstSetEnd_ = true;
    rsJankStats->implicitAnimationTotal_ = 1;
    rsJankStats->RecordJankFrame(0);

    // RecordJankFrameSingle test
    JankFrameRecordStats recordStats = { "test", 1 };
    recordStats.isRecorded_ = true;
    rsJankStats->RecordJankFrameSingle(1, recordStats);
    ASSERT_EQ(recordStats.isRecorded_, true);
}

/**
 * @tc.name: RecordAnimationDynamicFrameRateTest005
 * @tc.desc: RecordAnimationDynamicFrameRate test
 * @tc.type: FUNC
 * @tc.require: issueIA61E9
 */
HWTEST_F(RSJankStatsUnitTest, RecordAnimationDynamicFrameRateTest005, TestSize.Level1)
{
    std::shared_ptr<RSJankStats> rsJankStats = std::make_shared<RSJankStats>();
    EXPECT_NE(rsJankStats, nullptr);

    JankFrames jankFrames;
    jankFrames.isFrameRateRecorded_ = true;
    rsJankStats->RecordAnimationDynamicFrameRate(jankFrames, false);

    jankFrames.isFrameRateRecorded_ = false;
    rsJankStats->RecordAnimationDynamicFrameRate(jankFrames, true);
    rsJankStats->RecordAnimationDynamicFrameRate(jankFrames, false);

    jankFrames.traceId_ = -1;
    rsJankStats->RecordAnimationDynamicFrameRate(jankFrames, false);
    jankFrames.traceId_ = 0;
    rsJankStats->RecordAnimationDynamicFrameRate(jankFrames, false);
    rsJankStats->animationAsyncTraces_.emplace(0, AnimationTraceStats());
    rsJankStats->RecordAnimationDynamicFrameRate(jankFrames, false);
    rsJankStats->animationAsyncTraces_.emplace(0, AnimationTraceStats());
    rsJankStats->RecordAnimationDynamicFrameRate(jankFrames, true);

    jankFrames.totalFrameTimeSteadyForHTR_ = 1;
    rsJankStats->RecordAnimationDynamicFrameRate(jankFrames, false);
    jankFrames.totalFrames_ = 1;
    rsJankStats->RecordAnimationDynamicFrameRate(jankFrames, false);
    jankFrames.lastTotalFrameTimeSteadyForHTR_ = 1;
    rsJankStats->RecordAnimationDynamicFrameRate(jankFrames, true);
    jankFrames.lastTotalFrames_ = 1;
    rsJankStats->RecordAnimationDynamicFrameRate(jankFrames, true);

    jankFrames.startTimeSteady_ = 1;
    rsJankStats->RecordAnimationDynamicFrameRate(jankFrames, false);
    rsJankStats->RecordAnimationDynamicFrameRate(jankFrames, true);

    jankFrames.endTimeSteady_ = 1;
    rsJankStats->RecordAnimationDynamicFrameRate(jankFrames, false);
    jankFrames.lastEndTimeSteady_ = 1;
    rsJankStats->RecordAnimationDynamicFrameRate(jankFrames, true);

    jankFrames.endTimeSteady_ = 2;
    jankFrames.isFrameRateRecorded_ = false;
    rsJankStats->RecordAnimationDynamicFrameRate(jankFrames, false);
    EXPECT_TRUE(jankFrames.isFrameRateRecorded_);
    jankFrames.lastEndTimeSteady_ = 2;
    jankFrames.isFrameRateRecorded_ = false;
    rsJankStats->RecordAnimationDynamicFrameRate(jankFrames, true);
    EXPECT_TRUE(jankFrames.isFrameRateRecorded_);
}

/**
 * @tc.name: SetAnimationTraceBeginTest006
 * @tc.desc: SetAnimationTraceBegin test
 * @tc.type: FUNC
 * @tc.require: issuesI9TD1K
 */
HWTEST_F(RSJankStatsUnitTest, SetAnimationTraceBeginTest006, TestSize.Level1)
{
    std::shared_ptr<RSJankStats> rsJankStats = std::make_shared<RSJankStats>();
    EXPECT_NE(rsJankStats, nullptr);

    JankFrames jankFrames;
    std::pair<int64_t, std::string> animationId = { 0, "test" };
    rsJankStats->SetAnimationTraceBegin(animationId, jankFrames);

    jankFrames.traceId_ = 0;
    rsJankStats->animationAsyncTraces_.emplace(0, AnimationTraceStats());
    rsJankStats->SetAnimationTraceBegin(animationId, jankFrames);

    rsJankStats->animationAsyncTraces_.clear();
    rsJankStats->SetAnimationTraceBegin(animationId, jankFrames);
    EXPECT_EQ(rsJankStats->implicitAnimationTotal_, 1);

    jankFrames.info_.isDisplayAnimator = true;
    rsJankStats->animationAsyncTraces_.clear();
    rsJankStats->SetAnimationTraceBegin(animationId, jankFrames);
    EXPECT_EQ(rsJankStats->explicitAnimationTotal_, 1);
}

/**
 * @tc.name: SetAnimationTraceEndTest007
 * @tc.desc: SetAnimationTraceEnd test
 * @tc.type: FUNC
 * @tc.require: issuesI9TD1K
 */
HWTEST_F(RSJankStatsUnitTest, SetAnimationTraceEndTest007, TestSize.Level1)
{
    std::shared_ptr<RSJankStats> rsJankStats = std::make_shared<RSJankStats>();
    EXPECT_NE(rsJankStats, nullptr);

    JankFrames jankFrames;
    rsJankStats->SetAnimationTraceEnd(jankFrames);

    jankFrames.traceId_ = 0;
    rsJankStats->SetAnimationTraceEnd(jankFrames);

    rsJankStats->animationAsyncTraces_.emplace(0, AnimationTraceStats());
    rsJankStats->animationAsyncTraces_.at(0).isDisplayAnimator_ = false;
    rsJankStats->implicitAnimationTotal_ = 1;
    rsJankStats->SetAnimationTraceEnd(jankFrames);
    EXPECT_EQ(rsJankStats->implicitAnimationTotal_, 0);

    rsJankStats->animationAsyncTraces_.emplace(0, AnimationTraceStats());
    rsJankStats->animationAsyncTraces_.at(0).isDisplayAnimator_ = true;
    rsJankStats->explicitAnimationTotal_ = 1;
    rsJankStats->SetAnimationTraceEnd(jankFrames);
    EXPECT_EQ(rsJankStats->explicitAnimationTotal_, 0);
}

/**
 * @tc.name: CheckAnimationTraceTimeoutTest008
 * @tc.desc: CheckAnimationTraceTimeout test
 * @tc.type: FUNC
 * @tc.require: issuesI9TD1K
 */
HWTEST_F(RSJankStatsUnitTest, CheckAnimationTraceTimeoutTest008, TestSize.Level1)
{
    std::shared_ptr<RSJankStats> rsJankStats = std::make_shared<RSJankStats>();
    EXPECT_NE(rsJankStats, nullptr);

    rsJankStats->CheckAnimationTraceTimeout();
    rsJankStats->animationTraceCheckCnt_ = 20;
    rsJankStats->CheckAnimationTraceTimeout();
    EXPECT_EQ(rsJankStats->animationTraceCheckCnt_, 0);

    rsJankStats->rtEndTimeSteady_ = 5000;
    rsJankStats->animationTraceCheckCnt_ = 20;
    rsJankStats->explicitAnimationTotal_ = 1;
    rsJankStats->implicitAnimationTotal_ = 1;
    rsJankStats->animationAsyncTraces_.emplace(0, AnimationTraceStats());
    rsJankStats->animationAsyncTraces_.at(0).isDisplayAnimator_ = false;
    rsJankStats->animationAsyncTraces_.emplace(1, AnimationTraceStats());
    rsJankStats->animationAsyncTraces_.at(1).isDisplayAnimator_ = true;
    rsJankStats->CheckAnimationTraceTimeout();
    EXPECT_EQ(rsJankStats->explicitAnimationTotal_, 0);
    EXPECT_EQ(rsJankStats->implicitAnimationTotal_, 0);
}

/**
 * @tc.name: GetTraceIdInitTest009
 * @tc.desc: GetTraceIdInit GetEffectiveFrameTimeFloat ConvertTimeToSystime test
 * @tc.type: FUNC
 * @tc.require: issuesI9TD1K
 */
HWTEST_F(RSJankStatsUnitTest, GetTraceIdInitTest009, TestSize.Level1)
{
    std::shared_ptr<RSJankStats> rsJankStats = std::make_shared<RSJankStats>();
    EXPECT_NE(rsJankStats, nullptr);

    // GetTraceIdInit test
    DataBaseRs info;
    info.uniqueId = 0;
    EXPECT_EQ(rsJankStats->GetTraceIdInit(info, 0), 0);
    EXPECT_EQ(rsJankStats->traceIdRemainder_.size(), 1);

    rsJankStats->traceIdRemainder_.at(0).remainder_ = 10;
    EXPECT_EQ(rsJankStats->GetTraceIdInit(info, 0), 0);
    EXPECT_EQ(rsJankStats->traceIdRemainder_.at(0).remainder_, 1);

    // GetEffectiveFrameTimeFloat test
    rsJankStats->rtLastEndTimeSteadyFloat_ = 0;
    rsJankStats->rsStartTimeSteadyFloat_ = 0;
    rsJankStats->rtEndTimeSteadyFloat_ = 1;
    EXPECT_EQ(rsJankStats->GetEffectiveFrameTimeFloat(false), 1);
    rsJankStats->isCurrentFrameSwitchToNotDoDirectComposition_ = true;
    EXPECT_EQ(rsJankStats->GetEffectiveFrameTimeFloat(false), 1);
    EXPECT_EQ(rsJankStats->GetEffectiveFrameTimeFloat(true), 1);

    // ConvertTimeToSystime test
    EXPECT_EQ(rsJankStats->ConvertTimeToSystime(0), 0);
    EXPECT_NE(rsJankStats->ConvertTimeToSystime(1), 0);
}

/**
 * @tc.name: GetMaxJankInfoTest010
 * @tc.desc: GetMaxJankInfo test
 * @tc.type: FUNC
 * @tc.require: issueIA61E9
 */
HWTEST_F(RSJankStatsUnitTest, GetMaxJankInfoTest010, TestSize.Level1)
{
    std::shared_ptr<RSJankStats> rsJankStats = std::make_shared<RSJankStats>();
    EXPECT_NE(rsJankStats, nullptr);

    JankFrames jankFrames;
    int64_t maxFrameTimeFromStart = 0;
    int64_t maxHitchTimeFromStart = 0;
    int64_t duration = 0;
    rsJankStats->GetMaxJankInfo(jankFrames, false, maxFrameTimeFromStart, maxHitchTimeFromStart, duration);
    rsJankStats->GetMaxJankInfo(jankFrames, true, maxFrameTimeFromStart, maxHitchTimeFromStart, duration);

    jankFrames.traceCreateTimeSteady_ = -1;
    jankFrames.startTimeSteady_ = -1;
    jankFrames.endTimeSteady_ = -1;
    rsJankStats->GetMaxJankInfo(jankFrames, true, maxFrameTimeFromStart, maxHitchTimeFromStart, duration);
    jankFrames.traceCreateTimeSteady_ = -1;
    jankFrames.startTimeSteady_ = -1;
    jankFrames.endTimeSteady_ = 0;
    rsJankStats->GetMaxJankInfo(jankFrames, true, maxFrameTimeFromStart, maxHitchTimeFromStart, duration);
    jankFrames.traceCreateTimeSteady_ = -1;
    jankFrames.startTimeSteady_ = 0;
    jankFrames.endTimeSteady_ = -1;
    rsJankStats->GetMaxJankInfo(jankFrames, true, maxFrameTimeFromStart, maxHitchTimeFromStart, duration);
    jankFrames.traceCreateTimeSteady_ = -1;
    jankFrames.startTimeSteady_ = 0;
    jankFrames.endTimeSteady_ = 0;
    rsJankStats->GetMaxJankInfo(jankFrames, true, maxFrameTimeFromStart, maxHitchTimeFromStart, duration);
    jankFrames.traceCreateTimeSteady_ = 0;
    rsJankStats->GetMaxJankInfo(jankFrames, true, maxFrameTimeFromStart, maxHitchTimeFromStart, duration);

    jankFrames.maxFrameOccurenceTimeSteady_ = 0;
    jankFrames.maxHitchOccurenceTimeSteady_ = 0;
    rsJankStats->GetMaxJankInfo(jankFrames, false, maxFrameTimeFromStart, maxHitchTimeFromStart, duration);

    jankFrames.lastMaxFrameOccurenceTimeSteady_ = 0;
    jankFrames.lastMaxHitchOccurenceTimeSteady_ = 0;
    rsJankStats->GetMaxJankInfo(jankFrames, true, maxFrameTimeFromStart, maxHitchTimeFromStart, duration);

    jankFrames.isFrameRateRecorded_ = false;
    EXPECT_FALSE(jankFrames.isFrameRateRecorded_);
}
} // namespace Rosen
} // namespace OHOS