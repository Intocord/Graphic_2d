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
#include "effect/shader_image_filter_obj.h"
#include "effect/shader_effect.h"
#include "effect/shader_effect_lazy.h"
#include "effect/image_filter.h"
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
class ShaderImageFilterObjTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void ShaderImageFilterObjTest::SetUpTestCase() {}
void ShaderImageFilterObjTest::TearDownTestCase() {}
void ShaderImageFilterObjTest::SetUp() {}
void ShaderImageFilterObjTest::TearDown() {}

/*
 * @tc.name: CreateForUnmarshalling001
 * @tc.desc: Test ShaderImageFilterObj::CreateForUnmarshalling
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, CreateForUnmarshalling001, TestSize.Level1)
{
    auto obj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    EXPECT_EQ(obj->GetType(), static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(obj->GetSubType(), static_cast<int32_t>(ImageFilter::FilterType::SHADER));
}

/*
 * @tc.name: Create001
 * @tc.desc: Test ShaderImageFilterObj::Create with valid shader and crop rect
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, Create001, TestSize.Level1)
{
    auto shader = ShaderEffect::CreateColorShader(0xFF0000FF);
    Rect cropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto obj = ShaderImageFilterObj::Create(shader, cropRect);
    EXPECT_TRUE(obj != nullptr);
    EXPECT_EQ(obj->GetType(), static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(obj->GetSubType(), static_cast<int32_t>(ImageFilter::FilterType::SHADER));
}

/*
 * @tc.name: Create002
 * @tc.desc: Test ShaderImageFilterObj::Create with null shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, Create002, TestSize.Level1)
{
    std::shared_ptr<ShaderEffect> nullShader = nullptr;
    Rect cropRect(0.0f, 0.0f, 50.0f, 50.0f);
    auto obj = ShaderImageFilterObj::Create(nullShader, cropRect);
    EXPECT_TRUE(obj != nullptr); // Object is created but with null shader
}

/*
 * @tc.name: Create003
 * @tc.desc: Test ShaderImageFilterObj::Create with Lazy shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, Create003, TestSize.Level1)
{
    auto dstShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    auto srcShader = ShaderEffect::CreateColorShader(0xFF00FF00);
    auto lazyShader = ShaderEffectLazy::CreateBlendShader(dstShader, srcShader, BlendMode::SRC_OVER);
    Rect cropRect(10.0f, 20.0f, 110.0f, 120.0f);
    auto obj = ShaderImageFilterObj::Create(lazyShader, cropRect);
    EXPECT_TRUE(obj != nullptr);
    EXPECT_EQ(obj->GetType(), static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(obj->GetSubType(), static_cast<int32_t>(ImageFilter::FilterType::SHADER));
}

/*
 * @tc.name: GenerateBaseObject001
 * @tc.desc: Test ShaderImageFilterObj::GenerateBaseObject with valid shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, GenerateBaseObject001, TestSize.Level1)
{
    auto shader = ShaderEffect::CreateColorShader(0xFFFF0000);
    Rect cropRect(5.0f, 5.0f, 95.0f, 95.0f);
    auto obj = ShaderImageFilterObj::Create(shader, cropRect);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);

    // Verify the generated object is an ImageFilter
    auto imageFilter = std::static_pointer_cast<ImageFilter>(baseObject);
    EXPECT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: GenerateBaseObject002
 * @tc.desc: Test ShaderImageFilterObj::GenerateBaseObject with invalid shader that produces empty serialization
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, GenerateBaseObject002, TestSize.Level1)
{
    // Create a valid shader that will produce a non-null baseObject
    auto shader = ShaderEffect::CreateColorShader(0xFF000000);
    Rect cropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto obj = ShaderImageFilterObj::Create(shader, cropRect);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr); // Ensure baseObject is not null

    // Test Serialize on the ImageFilter baseObject (which is valid)
    auto imageFilter = std::static_pointer_cast<ImageFilter>(baseObject);
    EXPECT_TRUE(imageFilter != nullptr);
    auto serializedData = imageFilter->Serialize();
    // For a simple color shader ImageFilter, serialization should produce valid data
    EXPECT_TRUE(serializedData != nullptr);
    EXPECT_GT(serializedData->GetSize(), 0); // Should have valid serialized content
}

/*
 * @tc.name: GenerateBaseObject003
 * @tc.desc: Test ShaderImageFilterObj::GenerateBaseObject with Lazy shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, GenerateBaseObject003, TestSize.Level1)
{
    auto dstShader = ShaderEffect::CreateColorShader(0xFF00FF00);
    auto srcShader = ShaderEffect::CreateColorShader(0xFFFF0000);
    auto lazyShader = ShaderEffectLazy::CreateBlendShader(dstShader, srcShader, BlendMode::MULTIPLY);
    Rect cropRect(0.0f, 0.0f, 200.0f, 200.0f);
    auto obj = ShaderImageFilterObj::Create(lazyShader, cropRect);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
    // Verify the generated object is an ImageFilter
    auto imageFilter = std::static_pointer_cast<ImageFilter>(baseObject);
    EXPECT_TRUE(imageFilter != nullptr);
}

/*
 * @tc.name: CreateWithDifferentLazyShaderTypes001
 * @tc.desc: Test ShaderImageFilterObj::Create with different types of Lazy shaders
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, CreateWithDifferentLazyShaderTypes001, TestSize.Level1)
{
    Rect cropRect(0.0f, 0.0f, 100.0f, 100.0f);
    // Test with different BlendMode types in Lazy shader
    std::vector<BlendMode> blendModes = {
        BlendMode::SRC_OVER,
        BlendMode::MULTIPLY,
        BlendMode::SCREEN,
        BlendMode::OVERLAY,
        BlendMode::DARKEN,
        BlendMode::LIGHTEN
    };
    for (const auto& mode : blendModes) {
        auto dstShader = ShaderEffect::CreateColorShader(0xFF0000FF);
        auto srcShader = ShaderEffect::CreateColorShader(0xFF00FF00);
        auto lazyShader = ShaderEffectLazy::CreateBlendShader(dstShader, srcShader, mode);
        auto obj = ShaderImageFilterObj::Create(lazyShader, cropRect);
        EXPECT_TRUE(obj != nullptr);
        EXPECT_EQ(obj->GetType(), static_cast<int32_t>(Object::ObjectType::IMAGE_FILTER));
        EXPECT_EQ(obj->GetSubType(), static_cast<int32_t>(ImageFilter::FilterType::SHADER));
        // Test GenerateBaseObject
        auto baseObject = obj->GenerateBaseObject();
        EXPECT_TRUE(baseObject != nullptr);
        auto imageFilter = std::static_pointer_cast<ImageFilter>(baseObject);
        EXPECT_TRUE(imageFilter != nullptr);
    }
}

/*
 * @tc.name: NestedLazyShader001
 * @tc.desc: Test ShaderImageFilterObj with nested Lazy shaders
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, NestedLazyShader001, TestSize.Level1)
{
    // Create nested Lazy shaders: LazyShader(LazyShader1, LazyShader2)
    auto baseShader1 = ShaderEffect::CreateColorShader(0xFF0000FF);
    auto baseShader2 = ShaderEffect::CreateColorShader(0xFF00FF00);
    auto innerLazy1 = ShaderEffectLazy::CreateBlendShader(baseShader1, baseShader2, BlendMode::SRC_OVER);
    auto baseShader3 = ShaderEffect::CreateColorShader(0xFFFF0000);
    auto baseShader4 = ShaderEffect::CreateColorShader(0xFF0000FF);
    auto innerLazy2 = ShaderEffectLazy::CreateBlendShader(baseShader3, baseShader4, BlendMode::MULTIPLY);

    // Create outer Lazy shader with two inner Lazy shaders
    auto outerLazy = ShaderEffectLazy::CreateBlendShader(innerLazy1, innerLazy2, BlendMode::SCREEN);
    Rect cropRect(10.0f, 10.0f, 110.0f, 110.0f);
    auto obj = ShaderImageFilterObj::Create(outerLazy, cropRect);
    EXPECT_TRUE(obj != nullptr);

    // Test GenerateBaseObject with nested Lazy shaders
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
    auto imageFilter = std::static_pointer_cast<ImageFilter>(baseObject);
    EXPECT_TRUE(imageFilter != nullptr);
}

#ifdef ROSEN_OHOS
/*
 * @tc.name: Marshalling001
 * @tc.desc: Test ShaderImageFilterObj::Marshalling with non-Lazy shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, Marshalling001, TestSize.Level1)
{
    ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return RSMarshallingHelper::Marshalling(parcel, data);
        });
    auto shader = ShaderEffect::CreateColorShader(0xFF888888);
    Rect cropRect(10.0f, 20.0f, 110.0f, 120.0f);
    auto obj = ShaderImageFilterObj::Create(shader, cropRect);
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_TRUE(result); // Should succeed with registered DataMarshallingCallback
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
}

/*
 * @tc.name: Marshalling002
 * @tc.desc: Test ShaderImageFilterObj::Marshalling with Lazy shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, Marshalling002, TestSize.Level1)
{
    ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return RSMarshallingHelper::Marshalling(parcel, data);
        });
    auto dstShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    auto srcShader = ShaderEffect::CreateColorShader(0xFF00FF00);
    auto lazyShader = ShaderEffectLazy::CreateBlendShader(dstShader, srcShader, BlendMode::SCREEN);
    Rect cropRect(5.0f, 15.0f, 105.0f, 115.0f);
    auto obj = ShaderImageFilterObj::Create(lazyShader, cropRect);
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_TRUE(result); // Should succeed with Lazy shader
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
}

/*
 * @tc.name: Marshalling003
 * @tc.desc: Test ShaderImageFilterObj::Marshalling with null shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, Marshalling003, TestSize.Level1)
{
    std::shared_ptr<ShaderEffect> nullShader = nullptr;
    Rect cropRect(0.0f, 0.0f, 50.0f, 50.0f);
    auto obj = ShaderImageFilterObj::Create(nullShader, cropRect);
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_FALSE(result); // Should fail for null shader
}

/*
 * @tc.name: Marshalling004
 * @tc.desc: Test ShaderImageFilterObj::Marshalling without DataMarshallingCallback
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, Marshalling004, TestSize.Level1)
{
    auto shader = ShaderEffect::CreateColorShader(0xFF0000FF);
    Rect cropRect(0.0f, 0.0f, 100.0f, 100.0f);
    auto obj = ShaderImageFilterObj::Create(shader, cropRect);
    EXPECT_TRUE(obj != nullptr);
    // Ensure no DataMarshallingCallback is set
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_FALSE(result); // Should fail without DataMarshallingCallback
}

/*
 * @tc.name: Marshalling005
 * @tc.desc: Test ShaderImageFilterObj::Marshalling with nested Lazy shaders
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, Marshalling005, TestSize.Level1)
{
    ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return RSMarshallingHelper::Marshalling(parcel, data);
        });

    // Create nested Lazy shaders
    auto baseShader1 = ShaderEffect::CreateColorShader(0xFF0000FF);
    auto baseShader2 = ShaderEffect::CreateColorShader(0xFF00FF00);
    auto innerLazy = ShaderEffectLazy::CreateBlendShader(baseShader1, baseShader2, BlendMode::SRC_OVER);
    auto baseShader3 = ShaderEffect::CreateColorShader(0xFFFF0000);
    auto outerLazy = ShaderEffectLazy::CreateBlendShader(innerLazy, baseShader3, BlendMode::MULTIPLY);
    Rect cropRect(5.0f, 15.0f, 105.0f, 115.0f);
    auto obj = ShaderImageFilterObj::Create(outerLazy, cropRect);
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool result = obj->Marshalling(parcel);
    EXPECT_TRUE(result); // Should succeed with nested Lazy shaders
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
}

/*
 * @tc.name: Marshalling006
 * @tc.desc: Test ShaderImageFilterObj::Marshalling with different Lazy shader BlendModes
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, Marshalling006, TestSize.Level1)
{
    ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return RSMarshallingHelper::Marshalling(parcel, data);
        });
    Rect cropRect(0.0f, 0.0f, 100.0f, 100.0f);
    // Test different BlendMode types in Lazy shader marshalling
    std::vector<BlendMode> blendModes = {
        BlendMode::CLEAR,
        BlendMode::SRC,
        BlendMode::DST,
        BlendMode::SRC_IN,
        BlendMode::DST_IN
    };
    for (const auto& mode : blendModes) {
        auto dstShader = ShaderEffect::CreateColorShader(0xFF0000FF);
        auto srcShader = ShaderEffect::CreateColorShader(0xFF00FF00);
        auto lazyShader = ShaderEffectLazy::CreateBlendShader(dstShader, srcShader, mode);
        auto obj = ShaderImageFilterObj::Create(lazyShader, cropRect);
        EXPECT_TRUE(obj != nullptr);
        MessageParcel parcel;
        bool result = obj->Marshalling(parcel);
        EXPECT_TRUE(result); // Should succeed with different BlendModes
    }
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
}

/*
 * @tc.name: Unmarshalling001
 * @tc.desc: Test ShaderImageFilterObj::Unmarshalling with non-Lazy shader data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, Unmarshalling001, TestSize.Level1)
{
    MessageParcel parcel;
    // Write test data to parcel for non-Lazy shader
    parcel.WriteFloat(10.0f); // left
    parcel.WriteFloat(20.0f); // top
    parcel.WriteFloat(110.0f); // right
    parcel.WriteFloat(120.0f); // bottom
    parcel.WriteBool(false); // isLazy = false
    auto obj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid);
    // Will fail due to missing DataUnmarshallingCallback, but test the code path
    EXPECT_FALSE(result); // Expected to fail without proper callback registration
}

/*
 * @tc.name: Unmarshalling002
 * @tc.desc: Test ShaderImageFilterObj::Unmarshalling with Lazy shader data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, Unmarshalling002, TestSize.Level1)
{
    MessageParcel parcel;
    // Write test data to parcel for Lazy shader
    parcel.WriteFloat(5.0f); // left
    parcel.WriteFloat(10.0f); // top
    parcel.WriteFloat(105.0f); // right
    parcel.WriteFloat(110.0f); // bottom
    parcel.WriteBool(true); // isLazy = true
    parcel.WriteInt32(static_cast<int32_t>(Drawing::Object::ObjectType::SHADER_EFFECT));
    parcel.WriteInt32(static_cast<int32_t>(ShaderEffect::ShaderEffectType::BLEND));
    auto obj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid);
    // May fail due to missing nested object creation, but test the code path
    EXPECT_FALSE(result); // Expected to fail without proper object creation
}

/*
 * @tc.name: Unmarshalling003
 * @tc.desc: Test ShaderImageFilterObj::Unmarshalling without DataUnmarshallingCallback
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, Unmarshalling003, TestSize.Level1)
{
    MessageParcel parcel;
    // Write test data for non-Lazy shader
    parcel.WriteFloat(15.0f); // left
    parcel.WriteFloat(25.0f); // top
    parcel.WriteFloat(115.0f); // right
    parcel.WriteFloat(125.0f); // bottom
    parcel.WriteBool(false); // isLazy = false
    // Ensure no DataUnmarshallingCallback is set
    ObjectHelper::Instance().SetDataUnmarshallingCallback(nullptr);
    auto obj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid);
    EXPECT_FALSE(result); // Should fail without DataUnmarshallingCallback
}

/*
 * @tc.name: Unmarshalling004
 * @tc.desc: Test ShaderImageFilterObj::Unmarshalling depth protection
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, Unmarshalling004, TestSize.Level1)
{
    auto obj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    MessageParcel parcel;
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, ObjectHelper::MAX_NESTING_DEPTH);
    EXPECT_FALSE(result); // Should fail due to depth limit
}

/*
 * @tc.name: Unmarshalling005
 * @tc.desc: Test ShaderImageFilterObj::Unmarshalling with invalid nested object
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, Unmarshalling005, TestSize.Level1)
{
    MessageParcel parcel;
    // Write test data for Lazy shader with invalid type
    parcel.WriteFloat(1.0f); // left
    parcel.WriteFloat(2.0f); // top
    parcel.WriteFloat(101.0f); // right
    parcel.WriteFloat(102.0f); // bottom
    parcel.WriteBool(true); // isLazy = true
    parcel.WriteInt32(999); // Invalid type
    parcel.WriteInt32(888); // Invalid subType
    auto obj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid);
    EXPECT_FALSE(result); // Should fail with invalid nested object type
}

/*
 * @tc.name: Unmarshalling006
 * @tc.desc: Test ShaderImageFilterObj::Unmarshalling with Lazy shader invalid nested data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, Unmarshalling006, TestSize.Level1)
{
    MessageParcel parcel;
    // Write test data for Lazy shader with partially invalid data
    parcel.WriteFloat(5.0f); // left
    parcel.WriteFloat(10.0f); // top
    parcel.WriteFloat(105.0f); // right
    parcel.WriteFloat(110.0f); // bottom
    parcel.WriteBool(true); // isLazy = true
    parcel.WriteInt32(static_cast<int32_t>(Drawing::Object::ObjectType::SHADER_EFFECT));
    parcel.WriteInt32(static_cast<int32_t>(ShaderEffect::ShaderEffectType::BLEND));
    // Write incomplete data for BlendShaderObj to cause unmarshalling failure
    parcel.WriteInt32(static_cast<int32_t>(BlendMode::SRC_OVER)); // blendMode
    parcel.WriteBool(false); // isDstLazy
    // Missing shader data will cause failure
    auto obj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid);
    EXPECT_FALSE(result); // Should fail when nested object unmarshalling fails due to incomplete data
}

/*
 * @tc.name: Unmarshalling007
 * @tc.desc: Test ShaderImageFilterObj::Unmarshalling with DataUnmarshallingCallback failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, Unmarshalling007, TestSize.Level1)
{
    MessageParcel parcel;
    // Write test data for non-Lazy shader
    parcel.WriteFloat(10.0f); // left
    parcel.WriteFloat(20.0f); // top
    parcel.WriteFloat(110.0f); // right
    parcel.WriteFloat(120.0f); // bottom
    parcel.WriteBool(false); // isLazy = false
    // Set up DataUnmarshallingCallback that returns nullptr to simulate data reading failure
    ObjectHelper::Instance().SetDataUnmarshallingCallback(
        [](Parcel& parcel) -> std::shared_ptr<Drawing::Data> {
            // Return nullptr to trigger DataUnmarshallingCallback failure path
            return nullptr;
        });
    auto obj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid);
    EXPECT_FALSE(result); // Should fail when DataUnmarshallingCallback returns nullptr
    // Clean up
    ObjectHelper::Instance().SetDataUnmarshallingCallback(nullptr);
}

/*
 * @tc.name: MarshallingUnmarshallingRoundTrip001
 * @tc.desc: Test complete marshalling/unmarshalling round trip for ShaderImageFilterObj with non-Lazy shader
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, MarshallingUnmarshallingRoundTrip001, TestSize.Level1)
{
    // Create original ShaderImageFilterObj
    auto originalShader = ShaderEffect::CreateColorShader(0xFF0000FF);
    Rect originalCropRect(10.0f, 20.0f, 110.0f, 120.0f);
    auto originalObj = ShaderImageFilterObj::Create(originalShader, originalCropRect);
    EXPECT_TRUE(originalObj != nullptr);
    // Set up DataMarshallingCallback for successful marshalling
    ObjectHelper::Instance().SetDataMarshallingCallback(
        [](Parcel& parcel, std::shared_ptr<Drawing::Data> data) -> bool {
            return RSMarshallingHelper::Marshalling(parcel, data);
        });
    // Set up DataUnmarshallingCallback for successful unmarshalling
    ObjectHelper::Instance().SetDataUnmarshallingCallback(
        [](Parcel& parcel) -> std::shared_ptr<Drawing::Data> {
            std::shared_ptr<Drawing::Data> data;
            if (RSMarshallingHelper::Unmarshalling(parcel, data)) {
                return data;
            }
            return nullptr;
        });
    // Marshal
    MessageParcel parcel;
    
    // Write type and subType externally (as done by MarshallingDrawingObjectFromDrawCmdList)
    parcel.WriteInt32(originalObj->GetType());
    parcel.WriteInt32(originalObj->GetSubType());
    
    bool marshalResult = originalObj->Marshalling(parcel);
    EXPECT_TRUE(marshalResult);
    // Unmarshal
    auto newObj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(newObj != nullptr);
    // Read type and subType that were written by Marshalling
    int32_t type = parcel.ReadInt32();
    int32_t subType = parcel.ReadInt32();
    EXPECT_EQ(type, static_cast<int32_t>(Drawing::Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(subType, static_cast<int32_t>(ImageFilter::FilterType::SHADER));
    bool isValid = true;
    bool unmarshalResult = newObj->Unmarshalling(parcel, isValid);
    EXPECT_TRUE(unmarshalResult);
    EXPECT_TRUE(isValid);
    // Verify consistency
    EXPECT_EQ(originalObj->GetType(), newObj->GetType());
    EXPECT_EQ(originalObj->GetSubType(), newObj->GetSubType());
    // Test that both can generate base objects
    auto originalBaseObject = originalObj->GenerateBaseObject();
    auto newBaseObject = newObj->GenerateBaseObject();
    EXPECT_TRUE(originalBaseObject != nullptr);
    EXPECT_TRUE(newBaseObject != nullptr);
    auto originalImageFilter = std::static_pointer_cast<ImageFilter>(originalBaseObject);
    auto newImageFilter = std::static_pointer_cast<ImageFilter>(newBaseObject);
    EXPECT_TRUE(originalImageFilter != nullptr);
    EXPECT_TRUE(newImageFilter != nullptr);
    // Real memory content comparison through Serialize
    auto originalData = originalImageFilter->Serialize();
    auto newData = newImageFilter->Serialize();
    EXPECT_TRUE(originalData != nullptr);
    EXPECT_TRUE(newData != nullptr);
    // Compare serialized data size
    EXPECT_EQ(originalData->GetSize(), newData->GetSize());
    EXPECT_GT(originalData->GetSize(), 0);
    EXPECT_GT(newData->GetSize(), 0);
    // Compare serialized memory content
    if (originalData->GetSize() > 0 && newData->GetSize() > 0) {
        const void* originalMemory = originalData->GetData();
        const void* newMemory = newData->GetData();
        EXPECT_TRUE(originalMemory != nullptr);
        EXPECT_TRUE(newMemory != nullptr);
        // Byte-level memory comparison
        int memResult = memcmp(originalMemory, newMemory, originalData->GetSize());
        EXPECT_EQ(memResult, 0);
    }
    // Clean up callbacks
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
    ObjectHelper::Instance().SetDataUnmarshallingCallback(nullptr);
}

/*
 * @tc.name: MarshallingUnmarshallingRoundTrip002
 * @tc.desc: Test round trip with Lazy + non-Lazy shader combination
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, MarshallingUnmarshallingRoundTrip002, TestSize.Level1)
{
    // Create a BlendShader with dst=Lazy, src=non-Lazy
    auto dstShader = ShaderEffect::CreateColorShader(0xFF0000FF);  // non-Lazy
    auto srcShader = ShaderEffect::CreateColorShader(0xFF00FF00);  // non-Lazy
    auto lazyDst = ShaderEffectLazy::CreateBlendShader(dstShader, srcShader, BlendMode::SRC_OVER);  // Lazy
    auto nonLazySrc = ShaderEffect::CreateColorShader(0xFFFF0000);  // non-Lazy
    // Combination: Lazy(non-Lazy + non-Lazy) + non-Lazy
    auto mixedShader = ShaderEffectLazy::CreateBlendShader(lazyDst, nonLazySrc, BlendMode::MULTIPLY);
    Rect cropRect(5.0f, 10.0f, 105.0f, 110.0f);
    auto originalObj = ShaderImageFilterObj::Create(mixedShader, cropRect);
    EXPECT_TRUE(originalObj != nullptr);
    // Set up callbacks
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
    // Marshal
    MessageParcel parcel;
    
    // Write type and subType externally (as done by MarshallingDrawingObjectFromDrawCmdList)
    parcel.WriteInt32(originalObj->GetType());
    parcel.WriteInt32(originalObj->GetSubType());
    
    bool marshalResult = originalObj->Marshalling(parcel);
    EXPECT_TRUE(marshalResult);
    // Unmarshal
    auto newObj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(newObj != nullptr);
    // Read type and subType
    int32_t type = parcel.ReadInt32();
    int32_t subType = parcel.ReadInt32();
    EXPECT_EQ(type, static_cast<int32_t>(Drawing::Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(subType, static_cast<int32_t>(ImageFilter::FilterType::SHADER));
    bool isValid = true;
    bool unmarshalResult = newObj->Unmarshalling(parcel, isValid);
    EXPECT_TRUE(unmarshalResult);
    EXPECT_TRUE(isValid);
    // Enhanced verification: compare Materialize results
    auto originalBaseObject = originalObj->GenerateBaseObject();
    auto newBaseObject = newObj->GenerateBaseObject();
    EXPECT_TRUE(originalBaseObject != nullptr);
    EXPECT_TRUE(newBaseObject != nullptr);
    auto originalImageFilter = std::static_pointer_cast<ImageFilter>(originalBaseObject);
    auto newImageFilter = std::static_pointer_cast<ImageFilter>(newBaseObject);
    EXPECT_TRUE(originalImageFilter != nullptr);
    EXPECT_TRUE(newImageFilter != nullptr);
    // Real memory content comparison through Serialize
    auto originalData = originalImageFilter->Serialize();
    auto newData = newImageFilter->Serialize();
    EXPECT_TRUE(originalData != nullptr);
    EXPECT_TRUE(newData != nullptr);
    // Compare serialized data size
    EXPECT_EQ(originalData->GetSize(), newData->GetSize());
    EXPECT_GT(originalData->GetSize(), 0);
    EXPECT_GT(newData->GetSize(), 0);
    // Compare serialized memory content
    if (originalData->GetSize() > 0 && newData->GetSize() > 0) {
        const void* originalMemory = originalData->GetData();
        const void* newMemory = newData->GetData();
        EXPECT_TRUE(originalMemory != nullptr);
        EXPECT_TRUE(newMemory != nullptr);
        // Byte-level memory comparison
        int memResult = memcmp(originalMemory, newMemory, originalData->GetSize());
        EXPECT_EQ(memResult, 0);
    }
    // Clean up callbacks
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
    ObjectHelper::Instance().SetDataUnmarshallingCallback(nullptr);
}

/*
 * @tc.name: MarshallingUnmarshallingRoundTrip003
 * @tc.desc: Test round trip with deep nested Lazy and non-Lazy shaders
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, MarshallingUnmarshallingRoundTrip003, TestSize.Level1)
{
    // Create multi-level nesting: Lazy(Lazy(non-Lazy, non-Lazy), non-Lazy(Lazy, non-Lazy))
    // Level 1: Base non-Lazy shaders
    auto base1 = ShaderEffect::CreateColorShader(0xFF0000FF);
    auto base2 = ShaderEffect::CreateColorShader(0xFF00FF00);
    auto base3 = ShaderEffect::CreateColorShader(0xFFFF0000);
    auto base4 = ShaderEffect::CreateColorShader(0xFF000000);
    // Level 2: First Lazy shader
    auto lazy1 = ShaderEffectLazy::CreateBlendShader(base1, base2, BlendMode::SRC_OVER);
    // Level 2: Create inner Lazy shader for mixed branch
    auto innerLazy = ShaderEffectLazy::CreateBlendShader(base3, base4, BlendMode::SCREEN);
    auto mixed1 = ShaderEffectLazy::CreateBlendShader(innerLazy, base1, BlendMode::MULTIPLY);
    // Level 3: Final nesting
    auto finalShader = ShaderEffectLazy::CreateBlendShader(lazy1, mixed1, BlendMode::OVERLAY);
    Rect cropRect(0.0f, 0.0f, 200.0f, 200.0f);
    auto originalObj = ShaderImageFilterObj::Create(finalShader, cropRect);
    EXPECT_TRUE(originalObj != nullptr);
    // Set up callbacks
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
    // Marshal
    MessageParcel parcel;
    
    // Write type and subType externally (as done by MarshallingDrawingObjectFromDrawCmdList)
    parcel.WriteInt32(originalObj->GetType());
    parcel.WriteInt32(originalObj->GetSubType());
    
    bool marshalResult = originalObj->Marshalling(parcel);
    EXPECT_TRUE(marshalResult);
    // Unmarshal
    auto newObj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(newObj != nullptr);
    // Read type and subType
    int32_t type = parcel.ReadInt32();
    int32_t subType = parcel.ReadInt32();
    EXPECT_EQ(type, static_cast<int32_t>(Drawing::Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(subType, static_cast<int32_t>(ImageFilter::FilterType::SHADER));
    bool isValid = true;
    bool unmarshalResult = newObj->Unmarshalling(parcel, isValid);
    EXPECT_TRUE(unmarshalResult);
    EXPECT_TRUE(isValid);
    // Enhanced verification: Test GenerateBaseObject for deep nesting
    auto originalBaseObject = originalObj->GenerateBaseObject();
    auto newBaseObject = newObj->GenerateBaseObject();
    EXPECT_TRUE(originalBaseObject != nullptr);
    EXPECT_TRUE(newBaseObject != nullptr);
    auto originalImageFilter = std::static_pointer_cast<ImageFilter>(originalBaseObject);
    auto newImageFilter = std::static_pointer_cast<ImageFilter>(newBaseObject);
    EXPECT_TRUE(originalImageFilter != nullptr);
    EXPECT_TRUE(newImageFilter != nullptr);
    // Real memory content comparison through Serialize
    auto originalData = originalImageFilter->Serialize();
    auto newData = newImageFilter->Serialize();
    EXPECT_TRUE(originalData != nullptr);
    EXPECT_TRUE(newData != nullptr);
    // Compare serialized data size
    EXPECT_EQ(originalData->GetSize(), newData->GetSize());
    EXPECT_GT(originalData->GetSize(), 0);
    EXPECT_GT(newData->GetSize(), 0);
    // Compare serialized memory content
    if (originalData->GetSize() > 0 && newData->GetSize() > 0) {
        const void* originalMemory = originalData->GetData();
        const void* newMemory = newData->GetData();
        EXPECT_TRUE(originalMemory != nullptr);
        EXPECT_TRUE(newMemory != nullptr);
        // Byte-level memory comparison
        int memResult = memcmp(originalMemory, newMemory, originalData->GetSize());
        EXPECT_EQ(memResult, 0);
    }
    // Clean up callbacks
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
    ObjectHelper::Instance().SetDataUnmarshallingCallback(nullptr);
}

/*
 * @tc.name: MarshallingUnmarshallingRoundTrip004
 * @tc.desc: Test round trip with symmetric nested structure and memory comparison
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, MarshallingUnmarshallingRoundTrip004, TestSize.Level1)
{
    // Create symmetric nested structure
    // Left branch: Lazy(non-Lazy, non-Lazy)
    auto leftBranch = ShaderEffectLazy::CreateBlendShader(
        ShaderEffect::CreateColorShader(0xFF0000FF),
        ShaderEffect::CreateColorShader(0xFF00FF00),
        BlendMode::SRC_OVER);
    // Right branch: non-Lazy + Lazy combination
    auto rightBase = ShaderEffect::CreateColorShader(0xFFFF0000);
    auto rightLazy = ShaderEffectLazy::CreateBlendShader(
        ShaderEffect::CreateColorShader(0xFF000000),
        ShaderEffect::CreateColorShader(0xFFFFFFFF),
        BlendMode::MULTIPLY);
    auto rightBranch = ShaderEffectLazy::CreateBlendShader(rightBase, rightLazy, BlendMode::OVERLAY);
    // Root node: Lazy(left branch, right branch)
    auto rootShader = ShaderEffectLazy::CreateBlendShader(leftBranch, rightBranch, BlendMode::DARKEN);
    Rect cropRect(15.0f, 25.0f, 115.0f, 125.0f);
    auto originalObj = ShaderImageFilterObj::Create(rootShader, cropRect);
    EXPECT_TRUE(originalObj != nullptr);
    // Set up callbacks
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
    // Marshal
    MessageParcel parcel;
    
    // Write type and subType externally (as done by MarshallingDrawingObjectFromDrawCmdList)
    parcel.WriteInt32(originalObj->GetType());
    parcel.WriteInt32(originalObj->GetSubType());
    
    bool marshalResult = originalObj->Marshalling(parcel);
    EXPECT_TRUE(marshalResult);
    // Unmarshal
    auto newObj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(newObj != nullptr);
    // Read type and subType
    int32_t type = parcel.ReadInt32();
    int32_t subType = parcel.ReadInt32();
    EXPECT_EQ(type, static_cast<int32_t>(Drawing::Object::ObjectType::IMAGE_FILTER));
    EXPECT_EQ(subType, static_cast<int32_t>(ImageFilter::FilterType::SHADER));
    bool isValid = true;
    bool unmarshalResult = newObj->Unmarshalling(parcel, isValid);
    EXPECT_TRUE(unmarshalResult);
    EXPECT_TRUE(isValid);
    // Enhanced verification: Memory comparison through Serialize
    auto originalBaseObject = originalObj->GenerateBaseObject();
    auto newBaseObject = newObj->GenerateBaseObject();
    EXPECT_TRUE(originalBaseObject != nullptr);
    EXPECT_TRUE(newBaseObject != nullptr);
    auto originalImageFilter = std::static_pointer_cast<ImageFilter>(originalBaseObject);
    auto newImageFilter = std::static_pointer_cast<ImageFilter>(newBaseObject);
    EXPECT_TRUE(originalImageFilter != nullptr);
    EXPECT_TRUE(newImageFilter != nullptr);
    // Real memory content comparison through Serialize
    auto originalData = originalImageFilter->Serialize();
    auto newData = newImageFilter->Serialize();
    EXPECT_TRUE(originalData != nullptr);
    EXPECT_TRUE(newData != nullptr);
    // Compare serialized data size
    EXPECT_EQ(originalData->GetSize(), newData->GetSize());
    EXPECT_GT(originalData->GetSize(), 0);
    EXPECT_GT(newData->GetSize(), 0);
    // Compare serialized memory content
    if (originalData->GetSize() > 0 && newData->GetSize() > 0) {
        const void* originalMemory = originalData->GetData();
        const void* newMemory = newData->GetData();
        EXPECT_TRUE(originalMemory != nullptr);
        EXPECT_TRUE(newMemory != nullptr);
        // Byte-level memory comparison
        int memResult = memcmp(originalMemory, newMemory, originalData->GetSize());
        EXPECT_EQ(memResult, 0);
    }
    // Verify object metadata consistency
    EXPECT_EQ(originalObj->GetType(), newObj->GetType());
    EXPECT_EQ(originalObj->GetSubType(), newObj->GetSubType());
    // Clean up callbacks
    ObjectHelper::Instance().SetDataMarshallingCallback(nullptr);
    ObjectHelper::Instance().SetDataUnmarshallingCallback(nullptr);
}

/*
 * @tc.name: ComplexNesting001
 * @tc.desc: Test complex nesting scenario with depth close to limit
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, ComplexNesting001, TestSize.Level1)
{
    auto shader = ShaderEffect::CreateColorShader(0xFF123456);
    Rect cropRect(1.0f, 2.0f, 101.0f, 102.0f);
    auto obj = ShaderImageFilterObj::Create(shader, cropRect);
    EXPECT_TRUE(obj != nullptr);
    // Test with depth just below the limit
    int32_t testDepth = ObjectHelper::MAX_NESTING_DEPTH - 1;
    MessageParcel parcel;
    // Write minimal valid data
    parcel.WriteFloat(1.0f);   // left
    parcel.WriteFloat(2.0f);   // top
    parcel.WriteFloat(101.0f); // right
    parcel.WriteFloat(102.0f); // bottom
    parcel.WriteBool(false);   // isLazy = false
    auto testObj = ShaderImageFilterObj::CreateForUnmarshalling();
    bool isValid = true;
    bool result = testObj->Unmarshalling(parcel, isValid, testDepth);
    // Will fail due to missing shader callback/data, but depth check should pass
    EXPECT_FALSE(result);
}

/*
 * @tc.name: EdgeCases001
 * @tc.desc: Test edge cases with extreme crop rect values
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, EdgeCases001, TestSize.Level1)
{
    auto shader = ShaderEffect::CreateColorShader(0xFFFFFFFF);
    // Test with extreme rect values
    Rect extremeRect(-1000.0f, -2000.0f, 3000.0f, 4000.0f);
    auto obj = ShaderImageFilterObj::Create(shader, extremeRect);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
}

/*
 * @tc.name: EdgeCases002
 * @tc.desc: Test edge cases with zero-sized crop rect
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(ShaderImageFilterObjTest, EdgeCases002, TestSize.Level1)
{
    auto shader = ShaderEffect::CreateColorShader(0xFF000000);
    // Test with zero-sized rect
    Rect zeroRect(50.0f, 50.0f, 50.0f, 50.0f);
    auto obj = ShaderImageFilterObj::Create(shader, zeroRect);
    EXPECT_TRUE(obj != nullptr);
    auto baseObject = obj->GenerateBaseObject();
    EXPECT_TRUE(baseObject != nullptr);
}

/*
 * @tc.name: UnmarshallingReadLeftFailure001
 * @tc.desc: Test ShaderImageFilterObj::Unmarshalling with parcel.ReadFloat(left) failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ShaderImageFilterObjTest, UnmarshallingReadLeftFailure001, TestSize.Level1)
{
    auto obj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    // Create an empty Parcel - ReadFloat will fail due to no data
    MessageParcel emptyParcel;
    bool isValid = true;
    bool result = obj->Unmarshalling(emptyParcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingReadTopFailure001
 * @tc.desc: Test ShaderImageFilterObj::Unmarshalling with parcel.ReadFloat(top) failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ShaderImageFilterObjTest, UnmarshallingReadTopFailure001, TestSize.Level1)
{
    auto obj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    // Create a Parcel with only left - top read will fail
    MessageParcel parcel;
    parcel.WriteFloat(10.0f); // left
    // No top written, so ReadFloat(top) will fail
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingReadRightFailure001
 * @tc.desc: Test ShaderImageFilterObj::Unmarshalling with parcel.ReadFloat(right) failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ShaderImageFilterObjTest, UnmarshallingReadRightFailure001, TestSize.Level1)
{
    auto obj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    // Create a Parcel with left and top only - right read will fail
    MessageParcel parcel;
    parcel.WriteFloat(10.0f); // left
    parcel.WriteFloat(20.0f); // top
    // No right written, so ReadFloat(right) will fail
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingReadBottomFailure001
 * @tc.desc: Test ShaderImageFilterObj::Unmarshalling with parcel.ReadFloat(bottom) failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ShaderImageFilterObjTest, UnmarshallingReadBottomFailure001, TestSize.Level1)
{
    auto obj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    // Create a Parcel with left, top, and right only - bottom read will fail
    MessageParcel parcel;
    parcel.WriteFloat(10.0f); // left
    parcel.WriteFloat(20.0f); // top
    parcel.WriteFloat(110.0f); // right
    // No bottom written, so ReadFloat(bottom) will fail
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingReadIsLazyFailure001
 * @tc.desc: Test ShaderImageFilterObj::Unmarshalling with parcel.ReadBool(isLazy) failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ShaderImageFilterObjTest, UnmarshallingReadIsLazyFailure001, TestSize.Level1)
{
    auto obj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    // Create a Parcel with cropRect only - isLazy read will fail
    MessageParcel parcel;
    parcel.WriteFloat(10.0f); // left
    parcel.WriteFloat(20.0f); // top
    parcel.WriteFloat(110.0f); // right
    parcel.WriteFloat(120.0f); // bottom
    // No isLazy written, so ReadBool(isLazy) will fail
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingNonLazyShaderFailure001
 * @tc.desc: Test ShaderImageFilterObj::Unmarshalling with ShaderEffect::Unmarshalling failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ShaderImageFilterObjTest, UnmarshallingNonLazyShaderFailure001, TestSize.Level1)
{
    auto obj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    // Create a Parcel with complete basic data but isLazy=false
    MessageParcel parcel;
    parcel.WriteFloat(10.0f); // left
    parcel.WriteFloat(20.0f); // top
    parcel.WriteFloat(110.0f); // right
    parcel.WriteFloat(120.0f); // bottom
    parcel.WriteBool(false); // isLazy = false
    // No shader data written, so ShaderEffect::Unmarshalling will fail
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}

/*
 * @tc.name: UnmarshallingLazyShaderFailure001
 * @tc.desc: Test ShaderImageFilterObj::Unmarshalling with ShaderEffectLazy::Unmarshalling failure
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 */
HWTEST_F(ShaderImageFilterObjTest, UnmarshallingLazyShaderFailure001, TestSize.Level1)
{
    auto obj = ShaderImageFilterObj::CreateForUnmarshalling();
    EXPECT_TRUE(obj != nullptr);
    // Create a Parcel with complete basic data but isLazy=true
    MessageParcel parcel;
    parcel.WriteFloat(10.0f); // left
    parcel.WriteFloat(20.0f); // top
    parcel.WriteFloat(110.0f); // right
    parcel.WriteFloat(120.0f); // bottom
    parcel.WriteBool(true); // isLazy = true
    // Write incomplete data for ShaderEffectLazy to cause failure
    parcel.WriteInt32(static_cast<int32_t>(Drawing::Object::ObjectType::SHADER_EFFECT));
    // Missing subType data will cause ShaderEffectLazy::Unmarshalling to fail
    bool isValid = true;
    bool result = obj->Unmarshalling(parcel, isValid, 0);
    EXPECT_FALSE(result);
}
#endif
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
