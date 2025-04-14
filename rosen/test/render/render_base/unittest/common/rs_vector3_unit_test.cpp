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

#include "common/rs_vector3.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class Vector3Test : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void Vector3Test::SetUpTestCase() {}
void Vector3Test::TearDownTestCase() {}
void Vector3Test::SetUp() {}
void Vector3Test::TearDown() {}

/**
 * @tc.name: DotTest001
 * @tc.desc: test results of Dot
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, DotTest001, TestSize.Level1)
{
    Vector3 vector(1.f, 1.f, 1.f); // for test
    Vector3 vectorNew(1.f, 2.f, 2.f); // for test
    float sum = vector.Dot(vectorNew);
    EXPECT_TRUE(sum != 1.f);
}

/**
 * @tc.name: NormalizedTest001
 * @tc.desc: test results of Normalized
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, NormalizedTest001, TestSize.Level1)
{
    Vector3 vector(1.f, 2.f, 2.f); // for test
    vector.Normalized();
    EXPECT_TRUE(vector.data_[0] == 1.f);
}

/**
 * @tc.name: GetSqrLengthTest001
 * @tc.desc: test results of GetSqrLength
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, GetSqrLengthTest001, TestSize.Level1)
{
    Vector3 vector(1.f, 2.f, 2.f); // for test
    float res = vector.GetSqrLength();
    EXPECT_TRUE(res == 9.f);
}

/**
 * @tc.name: CrossTest001
 * @tc.desc: test results of Cross
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, CrossTest001, TestSize.Level1)
{
    Vector3 vector(1.f, 1.f, 1.f); // for test
    Vector3 vectorNew(1.f, 2.f, 2.f); // for test
    Vector3 rCross = vector.Cross(vectorNew);
    EXPECT_TRUE(rCross.data_[0] == 0.f);
}

/**
 * @tc.name: SetZeroTest001
 * @tc.desc: test results of SetZero
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, SetZeroTest001, TestSize.Level1)
{
    Vector3 vector(1.f, 2.f, 2.f); // for test
    vector.SetZero();
    EXPECT_TRUE(vector.data_[0] == 0.f);
}

/**
 * @tc.name: GetLengthTest001
 * @tc.desc: test results of GetLength
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, GetLengthTest001, TestSize.Level1)
{
    Vector3 vector(1.f, 2.f, 2.f); // for test
    float res = vector.GetLength();
    EXPECT_TRUE(res == 3.f);
}

/**
 * @tc.name: NormalizeTest001
 * @tc.desc: test results of Normalize
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, NormalizeTest001, TestSize.Level1)
{
    Vector3 vector(1.f, 2.f, 2.f); // for test
    float res = vector.Normalize();
    EXPECT_TRUE(res == 3.f);
}

/**
 * @tc.name: SetValuesTest001
 * @tc.desc: test results of SetValues
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, SetValuesTest001, TestSize.Level1)
{
    Vector3 vector(1.f, 2.f, 2.f); // for test
    vector.SetValues(2.f, 0.f, 0.f);
    EXPECT_TRUE(vector.data_[0] == 2.f);
}

/**
 * @tc.name: MultiplyEqualTest002
 * @tc.desc: test results of operator*=
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, MultiplyEqualTest002, TestSize.Level1)
{
    Vector3 vector(1.f, 1.f, 1.f); // for test
    vector *= 2.f;
    EXPECT_TRUE(vector.data_[1] == 2.f);
}

/**
 * @tc.name: MultiplyEqualTest001
 * @tc.desc: test results of operator*=
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, MultiplyEqualTest001, TestSize.Level1)
{
    Vector3 vector(1.f, 1.f, 1.f); // for test
    Vector3 vectorNew(1.f, 2.f, 2.f); // for test
    vector *= vectorNew;
    EXPECT_TRUE(vector.data_[1] == 2.f);
}

/**
 * @tc.name: AddTest001
 * @tc.desc: test results of operator+
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, AddTest001, TestSize.Level1)
{
    Vector3 vector(1.f, 1.f, 1.f); // for test
    Vector3 vectorNew(1.f, 2.f, 2.f); // for test
    Vector3 VectorRes = vector + vectorNew;
    EXPECT_TRUE(VectorRes.data_[1] == 3.f);
}

/**
 * @tc.name: MultiplyTest001
 * @tc.desc: test results of operator*
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, MultiplyTest001, TestSize.Level1)
{
    Vector3 vector(1.f, 1.f, 1.f); // for test
    Vector3 VectorNew = vector * 2.f;
    EXPECT_TRUE(VectorNew.data_[1] == 2.f);
}

/**
 * @tc.name: EqualTest001
 * @tc.desc: test results of operator=
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, EqualTest001, TestSize.Level1)
{
    Vector3 vector(1.f, 1.f, 1.f); // for test
    Vector3 vectorNew(1.f, 2.f, 2.f); // for test
    vector = vectorNew;
    EXPECT_TRUE(vector.data_[1] == 2.f);
}

/**
 * @tc.name: AddEqualTest001
 * @tc.desc: test results of operator+=
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, AddEqualTest001, TestSize.Level1)
{
    Vector3 vector(1.f, 1.f, 1.f); // for test
    Vector3 vectorNew(1.f, 2.f, 2.f); // for test
    vector += vectorNew;
    EXPECT_TRUE(vector.data_[0] == 2.f);
}

/**
 * @tc.name: BracketsTest001
 * @tc.desc: test results of operator[]
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, BracketsTest001, TestSize.Level1)
{
    Vector3 vector(1.f, 1.f, 1.f); // for test
    vector.data_[1] += 1.f;
    EXPECT_TRUE(vector.data_[1] == 2.f);
}

/**
 * @tc.name: MinusTest001
 * @tc.desc: test results of operator-
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, MinusTest001, TestSize.Level1)
{
    Vector3 vector(1.f, 1.f, 1.f); // for test
    Vector3 vectorNew(1.f, 2.f, 2.f); // for test
    Vector3 vectorRes = vector - vectorNew;
    EXPECT_TRUE(vectorRes.data_[0] == 0.f);
}

/**
 * @tc.name: EqualTest002
 * @tc.desc: test results of operator==
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, EqualTest002, TestSize.Level1)
{
    Vector3 vector(1.f, 1.f, 1.f); // for test
    Vector3 vectorNew(1.f, 1.f, 1.f); // for test
    EXPECT_TRUE(vector == vectorNew);
}

/**
 * @tc.name: GetDataTest001
 * @tc.desc: test results of GetData
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, GetDataTest001, TestSize.Level1)
{
    Vector3 vector(1.f, 1.f, 1.f); // for test
    vector.GetData();
    EXPECT_TRUE(vector.data_[1] != 2.f);
}

/**
 * @tc.name: BracketsTest002
 * @tc.desc: test results of operator[]
 * @tc.type: FUNC
 * @tc.require: issueIBEYVL
 */
HWTEST_F(Vector3Test, BracketsTest002, TestSize.Level1)
{
    const Vector3 vector(1.f, 1.f, 1.f); // for test
    EXPECT_TRUE(vector.data_[1] == 1.f);
}
} // namespace OHOS::Rosen