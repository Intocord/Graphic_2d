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

#include "effect/color_filter.h"
#include "effect/image_filter.h"
#include "effect/image_filter_lazy.h"
#include "effect/shader_effect.h"
#include "utils/rect.h"
#include "utils/scalar.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace Drawing {
class ImageFilterLazyTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void ImageFilterLazyTest::SetUpTestCase() {}
void ImageFilterLazyTest::TearDownTestCase() {}
void ImageFilterLazyTest::SetUp() {}
void ImageFilterLazyTest::TearDown() {}

/*
 * @tc.name: CreateBlur001
 * @tc.desc: Test ImageFilterLazy::CreateBlur with valid parameters
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterLazyTest, CreateBlur001, TestSize.Level1)
{
    scalar sigmaX = 2.0f;
    scalar sigmaY = 3.0f;
    TileMode tileMode = TileMode::CLAMP;
    
    auto lazyBlur = ImageFilterLazy::CreateBlur(sigmaX, sigmaY, tileMode, nullptr);
    EXPECT_NE(lazyBlur, nullptr);
    EXPECT_TRUE(lazyBlur->IsLazy());
    
    // Test materialization
    auto materializedFilter = lazyBlur->Materialize();
    EXPECT_NE(materializedFilter, nullptr);
    EXPECT_FALSE(materializedFilter->IsLazy());
}

/*
 * @tc.name: CreateColorFilter001
 * @tc.desc: Test ImageFilterLazy::CreateColorFilter with valid parameters
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterLazyTest, CreateColorFilter001, TestSize.Level1)
{
    // Create a simple color filter
    auto colorFilter = ColorFilter::CreateLinearToSrgbGamma();
    ASSERT_NE(colorFilter, nullptr);
    
    auto lazyColorFilter = ImageFilterLazy::CreateColorFilter(colorFilter, nullptr);
    EXPECT_NE(lazyColorFilter, nullptr);
    EXPECT_TRUE(lazyColorFilter->IsLazy());
    
    // Test materialization
    auto materializedFilter = lazyColorFilter->Materialize();
    EXPECT_NE(materializedFilter, nullptr);
    EXPECT_FALSE(materializedFilter->IsLazy());
}

/*
 * @tc.name: CreateColorFilter002
 * @tc.desc: Test ImageFilterLazy::CreateColorFilter with null color filter
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterLazyTest, CreateColorFilter002, TestSize.Level1)
{
    auto lazyColorFilter = ImageFilterLazy::CreateColorFilter(nullptr, nullptr);
    EXPECT_EQ(lazyColorFilter, nullptr);
}

/*
 * @tc.name: CreateOffset001
 * @tc.desc: Test ImageFilterLazy::CreateOffset with valid parameters
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterLazyTest, CreateOffset001, TestSize.Level1)
{
    scalar dx = 10.0f;
    scalar dy = 20.0f;
    Rect cropRect(0, 0, 100, 100);
    
    auto lazyOffset = ImageFilterLazy::CreateOffset(dx, dy, nullptr, cropRect);
    EXPECT_NE(lazyOffset, nullptr);
    EXPECT_TRUE(lazyOffset->IsLazy());
    
    // Test materialization
    auto materializedFilter = lazyOffset->Materialize();
    EXPECT_NE(materializedFilter, nullptr);
    EXPECT_FALSE(materializedFilter->IsLazy());
}

/*
 * @tc.name: CreateShader001
 * @tc.desc: Test ImageFilterLazy::CreateShader with valid parameters
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterLazyTest, CreateShader001, TestSize.Level1)
{
    // Create a simple color shader
    ColorQuad color = 0xFF0000FF; // Red color
    auto shader = ShaderEffect::CreateColorShader(color);
    ASSERT_NE(shader, nullptr);
    
    Rect cropRect(0, 0, 50, 50);
    auto lazyShader = ImageFilterLazy::CreateShader(shader, cropRect);
    EXPECT_NE(lazyShader, nullptr);
    EXPECT_TRUE(lazyShader->IsLazy());
    
    // Test materialization
    auto materializedFilter = lazyShader->Materialize();
    EXPECT_NE(materializedFilter, nullptr);
    EXPECT_FALSE(materializedFilter->IsLazy());
}

/*
 * @tc.name: CreateShader002
 * @tc.desc: Test ImageFilterLazy::CreateShader with null shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterLazyTest, CreateShader002, TestSize.Level1)
{
    Rect cropRect(0, 0, 50, 50);
    auto lazyShader = ImageFilterLazy::CreateShader(nullptr, cropRect);
    EXPECT_EQ(lazyShader, nullptr);
}

/*
 * @tc.name: SerializeDeserialize001
 * @tc.desc: Test ImageFilterLazy Serialize/Deserialize should fail with proper error logging
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterLazyTest, SerializeDeserialize001, TestSize.Level1)
{
    scalar sigmaX = 2.0f;
    scalar sigmaY = 3.0f;
    auto lazyBlur = ImageFilterLazy::CreateBlur(sigmaX, sigmaY);
    ASSERT_NE(lazyBlur, nullptr);
    
    // Serialize should return nullptr and log error
    auto data = lazyBlur->Serialize();
    EXPECT_EQ(data, nullptr);
    
    // Deserialize should return false and log error
    auto testData = std::make_shared<Data>();
    bool result = lazyBlur->Deserialize(testData);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: NestedLazyFilter001
 * @tc.desc: Test nested lazy filters work correctly
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterLazyTest, NestedLazyFilter001, TestSize.Level1)
{
    // Create a lazy blur filter
    auto lazyBlur = ImageFilterLazy::CreateBlur(2.0f, 2.0f);
    ASSERT_NE(lazyBlur, nullptr);
    
    // Use lazy blur as input to offset filter
    auto lazyOffset = ImageFilterLazy::CreateOffset(10.0f, 10.0f, lazyBlur);
    EXPECT_NE(lazyOffset, nullptr);
    EXPECT_TRUE(lazyOffset->IsLazy());
    
    // Test materialization of nested filters
    auto materializedFilter = lazyOffset->Materialize();
    EXPECT_NE(materializedFilter, nullptr);
    EXPECT_FALSE(materializedFilter->IsLazy());
}

/*
 * @tc.name: GetImageFilterObj001
 * @tc.desc: Test GetImageFilterObj returns valid object
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterLazyTest, GetImageFilterObj001, TestSize.Level1)
{
    auto lazyBlur = ImageFilterLazy::CreateBlur(1.0f, 1.0f);
    ASSERT_NE(lazyBlur, nullptr);
    
    auto imageFilterObj = lazyBlur->GetImageFilterObj();
    EXPECT_NE(imageFilterObj, nullptr);
    EXPECT_EQ(imageFilterObj->GetType(), static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(imageFilterObj->GetSubType(), static_cast<int32_t>(ImageFilter::FilterType::BLUR));
}

/*
 * @tc.name: ClearCache001
 * @tc.desc: Test ClearCache functionality
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterLazyTest, ClearCache001, TestSize.Level1)
{
    auto lazyBlur = ImageFilterLazy::CreateBlur(2.0f, 2.0f);
    ASSERT_NE(lazyBlur, nullptr);
    
    // First materialization
    auto filter1 = lazyBlur->Materialize();
    EXPECT_NE(filter1, nullptr);
    
    // Second materialization should return cached result (same pointer)
    auto filter2 = lazyBlur->Materialize();
    EXPECT_EQ(filter1, filter2);
    
    // Clear cache
    lazyBlur->ClearCache();
    
    // Third materialization should create new object
    auto filter3 = lazyBlur->Materialize();
    EXPECT_NE(filter3, nullptr);
    // Note: Can't reliably test pointer inequality due to memory reuse
}

/*
 * @tc.name: InvalidParameters001
 * @tc.desc: Test creation with invalid parameters
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterLazyTest, InvalidParameters001, TestSize.Level1)
{
    // Test negative sigma values for blur
    auto lazyBlur1 = ImageFilterLazy::CreateBlur(-1.0f, 2.0f);
    EXPECT_EQ(lazyBlur1, nullptr);
    
    auto lazyBlur2 = ImageFilterLazy::CreateBlur(2.0f, -1.0f);
    EXPECT_EQ(lazyBlur2, nullptr);
    
    auto lazyBlur3 = ImageFilterLazy::CreateBlur(-1.0f, -1.0f);
    EXPECT_EQ(lazyBlur3, nullptr);
}

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS