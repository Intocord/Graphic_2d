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
#include "draw/surface.h"
#include "recording/cmd_list_helper.h"
#include "recording/draw_cmd_list.h"
#include "render/rs_pixel_map_shader.h"
#include "effect/shader_effect_lazy.h"
#include "pixel_map.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {
class RSPixelMapShaderTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RSPixelMapShaderTest::SetUpTestCase() {}
void RSPixelMapShaderTest::TearDownTestCase() {}
void RSPixelMapShaderTest::SetUp() {}
void RSPixelMapShaderTest::TearDown() {}

static std::shared_ptr<Media::PixelMap> CreatePixelMap(int width, int height)
{
    Media::InitializationOptions opts;
    opts.size.width = width;
    opts.size.height = height;
    auto pixelmap = Media::PixelMap::Create(opts);
    if (pixelmap == nullptr) {
        return nullptr;
    }
    auto address = const_cast<uint32_t*>(pixelmap->GetPixel32(0, 0));
    if (address == nullptr) {
        return nullptr;
    }
    Drawing::ImageInfo info =
        Drawing::ImageInfo(pixelmap->GetWidth(), pixelmap->GetHeight(),
        Drawing::COLORTYPE_RGBA_8888, Drawing::ALPHATYPE_PREMUL);
    auto surface = Drawing::Surface::MakeRasterDirect(info, address, pixelmap->GetRowBytes());
    if (surface == nullptr) {
        return nullptr;
    }
    auto canvas = surface->GetCanvas();
    if (canvas == nullptr) {
        return nullptr;
    }
    canvas->Clear(Drawing::Color::COLOR_YELLOW);
    Drawing::Brush brush;
    brush.SetColor(Drawing::Color::COLOR_RED);
    canvas->AttachBrush(brush);
    canvas->DrawRect(Drawing::Rect(0, 0, width, height));
    canvas->DetachBrush();
    return pixelmap;
}

/**
 * @tc.name: CreatePixelMapShaderTest001
 * @tc.desc: Test RSPixelMapShader::CreatePixelMapShader with valid PixelMap
 * @tc.type: FUNC
 */
HWTEST_F(RSPixelMapShaderTest, CreatePixelMapShaderTest001, TestSize.Level1)
{
    int width = 200;
    int height = 300;
    std::shared_ptr<Media::PixelMap> pixelMap = CreatePixelMap(width, height);
    auto shaderEffect = RSPixelMapShader::CreatePixelMapShader(pixelMap, Drawing::TileMode::CLAMP,
        Drawing::TileMode::CLAMP, Drawing::SamplingOptions(), Drawing::Matrix());
    EXPECT_TRUE(shaderEffect != nullptr);
    if (shaderEffect) {
        EXPECT_TRUE(shaderEffect->IsLazy());
        EXPECT_EQ(shaderEffect->GetType(), Drawing::ShaderEffect::ShaderEffectType::IMAGE);
    }
}

/**
 * @tc.name: CreatePixelMapShaderTest002
 * @tc.desc: Test RSPixelMapShader::CreatePixelMapShader with null PixelMap
 * @tc.type: FUNC
 */
HWTEST_F(RSPixelMapShaderTest, CreatePixelMapShaderTest002, TestSize.Level1)
{
    auto shaderEffect = RSPixelMapShader::CreatePixelMapShader(nullptr, Drawing::TileMode::CLAMP,
        Drawing::TileMode::CLAMP, Drawing::SamplingOptions(), Drawing::Matrix());
    EXPECT_TRUE(shaderEffect == nullptr);
}

/**
 * @tc.name: CreatePixelMapShaderTest003
 * @tc.desc: Test RSPixelMapShader::CreatePixelMapShader with different tile modes
 * @tc.type: FUNC
 */
HWTEST_F(RSPixelMapShaderTest, CreatePixelMapShaderTest003, TestSize.Level1)
{
    int width = 100;
    int height = 100;
    std::shared_ptr<Media::PixelMap> pixelMap = CreatePixelMap(width, height);
    
    auto shaderEffect1 = RSPixelMapShader::CreatePixelMapShader(pixelMap, Drawing::TileMode::REPEAT,
        Drawing::TileMode::MIRROR, Drawing::SamplingOptions(), Drawing::Matrix());
    EXPECT_TRUE(shaderEffect1 != nullptr);
    
    auto shaderEffect2 = RSPixelMapShader::CreatePixelMapShader(pixelMap, Drawing::TileMode::DECAL,
        Drawing::TileMode::CLAMP, Drawing::SamplingOptions(), Drawing::Matrix());
    EXPECT_TRUE(shaderEffect2 != nullptr);
}

/**
 * @tc.name: LazyShaderMaterializeTest
 * @tc.desc: Test lazy shader materialization
 * @tc.type: FUNC
 */
HWTEST_F(RSPixelMapShaderTest, LazyShaderMaterializeTest, TestSize.Level1)
{
    int width = 200;
    int height = 300;
    std::shared_ptr<Media::PixelMap> pixelMap = CreatePixelMap(width, height);
    auto lazyShader = RSPixelMapShader::CreatePixelMapShader(pixelMap, Drawing::TileMode::CLAMP,
        Drawing::TileMode::CLAMP, Drawing::SamplingOptions(), Drawing::Matrix());
    EXPECT_TRUE(lazyShader != nullptr);
    EXPECT_TRUE(lazyShader->IsLazy());

    // Test materialization
    if (lazyShader && lazyShader->IsLazy()) {
        auto lazyShaderPtr = std::static_pointer_cast<Drawing::ShaderEffectLazy>(lazyShader);
        auto materializedShader = lazyShaderPtr->Materialize();
        EXPECT_TRUE(materializedShader != nullptr);
        if (materializedShader) {
            EXPECT_FALSE(materializedShader->IsLazy());
            EXPECT_EQ(materializedShader->GetType(), Drawing::ShaderEffect::ShaderEffectType::IMAGE);
        }
    }
}

/**
 * @tc.name: LazyShaderSerializationTest
 * @tc.desc: Test lazy shader serialization/deserialization
 * @tc.type: FUNC
 */
HWTEST_F(RSPixelMapShaderTest, LazyShaderSerializationTest, TestSize.Level1)
{
    int width = 100;
    int height = 100;
    std::shared_ptr<Media::PixelMap> pixelMap = CreatePixelMap(width, height);
    auto lazyShader = RSPixelMapShader::CreatePixelMapShader(pixelMap, Drawing::TileMode::REPEAT,
        Drawing::TileMode::REPEAT, Drawing::SamplingOptions(), Drawing::Matrix());
    EXPECT_TRUE(lazyShader != nullptr);
    EXPECT_TRUE(lazyShader->IsLazy());

    // Test defensive serialization (should return nullptr)
    auto serializedData = lazyShader->Serialize();
    EXPECT_TRUE(serializedData == nullptr);

    // Test defensive deserialization (should return false)
    auto dummyData = std::make_shared<Drawing::Data>();
    bool deserializeResult = lazyShader->Deserialize(dummyData);
    EXPECT_FALSE(deserializeResult);
}

/**
 * @tc.name: CmdListHelperTest
 * @tc.desc: Test CmdListHelper with lazy shader
 * @tc.type: FUNC
 */
HWTEST_F(RSPixelMapShaderTest, CmdListHelperTest, TestSize.Level1)
{
    int width = 200;
    int height = 300;
    std::shared_ptr<Media::PixelMap> pixelMap = CreatePixelMap(width, height);
    auto lazyShader = RSPixelMapShader::CreatePixelMapShader(pixelMap, Drawing::TileMode::CLAMP,
        Drawing::TileMode::CLAMP, Drawing::SamplingOptions(), Drawing::Matrix());
    EXPECT_TRUE(lazyShader != nullptr);
    EXPECT_TRUE(lazyShader->IsLazy());

    // Test CmdListHelper operations
    auto cmdList = Drawing::DrawCmdList::CreateFromData({ nullptr, 0 }, false);
    Drawing::FlattenableHandle handle = Drawing::CmdListHelper::AddShaderEffectToCmdList(*cmdList, lazyShader);
    EXPECT_EQ(handle.size, 1);
    
    std::shared_ptr<Drawing::ShaderEffect> retrievedEffect =
        Drawing::CmdListHelper::GetShaderEffectFromCmdList(*cmdList, handle);
    EXPECT_TRUE(retrievedEffect != nullptr);
    
    // The retrieved effect should be materialized (non-lazy)
    if (retrievedEffect) {
        EXPECT_FALSE(retrievedEffect->IsLazy());
        EXPECT_EQ(retrievedEffect->GetType(), Drawing::ShaderEffect::ShaderEffectType::IMAGE);
    }
}
} // namespace OHOS::Rosen