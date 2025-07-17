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
#include "effect/offset_image_filter_obj.h"
#include "effect/image_filter.h"
#include "effect/image_filter_lazy.h"
#include "utils/rect.h"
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
class OffsetImageFilterObjTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void OffsetImageFilterObjTest::SetUpTestCase() {}
void OffsetImageFilterObjTest::TearDownTestCase() {}
void OffsetImageFilterObjTest::SetUp() {}
void OffsetImageFilterObjTest::TearDown() {}

/*
 * @tc.name: CreateForUnmarshalling001
 * @tc.desc: Test OffsetImageFilterObj::CreateForUnmarshalling
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, CreateForUnmarshalling001, TestSize.Level1)
{
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    EXPECT_EQ(obj->GetType(), static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(obj->GetSubType(), static_cast<int32_t>(ImageFilter::FilterType::OFFSET));
}

/*
 * @tc.name: Create001
 * @tc.desc: Test OffsetImageFilterObj::Create with valid parameters
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, Create001, TestSize.Level1)
{
    scalar dx = 10.0f;
    scalar dy = 20.0f;
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(5.0f, 5.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    Rect cropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto obj = OffsetImageFilterObj::Create(dx, dy, input, cropRect);
    EXPECT_TRUE(obj != nullptr);
    EXPECT_EQ(obj->GetType(), static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(obj->GetSubType(), static_cast<int32_t>(ImageFilter::FilterType::OFFSET));
}

/*
 * @tc.name: Create002
 * @tc.desc: Test OffsetImageFilterObj::Create with null input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, Create002, TestSize.Level1)
{
    scalar dx = 5.0f;
    scalar dy = 15.0f;
    std::shared_ptr<ImageFilter> nullInput = nullptr;
    Rect cropRect(0.0f, 0.0f, 50.0f, 50.0f);
    auto obj = OffsetImageFilterObj::Create(dx, dy, nullInput, cropRect);
    EXPECT_TRUE(obj != nullptr);
}

/*
 * @tc.name: Create003
 * @tc.desc: Test OffsetImageFilterObj::Create with Lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, Create003, TestSize.Level1)
{
    scalar dx = 8.0f;
    scalar dy = 12.0f;
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto baseInput = ImageFilter::CreateBlurImageFilter(3.0f, 3.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    auto lazyInput = ImageFilterLazy::CreateFromImageFilterObj(nullptr);
    Rect cropRect(10.0f, 20.0f, 110.0f, 120.0f);
    auto obj = OffsetImageFilterObj::Create(dx, dy, lazyInput, cropRect);
    EXPECT_TRUE(obj != nullptr);
    EXPECT_EQ(obj->GetType(), static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(obj->GetSubType(), static_cast<int32_t>(ImageFilter::FilterType::OFFSET));
}

/*
 * @tc.name: GenerateBaseObject001
 * @tc.desc: Test OffsetImageFilterObj::GenerateBaseObject with valid input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, GenerateBaseObject001, TestSize.Level1)
{
    scalar dx = 15.0f;
    scalar dy = 25.0f;
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(2.0f, 2.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    Rect cropRect(5.0f, 5.0f, 95.0f, 95.0f);
    auto obj = OffsetImageFilterObj::Create(dx, dy, input, cropRect);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
    auto imageFilter = std::static_pointer_cast<ImageFilter>(baseObject);
    EXPECT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: GenerateBaseObject002
 * @tc.desc: Test OffsetImageFilterObj::GenerateBaseObject with null input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, GenerateBaseObject002, TestSize.Level1)
{
    scalar dx = 10.0f;
    scalar dy = 10.0f;
    std::shared_ptr<ImageFilter> nullInput = nullptr;
    Rect cropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto obj = OffsetImageFilterObj::Create(dx, dy, nullInput, cropRect);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
}

/*
 * @tc.name: GenerateBaseObject003
 * @tc.desc: Test OffsetImageFilterObj::GenerateBaseObject with Lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, GenerateBaseObject003, TestSize.Level1)
{
    scalar dx = 20.0f;
    scalar dy = 30.0f;
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto baseInput = ImageFilter::CreateBlurImageFilter(4.0f, 4.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    auto lazyInput = ImageFilterLazy::CreateFromImageFilterObj(nullptr);
    Rect cropRect(0.0f, 0.0f, 200.0f, 200.0f);
    auto obj = OffsetImageFilterObj::Create(dx, dy, lazyInput, cropRect);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
}

/*
 * @tc.name: GenerateBaseObject004
 * @tc.desc: Test OffsetImageFilterObj::GenerateBaseObject with Lazy input Materialize failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, GenerateBaseObject004, TestSize.Level1)
{
    scalar dx = 5.0f;
    scalar dy = 5.0f;
    auto lazyInput = ImageFilterLazy::CreateFromImageFilterObj(nullptr);
    Rect cropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto obj = OffsetImageFilterObj::Create(dx, dy, lazyInput, cropRect);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
}

/*
 * @tc.name: CreateWithDifferentOffsets001
 * @tc.desc: Test OffsetImageFilterObj::Create with different offset values
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, CreateWithDifferentOffsets001, TestSize.Level1)
{
    Rect cropRect(0.0f, 0.0f, 100.0f, 100.0f);
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(1.0f, 1.0f,
        TileMode::CLAMP, nullptr, ImageBlurType::GAUSS, blurCropRect);
    std::vector<std::pair<scalar, scalar>> offsets = {
        {0.0f, 0.0f},
        {10.5f, 20.5f},
        {-15.0f, 25.0f},
        {100.0f, -50.0f},
        {-30.0f, -40.0f}
    };
    for (const auto& offset : offsets) {
        auto obj = OffsetImageFilterObj::Create(offset.first, offset.second, input, cropRect);
        EXPECT_TRUE(obj != nullptr);
        EXPECT_EQ(obj->GetType(), static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER));
        EXPECT_EQ(obj->GetSubType(), static_cast<int32_t>(ImageFilter::FilterType::OFFSET));
        auto baseObject = obj->GenerateBaseObject();
        EXPECT_TRUE(baseObject != nullptr);
    }
}

#ifdef ROSEN_OHOS
/*
 * @tc.name: Marshalling001
 * @tc.desc: Test OffsetImageFilterObj::Marshalling with non-Lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, Marshalling001, TestSize.Level1)
{
    ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return RSMarshallingHelper::Marshalling(parcel, data);
        });
    scalar dx = 12.0f;
    scalar dy = 18.0f;
    Rect cropRect(10.0f, 20.0f, 110.0f, 120.0f);
    auto input = ImageFilter::CreateBlurImageFilter(3.0f, 3.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, cropRect);
    auto obj = OffsetImageFilterObj::Create(dx, dy, input, cropRect);
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_TRUE(result);
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
}

/*
 * @tc.name: Marshalling002
 * @tc.desc: Test OffsetImageFilterObj::Marshalling with Lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, Marshalling002, TestSize.Level1)
{
    ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return RSMarshallingHelper::Marshalling(parcel, data);
        });
    scalar dx = 15.0f;
    scalar dy = 25.0f;
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto baseInput = ImageFilter::CreateBlurImageFilter(2.0f, 2.0f,
        TileMode::CLAMP, nullptr, ImageBlurType::GAUSS, blurCropRect);
    auto lazyInput = ImageFilterLazy::CreateFromImageFilterObj(nullptr);
    Rect cropRect(5.0f, 15.0f, 105.0f, 115.0f);
    auto obj = OffsetImageFilterObj::Create(dx, dy, lazyInput, cropRect);
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_TRUE(result);
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
}

/*
 * @tc.name: Marshalling003
 * @tc.desc: Test OffsetImageFilterObj::Marshalling with null input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, Marshalling003, TestSize.Level1)
{
    scalar dx = 8.0f;
    scalar dy = 12.0f;
    std::shared_ptr<ImageFilter> nullInput = nullptr;
    Rect cropRect(0.0f, 0.0f, 50.0f, 50.0f);
    auto obj = OffsetImageFilterObj::Create(dx, dy, nullInput, cropRect);
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_TRUE(result);
}

/*
 * @tc.name: Marshalling004
 * @tc.desc: Test OffsetImageFilterObj::Marshalling without DataMarshallingCallback
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, Marshalling004, TestSize.Level1)
{
    scalar dx = 10.0f;
    scalar dy = 20.0f;
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(2.0f, 2.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    Rect cropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto obj = OffsetImageFilterObj::Create(dx, dy, input, cropRect);
    EXPECT_TRUE(obj != nullptr);
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: Unmarshalling001
 * @tc.desc: Test OffsetImageFilterObj::Unmarshalling with non-Lazy input data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, Unmarshalling001, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteFloat(15.0f); // dx
    parcel.WriteFloat(25.0f); // dy
    parcel.WriteFloat(10.0f); // left
    parcel.WriteFloat(20.0f); // top
    parcel.WriteFloat(110.0f); // right
    parcel.WriteFloat(120.0f); // bottom
    parcel.WriteBool(true); // hasInput = true
    parcel.WriteBool(false); // isLazy = false
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: Unmarshalling002
 * @tc.desc: Test OffsetImageFilterObj::Unmarshalling with Lazy input data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, Unmarshalling002, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteFloat(8.0f); // dx
    parcel.WriteFloat(12.0f); // dy
    parcel.WriteFloat(5.0f); // left
    parcel.WriteFloat(10.0f); // top
    parcel.WriteFloat(105.0f); // right
    parcel.WriteFloat(110.0f); // bottom
    parcel.WriteBool(true); // hasInput = true
    parcel.WriteBool(true); // isLazy = true
    parcel.WriteInt32(static_cast<int32_t>(Drawing::Object::ObjectType::IMAGE_FILTER));
    parcel.WriteInt32(static_cast<int32_t>(ImageFilter::FilterType::BLUR));
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: Unmarshalling003
 * @tc.desc: Test OffsetImageFilterObj::Unmarshalling without DataUnmarshallingCallback
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, Unmarshalling003, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteFloat(20.0f); // dx
    parcel.WriteFloat(30.0f); // dy
    parcel.WriteFloat(15.0f); // left
    parcel.WriteFloat(25.0f); // top
    parcel.WriteFloat(115.0f); // right
    parcel.WriteFloat(125.0f); // bottom
    parcel.WriteBool(true); // hasInput = true
    parcel.WriteBool(false); // isLazy = false
    ObjectHelper::Instance().SetDataUnmarshallingCallback(nullptr);
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: Unmarshalling004
 * @tc.desc: Test OffsetImageFilterObj::Unmarshalling depth protection
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, Unmarshalling004, TestSize.Level1)
{
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, ObjectHelper::MAX_NESTING_DEPTH);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: Unmarshalling005
 * @tc.desc: Test OffsetImageFilterObj::Unmarshalling with invalid nested object
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, Unmarshalling005, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteFloat(5.0f); // dx
    parcel.WriteFloat(8.0f); // dy
    parcel.WriteFloat(1.0f); // left
    parcel.WriteFloat(2.0f); // top
    parcel.WriteFloat(101.0f); // right
    parcel.WriteFloat(102.0f); // bottom
    parcel.WriteBool(true); // hasInput = true
    parcel.WriteBool(true); // isLazy = true
    parcel.WriteInt32(999); // Invalid type
    parcel.WriteInt32(888); // Invalid subType
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: Unmarshalling006
 * @tc.desc: Test OffsetImageFilterObj::Unmarshalling with no input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, Unmarshalling006, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteFloat(10.0f); // dx
    parcel.WriteFloat(15.0f); // dy
    parcel.WriteFloat(0.0f); // left
    parcel.WriteFloat(0.0f); // top
    parcel.WriteFloat(100.0f); // right
    parcel.WriteFloat(100.0f); // bottom
    parcel.WriteBool(false); // hasInput = false
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid);
    EXPECT_TRUE(result);
    EXPECT_TRUE(isValid);
}

/*
 * @tc.name: Unmarshalling007
 * @tc.desc: Test OffsetImageFilterObj::Unmarshalling with DataUnmarshallingCallback failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, Unmarshalling007, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteFloat(12.0f); // dx
    parcel.WriteFloat(18.0f); // dy
    parcel.WriteFloat(10.0f); // left
    parcel.WriteFloat(20.0f); // top
    parcel.WriteFloat(110.0f); // right
    parcel.WriteFloat(120.0f); // bottom
    parcel.WriteBool(true); // hasInput = true
    parcel.WriteBool(false); // isLazy = false
    ObjectHelper::Instance().SetDataUnmarshallingCallback(
        [](Parcel& parcel) -> std::shared_ptr<Drawing::Data> {
            return nullptr;
        });
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid);
    EXPECT_FALSE(result);
    ObjectHelper::Instance().SetDataUnmarshallingCallback(nullptr);
}

/*
 * @tc.name: MarshallingUnmarshallingRoundTrip001
 * @tc.desc: Test complete marshalling/unmarshalling round trip for OffsetImageFilterObj with non-Lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, MarshallingUnmarshallingRoundTrip001, TestSize.Level1)
{
    scalar originalDx = 15.0f;
    scalar originalDy = 25.0f;
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto originalInput = ImageFilter::CreateBlurImageFilter(3.0f, 3.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    Rect originalCropRect(10.0f, 20.0f, 110.0f, 120.0f);
    auto originalObj = OffsetImageFilterObj::Create(originalDx, originalDy, originalInput, originalCropRect);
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
    // Write type and subType externally (as done by MarshallingDrawingObjectFromDrawCmdList)
    parcel.WriteInt32(originalObj->GetType());
    parcel.WriteInt32(originalObj->GetSubType());
    bool marshalResult = originalObj->Marshalling(parcel);
    EXPECT_TRUE(marshalResult);

    // Get original marshalled data for comparison
    size_t originalDataSize = parcel.GetDataSize();
    EXPECT_GT(originalDataSize, 0);

    // Reset parcel for reading
    parcel.RewindRead(0);

    auto newObj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(newObj != nullptr);
    int32_t type = parcel.ReadInt32();
    int32_t subType = parcel.ReadInt32();
    EXPECT_EQ(type, static_cast<int32_t>(Drawing::Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(subType, static_cast<int32_t>(ImageFilter::FilterType::OFFSET));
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

    // Memory content comparison - marshal the unmarshalled object and compare
    MessageParcel parcel2;
    // Write type and subType externally for second marshalling
    parcel2.WriteInt32(newObj->GetType());
    parcel2.WriteInt32(newObj->GetSubType());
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
        EXPECT_TRUE(contentMatches) <<
            "Marshalled data content does not match for OffsetImageFilterObj with non-Lazy input";
    }
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
    ObjectHelper::Instance().SetDataUnmarshallingCallback(nullptr);
}

/*
 * @tc.name: MarshallingUnmarshallingRoundTrip002
 * @tc.desc: Test round trip with Lazy input
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, MarshallingUnmarshallingRoundTrip002, TestSize.Level1)
{
    scalar dx = 20.0f;
    scalar dy = 30.0f;
    Rect blurCropRect2(0.0f, 0.0f, 50.0f, 50.0f);
    auto baseInput = ImageFilter::CreateBlurImageFilter(2.0f, 2.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect2);
    auto lazyInput = ImageFilterLazy::CreateFromImageFilterObj(nullptr);
    Rect cropRect(5.0f, 15.0f, 105.0f, 115.0f);
    auto originalObj = OffsetImageFilterObj::Create(dx, dy, lazyInput, cropRect);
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
    // Write type and subType externally (as done by MarshallingDrawingObjectFromDrawCmdList)
    parcel.WriteInt32(originalObj->GetType());
    parcel.WriteInt32(originalObj->GetSubType());
    bool marshalResult = originalObj->Marshalling(parcel);
    EXPECT_TRUE(marshalResult);

    // Get original marshalled data for comparison
    size_t originalDataSize = parcel.GetDataSize();
    EXPECT_GT(originalDataSize, 0);

    // Reset parcel for reading
    parcel.RewindRead(0);

    auto newObj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(newObj != nullptr);
    int32_t type = parcel.ReadInt32();
    int32_t subType = parcel.ReadInt32();
    EXPECT_EQ(type, static_cast<int32_t>(Drawing::Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(subType, static_cast<int32_t>(ImageFilter::FilterType::OFFSET));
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

    // Memory content comparison - marshal the unmarshalled object and compare
    MessageParcel parcel2;
    // Write type and subType externally for second marshalling
    parcel2.WriteInt32(newObj->GetType());
    parcel2.WriteInt32(newObj->GetSubType());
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
        EXPECT_TRUE(contentMatches) <<
            "Marshalled data content does not match for OffsetImageFilterObj with Lazy input";
    }
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
    ObjectHelper::Instance().SetDataUnmarshallingCallback(nullptr);
}

/*
 * @tc.name: DepthProtectionTest001
 * @tc.desc: Test OffsetImageFilterObj depth protection against malicious nesting
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, DepthProtectionTest001, TestSize.Level1)
{
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    int32_t maliciousDepth = ObjectHelper::MAX_NESTING_DEPTH - 1;
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, maliciousDepth);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: DepthProtectionTest002
 * @tc.desc: Test OffsetImageFilterObj depth protection with exact limit
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, DepthProtectionTest002, TestSize.Level1)
{
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    int32_t exactLimitDepth = ObjectHelper::MAX_NESTING_DEPTH;
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, exactLimitDepth);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: DepthProtectionTest003
 * @tc.desc: Test OffsetImageFilterObj depth protection with safe depth
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, DepthProtectionTest003, TestSize.Level1)
{
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return RSMarshallingHelper::Marshalling(parcel, data);
        });
    ObjectHelper::Instance().SetDataUnmarshallingCallback(
        [](Parcel& parcel) -> std::shared_ptr<Drawing::Data> {
            return nullptr;
        });
    MessageParcel parcel;
    parcel.WriteFloat(10.0f); // dx
    parcel.WriteFloat(15.0f); // dy
    parcel.WriteFloat(0.0f); // left
    parcel.WriteFloat(0.0f); // top
    parcel.WriteFloat(100.0f); // right
    parcel.WriteFloat(100.0f); // bottom
    parcel.WriteBool(true); // hasInput = true
    parcel.WriteBool(false); // isLazy = false
    int32_t safeDepth = ObjectHelper::MAX_NESTING_DEPTH / 10;
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, safeDepth);
    EXPECT_FALSE(result);
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
    ObjectHelper::Instance().SetDataUnmarshallingCallback(nullptr);
}

/*
 * @tc.name: EdgeCases001
 * @tc.desc: Test edge cases with extreme offset values
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, EdgeCases001, TestSize.Level1)
{
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(1.0f, 1.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    Rect cropRect(-1000.0f, -2000.0f, 3000.0f, 4000.0f);
    scalar extremeDx = -10000.0f;
    scalar extremeDy = 20000.0f;
    auto obj = OffsetImageFilterObj::Create(extremeDx, extremeDy, input, cropRect);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
}

/*
 * @tc.name: EdgeCases002
 * @tc.desc: Test edge cases with zero offset values
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(OffsetImageFilterObjTest, EdgeCases002, TestSize.Level1)
{
    Rect blurCropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto input = ImageFilter::CreateBlurImageFilter(1.0f, 1.0f, TileMode::CLAMP, nullptr,
        ImageBlurType::GAUSS, blurCropRect);
    Rect cropRect(50.0f, 50.0f, 50.0f, 50.0f);
    scalar zeroDx = 0.0f;
    scalar zeroDy = 0.0f;
    auto obj = OffsetImageFilterObj::Create(zeroDx, zeroDy, input, cropRect);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
}

/*
 * @tc.name: UnmarshallingReadDxFailure001
 * @tc.desc: Test OffsetImageFilterObj::Unmarshalling with parcel.ReadFloat(dx_) failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(OffsetImageFilterObjTest, UnmarshallingReadDxFailure001, TestSize.Level1)
{
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);

    // Create an empty Parcel - ReadFloat will fail due to no data
    MessageParcel emptyParcel;
    bool isValid = true;
    bool result = obj->Unmarshalling(emptyParcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingReadDyFailure001
 * @tc.desc: Test OffsetImageFilterObj::Unmarshalling with parcel.ReadFloat(dy_) failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(OffsetImageFilterObjTest, UnmarshallingReadDyFailure001, TestSize.Level1)
{
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);

    // Create a Parcel with only dx - dy read will fail
    MessageParcel parcel;
    parcel.WriteFloat(10.0f); // dx
    // No dy written, so ReadFloat(dy_) will fail

    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingReadLeftFailure001
 * @tc.desc: Test OffsetImageFilterObj::Unmarshalling with cropRect left read failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(OffsetImageFilterObjTest, UnmarshallingReadLeftFailure001, TestSize.Level1)
{
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);

    // Create a Parcel with dx and dy only - left read will fail
    MessageParcel parcel;
    parcel.WriteFloat(10.0f); // dx
    parcel.WriteFloat(20.0f); // dy
    // No left written, so ReadFloat(left) will fail

    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingReadTopFailure001
 * @tc.desc: Test OffsetImageFilterObj::Unmarshalling with cropRect top read failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(OffsetImageFilterObjTest, UnmarshallingReadTopFailure001, TestSize.Level1)
{
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);

    // Create a Parcel missing top - top read will fail
    MessageParcel parcel;
    parcel.WriteFloat(10.0f); // dx
    parcel.WriteFloat(20.0f); // dy
    parcel.WriteFloat(0.0f);  // left
    // No top written, so ReadFloat(top) will fail

    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingReadRightFailure001
 * @tc.desc: Test OffsetImageFilterObj::Unmarshalling with cropRect right read failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(OffsetImageFilterObjTest, UnmarshallingReadRightFailure001, TestSize.Level1)
{
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);

    // Create a Parcel missing right - right read will fail
    MessageParcel parcel;
    parcel.WriteFloat(10.0f); // dx
    parcel.WriteFloat(20.0f); // dy
    parcel.WriteFloat(0.0f);  // left
    parcel.WriteFloat(0.0f);  // top
    // No right written, so ReadFloat(right) will fail

    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingReadBottomFailure001
 * @tc.desc: Test OffsetImageFilterObj::Unmarshalling with cropRect bottom read failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(OffsetImageFilterObjTest, UnmarshallingReadBottomFailure001, TestSize.Level1)
{
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);

    // Create a Parcel missing bottom - bottom read will fail
    MessageParcel parcel;
    parcel.WriteFloat(10.0f); // dx
    parcel.WriteFloat(20.0f); // dy
    parcel.WriteFloat(0.0f);  // left
    parcel.WriteFloat(0.0f);  // top
    parcel.WriteFloat(100.0f); // right
    // No bottom written, so ReadFloat(bottom) will fail

    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingReadHasInputFailure001
 * @tc.desc: Test OffsetImageFilterObj::Unmarshalling with parcel.ReadBool(hasInput) failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(OffsetImageFilterObjTest, UnmarshallingReadHasInputFailure001, TestSize.Level1)
{
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);

    // Create a Parcel missing hasInput flag - hasInput read will fail
    MessageParcel parcel;
    parcel.WriteFloat(10.0f); // dx
    parcel.WriteFloat(20.0f); // dy
    parcel.WriteFloat(0.0f);  // left
    parcel.WriteFloat(0.0f);  // top
    parcel.WriteFloat(100.0f); // right
    parcel.WriteFloat(100.0f); // bottom
    // No hasInput written, so ReadBool(hasInput) will fail

    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingReadIsLazyFailure001
 * @tc.desc: Test OffsetImageFilterObj::Unmarshalling with parcel.ReadBool(isLazy) failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(OffsetImageFilterObjTest, UnmarshallingReadIsLazyFailure001, TestSize.Level1)
{
    auto obj = OffsetImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);

    // Create a Parcel missing isLazy flag - isLazy read will fail
    MessageParcel parcel;
    parcel.WriteFloat(10.0f); // dx
    parcel.WriteFloat(20.0f); // dy
    parcel.WriteFloat(0.0f);  // left
    parcel.WriteFloat(0.0f);  // top
    parcel.WriteFloat(100.0f); // right
    parcel.WriteFloat(100.0f); // bottom
    parcel.WriteBool(true);   // hasInput = true
    // No isLazy written, so ReadBool(isLazy) will fail

    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}
#endif
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS