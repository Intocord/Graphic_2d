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

#include "utils/vertices.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace Drawing {
class VerticesTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void VerticesTest::SetUpTestCase() {}
void VerticesTest::TearDownTestCase() {}
void VerticesTest::SetUp() {}
void VerticesTest::TearDown() {}

/**
 * @tc.name: MakeCopy001
 * @tc.desc:
 * @tc.type: FUNC
 * @tc.require:AR000GGNV3
 * @tc.author:
 */
HWTEST_F(VerticesTest, MakeCopy001, TestSize.Level1)
{
    int vertCounts = 4; // 4 means vertices count for test
    int indexCount = 6; // 6 means index count for test
    Vertices::Builder builder(VertexMode::TRIANGLES_VERTEXMODE, vertCounts, indexCount, 1);
    ASSERT_TRUE(builder.IsValid());
    Vertices ver;
    Vertices ver1 = Vertices(nullptr);
    bool ret = ver.MakeCopy(VertexMode::TRIANGLES_VERTEXMODE, vertCounts,
        builder.Positions(), builder.TexCoords(), builder.Colors(),
        indexCount, builder.Indices());
    ASSERT_TRUE(ret);
    ret = ver1.MakeCopy(VertexMode::TRIANGLES_VERTEXMODE, vertCounts,
        builder.Positions(), builder.TexCoords(), builder.Colors(),
        indexCount, builder.Indices());
    ASSERT_FALSE(ret);
}

/**
 * @tc.name: MakeCopy002
 * @tc.desc:
 * @tc.type: FUNC
 * @tc.require:AR000GGNV3
 * @tc.author:
 */
HWTEST_F(VerticesTest, MakeCopy002, TestSize.Level1)
{
    int vertCounts = 4; // 4 means vertices count for test
    int indexCount = 6; // 6 means index count for test
    Vertices::Builder builder(VertexMode::TRIANGLES_VERTEXMODE, vertCounts, indexCount, 1);
    ASSERT_TRUE(builder.IsValid());
    Vertices ver;
    Vertices ver1 = Vertices(nullptr);
    bool ret = ver.MakeCopy(VertexMode::TRIANGLES_VERTEXMODE, vertCounts,
        builder.Positions(), builder.TexCoords(), builder.Colors());
    ASSERT_TRUE(ret);
    ret = ver1.MakeCopy(VertexMode::TRIANGLES_VERTEXMODE, vertCounts,
        builder.Positions(), builder.TexCoords(), builder.Colors());
    ASSERT_FALSE(ret);
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS