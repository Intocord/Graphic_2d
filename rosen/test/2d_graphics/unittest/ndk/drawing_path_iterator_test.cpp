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

#include "gtest/gtest.h"

#include "drawing_error_code.h"
#include "drawing_path.h"
#include "drawing_path_iterator.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace Drawing {
class NativeDrawingPathIteratorTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void NativeDrawingPathIteratorTest::SetUpTestCase() {}
void NativeDrawingPathIteratorTest::TearDownTestCase() {}
void NativeDrawingPathIteratorTest::SetUp() {}
void NativeDrawingPathIteratorTest::TearDown() {}

/*
 * @tc.name: NativeDrawingPathIteratorTest_pathiterator001
 * @tc.desc: test for create drawing_pathiterator.
 * @tc.type: FUNC
 * @tc.require: IB0SY6
 */
HWTEST_F(NativeDrawingPathIteratorTest, NativeDrawingPathIteratorTest_pathiterator001, TestSize.Level1)
{
    OH_Drawing_PathIterator* iter = OH_Drawing_PathIteratorCreate();
    EXPECT_NE(iter, nullptr);
    OH_Drawing_PathIteratorDestroy(iter);
}

/*
 * @tc.name: NativeDrawingPathIteratorTest_pathiterator002
 * @tc.desc: test for create drawing_pathiterator with path.
 * @tc.type: FUNC
 * @tc.require: IB0SY6
 */
HWTEST_F(NativeDrawingPathIteratorTest, NativeDrawingPathIteratorTest_pathiterator002, TestSize.Level1)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    EXPECT_NE(path, nullptr);
    OH_Drawing_PathIterator* iter = OH_Drawing_PathIteratorCreateWithPath(path);
    EXPECT_NE(iter, nullptr);
    OH_Drawing_PathIteratorDestroy(iter);
    OH_Drawing_PathDestroy(path);
}

/*
 * @tc.name: NativeDrawingPathIteratorTest_pathiterator003
 * @tc.desc: test for next func.
 * @tc.type: FUNC
 * @tc.require: IB0SY6
 */
HWTEST_F(NativeDrawingPathIteratorTest, NativeDrawingPathIteratorTest_pathiterator003, TestSize.Level1)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(path, 20, 20);
    OH_Drawing_PathMoveTo(path, -1, 21.5);
    OH_Drawing_PathIterator* iter = OH_Drawing_PathIteratorCreateWithPath(path);
    OH_Drawing_Point2D points[4] = { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } };
    OH_Drawing_PathIteratorVerb verb;
    OH_Drawing_PathIteratorNext(iter, points, 4, &verb);
    EXPECT_EQ(verb, PATHITERATOR_VERB_MOVE);
}

/*
 * @tc.name: NativeDrawingPathIteratorTest_pathiterator004
 * @tc.desc: test for peek func.
 * @tc.type: FUNC
 * @tc.require: IB0SY6
 */
HWTEST_F(NativeDrawingPathIteratorTest, NativeDrawingPathIteratorTest_pathiterator004, TestSize.Level1)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(path, 20, 20);
    OH_Drawing_PathMoveTo(path, -1, 21.5);
    OH_Drawing_PathIterator* iter = OH_Drawing_PathIteratorCreateWithPath(path);
    OH_Drawing_PathIteratorVerb verb;
    OH_Drawing_PathIteratorPeek(iter, &verb);
    EXPECT_EQ(verb, PATHITERATOR_VERB_MOVE);
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS