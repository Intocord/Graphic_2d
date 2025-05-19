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

#include "gtest/gtest.h"

#include "draw/path_iter.h"
#include "draw/path.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace Drawing {
class PathIterTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void PathIterTest::SetUpTestCase() {}
void PathIterTest::TearDownTestCase() {}
void PathIterTest::SetUp() {}
void PathIterTest::TearDown() {}

/**
 * @tc.name: CreatePathIter001
 * @tc.desc: test for creating PathIter with path.
 * @tc.type: FUNC
 * @tc.require: 
 */
HWTEST_F(PathIterTest, CreatePathIter001, TestSize.Level1)
{
    auto path = std::make_unique<Path>();
    std::unique_ptr<PathIter> iter = std::make_unique<PathIter>(*path, false);
    ASSERT_TRUE(iter != nullptr);
}

/**
 * @tc.name: NextTest001
 * @tc.desc: test for next func.
 * @tc.type: FUNC
 * @tc.require: 
 */
HWTEST_F(PathIterTest, NextTest001, TestSize.Level1)
{
    auto path = std::make_unique<Path>();
    ASSERT_TRUE(path != nullptr);
    // 4.5f, 5.0f for test
    path->MoveTo(4.5f, 5.0f);
    std::unique_ptr<PathIter> iter = std::make_unique<PathIter>(*path, false);
    ASSERT_TRUE(iter != nullptr);
    // 0, 0 for test
    Point points[4] = { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } };
    // 0 for test
    auto verb = iter->Next(points);
    ASSERT_TRUE(verb == PathVerb::MOVE);
}

/**
 * @tc.name: ConicWeightTest001
 * @tc.desc: Test ConicWeight with default and custom weights.
 * @tc.type: FUNC
 * @tc.require: 
 */
HWTEST_F(PathIterTest, ConicWeightTest001, TestSize.Level1)
{
    auto path = std::make_unique<Path>();
    ASSERT_TRUE(path != nullptr);

    std::unique_ptr<PathIter> iter = std::make_unique<PathIter>(*path, false);
    ASSERT_TRUE(iter != nullptr);
    auto weight = iter->ConicWeight();
    ASSERT_EQ(weight, 0.0f);

    path->MoveTo(0.0f, 0.0f);
    path->ConicTo(50.0f, 50.0f, 100.0f, 100.0f, 2.0f); // 50.0f, 50.0f, 100.0f, 100.0f, 2.0f for test
    iter = std::make_unique<PathIter>(*path, false);
    ASSERT_TRUE(iter != nullptr);
    iter->Next(nullptr);
    weight = iter->ConicWeight();
    ASSERT_EQ(weight, 2.0f); // 2.0f for test

    path->ConicTo(150.0f, 150.0f, 200.0f, 200.0f, 3.0f); // 150.0f, 150.0f, 200.0f, 200.0f, 3.0f for test
    iter = std::make_unique<PathIter>(*path, false);
    ASSERT_TRUE(iter != nullptr);

    iter->Next(nullptr);
    iter->Next(nullptr);
    weight = iter->ConicWeight();
    ASSERT_EQ(weight, 2.0f); // 2.0f for test

    iter->Next(nullptr);
    weight = iter->ConicWeight();
    ASSERT_EQ(weight, 3.0f); // 3.0f for test
}

/**
 * @tc.name: IsCloseLineTest001
 * @tc.desc: test for IsCloseLine func.
 * @tc.type: FUNC
 * @tc.require: IB0SY6
 */
HWTEST_F(PathIterTest, IsCloseLineTest001, TestSize.Level1)
{
    auto path = std::make_unique<Path>();
    ASSERT_TRUE(path != nullptr);

    std::unique_ptr<PathIter> iter = std::make_unique<PathIter>(*path, false);
    ASSERT_TRUE(iter != nullptr);
    auto isCloseLine = iter->IsCloseLine();
    ASSERT_FALSE(isCloseLine);

    path->MoveTo(0.0f, 0.0f);
    path->LineTo(50.0f, 50.0f); // 50.0f, 50.0f for test
    iter = std::make_unique<PathIter>(*path, false);
    ASSERT_TRUE(iter != nullptr);
    isCloseLine = iter->IsCloseLine();
    ASSERT_FALSE(isCloseLine);

    path->LineTo(0.0f, 0.0f);
    iter = std::make_unique<PathIter>(*path, false);
    ASSERT_TRUE(iter != nullptr);
    isCloseLine = iter->IsCloseLine();
    ASSERT_TRUE(isCloseLine);
}
/**
 * @tc.name: IsClosedContourTest001
 * @tc.desc: test for IsClosedContour func.
 * @tc.type: FUNC
 * @tc.require: IB0SY6
 */
