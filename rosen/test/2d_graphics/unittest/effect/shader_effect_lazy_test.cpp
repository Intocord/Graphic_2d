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
#include "effect/light_up_shader_obj.h"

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
 * @tc.name: CreateLightUp001
 * @tc.desc: Test ShaderEffectLazy::CreateLightUp with valid parameters
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderEffectLazyTest, CreateLightUp001, TestSize.Level1)
{
    float lightUpDeg = 0.5f;
    auto baseShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    EXPECT_TRUE(baseShader != nullptr);

    auto lazyShader = ShaderEffectLazy::CreateLightUp(lightUpDeg, baseShader);
    EXPECT_TRUE(lazyShader != nullptr);
    EXPECT_TRUE(lazyShader->IsLazy());
    EXPECT_EQ(lazyShader->GetType(), ShaderEffect::ShaderEffectType::LIGHT_UP);
}

/*
 * @tc.name: CreateLightUp002
 * @tc.desc: Test ShaderEffectLazy::CreateLightUp with null shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderEffectLazyTest, CreateLightUp002, TestSize.Level1)
{
    float lightUpDeg = 0.8f;
    std::shared_ptr<ShaderEffect> nullShader = nullptr;

    auto lazyShader = ShaderEffectLazy::CreateLightUp(lightUpDeg, nullShader);
    EXPECT_TRUE(lazyShader == nullptr);
}

/*
 * @tc.name: CreateFromShaderEffectObj001
 * @tc.desc: Test ShaderEffectLazy::CreateFromShaderEffectObj with LightUpShaderObj
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderEffectLazyTest, CreateFromShaderEffectObj001, TestSize.Level1)
{
    float lightUpDeg = 0.3f;
    auto baseShader = ShaderEffect::CreateColorShader(0xFF00FF00);
    auto shaderObj = std::make_shared<LightUpShaderObj>(lightUpDeg, baseShader);

    auto lazyShader = ShaderEffectLazy::CreateFromShaderEffectObj(shaderObj);
    EXPECT_TRUE(lazyShader != nullptr);
    EXPECT_TRUE(lazyShader->IsLazy());
    EXPECT_EQ(lazyShader->GetType(), ShaderEffect::ShaderEffectType::LIGHT_UP);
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
    float lightUpDeg = 0.7f;
    auto baseShader = ShaderEffect::CreateColorShader(0xFFFF0000);
    auto lazyShader = ShaderEffectLazy::CreateLightUp(lightUpDeg, baseShader);
    EXPECT_TRUE(lazyShader != nullptr);

    auto materializedShader = lazyShader->Materialize();
    EXPECT_TRUE(materializedShader != nullptr);
    EXPECT_FALSE(materializedShader->IsLazy());
    EXPECT_EQ(materializedShader->GetType(), ShaderEffect::ShaderEffectType::LIGHT_UP);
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
    float lightUpDeg = 0.4f;
    auto baseShader = ShaderEffect::CreateColorShader(0xFF888888);
    auto lazyShader = ShaderEffectLazy::CreateLightUp(lightUpDeg, baseShader);
    EXPECT_TRUE(lazyShader != nullptr);

    auto shaderObj = lazyShader->GetShaderEffectObj();
    EXPECT_TRUE(shaderObj != nullptr);
    EXPECT_EQ(shaderObj->GetType(), static_cast<int32_t>(ShaderEffect::ShaderEffectType::LIGHT_UP));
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
    float lightUpDeg = 0.6f;
    auto baseShader = ShaderEffect::CreateColorShader(0xFF123456);
    auto lazyShader = ShaderEffectLazy::CreateLightUp(lightUpDeg, baseShader);
    EXPECT_TRUE(lazyShader != nullptr);

    // Test defensive Serialize - should return nullptr
    auto serializedData = lazyShader->Serialize();
    EXPECT_TRUE(serializedData == nullptr);

    // Test defensive Deserialize - should return false
    auto dummyData = std::make_shared<Data>();
    bool deserializeResult = lazyShader->Deserialize(dummyData);
    EXPECT_FALSE(deserializeResult);
}

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS