/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include "gtest/gtest.h"
#include "drawing_error_code.h"
#include "drawing_path_effect.h"
#include "drawing_pen.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace Drawing {
class NativeDrawingPathEffectTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void NativeDrawingPathEffectTest::SetUpTestCase() {}
void NativeDrawingPathEffectTest::TearDownTestCase() {}
void NativeDrawingPathEffectTest::SetUp() {}
void NativeDrawingPathEffectTest::TearDown() {}

/*
 * @tc.name: NativeDrawingPathEffectTest_PathEffect001
 * @tc.desc: test for PathEffect.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPathEffectTest, NativeDrawingPathEffectTest_PathEffect001, TestSize.Level1)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    EXPECT_NE(pen, nullptr);
    float intervals[] = {1, 1, 1};
    OH_Drawing_PathEffect* pathEffect = OH_Drawing_CreateDashPathEffect(intervals, 3, 0.0);
    OH_Drawing_PenSetPathEffect(nullptr, pathEffect);
    EXPECT_EQ(OH_Drawing_ErrorCodeGet(), OH_DRAWING_ERROR_INVALID_PARAMETER);
    OH_Drawing_PenSetPathEffect(pen, pathEffect);
    OH_Drawing_PathEffectDestroy(pathEffect);
    // 3 is the number of elements of the intervals array
    pathEffect = OH_Drawing_CreateDashPathEffect(nullptr, 3, 0.0);
    EXPECT_EQ(pathEffect, nullptr);
    EXPECT_EQ(OH_Drawing_ErrorCodeGet(), OH_DRAWING_ERROR_INVALID_PARAMETER);
    pathEffect = OH_Drawing_CreateDashPathEffect(intervals, 0, 0.0);
    EXPECT_EQ(pathEffect, nullptr);
    EXPECT_EQ(OH_Drawing_ErrorCodeGet(), OH_DRAWING_ERROR_INVALID_PARAMETER);
    pathEffect = OH_Drawing_CreateDashPathEffect(intervals, -1, 0.0);
    EXPECT_EQ(pathEffect, nullptr);
}

/*
 * @tc.name: NativeDrawingPathEffectTest_PathEffect002
 * @tc.desc: test for PathEffect.
 * @tc.type: FUNC
 * @tc.require: IB09JE
 */
HWTEST_F(NativeDrawingPathEffectTest, NativeDrawingPathEffectTest_PathEffect002, TestSize.Level1)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    EXPECT_NE(pen, nullptr);
    // for test
    float segLength = 1.0;
    // for test
    float dev = 1.0;
    // for test
    uint32_t seedAssist = 1;
    OH_Drawing_PathEffect* pathEffect = OH_Drawing_CreateDiscretePathEffect(segLength, dev, seedAssist);
    EXPECT_TRUE(pathEffect != nullptr);
    OH_Drawing_PenSetPathEffect(pen, pathEffect);
    pathEffect = OH_Drawing_CreateDiscretePathEffect(0.0, dev, seedAssist);
    EXPECT_EQ(pathEffect, nullptr);
    EXPECT_EQ(OH_Drawing_ErrorCodeGet(), OH_DRAWING_ERROR_INVALID_PARAMETER);
    pathEffect = OH_Drawing_CreateDiscretePathEffect(segLength, 0.0, seedAssist);
    EXPECT_EQ(pathEffect, nullptr);
    EXPECT_EQ(OH_Drawing_ErrorCodeGet(), OH_DRAWING_ERROR_INVALID_PARAMETER);
    pathEffect = OH_Drawing_CreateDiscretePathEffect(segLength, dev, 0.0);
    EXPECT_TRUE(pathEffect != nullptr);
    OH_Drawing_PathEffectDestroy(pathEffect);
    OH_Drawing_PenDestroy(pen)
}

/*
 * @tc.name: NativeDrawingPathEffectTest_PathEffect003
 * @tc.desc: test for PathEffect.
 * @tc.type: FUNC
 * @tc.require: IB09JE
 */
HWTEST_F(NativeDrawingPathEffectTest, NativeDrawingPathEffectTest_PathEffect003, TestSize.Level1)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    EXPECT_NE(pen, nullptr);
    // for test
    uint32_t radius = 1;
    OH_Drawing_PathEffect* pathEffect = OH_Drawing_CreateCornerPathEffect(radius);
    EXPECT_TRUE(pathEffect != nullptr);
    OH_Drawing_PenSetPathEffect(pen, pathEffect);
    pathEffect = OH_Drawing_CreateCornerPathEffect(0);
    EXPECT_EQ(OH_Drawing_ErrorCodeGet(), OH_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(pathEffect == nullptr);
    OH_Drawing_PathEffectDestroy(pathEffect);
    OH_Drawing_PenDestroy(pen);
}

/*
 * @tc.name: NativeDrawingPathEffectTest_PathEffect004
 * @tc.desc: test for PathEffect.
 * @tc.type: FUNC
 * @tc.require: IB09JE
 */
HWTEST_F(NativeDrawingPathEffectTest, NativeDrawingPathEffectTest_PathEffect004, TestSize.Level1)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    EXPECT_NE(pen, nullptr);
    // for test
    uint32_t radius = 1;
    OH_Drawing_PathEffect* pathEffect1 = OH_Drawing_CreateCornerPathEffect(radius);
    radius = 2;
    OH_Drawing_PathEffect* pathEffect2 = OH_Drawing_CreateCornerPathEffect(radius);
    OH_Drawing_PathEffect* pathEffect = OH_Drawing_CreateComposePathEffect(pathEffect1, pathEffect2);
    EXPECT_TRUE(pathEffect != nullptr);
    OH_Drawing_PenSetPathEffect(pen, pathEffect);
    pathEffect = OH_Drawing_CreateComposePathEffect(nullptr, pathEffect2);
    EXPECT_EQ(OH_Drawing_ErrorCodeGet(), OH_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(pathEffect == nullptr);
    pathEffect = OH_Drawing_CreateComposePathEffect(pathEffect1, nullptr);
    EXPECT_EQ(OH_Drawing_ErrorCodeGet(), OH_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(pathEffect == nullptr);
    OH_Drawing_PathEffectDestroy(pathEffect1);
    OH_Drawing_PathEffectDestroy(pathEffect2);
    OH_Drawing_PathEffectDestroy(pathEffect);
    OH_Drawing_PenDestroy(pen);
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS