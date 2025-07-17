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
#include "effect/blur_image_filter_obj.h"
#include "effect/image_filter.h"
#include "effect/image_filter_lazy.h"
#include "utils/object_helper.h"
#ifdef ROSEN_OHOS
#include <parcel.h>
#include <message_parcel.h>
#endif
#include "transaction/rs_marshalling_helper.h"
#include "utils/log.h"
using namespace testing;
using namespace testing::ext;
using namespace OHOS::Rosen;

namespace OHOS {
namespace Rosen {
namespace Drawing {
class BlurImageFilterObjTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void BlurImageFilterObjTest::SetUpTestCase() {}
void BlurImageFilterObjTest::TearDownTestCase() {}
void BlurImageFilterObjTest::SetUp() {}
void BlurImageFilterObjTest::TearDown() {}

/*
 * @tc.name: CreateForUnmarshalling001
 * @tc.desc: Test BlurImageFilterObj::CreateForUnmarshalling
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, CreateForUnmarshalling001, TestSize.Level1)
{
    auto obj = BlurImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    EXPECT_EQ(obj->GetType(), static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(obj->GetSubType(), static_cast<int32_t>(ImageFilter::FilterType::BLUR));
}

/*
 * @tc.name: Create001
 * @tc.desc: Test BlurImageFilterObj::Create with valid parameters
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, Create001, TestSize.Level1)
{
    scalar sigmaX = 5.0f;
    scalar sigmaY = 10.0f;
    TileMode tileMode = TileMode::CLAMP;
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(2.0f, 2.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    auto obj = BlurImageFilterObj::Create(sigmaX, sigmaY, tileMode, input);
    EXPECT_TRUE(obj != nullptr);
    EXPECT_EQ(obj->GetType(), static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(obj->GetSubType(), static_cast<int32_t>(ImageFilter::FilterType::BLUR));
}

/*
 * @tc.name: Create002
 * @tc.desc: Test BlurImageFilterObj::Create with null input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, Create002, TestSize.Level1)
{
    scalar sigmaX = 3.0f;
    scalar sigmaY = 4.0f;
    TileMode tileMode = TileMode::REPEAT;
    std::shared_ptr<ImageFilter> nullInput = nullptr;
    auto obj = BlurImageFilterObj::Create(sigmaX, sigmaY, tileMode, nullInput);
    EXPECT_TRUE(obj != nullptr);
}

/*
 * @tc.name: Create003
 * @tc.desc: Test BlurImageFilterObj::Create with Lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, Create003, TestSize.Level1)
{
    scalar sigmaX = 8.0f;
    scalar sigmaY = 12.0f;
    TileMode tileMode = TileMode::MIRROR;
    auto lazyInput = ImageFilterLazy::CreateFromImageFilterObj(nullptr);
    auto obj = BlurImageFilterObj::Create(sigmaX, sigmaY, tileMode, lazyInput);
    EXPECT_TRUE(obj != nullptr);
    EXPECT_EQ(obj->GetType(), static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(obj->GetSubType(), static_cast<int32_t>(ImageFilter::FilterType::BLUR));
}

/*
 * @tc.name: GenerateBaseObject001
 * @tc.desc: Test BlurImageFilterObj::GenerateBaseObject with valid input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, GenerateBaseObject001, TestSize.Level1)
{
    scalar sigmaX = 6.0f;
    scalar sigmaY = 8.0f;
    TileMode tileMode = TileMode::CLAMP;
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(1.0f, 1.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    auto obj = BlurImageFilterObj::Create(sigmaX, sigmaY, tileMode, input);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
    auto imageFilter = std::static_pointer_cast<ImageFilter>(baseObject);
    EXPECT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: GenerateBaseObject002
 * @tc.desc: Test BlurImageFilterObj::GenerateBaseObject with null input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, GenerateBaseObject002, TestSize.Level1)
{
    scalar sigmaX = 4.0f;
    scalar sigmaY = 6.0f;
    TileMode tileMode = TileMode::REPEAT;
    std::shared_ptr<ImageFilter> nullInput = nullptr;
    auto obj = BlurImageFilterObj::Create(sigmaX, sigmaY, tileMode, nullInput);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
}

/*
 * @tc.name: GenerateBaseObject003
 * @tc.desc: Test BlurImageFilterObj::GenerateBaseObject with Lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, GenerateBaseObject003, TestSize.Level1)
{
    scalar sigmaX = 10.0f;
    scalar sigmaY = 15.0f;
    TileMode tileMode = TileMode::MIRROR;
    auto lazyInput = ImageFilterLazy::CreateFromImageFilterObj(nullptr);
    auto obj = BlurImageFilterObj::Create(sigmaX, sigmaY, tileMode, lazyInput);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
}

/*
 * @tc.name: CreateWithDifferentTileModes001
 * @tc.desc: Test BlurImageFilterObj::Create with different TileMode values
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, CreateWithDifferentTileModes001, TestSize.Level1)
{
    scalar sigmaX = 3.0f;
    scalar sigmaY = 3.0f;
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(1.0f, 1.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    std::vector<TileMode> tileModes = {
        TileMode::CLAMP,
        TileMode::REPEAT,
        TileMode::MIRROR,
        TileMode::DECAL
    };
    for (const auto& tileMode : tileModes) {
        auto obj = BlurImageFilterObj::Create(sigmaX, sigmaY, tileMode, input);
        EXPECT_TRUE(obj != nullptr);
        EXPECT_EQ(obj->GetType(), static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER));
        EXPECT_EQ(obj->GetSubType(), static_cast<int32_t>(ImageFilter::FilterType::BLUR));
        auto baseObject = obj->GenerateBaseObject();
        EXPECT_TRUE(baseObject != nullptr);
    }
}

#ifdef ROSEN_OHOS
/*
 * @tc.name: Marshalling001
 * @tc.desc: Test BlurImageFilterObj::Marshalling with non-Lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, Marshalling001, TestSize.Level1)
{
    ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return RSMarshallingHelper::Marshalling(parcel, data);
        });
    scalar sigmaX = 7.0f;
    scalar sigmaY = 9.0f;
    TileMode tileMode = TileMode::CLAMP;
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(2.0f, 2.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    auto obj = BlurImageFilterObj::Create(sigmaX, sigmaY, tileMode, input);
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_TRUE(result);
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
}

/*
 * @tc.name: Marshalling002
 * @tc.desc: Test BlurImageFilterObj::Marshalling with Lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, Marshalling002, TestSize.Level1)
{
    ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return RSMarshallingHelper::Marshalling(parcel, data);
        });
    scalar sigmaX = 5.0f;
    scalar sigmaY = 7.0f;
    TileMode tileMode = TileMode::REPEAT;
    auto lazyInput = ImageFilterLazy::CreateFromImageFilterObj(nullptr);
    auto obj = BlurImageFilterObj::Create(sigmaX, sigmaY, tileMode, lazyInput);
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_TRUE(result);
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
}

/*
 * @tc.name: Marshalling003
 * @tc.desc: Test BlurImageFilterObj::Marshalling with null input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, Marshalling003, TestSize.Level1)
{
    scalar sigmaX = 4.0f;
    scalar sigmaY = 6.0f;
    TileMode tileMode = TileMode::MIRROR;
    std::shared_ptr<ImageFilter> nullInput = nullptr;
    auto obj = BlurImageFilterObj::Create(sigmaX, sigmaY, tileMode, nullInput);
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_TRUE(result);
}

/*
 * @tc.name: Marshalling004
 * @tc.desc: Test BlurImageFilterObj::Marshalling without DataMarshallingCallback
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, Marshalling004, TestSize.Level1)
{
    scalar sigmaX = 3.0f;
    scalar sigmaY = 5.0f;
    TileMode tileMode = TileMode::DECAL;
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(1.0f, 1.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    auto obj = BlurImageFilterObj::Create(sigmaX, sigmaY, tileMode, input);
    EXPECT_TRUE(obj != nullptr);
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: Unmarshalling001
 * @tc.desc: Test BlurImageFilterObj::Unmarshalling with non-Lazy input data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, Unmarshalling001, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteFloat(8.0f); // sigmaX
    parcel.WriteFloat(12.0f); // sigmaY
    parcel.WriteInt32(static_cast<int32_t>(TileMode::CLAMP)); // tileMode
    parcel.WriteInt32(static_cast<int32_t>(ImageBlurType::GAUSS)); // blurType
    parcel.WriteFloat(0.0f); // cropRect left
    parcel.WriteFloat(0.0f); // cropRect top
    parcel.WriteFloat(100.0f); // cropRect right
    parcel.WriteFloat(100.0f); // cropRect bottom
    parcel.WriteBool(true); // hasInput = true
    parcel.WriteBool(false); // isLazy = false
    // No ImageFilter data written, so ImageFilter::Unmarshalling will fail
    auto obj = BlurImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: Unmarshalling002
 * @tc.desc: Test BlurImageFilterObj::Unmarshalling with Lazy input data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, Unmarshalling002, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteFloat(6.0f); // sigmaX
    parcel.WriteFloat(9.0f); // sigmaY
    parcel.WriteInt32(static_cast<int32_t>(TileMode::REPEAT)); // tileMode
    parcel.WriteInt32(static_cast<int32_t>(ImageBlurType::GAUSS)); // blurType
    parcel.WriteFloat(0.0f); // cropRect left
    parcel.WriteFloat(0.0f); // cropRect top
    parcel.WriteFloat(100.0f); // cropRect right
    parcel.WriteFloat(100.0f); // cropRect bottom
    parcel.WriteBool(true); // hasInput = true
    parcel.WriteBool(true); // isLazy = true
    // Write incomplete ImageFilterLazy data to cause ImageFilterLazy::Unmarshalling to fail
    parcel.WriteInt32(static_cast<int32_t>(Drawing::Object::ObjectType::IMAGE_FILTER));
    // Missing subType data will cause ImageFilterLazy::Unmarshalling to fail
    auto obj = BlurImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: Unmarshalling003
 * @tc.desc: Test BlurImageFilterObj::Unmarshalling without DataUnmarshallingCallback
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, Unmarshalling003, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteFloat(4.0f); // sigmaX
    parcel.WriteFloat(7.0f); // sigmaY
    parcel.WriteInt32(static_cast<int32_t>(TileMode::MIRROR)); // tileMode
    parcel.WriteBool(true); // hasInput = true
    parcel.WriteBool(false); // isLazy = false
    ObjectHelper::Instance().SetDataUnmarshallingCallback(nullptr);
    auto obj = BlurImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: Unmarshalling004
 * @tc.desc: Test BlurImageFilterObj::Unmarshalling depth protection
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, Unmarshalling004, TestSize.Level1)
{
    auto obj = BlurImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, ObjectHelper::MAX_NESTING_DEPTH);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: Unmarshalling005
 * @tc.desc: Test BlurImageFilterObj::Unmarshalling with no input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, Unmarshalling005, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteFloat(5.0f); // sigmaX
    parcel.WriteFloat(8.0f); // sigmaY
    parcel.WriteInt32(static_cast<int32_t>(TileMode::DECAL)); // tileMode
    parcel.WriteInt32(static_cast<int32_t>(ImageBlurType::GAUSS)); // blurType
    parcel.WriteFloat(0.0f); // cropRect left
    parcel.WriteFloat(0.0f); // cropRect top
    parcel.WriteFloat(100.0f); // cropRect right
    parcel.WriteFloat(100.0f); // cropRect bottom
    parcel.WriteBool(false); // hasInput = false
    auto obj = BlurImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid);
    EXPECT_TRUE(result);
    EXPECT_TRUE(isValid);
}

/*
 * @tc.name: MarshallingUnmarshallingRoundTrip001
 * @tc.desc: Test complete marshalling/unmarshalling round trip for BlurImageFilterObj
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, MarshallingUnmarshallingRoundTrip001, TestSize.Level1)
{
    scalar originalSigmaX = 10.0f;
    scalar originalSigmaY = 15.0f;
    TileMode originalTileMode = TileMode::CLAMP;
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto originalInput = ImageFilter::CreateBlurImageFilter(2.0f, 2.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    auto originalObj = BlurImageFilterObj::Create(originalSigmaX, originalSigmaY, originalTileMode, originalInput);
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
    MessageParcel parcel;
    // Write type and subType externally (as done by MarshallingDrawingObjectFromDrawCmdList)
    parcel.WriteInt32(originalObj->GetType());
    parcel.WriteInt32(originalObj->GetSubType());
    bool marshalResult = originalObj->Marshalling(parcel);
    EXPECT_TRUE(marshalResult);
    auto newObj = BlurImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(newObj != nullptr);
    int32_t type = parcel.ReadInt32();
    int32_t subType = parcel.ReadInt32();
    EXPECT_EQ(type, static_cast<int32_t>(Drawing::Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(subType, static_cast<int32_t>(ImageFilter::FilterType::BLUR));
    bool isValid = true;
    bool unmarshalResult = newObj->Unmarshalling(parcel, isValid);
    EXPECT_TRUE(unmarshalResult);
    EXPECT_TRUE(isValid);
    EXPECT_EQ(originalObj->GetType(), newObj->GetType());
    EXPECT_EQ(originalObj->GetSubType(), newObj->GetSubType());
    auto originalBaseObject = originalObj->GenerateBaseObject();
    auto newBaseObject = newObj->GenerateBaseObject();
    EXPECT_TRUE(originalBaseObject != nullptr);
    EXPECT_TRUE(newBaseObject != nullptr);
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
    ObjectHelper::Instance().SetDataUnmarshallingCallback(nullptr);
}

/*
 * @tc.name: DepthProtectionTest001
 * @tc.desc: Test BlurImageFilterObj depth protection against malicious nesting
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, DepthProtectionTest001, TestSize.Level1)
{
    auto obj = BlurImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    int32_t maliciousDepth = ObjectHelper::MAX_NESTING_DEPTH - 1;
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, maliciousDepth);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: DepthProtectionTest002
 * @tc.desc: Test BlurImageFilterObj depth protection with exact limit
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, DepthProtectionTest002, TestSize.Level1)
{
    auto obj = BlurImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    int32_t exactLimitDepth = ObjectHelper::MAX_NESTING_DEPTH;
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, exactLimitDepth);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: EdgeCases001
 * @tc.desc: Test edge cases with extreme sigma values
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, EdgeCases001, TestSize.Level1)
{
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(1.0f, 1.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    TileMode tileMode = TileMode::CLAMP;
    scalar extremeSigmaX = 1000.0f;
    scalar extremeSigmaY = 2000.0f;
    auto obj = BlurImageFilterObj::Create(extremeSigmaX, extremeSigmaY, tileMode, input);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
}

/*
 * @tc.name: EdgeCases002
 * @tc.desc: Test edge cases with zero sigma values
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(BlurImageFilterObjTest, EdgeCases002, TestSize.Level1)
{
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(1.0f, 1.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    TileMode tileMode = TileMode::REPEAT;
    scalar zeroSigmaX = 0.0f;
    scalar zeroSigmaY = 0.0f;
    auto obj = BlurImageFilterObj::Create(zeroSigmaX, zeroSigmaY, tileMode, input);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
}

/*
 * @tc.name: UnmarshallingReadSigmaXFailure001
 * @tc.desc: Test BlurImageFilterObj::Unmarshalling with parcel.ReadFloat(sigmaX_) failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(BlurImageFilterObjTest, UnmarshallingReadSigmaXFailure001, TestSize.Level1)
{
    auto obj = BlurImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);

    // Create an empty Parcel - ReadFloat will fail due to no data
    MessageParcel emptyParcel;
    bool isValid = true;
    bool result = obj->Unmarshalling(emptyParcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingReadSigmaYFailure001
 * @tc.desc: Test BlurImageFilterObj::Unmarshalling with parcel.ReadFloat(sigmaY_) failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(BlurImageFilterObjTest, UnmarshallingReadSigmaYFailure001, TestSize.Level1)
{
    auto obj = BlurImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);

    // Create a Parcel with only sigmaX - sigmaY read will fail
    MessageParcel parcel;
    parcel.WriteFloat(5.0f); // sigmaX
    // No sigmaY written, so ReadFloat(sigmaY_) will fail
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingReadTileModeFailure001
 * @tc.desc: Test BlurImageFilterObj::Unmarshalling with parcel.ReadInt32(tileModeValue) failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(BlurImageFilterObjTest, UnmarshallingReadTileModeFailure001, TestSize.Level1)
{
    auto obj = BlurImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);

    // Create a Parcel with sigmaX and sigmaY only - tileMode read will fail
    MessageParcel parcel;
    parcel.WriteFloat(5.0f); // sigmaX
    parcel.WriteFloat(6.0f); // sigmaY
    // No tileMode written, so ReadInt32(tileModeValue) will fail
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingReadBlurTypeFailure001
 * @tc.desc: Test BlurImageFilterObj::Unmarshalling with parcel.ReadInt32(blurTypeValue) failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(BlurImageFilterObjTest, UnmarshallingReadBlurTypeFailure001, TestSize.Level1)
{
    auto obj = BlurImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);

    // Create a Parcel missing blurType - blurType read will fail
    MessageParcel parcel;
    parcel.WriteFloat(5.0f); // sigmaX
    parcel.WriteFloat(6.0f); // sigmaY
    parcel.WriteInt32(static_cast<int32_t>(TileMode::CLAMP)); // tileMode
    // No blurType written, so ReadInt32(blurTypeValue) will fail
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingReadCropRectFailure001
 * @tc.desc: Test BlurImageFilterObj::Unmarshalling with cropRect read failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(BlurImageFilterObjTest, UnmarshallingReadCropRectFailure001, TestSize.Level1)
{
    auto obj = BlurImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);

    // Create a Parcel missing cropRect components - cropRect read will fail
    MessageParcel parcel;
    parcel.WriteFloat(5.0f); // sigmaX
    parcel.WriteFloat(6.0f); // sigmaY
    parcel.WriteInt32(static_cast<int32_t>(TileMode::CLAMP)); // tileMode
    parcel.WriteInt32(static_cast<int32_t>(ImageBlurType::GAUSS)); // blurType
    parcel.WriteFloat(0.0f); // left
    parcel.WriteFloat(0.0f); // top
    // Missing right and bottom, so cropRect read will fail
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingReadHasInputFailure001
 * @tc.desc: Test BlurImageFilterObj::Unmarshalling with parcel.ReadBool(hasInput) failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(BlurImageFilterObjTest, UnmarshallingReadHasInputFailure001, TestSize.Level1)
{
    auto obj = BlurImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);

    // Create a Parcel missing hasInput flag - hasInput read will fail
    MessageParcel parcel;
    parcel.WriteFloat(5.0f); // sigmaX
    parcel.WriteFloat(6.0f); // sigmaY
    parcel.WriteInt32(static_cast<int32_t>(TileMode::CLAMP)); // tileMode
    parcel.WriteInt32(static_cast<int32_t>(ImageBlurType::GAUSS)); // blurType
    parcel.WriteFloat(0.0f); // left
    parcel.WriteFloat(0.0f); // top
    parcel.WriteFloat(100.0f); // right
    parcel.WriteFloat(100.0f); // bottom
    // No hasInput written, so ReadBool(hasInput) will fail
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingReadIsLazyFailure001
 * @tc.desc: Test BlurImageFilterObj::Unmarshalling with parcel.ReadBool(isLazy) failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(BlurImageFilterObjTest, UnmarshallingReadIsLazyFailure001, TestSize.Level1)
{
    auto obj = BlurImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);

    // Create a Parcel missing isLazy flag - isLazy read will fail
    MessageParcel parcel;
    parcel.WriteFloat(5.0f); // sigmaX
    parcel.WriteFloat(6.0f); // sigmaY
    parcel.WriteInt32(static_cast<int32_t>(TileMode::CLAMP)); // tileMode
    parcel.WriteInt32(static_cast<int32_t>(ImageBlurType::GAUSS)); // blurType
    parcel.WriteFloat(0.0f); // left
    parcel.WriteFloat(0.0f); // top
    parcel.WriteFloat(100.0f); // right
    parcel.WriteFloat(100.0f); // bottom
    parcel.WriteBool(true); // hasInput = true
    // No isLazy written, so ReadBool(isLazy) will fail
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}
#endif
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS