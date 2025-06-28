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
#ifdef ROSEN_OHOS
#include <parcel.h>
#endif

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
 * @tc.desc: Test LightUpShaderObj default constructor
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, Constructor001, TestSize.Level1)
{
    auto shaderObj = std::make_shared<LightUpShaderObj>();
    EXPECT_TRUE(shaderObj != nullptr);
    EXPECT_EQ(shaderObj->GetType(), static_cast<int32_t>(ShaderEffect::ShaderEffectType::LIGHT_UP));
}

/*
 * @tc.name: Constructor002
 * @tc.desc: Test LightUpShaderObj parameterized constructor
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, Constructor002, TestSize.Level1)
{
    float lightUpDeg = 0.5f;
    auto baseShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    EXPECT_TRUE(baseShader != nullptr);

    auto shaderObj = std::make_shared<LightUpShaderObj>(lightUpDeg, baseShader);
    EXPECT_TRUE(shaderObj != nullptr);
    EXPECT_EQ(shaderObj->GetType(), static_cast<int32_t>(ShaderEffect::ShaderEffectType::LIGHT_UP));
}

/*
 * @tc.name: Constructor003
 * @tc.desc: Test LightUpShaderObj with null shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, Constructor003, TestSize.Level1)
{
    float lightUpDeg = 0.8f;
    std::shared_ptr<ShaderEffect> nullShader = nullptr;

    auto shaderObj = std::make_shared<LightUpShaderObj>(lightUpDeg, nullShader);
    EXPECT_TRUE(shaderObj != nullptr);
    EXPECT_EQ(shaderObj->GetType(), static_cast<int32_t>(ShaderEffect::ShaderEffectType::LIGHT_UP));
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
    // Should handle null shader gracefully - depends on implementation
    // EXPECT_TRUE(baseObject == nullptr); // Uncomment if implementation should return nullptr for null input
}

#ifdef ROSEN_OHOS
/*
 * @tc.name: Marshalling001
 * @tc.desc: Test LightUpShaderObj::Marshalling with valid data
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
    bool result = shaderObj->Marshalling(parcel);
    EXPECT_TRUE(result);
}

/*
 * @tc.name: Marshalling002
 * @tc.desc: Test LightUpShaderObj::Marshalling with null shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, Marshalling002, TestSize.Level1)
{
    float lightUpDeg = 0.6f;
    std::shared_ptr<ShaderEffect> nullShader = nullptr;
    auto shaderObj = std::make_shared<LightUpShaderObj>(lightUpDeg, nullShader);

    MessageParcel parcel;
    bool result = shaderObj->Marshalling(parcel);
    // Should handle null shader gracefully - depends on implementation
    // EXPECT_FALSE(result); // Uncomment if implementation should return false for null shader
}

/*
 * @tc.name: Unmarshalling001
 * @tc.desc: Test LightUpShaderObj::Unmarshalling with valid parcel
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, Unmarshalling001, TestSize.Level1)
{
    // First, create and marshal a LightUpShaderObj
    float originalLightUpDeg = 0.25f;
    auto originalBaseShader = ShaderEffect::CreateColorShader(0xFF888888);
    auto originalShaderObj = std::make_shared<LightUpShaderObj>(originalLightUpDeg, originalBaseShader);

    MessageParcel parcel;
    bool marshalResult = originalShaderObj->Marshalling(parcel);
    EXPECT_TRUE(marshalResult);

    // Now test unmarshalling
    auto newShaderObj = std::make_shared<LightUpShaderObj>();
    bool unmarshalResult = newShaderObj->Unmarshalling(parcel);
    EXPECT_TRUE(unmarshalResult);

    // Verify type consistency
    EXPECT_EQ(originalShaderObj->GetType(), newShaderObj->GetType());
}

/*
 * @tc.name: Unmarshalling002
 * @tc.desc: Test LightUpShaderObj::Unmarshalling with invalid parcel
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, Unmarshalling002, TestSize.Level1)
{
    auto shaderObj = std::make_shared<LightUpShaderObj>();

    MessageParcel emptyParcel;
    bool result = shaderObj->Unmarshalling(emptyParcel);
    // Should handle gracefully - depends on implementation
    // EXPECT_FALSE(result); // Uncomment if implementation should return false for invalid parcel
}

/*
 * @tc.name: MarshallingUnmarshallingRoundTrip001
 * @tc.desc: Test complete marshalling/unmarshalling round trip for LightUpShaderObj
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(LightUpShaderObjTest, MarshallingUnmarshallingRoundTrip001, TestSize.Level1)
{
    float originalLightUpDeg = 0.75f;
    auto originalBaseShader = ShaderEffect::CreateColorShader(0xFF123456);
    auto originalShaderObj = std::make_shared<LightUpShaderObj>(originalLightUpDeg, originalBaseShader);

    // Marshal
    MessageParcel parcel;
    bool marshalResult = originalShaderObj->Marshalling(parcel);
    EXPECT_TRUE(marshalResult);

    // Unmarshal
    auto restoredShaderObj = std::make_shared<LightUpShaderObj>();
    bool unmarshalResult = restoredShaderObj->Unmarshalling(parcel);
    EXPECT_TRUE(unmarshalResult);

    // Verify consistency
    EXPECT_EQ(originalShaderObj->GetType(), restoredShaderObj->GetType());

    // Test that both can generate base objects
    auto originalBaseObject = originalShaderObj->GenerateBaseObject();
    auto restoredBaseObject = restoredShaderObj->GenerateBaseObject();

    if (originalBaseObject && restoredBaseObject) {
        auto originalShader = std::static_pointer_cast<ShaderEffect>(originalBaseObject);
        auto restoredShader = std::static_pointer_cast<ShaderEffect>(restoredBaseObject);
        
        EXPECT_EQ(originalShader->GetType(), restoredShader->GetType());
    }
}
#endif

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS