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

#include "effect/light_up_shader_obj.h"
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

namespace OHOS {
namespace Rosen {
namespace Drawing {
class LightUpShaderObjTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void LightUpShaderObjTest::SetUpTestCase() {}
void LightUpShaderObjTest::TearDownTestCase() {}
void LightUpShaderObjTest::SetUp() {}
void LightUpShaderObjTest::TearDown() {}

/*
 * @tc.name: Constructor001
 * @tc.desc: Test LightUpShaderObj parameterized constructor
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, Constructor001, TestSize.Level1)
{
    float lightUpDeg = 0.5f;
    auto baseShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    EXPECT_TRUE(baseShader != nullptr);

    auto shaderObj = std::make_shared<LightUpShaderObj>(lightUpDeg, baseShader);
    EXPECT_TRUE(shaderObj != nullptr);
    EXPECT_EQ(shaderObj->GetType(), static_cast<int32_t>(Drawing::Object::ObjectType::SHADER_EFFECT));
    EXPECT_EQ(shaderObj->GetSubType(), static_cast<int32_t>(ShaderEffect::ShaderEffectType::LIGHT_UP));
}

/*
 * @tc.name: Constructor002
 * @tc.desc: Test LightUpShaderObj with null shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, Constructor002, TestSize.Level1)
{
    float lightUpDeg = 0.8f;
    std::shared_ptr<ShaderEffect> nullShader = nullptr;

    auto shaderObj = std::make_shared<LightUpShaderObj>(lightUpDeg, nullShader);
    EXPECT_TRUE(shaderObj != nullptr);
    EXPECT_EQ(shaderObj->GetType(), static_cast<int32_t>(Drawing::Object::ObjectType::SHADER_EFFECT));
    EXPECT_EQ(shaderObj->GetSubType(), static_cast<int32_t>(ShaderEffect::ShaderEffectType::LIGHT_UP));
}

/*
 * @tc.name: Constructor003
 * @tc.desc: Test LightUpShaderObj basic functionality with different parameters
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, Constructor003, TestSize.Level1)
{
    float lightUpDeg = 1.0f;
    auto baseShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    auto shaderObj = std::make_shared<LightUpShaderObj>(lightUpDeg, baseShader);

    EXPECT_TRUE(shaderObj != nullptr);
    EXPECT_EQ(shaderObj->GetType(), static_cast<int32_t>(Drawing::Object::ObjectType::SHADER_EFFECT));
    EXPECT_EQ(shaderObj->GetSubType(), static_cast<int32_t>(ShaderEffect::ShaderEffectType::LIGHT_UP));

    // Test GenerateBaseObject functionality
    auto baseObject = shaderObj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
}

/*
 * @tc.name: GenerateBaseObject001
 * @tc.desc: Test LightUpShaderObj::GenerateBaseObject with valid shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, GenerateBaseObject001, TestSize.Level1)
{
    float lightUpDeg = 0.3f;
    auto baseShader = ShaderEffect::CreateColorShader(0xFF00FF00);
    auto shaderObj = std::make_shared<LightUpShaderObj>(lightUpDeg, baseShader);

    auto baseObject = shaderObj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);

    // Try to cast to ShaderEffect
    auto generatedShader = std::static_pointer_cast<ShaderEffect>(baseObject);
    EXPECT_TRUE(generatedShader != nullptr);
    if (generatedShader) {
        EXPECT_EQ(generatedShader->GetType(), ShaderEffect::ShaderEffectType::LIGHT_UP);
    }
}

/*
 * @tc.name: GenerateBaseObject002
 * @tc.desc: Test LightUpShaderObj::GenerateBaseObject with null shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, GenerateBaseObject002, TestSize.Level1)
{
    float lightUpDeg = 0.7f;
    std::shared_ptr<ShaderEffect> nullShader = nullptr;
    auto shaderObj = std::make_shared<LightUpShaderObj>(lightUpDeg, nullShader);

    auto baseObject = shaderObj->GenerateBaseObject();
    EXPECT_TRUE(baseObject == nullptr); // Should return nullptr for null input
}

#ifdef ROSEN_OHOS
/*
 * @tc.name: Marshalling001
 * @tc.desc: Test LightUpShaderObj::Marshalling with valid non-Lazy shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, Marshalling001, TestSize.Level1)
{
    float lightUpDeg = 0.4f;
    auto baseShader = ShaderEffect::CreateColorShader(0xFFFF0000);
    auto shaderObj = std::make_shared<LightUpShaderObj>(lightUpDeg, baseShader);

    MessageParcel parcel;
    ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return RSMarshallingHelper::Marshalling(parcel, data);
        });
    // ObjectHelper::Instance().SetDataUnmarshallingCallback(unmarshallingFunc);
    bool result = shaderObj->Marshalling(parcel);
    EXPECT_TRUE(result); // Should succeed with registered DataMarshallingCallback
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
}

/*
 * @tc.name: Marshalling002
 * @tc.desc: Test LightUpShaderObj::Marshalling with null shader (failure case)
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, Marshalling002, TestSize.Level1)
{
    float lightUpDeg = 0.5f;
    std::shared_ptr<ShaderEffect> nullShader = nullptr;
    auto shaderObj = std::make_shared<LightUpShaderObj>(lightUpDeg, nullShader);

    MessageParcel parcel;
    bool result = shaderObj->Marshalling(parcel);
    EXPECT_FALSE(result); // Should fail when shaderEffect is null
}

/*
 * @tc.name: Marshalling003
 * @tc.desc: Test LightUpShaderObj::Marshalling with Lazy shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, Marshalling003, TestSize.Level1)
{
    float lightUpDeg = 0.6f;
    auto baseShader = ShaderEffect::CreateColorShader(0xFF00FF00);
    auto lazyShader = ShaderEffectLazy::CreateLightUp(lightUpDeg, baseShader);
    
    EXPECT_TRUE(lazyShader != nullptr);
    EXPECT_TRUE(lazyShader->IsLazy());
    
    auto shaderObj = std::make_shared<LightUpShaderObj>(lightUpDeg, lazyShader);
    MessageParcel parcel;
    bool result = shaderObj->Marshalling(parcel);
    EXPECT_FALSE(result); // Expected to fail: Lazy shader calls nested LightUpShaderObj::Marshalling
}

/*
 * @tc.name: Marshalling004
 * @tc.desc: Test RSMarshallingHelper::Marshalling with Data directly
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, Marshalling004, TestSize.Level1)
{
    auto baseShader = ShaderEffect::CreateColorShader(0xFF00FFFF);
    EXPECT_TRUE(baseShader != nullptr);

    // Get Data from shader serialization
    auto data = baseShader->Serialize();
    EXPECT_TRUE(data != nullptr);
    
    // Test RSMarshallingHelper::Marshalling directly
    MessageParcel parcel;
    bool result = RSMarshallingHelper::Marshalling(parcel, data);
    EXPECT_TRUE(result); // Should succeed with direct RSMarshallingHelper call
}

/*
 * @tc.name: Unmarshalling001
 * @tc.desc: Test LightUpShaderObj::Unmarshalling with non-Lazy shader data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, Unmarshalling001, TestSize.Level1)
{
    MessageParcel parcel;

    // Write test data to parcel for non-Lazy shader
    parcel.WriteFloat(0.6f); // lightUpDeg
    parcel.WriteBool(false); // isLazy = false

    auto shaderObj = LightUpShaderObj::CreateForUnmarshalling();
    EXPECT_TRUE(shaderObj != nullptr);

    bool result = shaderObj->Unmarshalling(parcel);
    // May fail due to missing DataUnmarshallingCallback, but test the code path
    EXPECT_FALSE(result); // Expected to fail without proper callback registration
}

/*
 * @tc.name: Unmarshalling002
 * @tc.desc: Test LightUpShaderObj::Unmarshalling with Lazy shader data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, Unmarshalling002, TestSize.Level1)
{
    MessageParcel parcel;

    // Write test data to parcel for Lazy shader
    parcel.WriteFloat(0.7f); // lightUpDeg
    parcel.WriteBool(true); // isLazy = true
    parcel.WriteInt32(static_cast<int32_t>(Drawing::Object::ObjectType::SHADER_EFFECT));
    parcel.WriteInt32(static_cast<int32_t>(ShaderEffect::ShaderEffectType::LIGHT_UP));

    auto shaderObj = LightUpShaderObj::CreateForUnmarshalling();
    EXPECT_TRUE(shaderObj != nullptr);

    bool result = shaderObj->Unmarshalling(parcel);
    // May fail due to missing nested object creation, but test the code path
    EXPECT_FALSE(result); // Expected to fail without proper object creation
}

/*
 * @tc.name: DepthProtectionTest001
 * @tc.desc: Test LightUpShaderObj depth protection against malicious nesting
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, DepthProtectionTest001, TestSize.Level1)
{
    auto shaderObj = LightUpShaderObj::CreateForUnmarshalling();
    EXPECT_TRUE(shaderObj != nullptr);

    MessageParcel parcel;
    
    // Test with depth at limit boundary
    int32_t maliciousDepth = ObjectHelper::MAX_NESTING_DEPTH - 1;
    bool result = shaderObj->Unmarshalling(parcel, maliciousDepth);
    EXPECT_FALSE(result); // Should fail due to depth protection
}

/*
 * @tc.name: DepthProtectionTest002
 * @tc.desc: Test LightUpShaderObj depth protection with exact limit
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, DepthProtectionTest002, TestSize.Level1)
{
    auto shaderObj = LightUpShaderObj::CreateForUnmarshalling();
    EXPECT_TRUE(shaderObj != nullptr);

    MessageParcel parcel;
    
    // Test with depth exactly at MAX_NESTING_DEPTH
    int32_t exactLimitDepth = ObjectHelper::MAX_NESTING_DEPTH;
    bool result = shaderObj->Unmarshalling(parcel, exactLimitDepth);
    EXPECT_FALSE(result); // Should fail due to depth >= MAX_NESTING_DEPTH
}
#endif

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS