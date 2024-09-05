/*
 * Copyright (c) 2022-2024 Huawei Device Co., Ltd.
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

#include <string>
#include <fstream>

#include "drawing_text_font_descriptor.h"

#include "gtest/gtest.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {

class OH_Drawing_FontDescriptorTest : public testing::Test {
};

/*
 * @tc.name: OH_Drawing_FontDescriptorTest001
 * @tc.desc: test for the fontDescriptor.
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_FontDescriptorTest, OH_Drawing_FontDescriptorTest001, TestSize.Level1)
{   
    OH_Drawing_SystemFontType fontType = OH_Drawing_SystemFontType(0b10000);
    OH_Drawing_Array *fontList = OH_Drawing_GetSystemFontFullNamesByType(fontType);
    EXPECT_EQ(fontList, nullptr);

    OH_Drawing_FontDescriptor *descriptor = OH_Drawing_GetFontDescriptorByFullName(nullptr, fontType);
    EXPECT_EQ(descriptor, nullptr);

    const uint8_t TTF_FULLNAME[] = {
        0x4F, 0x60,  // "你"
        0x59, 0x7D,  // "好"
        0x00, 0x6F,  // "o"
        0x00, 0x70,  // "p"
        0x00, 0x65,  // "e"
        0x00, 0x6E,  // "n"
        0x00, 0x68,  // "h"
        0x00, 0x61,  // "a"
        0x00, 0x72,  // "r"
        0x00, 0x6D,  // "m"
        0x00, 0x6F,  // "o"
        0x00, 0x6E,  // "n"
        0x00, 0x79   // "y"
    };
    OH_Drawing_String drawingString;
    drawingString.strData = const_cast<uint8_t*>(TTF_FULLNAME);
    drawingString.strLen = sizeof(TTF_FULLNAME);
    OH_Drawing_FontDescriptor *descriptor1 = OH_Drawing_GetFontDescriptorByFullName(&drawingString, OH_Drawing_SystemFontType::ALL);
    EXPECT_EQ(descriptor1, nullptr); 
}

/*
 * @tc.name: OH_Drawing_FontDescriptorTest002
 * @tc.desc: test for the fontDescriptor.
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_FontDescriptorTest, OH_Drawing_FontDescriptorTest002, TestSize.Level1)
{   
    OH_Drawing_SystemFontType fontType = OH_Drawing_SystemFontType::INSTALLED;
    OH_Drawing_Array *fontList = OH_Drawing_GetSystemFontFullNamesByType(fontType);
    EXPECT_NE(fontList, nullptr);
    for(int i = 0; i < 12; i++) {
        const OH_Drawing_String *fontFullName = OH_Drawing_GetSystemFontFullNameByIndex(fontList, i);
        OH_Drawing_FontDescriptor *descriptor = OH_Drawing_GetFontDescriptorByFullName(fontFullName, fontType);
        EXPECT_NE(descriptor, nullptr);
        OH_Drawing_DestroyFontDescriptor(descriptor);
    }
    OH_Drawing_DestroySystemFontFullNames(fontList);
}

/*
 * @tc.name: OH_Drawing_FontDescriptorTest003
 * @tc.desc: test for the fontDescriptor.
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_FontDescriptorTest, OH_Drawing_FontDescriptorTest003, TestSize.Level1)
{   
    OH_Drawing_SystemFontType fontType = OH_Drawing_SystemFontType::STYLISH;
    OH_Drawing_Array *fontList = OH_Drawing_GetSystemFontFullNamesByType(fontType);
    EXPECT_NE(fontList, nullptr);
    for(int i = 0; i < 3; i++) {
        const OH_Drawing_String *fontFullName = OH_Drawing_GetSystemFontFullNameByIndex(fontList, i);
        OH_Drawing_FontDescriptor *descriptor = OH_Drawing_GetFontDescriptorByFullName(fontFullName, fontType);
        EXPECT_NE(descriptor, nullptr);
        OH_Drawing_DestroyFontDescriptor(descriptor);
    }
    OH_Drawing_DestroySystemFontFullNames(fontList);
}

/*
 * @tc.name: OH_Drawing_FontDescriptorTest004
 * @tc.desc: test for the fontDescriptor.
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_FontDescriptorTest, OH_Drawing_FontDescriptorTest004, TestSize.Level1)
{
    OH_Drawing_SystemFontType fontType = OH_Drawing_SystemFontType::GENERIC;
    OH_Drawing_Array *fontList = OH_Drawing_GetSystemFontFullNamesByType(fontType);
    EXPECT_NE(fontList, nullptr);
    for(int i = 0; i < 138; i++) {
        const OH_Drawing_String *fontFullName = OH_Drawing_GetSystemFontFullNameByIndex(fontList, i);
        OH_Drawing_FontDescriptor *descriptor = OH_Drawing_GetFontDescriptorByFullName(fontFullName, fontType);
        EXPECT_NE(descriptor, nullptr);
        OH_Drawing_DestroyFontDescriptor(descriptor);
    }
    OH_Drawing_DestroySystemFontFullNames(fontList);
}

/*
 * @tc.name: OH_Drawing_FontDescriptorTest005
 * @tc.desc: test for the fontDescriptor.
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_FontDescriptorTest, OH_Drawing_FontDescriptorTest005, TestSize.Level1)
{
    OH_Drawing_SystemFontType fontType = OH_Drawing_SystemFontType(INSTALLED | STYLISH);
    OH_Drawing_Array *fontList = OH_Drawing_GetSystemFontFullNamesByType(fontType);
    EXPECT_NE(fontList, nullptr);
    for(int i = 0; i < 15; i++) {
        const OH_Drawing_String *fontFullName = OH_Drawing_GetSystemFontFullNameByIndex(fontList, i);
        OH_Drawing_FontDescriptor *descriptor = OH_Drawing_GetFontDescriptorByFullName(fontFullName, fontType);
        EXPECT_NE(descriptor, nullptr);
        OH_Drawing_DestroyFontDescriptor(descriptor);
    }
    OH_Drawing_DestroySystemFontFullNames(fontList);
}

/*
 * @tc.name: OH_Drawing_FontDescriptorTest006
 * @tc.desc: test for the fontDescriptor.
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_FontDescriptorTest, OH_Drawing_FontDescriptorTest006, TestSize.Level1)
{
    OH_Drawing_SystemFontType fontType = OH_Drawing_SystemFontType(ALL | STYLISH);
    OH_Drawing_Array *fontList = OH_Drawing_GetSystemFontFullNamesByType(fontType);
    EXPECT_NE(fontList, nullptr);
    for(int i = 0; i < 151; i++) {
        const OH_Drawing_String *fontFullName = OH_Drawing_GetSystemFontFullNameByIndex(fontList, i);
        OH_Drawing_FontDescriptor *descriptor = OH_Drawing_GetFontDescriptorByFullName(fontFullName, fontType);
        EXPECT_NE(descriptor, nullptr);
        OH_Drawing_DestroyFontDescriptor(descriptor);
    }
    OH_Drawing_DestroySystemFontFullNames(fontList);
}

/*
 * @tc.name: OH_Drawing_FontDescriptorTest007
 * @tc.desc: test for the fontDescriptor.
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_FontDescriptorTest, OH_Drawing_FontDescriptorTest007, TestSize.Level1)
{
    OH_Drawing_SystemFontType fontType = OH_Drawing_SystemFontType::GENERIC;
    OH_Drawing_Array *fontList = OH_Drawing_GetSystemFontFullNamesByType(fontType);
    EXPECT_NE(fontList, nullptr);
    const OH_Drawing_String* fullName = OH_Drawing_GetSystemFontFullNameByIndex(fontList, 500);
    EXPECT_EQ(fullName, nullptr);
    OH_Drawing_DestroySystemFontFullNames(fontList);

    const OH_Drawing_String* fullName1 = OH_Drawing_GetSystemFontFullNameByIndex(nullptr, 0);
    EXPECT_EQ(fullName1, nullptr);

    const OH_Drawing_String* fullName2 = OH_Drawing_GetSystemFontFullNameByIndex(nullptr, 500);
    EXPECT_EQ(fullName2, nullptr);

    OH_Drawing_DestroySystemFontFullNames(nullptr);
}
}