HWTEST_F(PathIterTest, IsClosedContourTest001, TestSize.Level1)
{
    auto path = std::make_unique<Path>();
    ASSERT_TRUE(path != nullptr);

    std::unique_ptr<PathIter> iter = std::make_unique<PathIter>(*path, false);
    ASSERT_TRUE(iter != nullptr);
    auto isClosedContour = iter->IsClosedContour();
    ASSERT_FALSE(isClosedContour);

    path->MoveTo(0.0f, 0.0f);
    path->LineTo(50.0f, 50.0f); // 50.0f, 50.0f for test
    iter = std::make_unique<PathIter>(*path, false);
    ASSERT_TRUE(iter != nullptr);
    isClosedContour = iter->IsClosedContour();
    ASSERT_FALSE(isClosedContour);

    path->LineTo(0.0f, 0.0f);
    iter = std::make_unique<PathIter>(*path, false);
    ASSERT_TRUE(iter != nullptr);
    isClosedContour = iter->IsClosedContour();
    ASSERT_TRUE(isClosedContour);
}
/**
 * @tc.name: ApproximateTest001
 * @tc.desc: test for Approximate func.
 * @tc.type: FUNC
 * @tc.require: 
 */
HWTEST_F(PathIterTest, ApproximateTest001, TestSize.Level1)
{
    auto path = std::make_unique<Path>();
    path->MoveTo(0.0f, 0.0f);
    path->LineTo(50.0f, 50.0f); // 50.0f, 50.0f for test
    path->LineTo(0.0f, 0.0f);
    std::unique_ptr<PathIter> iter = std::make_unique<PathIter>(*path, false);
    ASSERT_TRUE(iter != nullptr);
    std::vector<scalar> approximatedPoints;
    iter->Approximate(path, 1.0f, approximatedPoints);
    // 验证返回的点数据
    uint32_t count = approximatedPoints.size();
    EXPECT_EQ(count % 3, 0); // 每个点包含3个值
    for (uint32_t i = 0; i < count; i += 3) {
        scalar fraction = approximatedPoints[i];
        scalar x = approximatedPoints[i + 1];
        scalar y = approximatedPoints[i + 2];
        // 打印拟合结果
        printf("Fraction: %f, X: %f, Y: %f\n", fraction, x, y);
        // 验证 fraction 在 [0, 1] 范围内
        EXPECT_GE(fraction, 0.0f);
        EXPECT_LE(fraction, 1.0f);
    }
    path->reset();
    path->MoveTo(0.0f, 0.0f);
    path->QuadTo(50.0f, 50.0f, 100.0f, 100.0f); // 50.0f, 50.0f, 100.0f, 100.0f for test
    iter = std::make_unique<PathIter>(*path, false);
    ASSERT_TRUE(iter != nullptr);
    approximatedPoints.clear();
    iter->Approximate(path, 0.5f, approximatedPoints);
    // 验证返回的点数据
    count = approximatedPoints.size();
    EXPECT_EQ(count % 3, 0); // 每个点包含3个值
    for (uint32_t i = 0; i < count; i += 3) {
        scalar fraction = approximatedPoints[i];
        scalar x = approximatedPoints[i + 1];
        scalar y = approximatedPoints[i + 2];
        // 打印拟合结果
        printf("Fraction: %f, X: %f, Y: %f\n", fraction, x, y);
        // 验证 fraction 在 [0, 1] 范围内
        EXPECT_GE(fraction, 0.0f);
        EXPECT_LE(fraction, 1.0f);
    }
    EXPECT_EQ(count, 15);

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS