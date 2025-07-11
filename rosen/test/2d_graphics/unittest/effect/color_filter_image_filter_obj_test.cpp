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
#include "effect/color_filter_image_filter_obj.h"
#include "effect/color_filter.h"
#include "effect/image_filter.h"
#include "effect/image_filter_lazy.h"
#include "utils/object_helper.h"
#ifdef ROSEN_OHOS
#include <parcel.h>
#include <message_parcel.h>
#endif
#include "transaction/rs_marshalling_helper.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Rosen;

namespace OHOS {
namespace Rosen {
namespace Drawing {
class ColorFilterImageFilterObjTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void ColorFilterImageFilterObjTest::SetUpTestCase() {}
void ColorFilterImageFilterObjTest::TearDownTestCase() {}
void ColorFilterImageFilterObjTest::SetUp() {}
void ColorFilterImageFilterObjTest::TearDown() {}

/*
 * @tc.name: CreateForUnmarshalling001
 * @tc.desc: Test ColorFilterImageFilterObj::CreateForUnmarshalling
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, CreateForUnmarshalling001, TestSize.Level1)
{
    auto obj = ColorFilterImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    EXPECT_EQ(obj->GetType(), static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(obj->GetSubType(), static_cast<int32_t>(ImageFilter::FilterType::COLOR_FILTER));
}

/*
 * @tc.name: Create001
 * @tc.desc: Test ColorFilterImageFilterObj::Create with valid parameters
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, Create001, TestSize.Level1)
{
    auto colorFilter = ColorFilter::CreateBlendModeColorFilter(0xFF0000FF, BlendMode::SRC_OVER);
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(2.0f, 2.0f, TileMode::CLAMP, nullptr, ImageBlurType::GAUSS, blurCropRect);
    auto obj = ColorFilterImageFilterObj::Create(colorFilter, input);
    EXPECT_TRUE(obj != nullptr);
    EXPECT_EQ(obj->GetType(), static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(obj->GetSubType(), static_cast<int32_t>(ImageFilter::FilterType::COLOR_FILTER));
}

/*
 * @tc.name: Create002
 * @tc.desc: Test ColorFilterImageFilterObj::Create with null input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, Create002, TestSize.Level1)
{
    auto colorFilter = ColorFilter::CreateBlendModeColorFilter(0xFF00FF00, BlendMode::MULTIPLY);
    std::shared_ptr<ImageFilter> nullInput = nullptr;
    auto obj = ColorFilterImageFilterObj::Create(colorFilter, nullInput);
    EXPECT_TRUE(obj != nullptr);
}

/*
 * @tc.name: Create003
 * @tc.desc: Test ColorFilterImageFilterObj::Create with null ColorFilter
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, Create003, TestSize.Level1)
{
    std::shared_ptr<ColorFilter> nullColorFilter = nullptr;
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(1.0f, 1.0f, TileMode::CLAMP, nullptr, ImageBlurType::GAUSS, blurCropRect);
    auto obj = ColorFilterImageFilterObj::Create(nullColorFilter, input);
    EXPECT_TRUE(obj != nullptr);
}

/*
 * @tc.name: Create004
 * @tc.desc: Test ColorFilterImageFilterObj::Create with Lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, Create004, TestSize.Level1)
{
    auto colorFilter = ColorFilter::CreateBlendModeColorFilter(0xFFFF0000, BlendMode::SCREEN);
    auto lazyInput = ImageFilterLazy::CreateFromImageFilterObj(nullptr);
    auto obj = ColorFilterImageFilterObj::Create(colorFilter, lazyInput);
    EXPECT_TRUE(obj != nullptr);
    EXPECT_EQ(obj->GetType(), static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(obj->GetSubType(), static_cast<int32_t>(ImageFilter::FilterType::COLOR_FILTER));
}

/*
 * @tc.name: GenerateBaseObject001
 * @tc.desc: Test ColorFilterImageFilterObj::GenerateBaseObject with valid ColorFilter
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, GenerateBaseObject001, TestSize.Level1)
{
    auto colorFilter = ColorFilter::CreateBlendModeColorFilter(0xFF888888, BlendMode::OVERLAY);
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(3.0f, 3.0f, TileMode::CLAMP, nullptr, ImageBlurType::GAUSS, blurCropRect);
    auto obj = ColorFilterImageFilterObj::Create(colorFilter, input);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
    auto imageFilter = std::static_pointer_cast<ImageFilter>(baseObject);
    EXPECT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: GenerateBaseObject002
 * @tc.desc: Test ColorFilterImageFilterObj::GenerateBaseObject with null ColorFilter
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, GenerateBaseObject002, TestSize.Level1)
{
    std::shared_ptr<ColorFilter> nullColorFilter = nullptr;
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(2.0f, 2.0f, TileMode::CLAMP, nullptr, ImageBlurType::GAUSS, blurCropRect);
    auto obj = ColorFilterImageFilterObj::Create(nullColorFilter, input);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject == nullptr);
}

/*
 * @tc.name: GenerateBaseObject003
 * @tc.desc: Test ColorFilterImageFilterObj::GenerateBaseObject with null input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, GenerateBaseObject003, TestSize.Level1)
{
    auto colorFilter = ColorFilter::CreateBlendModeColorFilter(0xFF123456, BlendMode::DARKEN);
    std::shared_ptr<ImageFilter> nullInput = nullptr;
    auto obj = ColorFilterImageFilterObj::Create(colorFilter, nullInput);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
}

/*
 * @tc.name: GenerateBaseObject004
 * @tc.desc: Test ColorFilterImageFilterObj::GenerateBaseObject with Lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, GenerateBaseObject004, TestSize.Level1)
{
    auto colorFilter = ColorFilter::CreateBlendModeColorFilter(0xFF654321, BlendMode::LIGHTEN);
    auto lazyInput = ImageFilterLazy::CreateFromImageFilterObj(nullptr);
    auto obj = ColorFilterImageFilterObj::Create(colorFilter, lazyInput);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
}

/*
 * @tc.name: CreateWithDifferentBlendModes001
 * @tc.desc: Test ColorFilterImageFilterObj::Create with different BlendMode values
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, CreateWithDifferentBlendModes001, TestSize.Level1)
{
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(1.0f, 1.0f, TileMode::CLAMP, nullptr, ImageBlurType::GAUSS, blurCropRect);
    std::vector<BlendMode> blendModes = {
        BlendMode::SRC_OVER,
        BlendMode::MULTIPLY,
        BlendMode::SCREEN,
        BlendMode::OVERLAY,
        BlendMode::DARKEN,
        BlendMode::LIGHTEN
    };
    for (const auto& blendMode : blendModes) {
        auto colorFilter = ColorFilter::CreateBlendModeColorFilter(0xFF333333, blendMode);
        auto obj = ColorFilterImageFilterObj::Create(colorFilter, input);
        EXPECT_TRUE(obj != nullptr);
        EXPECT_EQ(obj->GetType(), static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER));
        EXPECT_EQ(obj->GetSubType(), static_cast<int32_t>(ImageFilter::FilterType::COLOR_FILTER));
        auto baseObject = obj->GenerateBaseObject();
        EXPECT_TRUE(baseObject != nullptr);
    }
}

#ifdef ROSEN_OHOS
/*
 * @tc.name: Marshalling001
 * @tc.desc: Test ColorFilterImageFilterObj::Marshalling with non-Lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, Marshalling001, TestSize.Level1)
{
    ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return RSMarshallingHelper::Marshalling(parcel, data);
        });
    auto colorFilter = ColorFilter::CreateBlendModeColorFilter(0xFF999999, BlendMode::SRC_OVER);
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(2.0f, 2.0f, TileMode::CLAMP, nullptr, ImageBlurType::GAUSS, blurCropRect);
    auto obj = ColorFilterImageFilterObj::Create(colorFilter, input);
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_TRUE(result);
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
}

/*
 * @tc.name: Marshalling002
 * @tc.desc: Test ColorFilterImageFilterObj::Marshalling with Lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, Marshalling002, TestSize.Level1)
{
    ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return RSMarshallingHelper::Marshalling(parcel, data);
        });
    auto colorFilter = ColorFilter::CreateBlendModeColorFilter(0xFF777777, BlendMode::MULTIPLY);
    auto lazyInput = ImageFilterLazy::CreateFromImageFilterObj(nullptr);
    auto obj = ColorFilterImageFilterObj::Create(colorFilter, lazyInput);
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_TRUE(result);
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
}

/*
 * @tc.name: Marshalling003
 * @tc.desc: Test ColorFilterImageFilterObj::Marshalling with null input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, Marshalling003, TestSize.Level1)
{
    ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return RSMarshallingHelper::Marshalling(parcel, data);
        });
    auto colorFilter = ColorFilter::CreateBlendModeColorFilter(0xFF555555, BlendMode::SCREEN);
    std::shared_ptr<ImageFilter> nullInput = nullptr;
    auto obj = ColorFilterImageFilterObj::Create(colorFilter, nullInput);
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_TRUE(result);
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
}

/*
 * @tc.name: Marshalling004
 * @tc.desc: Test ColorFilterImageFilterObj::Marshalling with null ColorFilter
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, Marshalling004, TestSize.Level1)
{
    std::shared_ptr<ColorFilter> nullColorFilter = nullptr;
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(1.0f, 1.0f, TileMode::CLAMP, nullptr, ImageBlurType::GAUSS, blurCropRect);
    auto obj = ColorFilterImageFilterObj::Create(nullColorFilter, input);
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: Marshalling005
 * @tc.desc: Test ColorFilterImageFilterObj::Marshalling without DataMarshallingCallback
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, Marshalling005, TestSize.Level1)
{
    auto colorFilter = ColorFilter::CreateBlendModeColorFilter(0xFF444444, BlendMode::OVERLAY);
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(1.0f, 1.0f, TileMode::CLAMP, nullptr, ImageBlurType::GAUSS, blurCropRect);
    auto obj = ColorFilterImageFilterObj::Create(colorFilter, input);
    EXPECT_TRUE(obj != nullptr);
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: Unmarshalling001
 * @tc.desc: Test ColorFilterImageFilterObj::Unmarshalling with non-Lazy input data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, Unmarshalling001, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteBool(true); // hasInput = true
    parcel.WriteBool(false); // isLazy = false
    auto obj = ColorFilterImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool result = obj->Unmarshalling(parcel);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: Unmarshalling002
 * @tc.desc: Test ColorFilterImageFilterObj::Unmarshalling with Lazy input data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, Unmarshalling002, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteBool(true); // hasInput = true
    parcel.WriteBool(true); // isLazy = true
    parcel.WriteInt32(static_cast<int32_t>(Drawing::Object::ObjectType::IMAGE_FILTER));
    parcel.WriteInt32(static_cast<int32_t>(ImageFilter::FilterType::BLUR));
    auto obj = ColorFilterImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool result = obj->Unmarshalling(parcel);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: Unmarshalling003
 * @tc.desc: Test ColorFilterImageFilterObj::Unmarshalling without DataUnmarshallingCallback
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, Unmarshalling003, TestSize.Level1)
{
    MessageParcel parcel;
    ObjectHelper::Instance().SetDataUnmarshallingCallback(nullptr);
    auto obj = ColorFilterImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool result = obj->Unmarshalling(parcel);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: Unmarshalling004
 * @tc.desc: Test ColorFilterImageFilterObj::Unmarshalling depth protection
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, Unmarshalling004, TestSize.Level1)
{
    auto obj = ColorFilterImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool result = obj->Unmarshalling(parcel, ObjectHelper::MAX_NESTING_DEPTH);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: Unmarshalling005
 * @tc.desc: Test ColorFilterImageFilterObj::Unmarshalling with no input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, Unmarshalling005, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteBool(false); // hasInput = false
    ObjectHelper::Instance().SetDataUnmarshallingCallback(
        [](Parcel& parcel) -> std::shared_ptr<Drawing::Data> {
            std::shared_ptr<Drawing::Data> data;
            if (RSMarshallingHelper::Unmarshalling(parcel, data)) {
                return data;
            }
            return nullptr;
        });
    auto obj = ColorFilterImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool result = obj->Unmarshalling(parcel);
    EXPECT_FALSE(result);
    ObjectHelper::Instance().SetDataUnmarshallingCallback(nullptr);
}

/*
 * @tc.name: MarshallingUnmarshallingRoundTrip001
 * @tc.desc: Test complete marshalling/unmarshalling round trip for ColorFilterImageFilterObj
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, MarshallingUnmarshallingRoundTrip001, TestSize.Level1)
{
    auto originalColorFilter = ColorFilter::CreateBlendModeColorFilter(0xFFABCDEF, BlendMode::SRC_OVER);
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto originalInput = ImageFilter::CreateBlurImageFilter(3.0f, 3.0f, TileMode::CLAMP, nullptr, ImageBlurType::GAUSS, blurCropRect);
    auto originalObj = ColorFilterImageFilterObj::Create(originalColorFilter, originalInput);
    EXPECT_TRUE(originalObj != nullptr);
    ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return RSMarshallingHelper::Marshalling(parcel, data);
        });
    ObjectHelper::Instance().SetDataUnmarshallingCallback(
        [](Parcel& parcel) -> std::shared_ptr<Drawing::Data> {
            std::shared_ptr<Drawing::Data> data;
            if (RSMarshallingHelper::Unmarshalling(parcel, data)) {
                return data;
            }
            return nullptr;
        });
    // Marshal original object
    MessageParcel parcel;
    bool marshalResult = originalObj->Marshalling(parcel);
    EXPECT_TRUE(marshalResult);
    
    // Get original marshalled data for comparison
    size_t originalDataSize = parcel.GetDataSize();
    EXPECT_GT(originalDataSize, 0);
    
    // Reset parcel for reading
    parcel.RewindRead(0);
    
    auto newObj = ColorFilterImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(newObj != nullptr);
    int32_t type = parcel.ReadInt32();
    int32_t subType = parcel.ReadInt32();
    EXPECT_EQ(type, static_cast<int32_t>(Drawing::Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(subType, static_cast<int32_t>(ImageFilter::FilterType::COLOR_FILTER));
    bool unmarshalResult = newObj->Unmarshalling(parcel);
    EXPECT_TRUE(unmarshalResult);
    EXPECT_EQ(originalObj->GetType(), newObj->GetType());
    EXPECT_EQ(originalObj->GetSubType(), newObj->GetSubType());
    auto originalBaseObject = originalObj->GenerateBaseObject();
    auto newBaseObject = newObj->GenerateBaseObject();
    EXPECT_TRUE(originalBaseObject != nullptr);
    EXPECT_TRUE(newBaseObject != nullptr);
    
    // Memory content comparison - marshal the unmarshalled object and compare
    MessageParcel parcel2;
    bool marshalResult2 = newObj->Marshalling(parcel2);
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
        EXPECT_TRUE(contentMatches) << "Marshalled data content does not match for ColorFilterImageFilterObj";
    }
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
    ObjectHelper::Instance().SetDataUnmarshallingCallback(nullptr);
}

/*
 * @tc.name: DepthProtectionTest001
 * @tc.desc: Test ColorFilterImageFilterObj depth protection against malicious nesting
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, DepthProtectionTest001, TestSize.Level1)
{
    auto obj = ColorFilterImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    int32_t maliciousDepth = ObjectHelper::MAX_NESTING_DEPTH - 1;
    bool result = obj->Unmarshalling(parcel, maliciousDepth);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: DepthProtectionTest002
 * @tc.desc: Test ColorFilterImageFilterObj depth protection with exact limit
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, DepthProtectionTest002, TestSize.Level1)
{
    auto obj = ColorFilterImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    int32_t exactLimitDepth = ObjectHelper::MAX_NESTING_DEPTH;
    bool result = obj->Unmarshalling(parcel, exactLimitDepth);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: EdgeCases001
 * @tc.desc: Test edge cases with extreme color values
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, EdgeCases001, TestSize.Level1)
{
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(1.0f, 1.0f, TileMode::CLAMP, nullptr, ImageBlurType::GAUSS, blurCropRect);
    ColorQuad extremeColor = 0xFFFFFFFF;
    auto colorFilter = ColorFilter::CreateBlendModeColorFilter(extremeColor, BlendMode::SRC_OVER);
    auto obj = ColorFilterImageFilterObj::Create(colorFilter, input);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
}

/*
 * @tc.name: EdgeCases002
 * @tc.desc: Test edge cases with transparent color
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ColorFilterImageFilterObjTest, EdgeCases002, TestSize.Level1)
{
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(1.0f, 1.0f, TileMode::CLAMP, nullptr, ImageBlurType::GAUSS, blurCropRect);
    ColorQuad transparentColor = 0x00000000;
    auto colorFilter = ColorFilter::CreateBlendModeColorFilter(transparentColor, BlendMode::SRC_OVER);
    auto obj = ColorFilterImageFilterObj::Create(colorFilter, input);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
}
#endif
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS