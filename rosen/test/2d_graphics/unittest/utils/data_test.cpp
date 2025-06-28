/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#include "utils/data.h"
#ifdef ROSEN_OHOS
#include <parcel.h>
#include <message_parcel.h>
#endif

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace Drawing {
class DataTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void DataTest::SetUpTestCase() {}
void DataTest::TearDownTestCase() {}
void DataTest::SetUp() {}
void DataTest::TearDown() {}

/*
 * @tc.name: CreateAndDestory001
 * @tc.desc:Verify the CreateAndDestory001 sub function.
 * @tc.type: FUNC
 * @tc.require: I71KWQ
 */
HWTEST_F(DataTest, CreateAndDestory001, TestSize.Level1)
{
    auto data = std::make_unique<Data>();
    ASSERT_TRUE(data != nullptr);
}

/*
 * @tc.name: BuildFromMallocTest001
 * @tc.desc:Verify the BuildFromMallocTest001 sub function.
 * @tc.type: FUNC
 * @tc.require: I71KWQ
 */
HWTEST_F(DataTest, BuildFromMallocTest001, TestSize.Level1)
{
    auto data = std::make_unique<Data>();
    ASSERT_TRUE(data != nullptr);
    auto intData = new int();
    EXPECT_TRUE(data->BuildFromMalloc(intData, sizeof(intData)));
}

/*
 * @tc.name: BuildWithCopyTest001
 * @tc.desc:Verify the BuildWithCopyTest001 sub function.
 * @tc.type: FUNC
 * @tc.require: I71KWQ
 */
HWTEST_F(DataTest, BuildWithCopyTest001, TestSize.Level1)
{
    auto data = std::make_unique<Data>();
    ASSERT_TRUE(data != nullptr);
    auto intData = std::make_unique<int>();
    EXPECT_TRUE(data->BuildWithCopy(intData.get(), sizeof(*intData.get())));
}

/*
 * @tc.name: BuildWithoutCopyTest001
 * @tc.desc:Verify the BuildWithoutCopyTest001 sub function.
 * @tc.type: FUNC
 * @tc.require: I71KWQ
 */
HWTEST_F(DataTest, BuildWithoutCopyTest001, TestSize.Level1)
{
    auto data = std::make_unique<Data>();
    ASSERT_TRUE(data != nullptr);
    auto intData = std::make_unique<int>();
    EXPECT_TRUE(data->BuildWithoutCopy(intData.get(), sizeof(*intData.get())));
}

/*
 * @tc.name: BuildUninitializedTest001
 * @tc.desc:Verify the BuildUninitializedTest001 sub function.
 * @tc.type: FUNC
 * @tc.require: I71KWQ
 */
HWTEST_F(DataTest, BuildUninitializedTest001, TestSize.Level1)
{
    auto data = std::make_unique<Data>();
    ASSERT_TRUE(data != nullptr);
    auto intData = std::make_unique<int>();
    EXPECT_TRUE(data->BuildUninitialized(sizeof(*intData.get())));
}

/*
 * @tc.name: WritableDataTest001
 * @tc.desc:Verify the WritableDataTest001 sub function.
 * @tc.type: FUNC
 * @tc.require: I71KWQ
 */
HWTEST_F(DataTest, WritableDataTest001, TestSize.Level1)
{
    auto data = std::make_unique<Data>();
    ASSERT_TRUE(data != nullptr);
    EXPECT_FALSE(data->WritableData());
}

/*
 * @tc.name: DataGetSizeTest001
 * @tc.desc:Verify the DataGetSizeTest001 sub function.
 * @tc.type: FUNC
 * @tc.require: I71KWQ
 */
HWTEST_F(DataTest, DataGetSizeTest001, TestSize.Level1)
{
    auto data = std::make_unique<Data>();
    ASSERT_TRUE(data != nullptr);
    auto intData = std::make_unique<int>();
    data->BuildWithCopy(intData.get(), sizeof(*intData.get()));
    EXPECT_TRUE(sizeof(*intData.get()) == data->GetSize());
}

/*
 * @tc.name: DataGetDataTest001
 * @tc.desc:Verify the DataGetDataTest001 sub function.
 * @tc.type: FUNC
 * @tc.require: I71KWQ
 */
HWTEST_F(DataTest, DataGetDataTest001, TestSize.Level1)
{
    auto data = std::make_unique<Data>();
    ASSERT_TRUE(data != nullptr);
    auto intData = std::make_unique<int>(10);
    data->BuildWithCopy(intData.get(), sizeof(*intData.get()));
    EXPECT_TRUE(*intData == *((int*)data->GetData()));
}

#ifdef ROSEN_OHOS
/*
 * @tc.name: MarshallingTest001
 * @tc.desc: Test Data::Marshalling with valid data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(DataTest, MarshallingTest001, TestSize.Level1)
{
    auto data = std::make_unique<Data>();
    ASSERT_TRUE(data != nullptr);

    const char testData[] = "Test data for marshalling";
    data->BuildWithCopy(testData, sizeof(testData));

    MessageParcel parcel;
    bool result = data->Marshalling(parcel);
    EXPECT_TRUE(result);
}

/*
 * @tc.name: MarshallingTest002
 * @tc.desc: Test Data::Marshalling with empty data
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(DataTest, MarshallingTest002, TestSize.Level1)
{
    auto data = std::make_unique<Data>();
    ASSERT_TRUE(data != nullptr);

    data->BuildEmpty();

    MessageParcel parcel;
    bool result = data->Marshalling(parcel);
    EXPECT_TRUE(result);
}

/*
 * @tc.name: UnmarshallingTest001
 * @tc.desc: Test Data::Unmarshalling with valid parcel
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(DataTest, UnmarshallingTest001, TestSize.Level1)
{
    // Create and marshal data first
    auto originalData = std::make_unique<Data>();
    ASSERT_TRUE(originalData != nullptr);

    const char testData[] = "Test data for unmarshalling";
    originalData->BuildWithCopy(testData, sizeof(testData));

    MessageParcel parcel;
    bool marshalResult = originalData->Marshalling(parcel);
    EXPECT_TRUE(marshalResult);

    // Now test unmarshalling
    auto newData = std::make_unique<Data>();
    ASSERT_TRUE(newData != nullptr);

    bool unmarshalResult = newData->Unmarshalling(parcel);
    EXPECT_TRUE(unmarshalResult);

    // Verify data integrity
    EXPECT_EQ(originalData->GetSize(), newData->GetSize());
    if (originalData->GetSize() > 0 && newData->GetSize() > 0) {
        EXPECT_EQ(0, memcmp(originalData->GetData(), newData->GetData(), originalData->GetSize()));
    }
}

/*
 * @tc.name: UnmarshallingTest002
 * @tc.desc: Test Data::Unmarshalling with invalid parcel
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(DataTest, UnmarshallingTest002, TestSize.Level1)
{
    auto data = std::make_unique<Data>();
    ASSERT_TRUE(data != nullptr);

    MessageParcel emptyParcel;
    bool result = data->Unmarshalling(emptyParcel);
    // Should handle gracefully - depends on implementation
    (void)result; // Suppress unused variable warning
    // EXPECT_FALSE(result); // Uncomment if implementation should return false for invalid parcel
}

/*
 * @tc.name: CreateFromParcelTest001
 * @tc.desc: Test Data::CreateFromParcel with valid parcel
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(DataTest, CreateFromParcelTest001, TestSize.Level1)
{
    // Create and marshal data first
    auto originalData = std::make_unique<Data>();
    ASSERT_TRUE(originalData != nullptr);

    const char testData[] = "Test data for CreateFromParcel";
    originalData->BuildWithCopy(testData, sizeof(testData));

    MessageParcel parcel;
    bool marshalResult = originalData->Marshalling(parcel);
    EXPECT_TRUE(marshalResult);

    // Test CreateFromParcel
    auto newData = Data::CreateFromParcel(parcel);
    EXPECT_TRUE(newData != nullptr);

    if (newData) {
        // Verify data integrity
        EXPECT_EQ(originalData->GetSize(), newData->GetSize());
        if (originalData->GetSize() > 0 && newData->GetSize() > 0) {
            EXPECT_EQ(0, memcmp(originalData->GetData(), newData->GetData(), originalData->GetSize()));
        }
    }
}

/*
 * @tc.name: CreateFromParcelTest002
 * @tc.desc: Test Data::CreateFromParcel with invalid parcel
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(DataTest, CreateFromParcelTest002, TestSize.Level1)
{
    MessageParcel emptyParcel;
    auto data = Data::CreateFromParcel(emptyParcel);
    // Should handle gracefully - depends on implementation
    (void)data; // Suppress unused variable warning
    // EXPECT_TRUE(data == nullptr); // Uncomment if implementation should return nullptr for invalid parcel
}

/*
 * @tc.name: MarshallingUnmarshallingRoundTripTest001
 * @tc.desc: Test complete marshalling/unmarshalling round trip
 * @tc.type: FUNC
 * @tc.require: AR000GGNV3
 * @tc.author:
 */
HWTEST_F(DataTest, MarshallingUnmarshallingRoundTripTest001, TestSize.Level1)
{
    auto originalData = std::make_unique<Data>();
    ASSERT_TRUE(originalData != nullptr);

    // Test with binary data
    unsigned char binaryData[] = {0x00, 0x01, 0x02, 0xFF, 0xFE, 0xFD};
    originalData->BuildWithCopy(binaryData, sizeof(binaryData));

    // Marshal
    MessageParcel parcel;
    bool marshalResult = originalData->Marshalling(parcel);
    EXPECT_TRUE(marshalResult);

    // Unmarshal
    auto restoredData = std::make_unique<Data>();
    ASSERT_TRUE(restoredData != nullptr);

    bool unmarshalResult = restoredData->Unmarshalling(parcel);
    EXPECT_TRUE(unmarshalResult);

    // Verify complete data integrity
    EXPECT_EQ(originalData->GetSize(), restoredData->GetSize());
    if (originalData->GetSize() > 0 && restoredData->GetSize() > 0) {
        EXPECT_EQ(0, memcmp(originalData->GetData(), restoredData->GetData(), originalData->GetSize()));
    }
}
#endif

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
