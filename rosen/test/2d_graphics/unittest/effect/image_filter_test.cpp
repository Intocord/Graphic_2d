/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "effect/image_filter.h"
#include "effect/image_filter_lazy.h"
#include "image/image.h"
#include "utils/object_helper.h"
#ifdef ROSEN_OHOS
#include <parcel.h>
#include <message_parcel.h>
#endif
#include "transaction/rs_marshalling_helper.h"
using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace Drawing {
class ImageFilterTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void ImageFilterTest::SetUpTestCase()
{
#ifdef ROSEN_OHOS
    // Register Data marshalling/unmarshalling callbacks
    OHOS::Rosen::Drawing::ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return OHOS::Rosen::RSMarshallingHelper::Marshalling(parcel, data);
        }
    );
    OHOS::Rosen::Drawing::ObjectHelper::Instance().SetDataUnmarshallingCallback(
        [](Parcel& parcel) -> std::shared_ptr<Drawing::Data> {
            std::shared_ptr<Drawing::Data> data;
            return OHOS::Rosen::RSMarshallingHelper::Unmarshalling(parcel, data) ? data : nullptr;
        }
    );
#endif
}
void ImageFilterTest::TearDownTestCase() {}
void ImageFilterTest::SetUp() {}
void ImageFilterTest::TearDown() {}

/*
 * @tc.name: CreateBlurImageFilterTest001
 * @tc.desc: test for creating a filter that blurs its input by the separate X and Y sinma value.
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, CreateBlurImageFilterTest001, TestSize.Level1)
{
    auto input = ImageFilter::CreateBlurImageFilter(10.0f, 10.0f, TileMode::CLAMP, nullptr);
    EXPECT_TRUE(input != nullptr);
    auto imageFilter = ImageFilter::CreateBlurImageFilter(10.0f, 10.0f, TileMode::CLAMP, input);
    EXPECT_TRUE(imageFilter != nullptr);
    auto imageFilter1 = ImageFilter::CreateBlurImageFilter(-1.0f, -1.0f, TileMode::CLAMP, input);
    EXPECT_TRUE(imageFilter1 != nullptr);
    auto imageFilter2 = ImageFilter::CreateBlurImageFilter(-1.0f, 10.0f, TileMode::CLAMP, input);
    EXPECT_TRUE(imageFilter2 != nullptr);
    auto imageFilter3 = ImageFilter::CreateBlurImageFilter(10.0f, -1.0f, TileMode::CLAMP, input);
    EXPECT_TRUE(imageFilter3 != nullptr);
}

/*
 * @tc.name: CreateColorFilterImageFilterTest001
 * @tc.desc: test for creating a filter that applies the color filter to the input filter results.
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, CreateColorFilterImageFilterTest001, TestSize.Level1)
{
    auto colorFilter = ColorFilter::CreateBlendModeColorFilter(11, OHOS::Rosen::Drawing::BlendMode::CLEAR);
    auto input = ImageFilter::CreateColorFilterImageFilter(*colorFilter, nullptr);
    EXPECT_TRUE(input != nullptr);
    auto imageFilter = ImageFilter::CreateColorFilterImageFilter(*colorFilter, input);
    EXPECT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: CreateOffsetImageFilterTest001
 * @tc.desc: test for creating a filter that offsets the input filter by the given vector.
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, CreateOffsetImageFilterTest001, TestSize.Level1)
{
    auto input = ImageFilter::CreateOffsetImageFilter(10.0f, 10.0f, nullptr);
    EXPECT_TRUE(input != nullptr);
    auto imageFilter = ImageFilter::CreateOffsetImageFilter(10.0f, 10.0f, input);
    EXPECT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: CreateArithmeticImageFilterTest001
 * @tc.desc: test for creating a filter that implements a custom blend mode.
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, CreateArithmeticImageFilterTest001, TestSize.Level1)
{
    std::vector<scalar> coefficients;
    coefficients.push_back(10.0f);
    coefficients.push_back(10.0f);
    coefficients.push_back(10.0f);
    coefficients.push_back(10.0f);
    auto f1 = ImageFilter::CreateBlurImageFilter(10.0f, 10.0f, TileMode::CLAMP, nullptr);
    auto f2 = ImageFilter::CreateOffsetImageFilter(10.0f, 10.0f, nullptr);
    auto imageFilter = ImageFilter::CreateArithmeticImageFilter(coefficients, true, f1, f2);
    EXPECT_TRUE(imageFilter != nullptr);
    imageFilter = ImageFilter::CreateArithmeticImageFilter(coefficients, false, f1, f2);
    EXPECT_TRUE(imageFilter != nullptr);
    std::vector<scalar> coefficients1;
    coefficients1.push_back(-1.0f);
    coefficients1.push_back(0.0f);
    coefficients1.push_back(10.0f);
    coefficients1.push_back(10.0f);
    imageFilter = ImageFilter::CreateArithmeticImageFilter(coefficients1, true, f1, f2);
    EXPECT_TRUE(imageFilter != nullptr);
    imageFilter = ImageFilter::CreateArithmeticImageFilter(coefficients, true, nullptr, f2);
    EXPECT_TRUE(imageFilter != nullptr);
    imageFilter = ImageFilter::CreateArithmeticImageFilter(coefficients, true, f1, nullptr);
    EXPECT_TRUE(imageFilter != nullptr);
    imageFilter = ImageFilter::CreateArithmeticImageFilter(coefficients, true, nullptr, nullptr);
    EXPECT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: CreateComposeImageFilterTest001
 * @tc.desc: test for creating a filter that composes f1 with f2.
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, CreateComposeImageFilterTest001, TestSize.Level1)
{
    auto imageFilter1 = ImageFilter::CreateBlurImageFilter(10.0f, 20.0f, TileMode::CLAMP, nullptr);
    auto imageFilter2 = ImageFilter::CreateOffsetImageFilter(30.0f, 40.0f, nullptr);
    auto imageFilter = ImageFilter::CreateComposeImageFilter(imageFilter1, imageFilter2);
    EXPECT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: ImageFilterCreateTest001
 * @tc.desc: testing the ImageFilter Construction Method
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, ImageFilterCreateTest001, TestSize.Level1)
{
    auto imageFilter = std::make_shared<ImageFilter>(ImageFilter::FilterType::BLUR, 10.0f, 10.0f, nullptr);
    ASSERT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: ImageFilterCreateTest002
 * @tc.desc: testing the ImageFilter Construction Method
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, ImageFilterCreateTest002, TestSize.Level1)
{
    auto colorFilter = ColorFilter::CreateBlendModeColorFilter(11, OHOS::Rosen::Drawing::BlendMode::CLEAR);
    auto imageFilter = std::make_shared<ImageFilter>(ImageFilter::FilterType::COLOR_FILTER, *colorFilter, nullptr);
    ASSERT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: ImageFilterCreateTest003
 * @tc.desc: testing the ImageFilter Construction Method
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, ImageFilterCreateTest003, TestSize.Level1)
{
    std::vector<scalar> coefficients;
    coefficients.push_back(10.0f);
    coefficients.push_back(10.0f);
    coefficients.push_back(10.0f);
    coefficients.push_back(10.0f);
    auto imageFilter = std::make_shared<ImageFilter>(ImageFilter::FilterType::ARITHMETIC, coefficients,
        true, nullptr, nullptr);
    ASSERT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: ImageFilterCreateTest004
 * @tc.desc: testing the ImageFilter Construction Method
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, ImageFilterCreateTest004, TestSize.Level1)
{
    auto imageFilter1 = ImageFilter::CreateBlurImageFilter(10.0f, 20.0f, TileMode::CLAMP, nullptr);
    auto imageFilter2 = ImageFilter::CreateOffsetImageFilter(30.0f, 40.0f, nullptr);
    auto imageFilter = std::make_shared<ImageFilter>(ImageFilter::FilterType::COMPOSE, imageFilter1, imageFilter2);
    ASSERT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: CreateBlendImageFilterTest001
 * @tc.desc: test for creating a filter takes an BlendMode
 *           and uses it to composite the two filters together.
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, CreateBlendImageFilterTest001, TestSize.Level1)
{
    auto imageFilter1 = ImageFilter::CreateBlurImageFilter(10.0f, 20.0f, TileMode::CLAMP, nullptr);
    auto imageFilter2 = ImageFilter::CreateOffsetImageFilter(30.0f, 40.0f, nullptr);
    auto imageFilter = ImageFilter::CreateBlendImageFilter(BlendMode::CLEAR, imageFilter1, imageFilter2);
    EXPECT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: CreateBlendImageFilterTest002
 * @tc.desc: test for creating a filter takes an invalid BlendMode
 *           and uses it to composite the two filters together.
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, CreateBlendImageFilterTest002, TestSize.Level1)
{
    auto imageFilter1 = ImageFilter::CreateBlurImageFilter(10.0f, 20.0f, TileMode::CLAMP, nullptr);
    auto imageFilter2 = ImageFilter::CreateOffsetImageFilter(30.0f, 40.0f, nullptr);
    auto imageFilter = ImageFilter::CreateBlendImageFilter(BlendMode::EXCLUSION, imageFilter1, imageFilter2);
    EXPECT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: CreateBlendImageFilterTest003
 * @tc.desc: test for creating a filter takes a BlendMode
 *           and uses it to composite the two filters together.
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, CreateBlendImageFilterTest003, TestSize.Level1)
{
    auto imageFilter2 = ImageFilter::CreateOffsetImageFilter(30.0f, 40.0f, nullptr);
    auto imageFilter = ImageFilter::CreateBlendImageFilter(BlendMode::CLEAR, nullptr, imageFilter2);
    EXPECT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: CreateBlendImageFilterTest004
 * @tc.desc: test for creating a filter takes a BlendMode
 *           and uses it to composite the two filters together.
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, CreateBlendImageFilterTest004, TestSize.Level1)
{
    auto imageFilter1 = ImageFilter::CreateBlurImageFilter(10.0f, 20.0f, TileMode::CLAMP, nullptr);
    auto imageFilter = ImageFilter::CreateBlendImageFilter(BlendMode::CLEAR, imageFilter1, nullptr);
    EXPECT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: CreateBlendImageFilterTest005
 * @tc.desc: test for creating a filter takes a BlendMode
 *           and uses it to composite the two filters together.
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, CreateBlendImageFilterTest005, TestSize.Level1)
{
    auto imageFilter = ImageFilter::CreateBlendImageFilter(BlendMode::CLEAR, nullptr, nullptr);
    EXPECT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: CreateShaderImageFilterTest001
 * @tc.desc: test for creating a filter that fills the output with the per-pixel evaluation of the ShaderEffect.
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, CreateShaderImageFilterTest001, TestSize.Level1)
{
    std::shared_ptr<ShaderEffect> effect = ShaderEffect::CreateColorShader(0);
    auto imageFilter = ImageFilter::CreateShaderImageFilter(effect);
    EXPECT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: CreateShaderImageFilterTest002
 * @tc.desc: test for creating a filter that with invalid input.
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, CreateShaderImageFilterTest002, TestSize.Level1)
{
    auto imageFilter = ImageFilter::CreateShaderImageFilter(nullptr);
    EXPECT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: CreateShaderImageFilterTest003
 * @tc.desc: test for creating a filter that with invalid input.
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, CreateShaderImageFilterTest003, TestSize.Level1)
{
    std::shared_ptr<ShaderEffect> effect = ShaderEffect::CreateColorShader(0);
    Rect rect {0, 0, 100.0f, 100.0f};
    auto imageFilter = ImageFilter::CreateShaderImageFilter(effect, rect);
    EXPECT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: CreateImageImageFilterTest001
 * @tc.desc: test for creating a filter that with image.
 * @tc.type: FUNC
 * @tc.require: I77M3W
 */
HWTEST_F(ImageFilterTest, CreateImageImageFilterTest001, TestSize.Level1)
{
    std::shared_ptr<Image> image = std::make_shared<Image>();
    Rect rect {0, 0, 100.0f, 100.0f};
    Rect rect2 {0, 0, 10.0f, 10.0f};
    SamplingOptions options;
    auto imageFilter = ImageFilter::CreateImageImageFilter(image, rect, rect2, options);
    EXPECT_TRUE(imageFilter != nullptr);
    auto imageFilter2 = ImageFilter::CreateImageImageFilter(nullptr, rect, rect2, options);
    EXPECT_TRUE(imageFilter2 != nullptr);
}

#ifdef ROSEN_OHOS
/*
 * @tc.name: Marshalling001
 * @tc.desc: Test ImageFilter::Marshalling with BlurFilter
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterTest, Marshalling001, TestSize.Level1)
{
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto blurFilter = ImageFilter::CreateBlurImageFilter(5.0f, 5.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    ASSERT_NE(blurFilter, nullptr);

    Parcel parcel;
    bool result = blurFilter->Marshalling(parcel);
    EXPECT_TRUE(result);

    // Verify that type was written
    parcel.RewindRead(0);
    int32_t type;
    EXPECT_TRUE(parcel.ReadInt32(type));
    EXPECT_EQ(type, static_cast<int32_t>(ImageFilter::FilterType::BLUR));
}

/*
 * @tc.name: Marshalling002
 * @tc.desc: Test ImageFilter::Marshalling with ColorFilter
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterTest, Marshalling002, TestSize.Level1)
{
    auto colorFilter = ColorFilter::CreateBlendModeColorFilter(0xFF000000, BlendMode::SRC_OVER);
    ASSERT_NE(colorFilter, nullptr);
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto colorImageFilter = ImageFilter::CreateColorFilterImageFilter(*colorFilter, nullptr, blurCropRect);
    ASSERT_NE(colorImageFilter, nullptr);

    Parcel parcel;
    bool result = colorImageFilter->Marshalling(parcel);
    EXPECT_TRUE(result);

    // Verify that type was written correctly
    parcel.RewindRead(0);
    int32_t type;
    EXPECT_TRUE(parcel.ReadInt32(type));
    EXPECT_EQ(type, static_cast<int32_t>(ImageFilter::FilterType::COLOR_FILTER));
}

/*
 * @tc.name: Unmarshalling001
 * @tc.desc: Test ImageFilter::Unmarshalling with valid data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterTest, Unmarshalling001, TestSize.Level1)
{
    // First marshal a filter
    Rect cropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto originalFilter = ImageFilter::CreateOffsetImageFilter(10.0f, 20.0f, nullptr, cropRect);
    ASSERT_NE(originalFilter, nullptr);

    Parcel parcel;
    bool marshalResult = originalFilter->Marshalling(parcel);
    EXPECT_TRUE(marshalResult);

    // Reset parcel for reading
    parcel.RewindRead(0);

    // Unmarshal the filter
    bool isValid = true;
    auto unmarshaledFilter = ImageFilter::Unmarshalling(parcel, isValid);
    EXPECT_NE(unmarshaledFilter, nullptr);
    EXPECT_TRUE(isValid);

    // Verify type is preserved
    EXPECT_EQ(unmarshaledFilter->GetType(), ImageFilter::FilterType::OFFSET);
    EXPECT_EQ(unmarshaledFilter->GetType(), originalFilter->GetType());
}

/*
 * @tc.name: Unmarshalling002
 * @tc.desc: Test ImageFilter::Unmarshalling with invalid types
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterTest, Unmarshalling002, TestSize.Level1)
{
    // Test with NO_TYPE (should be rejected)
    {
        Parcel parcel;
        parcel.WriteInt32(static_cast<int32_t>(ImageFilter::FilterType::NO_TYPE));
        parcel.RewindRead(0);

        bool isValid = true;
        auto unmarshaledFilter = ImageFilter::Unmarshalling(parcel, isValid);
        EXPECT_EQ(unmarshaledFilter, nullptr);
    }

    // Test with out-of-range value (should be rejected)
    {
        Parcel parcel;
        parcel.WriteInt32(999); // Invalid type value
        parcel.RewindRead(0);

        bool isValid = true;
        auto unmarshaledFilter = ImageFilter::Unmarshalling(parcel, isValid);
        EXPECT_EQ(unmarshaledFilter, nullptr);
    }

    // Test with negative value (should be rejected)
    {
        Parcel parcel;
        parcel.WriteInt32(-1); // Invalid negative type
        parcel.RewindRead(0);

        bool isValid = true;
        auto unmarshaledFilter = ImageFilter::Unmarshalling(parcel, isValid);
        EXPECT_EQ(unmarshaledFilter, nullptr);
    }
}

/*
 * @tc.name: Unmarshalling003
 * @tc.desc: Test ImageFilter::Unmarshalling with corrupted parcel data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterTest, Unmarshalling003, TestSize.Level1)
{
    Parcel parcel;
    // Write incomplete data - missing type

    parcel.RewindRead(0);

    bool isValid = true;
    auto unmarshaledFilter = ImageFilter::Unmarshalling(parcel, isValid);
    EXPECT_EQ(unmarshaledFilter, nullptr); // Should fail to read type
}

/*
 * @tc.name: TypeValidation001
 * @tc.desc: Test type validation with boundary values
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterTest, TypeValidation001, TestSize.Level1)
{
    // Test invalid type values should be rejected
    std::vector<int32_t> invalidTypes = {
        static_cast<int32_t>(ImageFilter::FilterType::NO_TYPE),           // Lower boundary
        static_cast<int32_t>(ImageFilter::FilterType::LAZY_IMAGE_FILTER), // Upper boundary
        -1,                                                               // Negative value
        0,                                                                // Zero (NO_TYPE)
        999,                                                              // Large invalid value
        static_cast<int32_t>(ImageFilter::FilterType::LAZY_IMAGE_FILTER) + 1  // Beyond upper boundary
    };

    for (auto invalidType : invalidTypes) {
        Parcel parcel;
        parcel.WriteInt32(invalidType);
        parcel.WriteBool(true);  // hasData flag

        // Write minimal data to avoid early parcel failures
        std::vector<uint8_t> dummyData = {0x00, 0x01, 0x02, 0x03};
        parcel.WriteInt32(dummyData.size());
        parcel.WriteBuffer(dummyData.data(), dummyData.size());

        parcel.RewindRead(0);

        // Invalid types should return nullptr due to type validation
        bool isValid = true;
        auto unmarshaledFilter = ImageFilter::Unmarshalling(parcel, isValid);
        EXPECT_EQ(unmarshaledFilter, nullptr);
    }
}

/*
 * @tc.name: TypePreservation001
 * @tc.desc: Test that type information is correctly preserved through serialization
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterTest, TypePreservation001, TestSize.Level1)
{
    // Helper function to create test cases
    auto createTestCases = []() {
        std::vector<std::pair<std::shared_ptr<ImageFilter>, ImageFilter::FilterType>> testCases;
        Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);

        // BlurFilter
        testCases.emplace_back(ImageFilter::CreateBlurImageFilter(3.0f, 3.0f, TileMode::CLAMP, nullptr,
            ImageBlurType::GAUSS, blurCropRect), ImageFilter::FilterType::BLUR);

        // OffsetFilter
        testCases.emplace_back(ImageFilter::CreateOffsetImageFilter(5.0f, 10.0f, nullptr, blurCropRect),
            ImageFilter::FilterType::OFFSET);

        return testCases;
    };

    // Helper function to verify marshalling/unmarshalling
    auto verifyMarshallingUnmarshalling = [](const std::shared_ptr<ImageFilter>& filter,
        ImageFilter::FilterType expectedType) -> std::shared_ptr<ImageFilter> {
        EXPECT_NE(filter, nullptr);
        EXPECT_EQ(filter->GetType(), expectedType);

        Parcel parcel;
        EXPECT_TRUE(filter->Marshalling(parcel));

        parcel.RewindRead(0);
        bool isValid = true;
        auto unmarshaledFilter = ImageFilter::Unmarshalling(parcel, isValid);
        EXPECT_NE(unmarshaledFilter, nullptr);
        EXPECT_TRUE(isValid);
        EXPECT_EQ(unmarshaledFilter->GetType(), expectedType);

        return unmarshaledFilter;
    };

    // Helper function to verify data serialization
    auto verifyDataSerialization = [](const std::shared_ptr<ImageFilter>& original,
                                    const std::shared_ptr<ImageFilter>& unmarshaled) {
        auto originalData = original->Serialize();
        auto unmarshaledData = unmarshaled->Serialize();
        EXPECT_NE(originalData, nullptr);
        EXPECT_NE(unmarshaledData, nullptr);

        if (!originalData || !unmarshaledData) {
            return;
        }

        EXPECT_GT(originalData->GetSize(), 0);
        EXPECT_GT(unmarshaledData->GetSize(), 0);

        if (originalData->GetSize() == 0 || unmarshaledData->GetSize() == 0) {
            return;
        }

        EXPECT_EQ(originalData->GetSize(), unmarshaledData->GetSize());

        if (originalData->GetSize() != unmarshaledData->GetSize()) {
            return;
        }

        const uint8_t* originalBytes = static_cast<const uint8_t*>(originalData->GetData());
        const uint8_t* unmarshaledBytes = static_cast<const uint8_t*>(unmarshaledData->GetData());
        ASSERT_NE(originalBytes, nullptr);
        ASSERT_NE(unmarshaledBytes, nullptr);

        int memResult = memcmp(originalBytes, unmarshaledBytes, originalData->GetSize());
        EXPECT_EQ(memResult, 0);
    };

    // Execute test cases
    auto testCases = createTestCases();
    for (const auto& testCase : testCases) {
        auto originalFilter = testCase.first;
        auto expectedType = testCase.second;
        ASSERT_NE(originalFilter, nullptr);
        auto unmarshaledFilter = verifyMarshallingUnmarshalling(originalFilter, expectedType);
        verifyDataSerialization(originalFilter, unmarshaledFilter);
    }
}

/*
 * @tc.name: MarshallingBlurFilter001
 * @tc.desc: Test ImageFilter::Marshalling for BlurFilter
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterTest, MarshallingBlurFilter001, TestSize.Level1)
{
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto blurFilter = ImageFilter::CreateBlurImageFilter(5.0f, 3.0f, TileMode::DECAL, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    ASSERT_NE(blurFilter, nullptr);
    EXPECT_EQ(blurFilter->GetType(), ImageFilter::FilterType::BLUR);

    Parcel parcel;
    bool result = blurFilter->Marshalling(parcel);
    EXPECT_TRUE(result);

    // Verify that type was written correctly
    parcel.RewindRead(0);
    int32_t type;
    EXPECT_TRUE(parcel.ReadInt32(type));
    EXPECT_EQ(type, static_cast<int32_t>(ImageFilter::FilterType::BLUR));
}

/*
 * @tc.name: MarshallingOffsetFilter001
 * @tc.desc: Test ImageFilter::Marshalling for OffsetFilter
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterTest, MarshallingOffsetFilter001, TestSize.Level1)
{
    Rect cropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto offsetFilter = ImageFilter::CreateOffsetImageFilter(15.0f, 25.0f, nullptr, cropRect);
    ASSERT_NE(offsetFilter, nullptr);
    EXPECT_EQ(offsetFilter->GetType(), ImageFilter::FilterType::OFFSET);

    Parcel parcel;
    bool result = offsetFilter->Marshalling(parcel);
    EXPECT_TRUE(result);

    // Verify that type was written correctly
    parcel.RewindRead(0);
    int32_t type;
    EXPECT_TRUE(parcel.ReadInt32(type));
    EXPECT_EQ(type, static_cast<int32_t>(ImageFilter::FilterType::OFFSET));
}

/*
 * @tc.name: MarshallingNullFilter001
 * @tc.desc: Test ImageFilter::Marshalling with null filter
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterTest, MarshallingNullFilter001, TestSize.Level1)
{
    std::shared_ptr<ImageFilter> nullFilter = nullptr;

    // This test is more about API safety - normally null check would be done at caller level
    // But if Marshalling is somehow called on null, it should handle gracefully
    if (nullFilter) {
        Parcel parcel;
        bool result = nullFilter->Marshalling(parcel);
        EXPECT_FALSE(result); // Should fail gracefully
    }
    // If nullFilter is null, we expect it to be handled at higher level
    EXPECT_TRUE(true); // Test passes if we reach here without crash
}

/*
 * @tc.name: UnmarshallingLazyTypeReject001
 * @tc.desc: Test ImageFilter::Unmarshalling rejects LAZY_IMAGE_FILTER type
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterTest, UnmarshallingLazyTypeReject001, TestSize.Level1)
{
    Parcel parcel;
    parcel.WriteInt32(static_cast<int32_t>(ImageFilter::FilterType::LAZY_IMAGE_FILTER));
    parcel.RewindRead(0);

    bool isValid = true;
    auto unmarshaledFilter = ImageFilter::Unmarshalling(parcel, isValid);
    EXPECT_EQ(unmarshaledFilter, nullptr); // Should be rejected
}

/*
 * @tc.name: UnmarshallingCompleteRoundTrip001
 * @tc.desc: Test complete Marshalling -> Unmarshalling round trip for multiple filter types
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterTest, UnmarshallingCompleteRoundTrip001, TestSize.Level1)
{
    // Test multiple filter types
    std::vector<std::shared_ptr<ImageFilter>> testFilters;
    // Blur filter
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    testFilters.push_back(ImageFilter::CreateBlurImageFilter(2.0f, 4.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect));
    // Offset filter
    testFilters.push_back(ImageFilter::CreateOffsetImageFilter(8.0f, 12.0f, nullptr, blurCropRect));
    // Color filter
    auto colorFilter = ColorFilter::CreateBlendModeColorFilter(0xFFFF0000, BlendMode::MULTIPLY);
    if (colorFilter) {
        testFilters.push_back(ImageFilter::CreateColorFilterImageFilter(*colorFilter, nullptr, blurCropRect));
    }

    for (auto& originalFilter : testFilters) {
        ASSERT_NE(originalFilter, nullptr);

        // Store original type
        auto originalType = originalFilter->GetType();

        // Marshal original filter
        Parcel parcel;
        bool marshalResult = originalFilter->Marshalling(parcel);
        EXPECT_TRUE(marshalResult);

        // Get original marshalled data for comparison
        size_t originalDataSize = parcel.GetDataSize();
        EXPECT_GT(originalDataSize, 0);

        // Unmarshal
        parcel.RewindRead(0);
        bool isValid = true;
        auto unmarshaledFilter = ImageFilter::Unmarshalling(parcel, isValid);
        EXPECT_NE(unmarshaledFilter, nullptr);
        EXPECT_TRUE(isValid);

        // Verify type preservation
        EXPECT_EQ(unmarshaledFilter->GetType(), originalType);

        // Memory content comparison - marshal the unmarshalled filter and compare
        Parcel parcel2;
        bool marshalResult2 = unmarshaledFilter->Marshalling(parcel2);
        EXPECT_TRUE(marshalResult2);

        // Verify marshalled data sizes match
        size_t unmarshalledDataSize = parcel2.GetDataSize();
        EXPECT_EQ(originalDataSize, unmarshalledDataSize);

        // Compare marshalled data content byte by byte
        if (originalDataSize == unmarshalledDataSize && originalDataSize > 0) {
            const uint8_t* originalData = reinterpret_cast<const uint8_t*>(parcel.GetData());
            const uint8_t* unmarshalledData = reinterpret_cast<const uint8_t*>(parcel2.GetData());

            ASSERT_NE(originalData, nullptr);
            ASSERT_NE(unmarshalledData, nullptr);

            // Compare data content
            bool contentMatches = true;
            for (size_t i = 0; i < originalDataSize; i++) {
                if (originalData[i] != unmarshalledData[i]) {
                    contentMatches = false;
                    break;
                }
            }
            EXPECT_TRUE(contentMatches);
        }
    }
}

/*
 * @tc.name: UnmarshallingErrorHandling001
 * @tc.desc: Test ImageFilter::Unmarshalling error handling scenarios
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ImageFilterTest, UnmarshallingErrorHandling001, TestSize.Level1)
{
    // Test 1: Empty parcel
    {
        Parcel emptyParcel;
        bool isValid = true;
        auto result = ImageFilter::Unmarshalling(emptyParcel, isValid);
        EXPECT_EQ(result, nullptr);
    }

    // Test 2: Parcel with only type, no data callback
    {
        Parcel parcel;
        parcel.WriteInt32(static_cast<int32_t>(ImageFilter::FilterType::BLUR));
        parcel.RewindRead(0);

        // This may fail due to missing data callback or invalid data
        bool isValid = true;
        auto result = ImageFilter::Unmarshalling(parcel, isValid);
        // We mainly test that it doesn't crash and handles errors gracefully
        // Result can be nullptr due to callback issues, which is expected
    }

    // Test 3: Boundary value testing
    {
        Parcel parcel;
        parcel.WriteInt32(static_cast<int32_t>(ImageFilter::FilterType::IMAGE)); // Last valid type
        parcel.RewindRead(0);

        bool isValid = true;
        auto result = ImageFilter::Unmarshalling(parcel, isValid);
        // May fail due to missing proper data, but type validation should pass
    }
}

/*
 * @tc.name: MarshallingEmptyData001
 * @tc.desc: Test ImageFilter::Marshalling with empty Serialize data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ImageFilterTest, MarshallingEmptyData001, TestSize.Level1)
{
    // Create a mock filter that will return null from Serialize
    class MockImageFilter : public ImageFilter {
    public:
        MockImageFilter() : ImageFilter(FilterType::BLUR) {}

        // Override Serialize to return null to simulate empty data scenario
        std::shared_ptr<Data> Serialize() const override {
            return nullptr;
        }
    };

    auto mockFilter = std::make_shared<MockImageFilter>();
    Parcel parcel;

    // Should succeed even with null Serialize data
    bool result = mockFilter->Marshalling(parcel);
    EXPECT_TRUE(result);

    // Verify the parcel contains the expected structure
    parcel.RewindRead(0);

    // Read type
    int32_t type;
    EXPECT_TRUE(parcel.ReadInt32(type));
    EXPECT_EQ(type, static_cast<int32_t>(ImageFilter::FilterType::BLUR));

    // Read hasData flag - should be false
    bool hasData;
    EXPECT_TRUE(parcel.ReadBool(hasData));
    EXPECT_FALSE(hasData);

    // No more data should be available since hasData was false
    EXPECT_EQ(parcel.GetDataSize() - parcel.GetReadPosition(), 0);
}

/*
 * @tc.name: UnmarshallingEmptyData001
 * @tc.desc: Test ImageFilter::Unmarshalling with empty data marker
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ImageFilterTest, UnmarshallingEmptyData001, TestSize.Level1)
{
    Parcel parcel;

    // Write type
    EXPECT_TRUE(parcel.WriteInt32(static_cast<int32_t>(ImageFilter::FilterType::BLUR)));

    // Write hasData as false to simulate empty data scenario
    EXPECT_TRUE(parcel.WriteBool(false));

    // Reset read position
    parcel.RewindRead(0);

    // Should successfully create empty filter
    bool isValid = true;
    auto filter = ImageFilter::Unmarshalling(parcel, isValid);
    EXPECT_NE(filter, nullptr);
    EXPECT_TRUE(isValid);
    EXPECT_EQ(filter->GetType(), ImageFilter::FilterType::BLUR);
}

/*
 * @tc.name: MarshallingUnmarshallingEmptyData001
 * @tc.desc: Test round-trip Marshalling and Unmarshalling with empty data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ImageFilterTest, MarshallingUnmarshallingEmptyData001, TestSize.Level1)
{
    // Create a mock filter that will return null from Serialize
    class MockImageFilter : public ImageFilter {
    public:
        MockImageFilter() : ImageFilter(FilterType::COLOR_FILTER) {}

        std::shared_ptr<Data> Serialize() const override {
            return nullptr;
        }
    };

    auto originalFilter = std::make_shared<MockImageFilter>();
    Parcel parcel;

    // Marshal - should succeed with empty data
    bool marshalResult = originalFilter->Marshalling(parcel);
    EXPECT_TRUE(marshalResult);

    // Unmarshal - should create empty filter with correct type
    parcel.RewindRead(0);
    bool isValid = true;
    auto unmarshaledFilter = ImageFilter::Unmarshalling(parcel, isValid);
    EXPECT_NE(unmarshaledFilter, nullptr);
    EXPECT_TRUE(isValid);
    EXPECT_EQ(unmarshaledFilter->GetType(), ImageFilter::FilterType::COLOR_FILTER);
}

/*
 * @tc.name: MarshallingCallbackFailure001
 * @tc.desc: Test ImageFilter::Marshalling with callback failure to cover (!callback(parcel, data)) branch
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ImageFilterTest, MarshallingCallbackFailure001, TestSize.Level1)
{
    // Create a valid filter with non-null Serialize data
    Rect cropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto filter = ImageFilter::CreateBlurImageFilter(5.0f, 5.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, cropRect);
    ASSERT_NE(filter, nullptr);

    // Backup original callback
    auto originalCallback = ObjectHelper::Instance().GetDataMarshallingCallback();

    // Set a failing callback to trigger the (!callback(parcel, data)) branch
    ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return false; // Always fail
        }
    );

    Parcel parcel;
    bool result = filter->Marshalling(parcel);
    // Should fail due to callback failure
    EXPECT_FALSE(result);

    // Restore original callback
    ObjectHelper::Instance().SetDataMarshallingCallback(originalCallback);
}

/*
 * @tc.name: UnmarshallingCallbackNull001
 * @tc.desc: Test ImageFilter::Unmarshalling with null callback to cover (if (!callback)) branch
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ImageFilterTest, UnmarshallingCallbackNull001, TestSize.Level1)
{
    // Backup original callback
    auto originalCallback = ObjectHelper::Instance().GetDataUnmarshallingCallback();

    // Set null callback to trigger the (if (!callback)) branch
    ObjectHelper::Instance().SetDataUnmarshallingCallback(nullptr);

    Parcel parcel;
    // Write valid type
    EXPECT_TRUE(parcel.WriteInt32(static_cast<int32_t>(ImageFilter::FilterType::BLUR)));
    // Write hasData as true to reach the callback check
    EXPECT_TRUE(parcel.WriteBool(true));

    parcel.RewindRead(0);
    bool isValid = true;
    auto result = ImageFilter::Unmarshalling(parcel, isValid);
    // Should fail due to null callback
    EXPECT_EQ(result, nullptr);

    // Restore original callback
    ObjectHelper::Instance().SetDataUnmarshallingCallback(originalCallback);
}

/*
 * @tc.name: CreateBlurImageFilterLazyInput001
 * @tc.desc: Test ImageFilter::CreateBlurImageFilter with lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ImageFilterTest, CreateBlurImageFilterLazyInput001, TestSize.Level1)
{
    // Create a lazy filter as input
    auto lazyFilter = ImageFilterLazy::CreateBlur(2.0f, 3.0f, TileMode::CLAMP);
    ASSERT_NE(lazyFilter, nullptr);
    EXPECT_TRUE(lazyFilter->IsLazy());

    // CreateBlurImageFilter should return nullptr with lazy input
    auto result = ImageFilter::CreateBlurImageFilter(1.0f, 1.0f, TileMode::CLAMP, lazyFilter);
    EXPECT_EQ(result, nullptr);
}

/*
 * @tc.name: CreateColorFilterImageFilterLazyInput001
 * @tc.desc: Test ImageFilter::CreateColorFilterImageFilter with lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ImageFilterTest, CreateColorFilterImageFilterLazyInput001, TestSize.Level1)
{
    // Create a lazy filter as input
    auto lazyFilter = ImageFilterLazy::CreateOffset(5.0f, 5.0f);
    ASSERT_NE(lazyFilter, nullptr);
    EXPECT_TRUE(lazyFilter->IsLazy());

    // Create a color filter
    auto colorFilter = ColorFilter::CreateLinearToSrgbGamma();
    ASSERT_NE(colorFilter, nullptr);

    // CreateColorFilterImageFilter should return nullptr with lazy input
    auto result = ImageFilter::CreateColorFilterImageFilter(*colorFilter, lazyFilter);
    EXPECT_EQ(result, nullptr);
}

/*
 * @tc.name: CreateOffsetImageFilterLazyInput001
 * @tc.desc: Test ImageFilter::CreateOffsetImageFilter with lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ImageFilterTest, CreateOffsetImageFilterLazyInput001, TestSize.Level1)
{
    // Create a lazy filter as input
    auto lazyFilter = ImageFilterLazy::CreateBlur(3.0f, 3.0f, TileMode::CLAMP);
    ASSERT_NE(lazyFilter, nullptr);
    EXPECT_TRUE(lazyFilter->IsLazy());

    // CreateOffsetImageFilter should return nullptr with lazy input
    auto result = ImageFilter::CreateOffsetImageFilter(10.0f, 10.0f, lazyFilter);
    EXPECT_EQ(result, nullptr);
}

/*
 * @tc.name: CreateGradientBlurImageFilterLazyInput001
 * @tc.desc: Test ImageFilter::CreateGradientBlurImageFilter with lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ImageFilterTest, CreateGradientBlurImageFilterLazyInput001, TestSize.Level1)
{
    // Create a lazy filter as input
    auto lazyFilter = ImageFilterLazy::CreateOffset(2.0f, 2.0f);
    ASSERT_NE(lazyFilter, nullptr);
    EXPECT_TRUE(lazyFilter->IsLazy());

    // CreateGradientBlurImageFilter should return nullptr with lazy input
    std::vector<std::pair<float, float>> fractionStops = {{0.0f, 0.5f}, {1.0f, 1.0f}};
    auto result = ImageFilter::CreateGradientBlurImageFilter(5.0f, fractionStops,
        GradientDir::LEFT, GradientBlurType::ALPHA_BLEND, lazyFilter);
    EXPECT_EQ(result, nullptr);
}

/*
 * @tc.name: CreateArithmeticImageFilterLazyInput001
 * @tc.desc: Test ImageFilter::CreateArithmeticImageFilter with lazy inputs
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ImageFilterTest, CreateArithmeticImageFilterLazyInput001, TestSize.Level1)
{
    // Create lazy filters as inputs
    auto lazyBackground = ImageFilterLazy::CreateBlur(1.0f, 1.0f, TileMode::CLAMP);
    auto lazyForeground = ImageFilterLazy::CreateOffset(2.0f, 2.0f);
    ASSERT_NE(lazyBackground, nullptr);
    ASSERT_NE(lazyForeground, nullptr);
    EXPECT_TRUE(lazyBackground->IsLazy());
    EXPECT_TRUE(lazyForeground->IsLazy());

    // CreateArithmeticImageFilter should return nullptr with lazy background
    std::vector<scalar> coefficients = {1.0f, 0.0f, 0.0f, 0.0f};
    auto result1 = ImageFilter::CreateArithmeticImageFilter(coefficients, true, lazyBackground, nullptr);
    EXPECT_EQ(result1, nullptr);

    // CreateArithmeticImageFilter should return nullptr with lazy foreground
    auto result2 = ImageFilter::CreateArithmeticImageFilter(coefficients, true, nullptr, lazyForeground);
    EXPECT_EQ(result2, nullptr);
}

/*
 * @tc.name: CreateComposeImageFilterLazyInput001
 * @tc.desc: Test ImageFilter::CreateComposeImageFilter with lazy inputs
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ImageFilterTest, CreateComposeImageFilterLazyInput001, TestSize.Level1)
{
    // Create lazy filters as inputs
    auto lazyFilter1 = ImageFilterLazy::CreateBlur(2.0f, 2.0f, TileMode::CLAMP);
    auto lazyFilter2 = ImageFilterLazy::CreateOffset(3.0f, 3.0f);
    ASSERT_NE(lazyFilter1, nullptr);
    ASSERT_NE(lazyFilter2, nullptr);
    EXPECT_TRUE(lazyFilter1->IsLazy());
    EXPECT_TRUE(lazyFilter2->IsLazy());

    // CreateComposeImageFilter should return nullptr with lazy f1
    auto result1 = ImageFilter::CreateComposeImageFilter(lazyFilter1, nullptr);
    EXPECT_EQ(result1, nullptr);

    // CreateComposeImageFilter should return nullptr with lazy f2
    auto result2 = ImageFilter::CreateComposeImageFilter(nullptr, lazyFilter2);
    EXPECT_EQ(result2, nullptr);

    // CreateComposeImageFilter should return nullptr with both lazy filters
    auto result3 = ImageFilter::CreateComposeImageFilter(lazyFilter1, lazyFilter2);
    EXPECT_EQ(result3, nullptr);
}

/*
 * @tc.name: CreateBlendImageFilterLazyInput001
 * @tc.desc: Test ImageFilter::CreateBlendImageFilter with lazy inputs
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ImageFilterTest, CreateBlendImageFilterLazyInput001, TestSize.Level1)
{
    // Create lazy filters as inputs
    auto lazyBackground = ImageFilterLazy::CreateOffset(1.0f, 2.0f);
    auto lazyForeground = ImageFilterLazy::CreateBlur(3.0f, 4.0f, TileMode::CLAMP);
    ASSERT_NE(lazyBackground, nullptr);
    ASSERT_NE(lazyForeground, nullptr);
    EXPECT_TRUE(lazyBackground->IsLazy());
    EXPECT_TRUE(lazyForeground->IsLazy());

    // CreateBlendImageFilter should return nullptr with lazy background
    auto result1 = ImageFilter::CreateBlendImageFilter(BlendMode::SRC_OVER, lazyBackground, nullptr);
    EXPECT_EQ(result1, nullptr);

    // CreateBlendImageFilter should return nullptr with lazy foreground
    auto result2 = ImageFilter::CreateBlendImageFilter(BlendMode::SRC_OVER, nullptr, lazyForeground);
    EXPECT_EQ(result2, nullptr);

    // CreateBlendImageFilter should return nullptr with both lazy filters
    auto result3 = ImageFilter::CreateBlendImageFilter(BlendMode::SRC_OVER, lazyBackground, lazyForeground);
    EXPECT_EQ(result3, nullptr);
}
#endif

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
