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

#include "effect/blend_shader_obj.h"
#include "effect/shader_effect.h"
#include "effect/shader_effect_lazy.h"
#ifdef ROSEN_OHOS
#include <parcel.h>
#include <message_parcel.h>
#include "utils/object_helper.h"
#endif
#include "transaction/rs_marshalling_helper.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Rosen;

namespace OHOS {
namespace Rosen {
namespace Drawing {
class BlendShaderObjTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void BlendShaderObjTest::SetUpTestCase() 
{
#ifdef ROSEN_OHOS
    // Register DATA_CALLBACKS for Marshalling/Unmarshalling tests
    RSMarshallingHelper::RegisterDataCallbacks();
#endif
}
void BlendShaderObjTest::TearDownTestCase() {}
void BlendShaderObjTest::SetUp() {}
void BlendShaderObjTest::TearDown() {}

/*
 * @tc.name: Constructor001
 * @tc.desc: Test BlendShaderObj CreateForUnmarshalling
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlendShaderObjTest, Constructor001, TestSize.Level1)
{
    auto shaderObj = BlendShaderObj::CreateForUnmarshalling();
    EXPECT_TRUE(shaderObj != nullptr);
    EXPECT_EQ(shaderObj->GetType(), static_cast<int32_t>(Drawing::Object::ObjectType::SHADER_EFFECT));
    EXPECT_EQ(shaderObj->GetSubType(), static_cast<int32_t>(ShaderEffect::ShaderEffectType::BLEND));
}

/*
 * @tc.name: Constructor002
 * @tc.desc: Test BlendShaderObj parameterized constructor with valid shaders
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlendShaderObjTest, Constructor002, TestSize.Level1)
{
    auto dstShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    auto srcShader = ShaderEffect::CreateColorShader(0xFF00FF00);
    BlendMode mode = BlendMode::SRC_OVER;
    
    auto shaderObj = std::make_shared<BlendShaderObj>(dstShader, srcShader, mode);
    EXPECT_TRUE(shaderObj != nullptr);
    EXPECT_EQ(shaderObj->GetType(), static_cast<int32_t>(Drawing::Object::ObjectType::SHADER_EFFECT));
    EXPECT_EQ(shaderObj->GetSubType(), static_cast<int32_t>(ShaderEffect::ShaderEffectType::BLEND));
}

/*
 * @tc.name: Constructor003
 * @tc.desc: Test BlendShaderObj with null shaders
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlendShaderObjTest, Constructor003, TestSize.Level1)
{
    std::shared_ptr<ShaderEffect> nullDst = nullptr;
    auto srcShader = ShaderEffect::CreateColorShader(0xFFFF0000);
    BlendMode mode = BlendMode::MULTIPLY;

    auto shaderObj = std::make_shared<BlendShaderObj>(nullDst, srcShader, mode);
    EXPECT_TRUE(shaderObj != nullptr);
    EXPECT_EQ(shaderObj->GetType(), static_cast<int32_t>(Drawing::Object::ObjectType::SHADER_EFFECT));
    EXPECT_EQ(shaderObj->GetSubType(), static_cast<int32_t>(ShaderEffect::ShaderEffectType::BLEND));
}

/*
 * @tc.name: GenerateBaseObject001
 * @tc.desc: Test BlendShaderObj::GenerateBaseObject with valid shaders
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlendShaderObjTest, GenerateBaseObject001, TestSize.Level1)
{
    auto dstShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    auto srcShader = ShaderEffect::CreateColorShader(0xFF00FF00);
    BlendMode mode = BlendMode::OVERLAY;

    auto shaderObj = std::make_shared<BlendShaderObj>(dstShader, srcShader, mode);
    auto baseObject = shaderObj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);

    // Try to cast to ShaderEffect
    auto generatedShader = std::static_pointer_cast<ShaderEffect>(baseObject);
    EXPECT_TRUE(generatedShader != nullptr);
    if (generatedShader) {
        EXPECT_EQ(generatedShader->GetType(), ShaderEffect::ShaderEffectType::BLEND);
        EXPECT_FALSE(generatedShader->IsLazy());
    }
}

/*
 * @tc.name: GenerateBaseObject002
 * @tc.desc: Test BlendShaderObj::GenerateBaseObject with null dst shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlendShaderObjTest, GenerateBaseObject002, TestSize.Level1)
{
    std::shared_ptr<ShaderEffect> nullDst = nullptr;
    auto srcShader = ShaderEffect::CreateColorShader(0xFFFF0000);
    BlendMode mode = BlendMode::SCREEN;

    auto shaderObj = std::make_shared<BlendShaderObj>(nullDst, srcShader, mode);
    auto baseObject = shaderObj->GenerateBaseObject();
    EXPECT_TRUE(baseObject == nullptr); // Should return nullptr for null dst
}

/*
 * @tc.name: GenerateBaseObject003
 * @tc.desc: Test BlendShaderObj::GenerateBaseObject with null src shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlendShaderObjTest, GenerateBaseObject003, TestSize.Level1)
{
    auto dstShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    std::shared_ptr<ShaderEffect> nullSrc = nullptr;
    BlendMode mode = BlendMode::DARKEN;

    auto shaderObj = std::make_shared<BlendShaderObj>(dstShader, nullSrc, mode);
    auto baseObject = shaderObj->GenerateBaseObject();
    EXPECT_TRUE(baseObject == nullptr); // Should return nullptr for null src
}

/*
 * @tc.name: GenerateBaseObject004
 * @tc.desc: Test BlendShaderObj::GenerateBaseObject with different blend modes
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlendShaderObjTest, GenerateBaseObject004, TestSize.Level1)
{
    auto dstShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    auto srcShader = ShaderEffect::CreateColorShader(0xFF00FF00);

    // Test different blend modes
    std::vector<BlendMode> blendModes = {
        BlendMode::SRC_OVER,
        BlendMode::MULTIPLY,
        BlendMode::SCREEN,
        BlendMode::OVERLAY,
        BlendMode::DARKEN,
        BlendMode::LIGHTEN
    };

    for (const auto& mode : blendModes) {
        auto shaderObj = std::make_shared<BlendShaderObj>(dstShader, srcShader, mode);
        auto baseObject = shaderObj->GenerateBaseObject();
        EXPECT_TRUE(baseObject != nullptr);

        auto generatedShader = std::static_pointer_cast<ShaderEffect>(baseObject);
        EXPECT_TRUE(generatedShader != nullptr);
        if (generatedShader) {
            EXPECT_EQ(generatedShader->GetType(), ShaderEffect::ShaderEffectType::BLEND);
        }
    }
}

#ifdef ROSEN_OHOS
/*
 * @tc.name: Marshalling001
 * @tc.desc: Test BlendShaderObj::Marshalling with valid non-Lazy shaders
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlendShaderObjTest, Marshalling001, TestSize.Level1)
{
    ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return RSMarshallingHelper::Marshalling(parcel, data);
        });

    auto dstShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    auto srcShader = ShaderEffect::CreateColorShader(0xFF00FF00);
    BlendMode mode = BlendMode::MULTIPLY;

    auto shaderObj = std::make_shared<BlendShaderObj>(dstShader, srcShader, mode);

    MessageParcel parcel;
    bool result = shaderObj->Marshalling(parcel);
    EXPECT_TRUE(result); // Should succeed with registered DataMarshallingCallback

    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
}

/*
 * @tc.name: Marshalling002
 * @tc.desc: Test BlendShaderObj::Marshalling with null dst shader (failure case)
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlendShaderObjTest, Marshalling002, TestSize.Level1)
{
    std::shared_ptr<ShaderEffect> nullDst = nullptr;
    auto srcShader = ShaderEffect::CreateColorShader(0xFF00FF00);
    BlendMode mode = BlendMode::SCREEN;

    auto shaderObj = std::make_shared<BlendShaderObj>(nullDst, srcShader, mode);

    MessageParcel parcel;
    bool result = shaderObj->Marshalling(parcel);
    EXPECT_FALSE(result); // Should fail when dst shader is null
}

/*
 * @tc.name: Marshalling003
 * @tc.desc: Test BlendShaderObj::Marshalling with null src shader (failure case)
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlendShaderObjTest, Marshalling003, TestSize.Level1)
{
    auto dstShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    std::shared_ptr<ShaderEffect> nullSrc = nullptr;
    BlendMode mode = BlendMode::OVERLAY;

    auto shaderObj = std::make_shared<BlendShaderObj>(dstShader, nullSrc, mode);

    MessageParcel parcel;
    bool result = shaderObj->Marshalling(parcel);
    EXPECT_FALSE(result); // Should fail when src shader is null
}

/*
 * @tc.name: Unmarshalling001
 * @tc.desc: Test BlendShaderObj::Unmarshalling with non-Lazy shader data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlendShaderObjTest, Unmarshalling001, TestSize.Level1)
{
    MessageParcel parcel;

    // Write test data to parcel for non-Lazy shaders
    parcel.WriteInt32(static_cast<int32_t>(BlendMode::DARKEN)); // blendMode
    parcel.WriteBool(false); // isDstLazy = false
    parcel.WriteBool(false); // isSrcLazy = false

    auto shaderObj = BlendShaderObj::CreateForUnmarshalling();
    EXPECT_TRUE(shaderObj != nullptr);

    bool result = shaderObj->Unmarshalling(parcel);
    // May fail due to missing DataUnmarshallingCallback, but test the code path
    EXPECT_FALSE(result); // Expected to fail without proper callback registration
}

/*
 * @tc.name: Unmarshalling002
 * @tc.desc: Test BlendShaderObj::Unmarshalling with Lazy shader data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlendShaderObjTest, Unmarshalling002, TestSize.Level1)
{
    MessageParcel parcel;

    // Write test data to parcel for Lazy shaders
    parcel.WriteInt32(static_cast<int32_t>(BlendMode::LIGHTEN)); // blendMode
    parcel.WriteBool(true); // isDstLazy = true
    parcel.WriteInt32(static_cast<int32_t>(Drawing::Object::ObjectType::SHADER_EFFECT));
    parcel.WriteInt32(static_cast<int32_t>(ShaderEffect::ShaderEffectType::LIGHT_UP));
    parcel.WriteBool(true); // isSrcLazy = true
    parcel.WriteInt32(static_cast<int32_t>(Drawing::Object::ObjectType::SHADER_EFFECT));
    parcel.WriteInt32(static_cast<int32_t>(ShaderEffect::ShaderEffectType::LIGHT_UP));

    auto shaderObj = BlendShaderObj::CreateForUnmarshalling();
    EXPECT_TRUE(shaderObj != nullptr);

    bool result = shaderObj->Unmarshalling(parcel);
    // May fail due to missing nested object creation, but test the code path
    EXPECT_FALSE(result); // Expected to fail without proper object creation
}
#endif

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS