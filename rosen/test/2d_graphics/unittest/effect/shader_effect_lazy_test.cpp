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

#include "effect/shader_effect.h"
#include "effect/shader_effect_lazy.h"
#include "effect/blend_shader_obj.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace Drawing {
class ShaderEffectLazyTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void ShaderEffectLazyTest::SetUpTestCase() {}
void ShaderEffectLazyTest::TearDownTestCase() {}
void ShaderEffectLazyTest::SetUp() {}
void ShaderEffectLazyTest::TearDown() {}

/*
 * @tc.name: CreateBlendShader001_v2
 * @tc.desc: Test ShaderEffectLazy::CreateBlendShader with valid parameters
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderEffectLazyTest, CreateBlendShader001_v2, TestSize.Level1)
{
    auto baseShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    auto srcShader = ShaderEffect::CreateColorShader(0xFF00FF00);
    EXPECT_TRUE(baseShader != nullptr);
    EXPECT_TRUE(srcShader != nullptr);

    auto lazyShader = ShaderEffectLazy::CreateBlendShader(baseShader, srcShader, BlendMode::SRC_OVER);
    EXPECT_TRUE(lazyShader != nullptr);
    EXPECT_TRUE(lazyShader->IsLazy());
    EXPECT_EQ(lazyShader->GetType(), ShaderEffect::ShaderEffectType::LAZY_SHADER);

    // Get ShaderEffectObj and verify subType
    auto shaderEffectObj = lazyShader->GetShaderEffectObj();
    EXPECT_TRUE(shaderEffectObj != nullptr);
    EXPECT_EQ(shaderEffectObj->GetType(), static_cast<int32_t>(Object::ObjectType::SHADER_EFFECT));
    EXPECT_EQ(shaderEffectObj->GetSubType(), static_cast<int32_t>(ShaderEffect::ShaderEffectType::BLEND));
}

/*
 * @tc.name: CreateBlendShader002_v2
 * @tc.desc: Test ShaderEffectLazy::CreateBlendShader with null shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderEffectLazyTest, CreateBlendShader002_v2, TestSize.Level1)
{
    auto baseShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    std::shared_ptr<ShaderEffect> nullShader = nullptr;

    auto lazyShader = ShaderEffectLazy::CreateBlendShader(baseShader, nullShader, BlendMode::SRC_OVER);
    EXPECT_TRUE(lazyShader == nullptr);
}

/*
 * @tc.name: CreateFromShaderEffectObj001
 * @tc.desc: Test ShaderEffectLazy::CreateFromShaderEffectObj with BlendShaderObj
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderEffectLazyTest, CreateFromShaderEffectObj001, TestSize.Level1)
{
    auto dstShader = ShaderEffect::CreateColorShader(0xFF00FF00);
    auto srcShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    auto shaderObj = BlendShaderObj::Create(dstShader, srcShader, BlendMode::SRC_OVER);

    auto lazyShader = ShaderEffectLazy::CreateFromShaderEffectObj(shaderObj);
    EXPECT_TRUE(lazyShader != nullptr);
    EXPECT_TRUE(lazyShader->IsLazy());
    EXPECT_EQ(lazyShader->GetType(), ShaderEffect::ShaderEffectType::LAZY_SHADER);
}

/*
 * @tc.name: CreateFromShaderEffectObj002
 * @tc.desc: Test ShaderEffectLazy::CreateFromShaderEffectObj with null object
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderEffectLazyTest, CreateFromShaderEffectObj002, TestSize.Level1)
{
    std::shared_ptr<ShaderEffectObj> nullObj = nullptr;

    auto lazyShader = ShaderEffectLazy::CreateFromShaderEffectObj(nullObj);
    EXPECT_TRUE(lazyShader == nullptr);
}

/*
 * @tc.name: Materialize001
 * @tc.desc: Test ShaderEffectLazy::Materialize functionality
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderEffectLazyTest, Materialize001, TestSize.Level1)
{
    auto dstShader = ShaderEffect::CreateColorShader(0xFFFF0000);
    auto srcShader = ShaderEffect::CreateColorShader(0xFF00FF00);
    auto lazyShader = ShaderEffectLazy::CreateBlendShader(dstShader, srcShader, BlendMode::SRC_OVER);
    EXPECT_TRUE(lazyShader != nullptr);

    auto materializedShader = lazyShader->Materialize();
    EXPECT_TRUE(materializedShader != nullptr);
    EXPECT_FALSE(materializedShader->IsLazy());
    EXPECT_EQ(materializedShader->GetType(), ShaderEffect::ShaderEffectType::BLEND);
}

/*
 * @tc.name: GetShaderEffectObj001
 * @tc.desc: Test ShaderEffectLazy::GetShaderEffectObj functionality
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderEffectLazyTest, GetShaderEffectObj001, TestSize.Level1)
{
    auto dstShader = ShaderEffect::CreateColorShader(0xFF888888);
    auto srcShader = ShaderEffect::CreateColorShader(0xFF444444);
    auto lazyShader = ShaderEffectLazy::CreateBlendShader(dstShader, srcShader, BlendMode::SRC_OVER);
    EXPECT_TRUE(lazyShader != nullptr);

    auto shaderObj = lazyShader->GetShaderEffectObj();
    EXPECT_TRUE(shaderObj != nullptr);
    EXPECT_EQ(shaderObj->GetType(), static_cast<int32_t>(Object::ObjectType::SHADER_EFFECT));
}

/*
 * @tc.name: CreateBlendShader001
 * @tc.desc: Test ShaderEffectLazy::CreateBlendShader with valid shaders
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderEffectLazyTest, CreateBlendShader001, TestSize.Level1)
{
    auto dstShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    auto srcShader = ShaderEffect::CreateColorShader(0xFF00FF00);
    EXPECT_TRUE(dstShader != nullptr);
    EXPECT_TRUE(srcShader != nullptr);

    auto lazyBlendShader = ShaderEffectLazy::CreateBlendShader(dstShader, srcShader, BlendMode::SRC_OVER);
    EXPECT_TRUE(lazyBlendShader != nullptr);

    // Verify it's a Lazy shader with correct type
    EXPECT_TRUE(lazyBlendShader->IsLazy());
    EXPECT_EQ(lazyBlendShader->GetType(), ShaderEffect::ShaderEffectType::LAZY_SHADER);

    // Verify the underlying object
    auto shaderObj = lazyBlendShader->GetShaderEffectObj();
    EXPECT_TRUE(shaderObj != nullptr);
    EXPECT_EQ(shaderObj->GetType(), static_cast<int32_t>(Object::ObjectType::SHADER_EFFECT));
    EXPECT_EQ(shaderObj->GetSubType(), static_cast<int32_t>(ShaderEffect::ShaderEffectType::BLEND));
}

/*
 * @tc.name: CreateBlendShader002
 * @tc.desc: Test ShaderEffectLazy::CreateBlendShader with null dst shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderEffectLazyTest, CreateBlendShader002, TestSize.Level1)
{
    std::shared_ptr<ShaderEffect> nullDst = nullptr;
    auto srcShader = ShaderEffect::CreateColorShader(0xFF00FF00);

    auto lazyBlendShader = ShaderEffectLazy::CreateBlendShader(nullDst, srcShader, BlendMode::MULTIPLY);
    EXPECT_TRUE(lazyBlendShader == nullptr); // Should return nullptr for null dst
}

/*
 * @tc.name: CreateBlendShader003
 * @tc.desc: Test ShaderEffectLazy::CreateBlendShader with null src shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderEffectLazyTest, CreateBlendShader003, TestSize.Level1)
{
    auto dstShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    std::shared_ptr<ShaderEffect> nullSrc = nullptr;

    auto lazyBlendShader = ShaderEffectLazy::CreateBlendShader(dstShader, nullSrc, BlendMode::SCREEN);
    EXPECT_TRUE(lazyBlendShader == nullptr); // Should return nullptr for null src
}

/*
 * @tc.name: CreateBlendShader004
 * @tc.desc: Test ShaderEffectLazy::CreateBlendShader with Lazy shaders as input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderEffectLazyTest, CreateBlendShader004, TestSize.Level1)
{
    // Create Lazy shaders as input
    auto baseShader1 = ShaderEffect::CreateColorShader(0xFF0000FF);
    auto baseShader2 = ShaderEffect::CreateColorShader(0xFF00FF00);
    auto lazyDst = ShaderEffectLazy::CreateBlendShader(baseShader1, baseShader1, BlendMode::SRC_OVER);
    auto lazySrc = ShaderEffectLazy::CreateBlendShader(baseShader2, baseShader2, BlendMode::SRC_OVER);

    EXPECT_TRUE(lazyDst != nullptr);
    EXPECT_TRUE(lazySrc != nullptr);
    EXPECT_TRUE(lazyDst->IsLazy());
    EXPECT_TRUE(lazySrc->IsLazy());

    // CreateBlendShader should accept Lazy shaders as input
    auto lazyBlendShader = ShaderEffectLazy::CreateBlendShader(lazyDst, lazySrc, BlendMode::OVERLAY);
    EXPECT_TRUE(lazyBlendShader != nullptr);
    EXPECT_TRUE(lazyBlendShader->IsLazy());
    EXPECT_EQ(lazyBlendShader->GetType(), ShaderEffect::ShaderEffectType::LAZY_SHADER);

    // Get ShaderEffectObj and verify subType
    auto shaderEffectObj = lazyBlendShader->GetShaderEffectObj();
    EXPECT_TRUE(shaderEffectObj != nullptr);
    EXPECT_EQ(shaderEffectObj->GetType(), static_cast<int32_t>(Object::ObjectType::SHADER_EFFECT));
    EXPECT_EQ(shaderEffectObj->GetSubType(), static_cast<int32_t>(ShaderEffect::ShaderEffectType::BLEND));
}

/*
 * @tc.name: SerializeDeserialize001
 * @tc.desc: Test ShaderEffectLazy defensive Serialize/Deserialize methods
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderEffectLazyTest, SerializeDeserialize001, TestSize.Level1)
{
    auto dstShader = ShaderEffect::CreateColorShader(0xFF123456);
    auto srcShader = ShaderEffect::CreateColorShader(0xFF654321);
    auto lazyShader = ShaderEffectLazy::CreateBlendShader(dstShader, srcShader, BlendMode::SRC_OVER);
    EXPECT_TRUE(lazyShader != nullptr);

    // Test defensive Serialize - should return nullptr
    auto serializedData = lazyShader->Serialize();
    EXPECT_TRUE(serializedData == nullptr);

    // Test defensive Deserialize - should return false
    auto dummyData = std::make_shared<Data>();
    bool deserializeResult = lazyShader->Deserialize(dummyData);
    EXPECT_FALSE(deserializeResult);
}

/*
 * @tc.name: MaterializeWithEmptyShader001
 * @tc.desc: Test ShaderEffectLazy::Materialize with empty underlying shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ShaderEffectLazyTest, MaterializeWithEmptyShader001, TestSize.Level1)
{
    // Create a mock ShaderEffectObj that returns empty shader
    class MockShaderEffectObj : public ShaderEffectObj {
    public:
        MockShaderEffectObj() : ShaderEffectObj(static_cast<int32_t>(ShaderEffect::ShaderEffectType::COLOR_SHADER)) {}

        std::shared_ptr<void> GenerateBaseObject() override
        {
            // Return a shader that will have empty Serialize data
            class MockShaderEffect : public ShaderEffect {
            public:
                MockShaderEffect() : ShaderEffect(ShaderEffectType::COLOR_SHADER) {}
                std::shared_ptr<Data> Serialize() const override
                {
                    return nullptr; // Simulate failed serialization
                }
            };
            return std::static_pointer_cast<void>(std::make_shared<MockShaderEffect>());
        }

#ifdef ROSEN_OHOS
        bool Marshalling(Parcel& parcel) override { return true; }
        bool Unmarshalling(Parcel& parcel, bool& isValid, int32_t depth) override { isValid = true; return true; }
#endif
    };

    auto mockObj = std::make_shared<MockShaderEffectObj>();
    auto lazyShader = ShaderEffectLazy::CreateFromShaderEffectObj(mockObj);
    EXPECT_NE(lazyShader, nullptr);

    // Materialize should succeed even with empty underlying shader
    auto materializedShader = lazyShader->Materialize();
    EXPECT_NE(materializedShader, nullptr);
    EXPECT_EQ(materializedShader->GetType(), ShaderEffect::ShaderEffectType::COLOR_SHADER);
}

/*
 * @tc.name: LazyContainingException001
 * @tc.desc: Test Lazy shader containing exception NoLazy shader scenarios
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ShaderEffectLazyTest, LazyContainingException001, TestSize.Level1)
{
    // Create shaders that may fail during creation/serialization
    auto baseShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    auto blendShader = ShaderEffect::CreateColorShader(0xFF00FF00);

    // Create lazy shader with these base shaders
    auto lazyShader = ShaderEffectLazy::CreateBlendShader(baseShader, blendShader, BlendMode::SRC_OVER);
    EXPECT_NE(lazyShader, nullptr);
    EXPECT_TRUE(lazyShader->IsLazy());

    // Test materialization - should handle potential exceptions gracefully
    auto materializedShader = lazyShader->Materialize();
    EXPECT_NE(materializedShader, nullptr);
    EXPECT_FALSE(materializedShader->IsLazy());
    EXPECT_EQ(materializedShader->GetType(), ShaderEffect::ShaderEffectType::BLEND);

    // Test that materialized shader can be used normally
    auto secondMaterialization = lazyShader->Materialize();
    EXPECT_NE(secondMaterialization, nullptr);
    EXPECT_EQ(secondMaterialization->GetType(), materializedShader->GetType());
}

/*
 * @tc.name: LazyShaderMarshallingWithEmptyData001
 * @tc.desc: Test lazy shader marshalling when containing empty data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ShaderEffectLazyTest, LazyShaderMarshallingWithEmptyData001, TestSize.Level1)
{
#ifdef ROSEN_OHOS
    // Create a mock ShaderEffectObj that simulates marshalling failure
    class MockFailingShaderEffectObj : public ShaderEffectObj {
    public:
        MockFailingShaderEffectObj()
            : ShaderEffectObj(static_cast<int32_t>(ShaderEffect::ShaderEffectType::COLOR_SHADER)) {}

        std::shared_ptr<void> GenerateBaseObject() override {
            return std::static_pointer_cast<void>(ShaderEffect::CreateColorShader(0xFF0000FF));
        }

        bool Marshalling(Parcel& parcel) override {
            // Simulate marshalling failure scenarios
            return false;
        }

        bool Unmarshalling(Parcel& parcel, bool& isValid, int32_t depth) override {
            isValid = true;
            return true;
        }
    };

    auto mockObj = std::make_shared<MockFailingShaderEffectObj>();
    auto lazyShader = ShaderEffectLazy::CreateFromShaderEffectObj(mockObj);
    EXPECT_NE(lazyShader, nullptr);

    // Even if underlying object marshalling fails, lazy wrapper should handle gracefully
    Parcel parcel;

    // The lazy shader should still attempt marshalling
    // Actual behavior depends on implementation - this tests defensive programming
    EXPECT_TRUE(lazyShader != nullptr);
    EXPECT_TRUE(lazyShader->IsLazy());

    // Test that the lazy shader can still materialize despite marshalling issues
    auto materializedShader = lazyShader->Materialize();
    EXPECT_NE(materializedShader, nullptr);
#endif
}

/*
 * @tc.name: UnmarshallingReadTypeFailure001
 * @tc.desc: Test ShaderEffectLazy::Unmarshalling with parcel.ReadInt32(type) failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ShaderEffectLazyTest, UnmarshallingReadTypeFailure001, TestSize.Level1)
{
#ifdef ROSEN_OHOS
    // Create an empty Parcel - ReadInt32 will fail due to no data
    Parcel emptyParcel;
    bool isValid = true;
    auto result = ShaderEffectLazy::Unmarshalling(emptyParcel, isValid, 0);
    EXPECT_EQ(result, nullptr);
#endif
}

/*
 * @tc.name: UnmarshallingReadSubTypeFailure001
 * @tc.desc: Test ShaderEffectLazy::Unmarshalling with parcel.ReadInt32(subType) failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ShaderEffectLazyTest, UnmarshallingReadSubTypeFailure001, TestSize.Level1)
{
#ifdef ROSEN_OHOS
    // Create a Parcel with only one int32 - first ReadInt32 succeeds, second fails
    Parcel parcel;
    parcel.WriteInt32(static_cast<int32_t>(Object::ObjectType::SHADER_EFFECT));
    // No second int32 written, so second ReadInt32 will fail
    bool isValid = true;
    auto result = ShaderEffectLazy::Unmarshalling(parcel, isValid, 0);
    EXPECT_EQ(result, nullptr);
#endif
}

/*
 * @tc.name: UnmarshallingCreateFromShaderEffectObjFailure001
 * @tc.desc: Test ShaderEffectLazy::Unmarshalling with CreateFromShaderEffectObj failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ShaderEffectLazyTest, UnmarshallingCreateFromShaderEffectObjFailure001, TestSize.Level1)
{
#ifdef ROSEN_OHOS
    // Since we can't easily mock ObjectHelper to make it return null object,
    // we'll test the CreateFromShaderEffectObj failure directly
    std::shared_ptr<ShaderEffectObj> nullObj = nullptr;
    auto result = ShaderEffectLazy::CreateFromShaderEffectObj(nullObj);
    EXPECT_EQ(result, nullptr);
#endif
}

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS