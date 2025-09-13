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

#include "draw/paint.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace Drawing {
constexpr float FLOAT_DATA_EPSILON = 1e-6f;
constexpr float DEFAULT_WIDTH = 10.0f;
constexpr float MITERLIMIT_SMALL = 0.8f;
constexpr float MITERLIMIT_MEDIUMS = 1.2f;
constexpr float MITERLIMIT_BIG = 2.0f;
static const float HALF_RATIO = 0.5f;

class PaintTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void PaintTest::SetUpTestCase() {}
void PaintTest::TearDownTestCase() {}
void PaintTest::SetUp() {}
void PaintTest::TearDown() {}

/**
 * @tc.name: GetInflationRadius001
 * @tc.desc: Test GetInflationRadius when width_ <= 0
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(PaintTest, GetInflationRadius001, TestSize.Level1)
{
    Paint paint;
    paint.SetWidth(0.0f);
    EXPECT_NEAR(paint.GetWidth(), 0.0f, FLOAT_DATA_EPSILON);
    EXPECT_NEAR(paint.GetInflationRadius(), SCALAR_ONE, FLOAT_DATA_EPSILON);

    paint.SetWidth(-1.0f);
    EXPECT_NEAR(paint.GetWidth(), -1.0f, FLOAT_DATA_EPSILON);
    EXPECT_NEAR(paint.GetInflationRadius(), 0.0f, FLOAT_DATA_EPSILON);
}

/**
 * @tc.name: GetInflationRadius002
 * @tc.desc: Test GetInflationRadius when width > 0, join is not MITER_JOIN and cap is not SQUARE_CAP
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(PaintTest, GetInflationRadius002, TestSize.Level1)
{
    Paint paint;
    paint.SetWidth(DEFAULT_WIDTH);
    EXPECT_NEAR(paint.GetWidth(), DEFAULT_WIDTH, FLOAT_DATA_EPSILON);
    paint.SetJoinStyle(Pen::JoinStyle::ROUND_JOIN);
    EXPECT_EQ(paint.GetJoinStyle(), Pen::JoinStyle::ROUND_JOIN);
    paint.SetCapStyle(Pen::CapStyle::DEFAULT_CAP);
    EXPECT_EQ(paint.GetCapStyle(), Pen::CapStyle::DEFAULT_CAP);

    EXPECT_NEAR(paint.GetInflationRadius(), DEFAULT_WIDTH * HALF_RATIO * SCALAR_ONE, FLOAT_DATA_EPSILON);
}

/**
 * @tc.name: GetInflationRadius003
 * @tc.desc: Test GetInflationRadius when width > 0, join is MITER_JOIN and cap is not SQUARE_CAP
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(PaintTest, GetInflationRadius003, TestSize.Level1)
{
    Paint paint;
    paint.SetWidth(DEFAULT_WIDTH);
    EXPECT_NEAR(paint.GetWidth(), DEFAULT_WIDTH, FLOAT_DATA_EPSILON);
    paint.SetJoinStyle(Pen::JoinStyle::MITER_JOIN);
    EXPECT_EQ(paint.GetJoinStyle(), Pen::JoinStyle::MITER_JOIN);
    paint.SetCapStyle(Pen::CapStyle::DEFAULT_CAP);
    EXPECT_EQ(paint.GetCapStyle(), Pen::CapStyle::DEFAULT_CAP);

    paint.SetMiterLimit(MITERLIMIT_SMALL);
    EXPECT_NEAR(paint.GetMiterLimit(), MITERLIMIT_SMALL, FLOAT_DATA_EPSILON);
    EXPECT_NEAR(paint.GetInflationRadius(), DEFAULT_WIDTH * HALF_RATIO * SCALAR_ONE, FLOAT_DATA_EPSILON);

    paint.SetMiterLimit(MITERLIMIT_BIG);
    EXPECT_NEAR(paint.GetMiterLimit(), MITERLIMIT_BIG, FLOAT_DATA_EPSILON);
    EXPECT_NEAR(paint.GetInflationRadius(), DEFAULT_WIDTH * HALF_RATIO * MITERLIMIT_BIG, FLOAT_DATA_EPSILON);
}

/**
 * @tc.name: GetInflationRadius004
 * @tc.desc: Test GetInflationRadius when width > 0, join is not MITER_JOIN and cap is SQUARE_CAP
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(PaintTest, GetInflationRadius004, TestSize.Level1)
{
    Paint paint;
    paint.SetWidth(DEFAULT_WIDTH);
    EXPECT_NEAR(paint.GetWidth(), DEFAULT_WIDTH, FLOAT_DATA_EPSILON);
    paint.SetJoinStyle(Pen::JoinStyle::ROUND_JOIN);
    EXPECT_EQ(paint.GetJoinStyle(), Pen::JoinStyle::ROUND_JOIN);
    paint.SetCapStyle(Pen::CapStyle::SQUARE_CAP);
    EXPECT_EQ(paint.GetCapStyle(), Pen::CapStyle::SQUARE_CAP);

    EXPECT_NEAR(paint.GetInflationRadius(), DEFAULT_WIDTH * HALF_RATIO * SCALAR_SQRT2, FLOAT_DATA_EPSILON);
}

/**
 * @tc.name: GetInflationRadius005
 * @tc.desc: Test GetInflationRadius when width > 0, join is MITER_JOIN and cap is SQUARE_CAP
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(PaintTest, GetInflationRadius005, TestSize.Level1)
{
    Paint paint;
    paint.SetWidth(DEFAULT_WIDTH);
    EXPECT_NEAR(paint.GetWidth(), DEFAULT_WIDTH, FLOAT_DATA_EPSILON);
    paint.SetJoinStyle(Pen::JoinStyle::MITER_JOIN);
    EXPECT_EQ(paint.GetJoinStyle(), Pen::JoinStyle::MITER_JOIN);
    paint.SetCapStyle(Pen::CapStyle::SQUARE_CAP);
    EXPECT_EQ(paint.GetCapStyle(), Pen::CapStyle::SQUARE_CAP);

    paint.SetMiterLimit(MITERLIMIT_SMALL);
    EXPECT_NEAR(paint.GetMiterLimit(), MITERLIMIT_SMALL, FLOAT_DATA_EPSILON);
    EXPECT_NEAR(paint.GetInflationRadius(), DEFAULT_WIDTH * HALF_RATIO * SCALAR_SQRT2, FLOAT_DATA_EPSILON);

    paint.SetMiterLimit(MITERLIMIT_MEDIUMS);
    EXPECT_NEAR(paint.GetMiterLimit(), MITERLIMIT_MEDIUMS, FLOAT_DATA_EPSILON);
    EXPECT_NEAR(paint.GetInflationRadius(), DEFAULT_WIDTH * HALF_RATIO * SCALAR_SQRT2, FLOAT_DATA_EPSILON);

    paint.SetMiterLimit(MITERLIMIT_BIG);
    EXPECT_NEAR(paint.GetMiterLimit(), MITERLIMIT_BIG, FLOAT_DATA_EPSILON);
    EXPECT_NEAR(paint.GetInflationRadius(), DEFAULT_WIDTH * HALF_RATIO * MITERLIMIT_BIG, FLOAT_DATA_EPSILON);
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
