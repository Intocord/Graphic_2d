/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "common/rs_vector4.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class Vector4Test : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void Vector4Test::SetUpTestCase() {}
void Vector4Test::TearDownTestCase() {}
void Vector4Test::SetUp() {}
void Vector4Test::TearDown() {}

/**
 * @tc.name: DotTest001
 * @tc.desc: test results of Dot
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, DotTest001, TestSize.Level1)
{
    Vector4 vector(1.f, 1.f, 1.f, 1.f); // for test
    Vector4 vectorNew(1.f, 2.f, 2.f, 1.f); // for test
    float sum = vector.Dot(vectorNew);
    EXPECT_TRUE(sum != 1.f);
}

/**
 * @tc.name: NormalizedTest001
 * @tc.desc: test results of Normalized
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, NormalizedTest001, TestSize.Level1)
{
    Vector4 vector(1.f, 2.f, 2.f, 1.f); // for test
    vector.Normalized();
    EXPECT_TRUE(vector.data_[0] == 1.f);
}

/**
 * @tc.name: GetLengthTest001
 * @tc.desc: test results of GetLength
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, GetLengthTest001, TestSize.Level1)
{
    Vector4 vector(1.f, 1.f, 1.f, 1.f); // for test
    float res = vector.GetLength();
    EXPECT_TRUE(res == 2.f);
}

/**
 * @tc.name: GetSqrLengthTest001
 * @tc.desc: test results of GetSqrLength
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, GetSqrLengthTest001, TestSize.Level1)
{
    Vector4 vector(1.f, 1.f, 1.f, 1.f); // for test
    float sum = vector.GetSqrLength();
    EXPECT_TRUE(sum == 4.f);
}

/**
 * @tc.name: IdentityTest001
 * @tc.desc: test results of Identity
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, IdentityTest001, TestSize.Level1)
{
    Vector4 vector(1.f, 1.f, 1.f, 1.f); // for test
    vector.Identity();
    EXPECT_TRUE(vector.data_[0] == 0.f);
}

/**
 * @tc.name: NormalizeTest001
 * @tc.desc: test results of Normalize
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, NormalizeTest001, TestSize.Level1)
{
    Vector4 vector(1.f, 1.f, 1.f, 1.f); // for test
    float res = vector.Normalize();
    EXPECT_TRUE(res == 2.f);
}

/**
 * @tc.name: IsIdentityTest001
 * @tc.desc: test results of IsIdentity
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, IsIdentityTest001, TestSize.Level1)
{
    Vector4 vector(0.f, 0.f, 0.f, 1.f); // for test
    EXPECT_TRUE(vector.IsIdentity());
}

/**
 * @tc.name: IsInfiniteTest001
 * @tc.desc: test results of IsInfinite
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, IsInfiniteTest001, TestSize.Level1)
{
    double num = 3.1415926; // for test
    Vector4d vector(num, num, num, num); // for test
    vector.data_[0] = std::numeric_limits<double>::infinity();
    EXPECT_TRUE(vector.IsInfinite());
}

/**
 * @tc.name: SetValuesTest001
 * @tc.desc: test results of SetValues
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, SetValuesTest001, TestSize.Level1)
{
    Vector4 vector(0.f, 0.f, 0.f, 0.f); // for test
    vector.SetValues(1.f, 1.f, 1.f, 1.f);
    EXPECT_TRUE(vector.data_[0] == 1.f);
}

/**
 * @tc.name: IsZeroTest001
 * @tc.desc: test results of IsZero
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, IsZeroTest001, TestSize.Level1)
{
    Vector4 vector(0.f, 0.f, 0.f, 0.f); // for test
    EXPECT_TRUE(vector.IsZero());
}

/**
 * @tc.name: SizeTest001
 * @tc.desc: test results of Size
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(Vector4Test, SizeTest001, TestSize.Level1)
{
    Vector4 vector(1.f, 0.f, 0.f, 0.f); // for test
    EXPECT_EQ(vector.Size(), 4);
}

/**
 * @tc.name: SetZeroTest001
 * @tc.desc: test results of SetZero
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, SetZeroTest001, TestSize.Level1)
{
    Vector4 vector(1.f, 0.f, 0.f, 0.f); // for test
    vector.SetZero();
    EXPECT_TRUE(vector.data_[0] == 0.f);
}

/**
 * @tc.name: MinusTest002
 * @tc.desc: test results of operator-
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, MinusTest002, TestSize.Level1)
{
    Vector4 vector(1.f, 0.f, 0.f, 0.f); // for test
    EXPECT_TRUE((-vector).data_[0] == -1.f);
}

/**
 * @tc.name: MinusTest001
 * @tc.desc: test results of operator-
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, MinusTest001, TestSize.Level1)
{
    Vector4 vector(1.f, 0.f, 0.f, 0.f); // for test
    Vector4 vectorNew(1.f, 2.f, 2.f, 1.f); // for test
    Vector4 vectorRes = vector - vectorNew;
    EXPECT_TRUE(vectorRes.data_[0] == 0.f);
}

/**
 * @tc.name: DivideTest001
 * @tc.desc: test results of operator/
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, DivideTest001, TestSize.Level1)
{
    Vector4 vector(4.f, 2.f, 0.f, 0.f); // for test
    Vector4 vectorRes = vector / 2.f;
    EXPECT_TRUE(vectorRes.data_[0] == 2.f);
}

/**
 * @tc.name: AddTest001
 * @tc.desc: test results of operator+
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, AddTest001, TestSize.Level1)
{
    Vector4 vector(1.f, 0.f, 0.f, 0.f); // for test
    Vector4 vectorNew(1.f, 2.f, 2.f, 1.f); // for test
    Vector4 vectorRes = vector + vectorNew;
    EXPECT_TRUE(vectorRes.data_[0] == 2.f);
}

/**
 * @tc.name: MultiplyTest002
 * @tc.desc: test results of operator*
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, MultiplyTest002, TestSize.Level1)
{
    Vector4 vector(4.f, 2.f, 0.f, 0.f); // for test
    Vector4 vectorNew(1.f, 2.f, 2.f, 1.f); // for test
    Vector4 vectorRes = vector * vectorNew;
    EXPECT_TRUE(vectorRes.data_[0] == 4.f);
}

/**
 * @tc.name: MultiplyTest001
 * @tc.desc: test results of operator*
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, MultiplyTest001, TestSize.Level1)
{
    Vector4 vector(4.f, 2.f, 0.f, 0.f); // for test
    Vector4 vectorRes = vector * 2.f;
    EXPECT_TRUE(vectorRes.data_[0] == 8.f);
}

/**
 * @tc.name: EqualTest001
 * @tc.desc: test results of operator=
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, EqualTest001, TestSize.Level1)
{
    Vector4 vector(4.f, 2.f, 0.f, 0.f); // for test
    Vector4 vectorNew(1.f, 2.f, 2.f, 1.f); // for test
    vector = vectorNew;
    EXPECT_TRUE(vector.data_[0] == 1.f);
}

/**
 * @tc.name: MultiplyEqualTest001
 * @tc.desc: test results of operator*=
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, MultiplyEqualTest001, TestSize.Level1)
{
    Vector4 vector(4.f, 2.f, 0.f, 0.f); // for test
    Vector4 vectorNew(1.f, 2.f, 2.f, 1.f); // for test
    vector *= vectorNew;
    EXPECT_TRUE(vector.data_[0] == 4.f);
}

/**
 * @tc.name: UnEqualTest001
 * @tc.desc: test results of operator!=
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, UnEqualTest001, TestSize.Level1)
{
    Vector4 vector(1.f, 4.f, 2.f, 1.f); // for test
    Vector4 vectorNew(1.f, 2.f, 2.f, 1.f); // for test
    EXPECT_TRUE(vector != vectorNew);
}

/**
 * @tc.name: EqualTest002
 * @tc.desc: test results of operator==
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, EqualTest002, TestSize.Level1)
{
    Vector4 vector(1.f, 2.f, 2.f, 1.f); // for test
    Vector4 vectorNew(1.f, 2.f, 2.f, 1.f); // for test
    EXPECT_TRUE(vector == vectorNew);
}

/**
 * @tc.name: BracketsTest001
 * @tc.desc: test results of operator[]
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, BracketsTest001, TestSize.Level1)
{
    Vector4 vector(1.f, 4.f, 2.f, 1.f); // for test
    vector.data_[1] += 1.f;
    EXPECT_TRUE(vector.data_[1] == 5.f);
}

/**
 * @tc.name: IsNearEqualTest001
 * @tc.desc: test results of IsNearEqual
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, IsNearEqualTest001, TestSize.Level1)
{
    Vector4 vector(1.f, 4.f, 2.f, 1.f); // for test
    Vector4 vectorNew(1.f, 2.f, 2.f, 1.f); // for test
    EXPECT_TRUE(vector.IsNearEqual(vectorNew, 3.f));
}

/**
 * @tc.name: GetDataTest001
 * @tc.desc: test results of GetData
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, GetDataTest001, TestSize.Level1)
{
    Vector4 vector(1.f, 4.f, 2.f, 1.f); // for test
    vector.GetData();
    EXPECT_TRUE(vector.data_[1] != 2.f);
}

/**
 * @tc.name: BracketsTest002
 * @tc.desc: test results of operator[]
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, BracketsTest002, TestSize.Level1)
{
    const Vector4 vector(1.f, 4.f, 2.f, 1.f); // for test
    EXPECT_TRUE(vector.data_[0] == 1.f);
}

/**
 * @tc.name: SubTest001
 * @tc.desc: test results of Sub
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, SubTest001, TestSize.Level1)
{
    Vector4 vector(1.f, 4.f, 2.f, 1.f); // for test
    Vector4 vectorNew(1.f, 2.f, 2.f, 1.f); // for test
    vector.Sub(vectorNew);
    EXPECT_TRUE(vector.data_[0] == 0.f);
}

/**
 * @tc.name: ScaleTest001
 * @tc.desc: test results of Scale
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, ScaleTest001, TestSize.Level1)
{
    Vector4 vector(1.f, 4.f, 2.f, 1.f); // for test
    vector.Scale(2.f);
    EXPECT_TRUE(vector.data_[0] == 2.f);
}

/**
 * @tc.name: MultiplyTest003
 * @tc.desc: test results of Multiply
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, MultiplyTest003, TestSize.Level1)
{
    Vector4 vector(1.f, 4.f, 2.f, 1.f); // for test
    Vector4 vectorNew(1.f, 2.f, 2.f, 1.f); // for test
    vector.Multiply(vectorNew);
    EXPECT_TRUE(vector.data_[0] == 1.f);
}

/**
 * @tc.name: AddTest002
 * @tc.desc: test results of Add
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, AddTest002, TestSize.Level1)
{
    Vector4 vector(1.f, 4.f, 2.f, 1.f); // for test
    Vector4 vectorNew(1.f, 2.f, 2.f, 1.f); // for test
    vector.Add(vectorNew);
    EXPECT_TRUE(vector.data_[0] == 2.f);
}

/**
 * @tc.name: AbsoluteTest001
 * @tc.desc: test results of Absolute
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, AbsoluteTest001, TestSize.Level1)
{
    Vector4 vector(1.f, -4.f, 2.f, 1.f); // for test
    vector.Absolute();
    EXPECT_TRUE(vector.data_[1] == 4.f);
}

/**
 * @tc.name: NegateTest001
 * @tc.desc: test results of Negate
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, NegateTest001, TestSize.Level1)
{
    Vector4 vector(1.f, 4.f, 2.f, 1.f); // for test
    vector.Negate();
    EXPECT_TRUE(vector.data_[0] == -1.f);
}

/**
 * @tc.name: MaxTest001
 * @tc.desc: test results of Max
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, MaxTest001, TestSize.Level1)
{
    Vector4 a(1.f, 2.f, 2.f, 1.f); // for test
    Vector4 b(1.f, 1.f, 1.f, 1.f); // for test
    Vector4 result(2.f, 1.f, 2.f, 1.f); // for test
    Vector4<float>::Max(a, b, result);
    EXPECT_TRUE(result.data_[1] == 2.f);
}

/**
 * @tc.name: MixTest001
 * @tc.desc: test results of Mix
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, MixTest001, TestSize.Level1)
{
    Vector4 min(1.f, 1.f, 2.f, 1.f); // for test
    Vector4 max(1.f, 2.f, 1.f, 1.f); // for test
    Vector4 result(2.f, 1.f, 2.f, 1.f); // for test
    Vector4<float>::Mix(min, max, 2.f, result);
    EXPECT_TRUE(result.data_[1] == 3.f);
}

/**
 * @tc.name: MinTest001
 * @tc.desc: test results of Min
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector4Test, MinTest001, TestSize.Level1)
{
    Vector4 a(1.f, 2.f, 2.f, 1.f); // for test
    Vector4 b(1.f, 1.f, 1.f, 1.f); // for test
    Vector4 result(2.f, 1.f, 2.f, 1.f); // for test
    Vector4<float>::Min(a, b, result);
    EXPECT_TRUE(result.data_[1] == 1.f);
}
} // namespace OHOS::Rosen