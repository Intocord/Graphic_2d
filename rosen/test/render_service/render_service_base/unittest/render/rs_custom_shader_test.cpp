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
#include "render/rs_custom_shader.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class RSCustomShaderTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSCustomShaderTest::SetUpTestCase() {}
void RSCustomShaderTest::TearDownTestCase() {}
void RSCustomShaderTest::SetUp() {}
void RSCustomShaderTest::TearDown() {}

/**
* @tc.name: MakeDrawingShaderTest
* @tc.desc: Verify function MakeDrawingShader
* @tc.type:FUNC
* @tc.require: issuesI9UWCD
*/
HWTEST_F(RSCustomShaderTest, MakeDrawingShaderTest, TestSize.Level1)
{
    std::unordered_map<std::string, std::vector<std::pair<float, float>>> customerParams;
    std::vector<std::pair<float, float>> paramValues = {{0.f, 0.f}, {1.f, 15.f}};
    customerParams["progress"] = paramValues;
    std::unordered_map<std::string, std::vector<float>> customerVecParams;
    std::vector<float> sizeVec;
    sizeVec.push_back(100.0);
    sizeVec.push_back(100.0);
    customerVecParams["resolutionSize"] = sizeVec;
    std::string customShader = R"(
        uniform float progress;
        uniform vec2 resolutionSize;
        float hash_2DWeyl(vec2 c)
        {
            int cx = int(c.x);
            int cy = int(c.y);
            int x = 0x3504f333*cx + cy;
            int y = 0x3504f333*cy + cx;
            return float(x*y)*(2.0/8589934592.0)+0.5;
        }
        void rainLayer(vec2 p, float intensity, float visbility, inout vec3 col, float progress)
        {
            float r = intensity;    // size of the rain
            float s = -3.5;
            vec2 uv = 1.0 * (p * vec2(-s, .15)+vec2(-progress*.1+p.y*.5, progress*.15));
            r = hash_2DWeyl(uv*40.);
            r = clamp(pow(abs(r)*0.7, 16.) * 40.0, 0.00, p.y*.4+.05);
            vec3 bri = vec3(0.9);
            col += visbility * r * bri * vec3(1.);
        }
        void renderRain(vec2 p, inout vec3 col, float progress)
        {
            rainLayer(p, 1., 0.15, col, progress);
        }
        half4 main(vec2 drawing_coord)
        {
            vec2 uv = drawing_coord.xy / resolutionSize.xy;
            vec3 col = vec3(0.);
            col = vec3(1.);
            renderRain(uv, col, progress);
            return vec4(col, 1.0);
        }
    )";
    auto rsCustomShader = std::make_shared<RSCustomShader>(customerParams, customerVecParams, customShader);
    RectF destRect(10.0f, 10.0f, 50.0f, 50.0f);
    float progress = 0.5f;
    rsCustomShader->MakeDrawingShader(destRect, progress);
    EXPECT_TRUE(rsCustomShader->GetShaderType() == RSShader::ShaderType::CUSTOM_SHADER);
}

/**
* @tc.name: MarshallingTest
* @tc.desc: Verify function Marshalling
* @tc.type:FUNC
* @tc.require: issuesI9UWCD
*/
HWTEST_F(RSCustomShaderTest, MarshallingTest, TestSize.Level1)
{
    std::unordered_map<std::string, std::vector<std::pair<float, float>>> customerParams;
    std::vector<std::pair<float, float>> paramValues = {{0.f, 0.f}, {1.f, 15.f}};
    customerParams["para1"] = paramValues;

    std::unordered_map<std::string, std::vector<float>> customerVecParams;
    std::vector<float> sizeVec;
    sizeVec.push_back(100.0);
    sizeVec.push_back(100.0);
    customerVecParams["size"] = sizeVec;

    string customerShader = "test shader";
    auto rsCustomShader = std::make_shared<RSCustomShader>(customerParams, customerVecParams, customerShader);

    Parcel parcel;
    EXPECT_TRUE(rsCustomShader->Marshalling(parcel) == true);
}

/**
* @tc.name: UnmarshallingTest
* @tc.desc: Verify function Unmarshalling
* @tc.type:FUNC
* @tc.require: issuesI9UWCD
*/
HWTEST_F(RSCustomShaderTest, UnmarshallingTest, TestSize.Level1)
{
    std::unordered_map<std::string, std::vector<std::pair<float, float>>> customerParams;
    std::vector<std::pair<float, float>> paramValues = {{0.f, 0.f}, {1.f, 15.f}};
    customerParams["para1"] = paramValues;

    std::unordered_map<std::string, std::vector<float>> customerVecParams;
    std::vector<float> sizeVec;
    sizeVec.push_back(100.0);
    sizeVec.push_back(100.0);
    customerVecParams["size"] = sizeVec;

    string customerShader = "test shader";
    auto rsCustomShader = std::make_shared<RSCustomShader>(customerParams, customerVecParams, customerShader);

    Parcel parcel;
    rsCustomShader->Marshalling(parcel);

    auto rsCustomShader2 = std::make_shared<RSCustomShader>();
    bool needReset = true;
    ASSERT_EQ(rsCustomShader2->Unmarshalling(parcel, needReset), true);
    EXPECT_FALSE(needReset);
}
} // namespace Rosen
} // namespace OHOS 