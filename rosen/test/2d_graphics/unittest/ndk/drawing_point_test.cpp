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

#include "drawing_point.h"
#include "gtest/gtest.h"
#include "utils/scalar.h"

#ifdef RS_ENABLE_VK
#include "platform/ohos/backend/rs_vulkan_context.h"
#endif

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace Drawing {
class NativeDrawingPointTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void NativeDrawingPointTest::SetUpTestCase()
{
#ifdef RS_ENABLE_VK
    RsVulkanContext::SetRecyclable(false);
#endif
}
void NativeDrawingPointTest::TearDownTestCase() {}
void NativeDrawingPointTest::SetUp() {}
void NativeDrawingPointTest::TearDown() {}

/*
 * @tc.name: NativeDrawingPointTest_PointGetAndSet001
 * @tc.desc: test for set and get the x-axis and y-axis coordinates of the point.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPointTest, NativeDrawingPointTest_PointGetAndSet001, TestSize.Level1)
{
    OH_Drawing_Point* centerPt = OH_Drawing_PointCreate(0, 0);
    EXPECT_EQ(OH_Drawing_PointSet(nullptr, 150, 250), OH_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(OH_Drawing_PointSet(centerPt, 150, 250), OH_DRAWING_SUCCESS); // 150: point's x, 250: point's y
    float x, y;
    EXPECT_EQ(OH_Drawing_PointGetX(centerPt, &x), OH_DRAWING_SUCCESS);
    EXPECT_EQ(OH_Drawing_PointGetX(nullptr, &x), OH_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(OH_Drawing_PointGetX(centerPt, nullptr), OH_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(OH_Drawing_PointGetY(centerPt, &y), OH_DRAWING_SUCCESS);
    EXPECT_EQ(OH_Drawing_PointGetY(nullptr, &y), OH_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(OH_Drawing_PointGetY(centerPt, nullptr), OH_DRAWING_ERROR_INVALID_PARAMETER);

    EXPECT_TRUE(IsScalarAlmostEqual(x, 150));
    EXPECT_TRUE(IsScalarAlmostEqual(y, 250));
    OH_Drawing_PointDestroy(centerPt);
    OH_Drawing_PointDestroy(nullptr);
}

/*
 * @tc.name: NativeDrawingPointTest_PointEquals001
 * @tc.desc: test whether firstPoint are equal to secondPoint.
 * @tc.type: FUNC
 * @tc.require: IAX09I
 */
HWTEST_F(NativeDrawingPointTest, NativeDrawingPointTest_PointEquals001, TestSize.Level1)
{
    float x = 10.0;
    float y = 1;
    OH_Drawing_Point* point1 = OH_Drawing_PointCreate(x, y);
    OH_Drawing_Point* point2 = OH_Drawing_PointCreate(x, y);
    bool isEqual = false;
    OH_Drawing_ErrorCode retCode = OH_Drawing_PointEquals(point1, point2, &isEqual);
    EXPECT_TRUE(retCode == OH_DRAWING_SUCCESS);
    EXPECT_TRUE(isEqual);

    OH_Drawing_Point* point3 = OH_Drawing_PointCreate(x + 1, y);
    retCode = OH_Drawing_PointEquals(point1, point3, &isEqual);
    EXPECT_TRUE(retCode == OH_DRAWING_SUCCESS);
    EXPECT_FALSE(isEqual);

    EXPECT_TRUE(OH_Drawing_PointEquals(nullptr, point3, &isEqual) == OH_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(OH_Drawing_PointEquals(point1, nullptr, &isEqual) == OH_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(OH_Drawing_PointEquals(point1, point3, nullptr) == OH_DRAWING_ERROR_INVALID_PARAMETER);

    OH_Drawing_PointDestroy(point1);
    OH_Drawing_PointDestroy(point2);
    OH_Drawing_PointDestroy(point3);
}

/*
 * @tc.name: NativeDrawingPointTest_PointOffset001
 * @tc.desc: test offset the coordinates of the point.
 * @tc.type: FUNC
 * @tc.require: IAX09I
 */
HWTEST_F(NativeDrawingPointTest, NativeDrawingPointTest_PointOffset001, TestSize.Level1)
{
    float x = 10.0;
    float y = 1;
    OH_Drawing_Point* point1 = OH_Drawing_PointCreate(x, y);
    float x1 = 20.0;
    float y1 = 3.0;

    OH_Drawing_ErrorCode retCode = OH_Drawing_PointOffset(point1, x1, y1);
    EXPECT_TRUE(retCode == OH_DRAWING_SUCCESS);

    OH_Drawing_Point* point2 = OH_Drawing_PointCreate(x + x1, y + y1);
    bool isEqual = false;
    OH_Drawing_PointEquals(point1, point2, &isEqual);
    EXPECT_TRUE(isEqual);

    OH_Drawing_PointSet(point1, x, y);
    retCode = OH_Drawing_PointOffset(point1, -x1, -y1);
    EXPECT_TRUE(retCode == OH_DRAWING_SUCCESS);
    OH_Drawing_Point* point3 = OH_Drawing_PointCreate(-x1 + x, -y1 + y);
    OH_Drawing_PointEquals(point1, point3, &isEqual);
    EXPECT_TRUE(isEqual);

    EXPECT_TRUE(OH_Drawing_PointEquals(nullptr, point2, &isEqual) == OH_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(OH_Drawing_PointEquals(point1, nullptr, &isEqual) == OH_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(OH_Drawing_PointEquals(point1, point2, nullptr) == OH_DRAWING_ERROR_INVALID_PARAMETER);

    OH_Drawing_PointDestroy(point1);
    OH_Drawing_PointDestroy(point2);
    OH_Drawing_PointDestroy(point3);
}

/*
 * @tc.name: NativeDrawingPointTest_PointLength001
 * @tc.desc: test offset the coordinates of the point.
 * @tc.type: FUNC
 * @tc.require: IAX09I
 */
HWTEST_F(NativeDrawingPointTest, NativeDrawingPointTest_PointLength001, TestSize.Level1)
{
    float x = 10.0;
    float y = 1;
    float len = 0;
    OH_Drawing_Point* point1 = OH_Drawing_PointCreate(x, y);
    OH_Drawing_ErrorCode retCode = OH_Drawing_PointLength(point1, &len);
    EXPECT_TRUE(retCode == OH_DRAWING_SUCCESS);
    EXPECT_TRUE(abs(len  - sqrt(x*x + y*y)) < 1e-6);

    EXPECT_TRUE(OH_Drawing_PointLength(nullptr, &len) == OH_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(OH_Drawing_PointLength(point1, nullptr) == OH_DRAWING_ERROR_INVALID_PARAMETER);
    OH_Drawing_PointDestroy(point1);
}

/*
 * @tc.name: NativeDrawingPointTest_PointNegate001
 * @tc.desc: test reverse the coordinates of a point.
 * @tc.type: FUNC
 * @tc.require: IAX09I
 */
HWTEST_F(NativeDrawingPointTest, NativeDrawingPointTest_PointNegate001, TestSize.Level1)
{
    float x = 10.0;
    float y = 1;
    OH_Drawing_Point* point1 = OH_Drawing_PointCreate(x, y);
    OH_Drawing_ErrorCode retCode = OH_Drawing_PointNegate(point1);
    EXPECT_TRUE(retCode == OH_DRAWING_SUCCESS);
    float getX = 0;
    float getY = 0;
    OH_Drawing_PointGetX(point1, &getX);
    OH_Drawing_PointGetY(point1, &getY);
    EXPECT_TRUE(abs(getX + x) < 1e-6 && abs(getY + y) < 1e-6);

    OH_Drawing_Point* point2 = OH_Drawing_PointCreate(-x, -y);
    retCode = OH_Drawing_PointNegate(point2);
    EXPECT_TRUE(abs(getX + x) < 1e-6 && abs(getY + y) < 1e-6);

    EXPECT_TRUE(OH_Drawing_PointNegate(nullptr) == OH_DRAWING_ERROR_INVALID_PARAMETER);
    OH_Drawing_PointDestroy(point1);
    OH_Drawing_PointDestroy(point2);
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS