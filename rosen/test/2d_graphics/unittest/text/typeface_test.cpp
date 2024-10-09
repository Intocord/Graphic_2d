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

#include <cstddef>

#include "gtest/gtest.h"
#include "typeface_resource.h"

#include "text/typeface.h"
#include "utils/memory_stream.h"

using namespace testing;
using namespace testing::ext;

#define HB_TAG(c1, c2, c3, c4)                                                                      \
    ((((uint32_t)(c1)&0xFF) << 24) | (((uint32_t)(c2)&0xFF) << 16) | (((uint32_t)(c3)&0xFF) << 8) | \
        ((uint32_t)(c4)&0xFF))

namespace OHOS {
namespace Rosen {
namespace Drawing {
class TypefaceTest : public testing::Test {
protected:
    static std::shared_ptr<Typeface> CreateTypeface();
};

std::shared_ptr<Typeface> TypefaceTest::CreateTypeface()
{
    auto stream = std::make_unique<MemoryStream>(roboto_regular_ttf, roboto_regular_ttf_len);
    auto typeface = Typeface::MakeFromStream(std::move(stream));
    return typeface;
}

/**
 * @tc.name: MakeFromStream001
 * @tc.desc: Test MakeFromStream
 * @tc.type: FUNC
 * @tc.require:I91EDT
 */
HWTEST_F(TypefaceTest, MakeFromStream001, TestSize.Level1)
{
    auto stream = std::make_unique<MemoryStream>(roboto_regular_ttf, roboto_regular_ttf_len);
    ASSERT_NE(stream, nullptr);
    auto typeface = Typeface::MakeFromStream(std::move(stream));
    ASSERT_NE(typeface, nullptr);
    EXPECT_EQ(typeface->GetFamilyName(), "Roboto");
}

/**
 * @tc.name: MakeFromName001
 * @tc.desc: Test MakeFromName
 * @tc.type: FUNC
 * @tc.require:I91EDT
 */
HWTEST_F(TypefaceTest, MakeFromName001, TestSize.Level1)
{
    FontStyle style;
    std::string familyName = "Arial";
    auto typeface = Typeface::MakeFromName(familyName.c_str(), style);
    ASSERT_NE(typeface, nullptr);
    EXPECT_EQ(typeface->GetFamilyName(), "HarmonyOS-Sans");
}

/**
 * @tc.name: MakeClone001
 * @tc.desc: Test MakeClone
 * @tc.type: FUNC
 * @tc.require:I91EDT
 */
HWTEST_F(TypefaceTest, MakeClone001, TestSize.Level1)
{
    auto stream = std::make_unique<MemoryStream>(roboto_regular_ttf, roboto_regular_ttf_len);
    ASSERT_NE(stream, nullptr);
    auto typeface = Typeface::MakeFromStream(std::move(stream));
    ASSERT_NE(typeface, nullptr);
    FontArguments arg;
    auto clonedTypeface = typeface->MakeClone(arg);
    ASSERT_NE(clonedTypeface, nullptr);
    EXPECT_EQ(clonedTypeface->GetHash(), typeface->GetHash());
}

/**
 * @tc.name: GetTableSize001
 * @tc.desc: Test GetTableSize
 * @tc.type: FUNC
 * @tc.require:I91EDT
 */
HWTEST_F(TypefaceTest, GetTableSize001, TestSize.Level1)
{
    auto typeface = CreateTypeface();
    ASSERT_NE(typeface, nullptr);
    // 'cmap' table size is 4678
    EXPECT_EQ(typeface->GetTableSize(HB_TAG('c', 'm', 'a', 'p')), 4678);
}

/**
 * @tc.name: Serialize001
 * @tc.desc: Test Serialize
 * @tc.type: FUNC
 * @tc.require:I91EDT
 */
HWTEST_F(TypefaceTest, Serialize001, TestSize.Level1)
{
    auto typeface = CreateTypeface();
    ASSERT_NE(typeface, nullptr);
    auto serialized = typeface->Serialize();
    ASSERT_NE(serialized, nullptr);
    EXPECT_EQ(serialized->GetSize(), typeface->GetSize());
}

/**
 * @tc.name: Deserialize001
 * @tc.desc: Test Deserialize
 * @tc.type: FUNC
 * @tc.require:I91EDT
 */
HWTEST_F(TypefaceTest, Deserialize001, TestSize.Level1)
{
    auto typeface = CreateTypeface();
    ASSERT_NE(typeface, nullptr);
    auto serialized = typeface->Serialize();
    ASSERT_NE(serialized, nullptr);
    auto deserialized = Typeface::Deserialize(serialized->GetData(), serialized->GetSize());
    ASSERT_NE(deserialized, nullptr);
    EXPECT_EQ(deserialized->GetFamilyName(), "Roboto");
}

/**
 * @tc.name: NullTests001
 * @tc.desc: Test nullptr
 * @tc.type: FUNC
 * @tc.require:I91EDT
 */
HWTEST_F(TypefaceTest, NullTests001, TestSize.Level1)
{
    auto typeface = std::make_shared<Typeface>(nullptr);
    ASSERT_NE(typeface, nullptr);
    EXPECT_EQ(typeface->GetFamilyName(), "");
    EXPECT_EQ(typeface->GetTableSize(0), 0);
    EXPECT_EQ(typeface->GetTableData(0, 0, 0, nullptr), 0);
    EXPECT_EQ(typeface->GetItalic(), false);
    EXPECT_EQ(typeface->GetUniqueID(), 0);
    EXPECT_EQ(typeface->Serialize(), nullptr);
    char data[10] = { 0 };
    EXPECT_EQ(Typeface::Deserialize(data, 10), nullptr);
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS