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

#include "gtest/gtest.h"

#include "utils/object_mgr.h"
#include "drawing_font_collection.h"
#include "drawing_text_declaration.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
class OH_Drawing_FontCollectionTest : public testing::Test {
};

/*
 * @tc.name: NativeDrawingTest001
 * @tc.desc: test for creating fontCollection
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_FontCollectionTest, OH_Drawing_FontCollectionTest001, TestSize.Level1)
{
    OH_Drawing_FontCollection* fontCollection = OH_Drawing_CreateFontCollection();
    EXPECT_EQ(fontCollection == nullptr, false);
    OH_Drawing_DestroyFontCollection(fontCollection);

    std::shared_ptr<Rosen::Drawing::FontCollectionMgr::FontCollectionType> fontCollectionPtr = nullptr;
    Rosen::Drawing::FontCollectionMgr::GetInstance().Insert(fontCollection, fontCollectionPtr);
    OH_Drawing_DestroyFontCollection(fontCollection);

    OH_Drawing_FontCollection* collection = nullptr;
    OH_Drawing_DestroyFontCollection(collection);
}

/*
 * @tc.name: NativeDrawingTest002
 * @tc.desc: test for disabling fontCollection fallback
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_FontCollectionTest, OH_Drawing_FontCollectionTest002, TestSize.Level1)
{
    OH_Drawing_FontCollection* fontCollection = OH_Drawing_CreateFontCollection();
    OH_Drawing_DisableFontCollectionFallback(fontCollection);
    OH_Drawing_DestroyFontCollection(fontCollection);

    OH_Drawing_FontCollection* collection = nullptr;
    OH_Drawing_DisableFontCollectionFallback(collection);
}

/*
 * @tc.name: NativeDrawingTest003
 * @tc.desc: test for disabling the font collection systemfont
 * @tc.type: FUNC
 */
HWTEST_F(OH_Drawing_FontCollectionTest, OH_Drawing_FontCollectionTest003, TestSize.Level1)
{
    OH_Drawing_FontCollection* fontCollection = OH_Drawing_CreateFontCollection();
    OH_Drawing_DisableFontCollectionSystemFont(fontCollection);
    OH_Drawing_ClearFontCaches(fontCollection);
    OH_Drawing_DestroyFontCollection(fontCollection);

    OH_Drawing_FontCollection* collection = nullptr;
    OH_Drawing_DisableFontCollectionSystemFont(collection);

    Rosen::Drawing::ObjectMgr::GetInstance()->AddObject(fontCollection);
    EXPECT_EQ(Rosen::Drawing::ObjectMgr::GetInstance()->RemoveObject(fontCollection), true);
    EXPECT_EQ(Rosen::Drawing::ObjectMgr::GetInstance()->HasObject(fontCollection), false);
    OH_Drawing_ClearFontCaches(fontCollection);
    OH_Drawing_ClearFontCaches(collection);
}

/*
 * @tc.name: NativeDrawingTest004
 * @tc.desc: test for disabling the font collection systemfont
 * @tc.type: FUNC
 * @tc.require: IALK43
 */
HWTEST_F(OH_Drawing_FontCollectionTest, OH_Drawing_FontCollectionTest004, TestSize.Level1)
{
    OH_Drawing_FontCollection* fontCollection = OH_Drawing_CreateFontCollection();
    std::shared_ptr<Rosen::Drawing::FontCollectionMgr::FontCollectionType> fontCollectionPtr = nullptr;
    Rosen::Drawing::FontCollectionMgr::GetInstance().Insert(fontCollection, fontCollectionPtr);
    OH_Drawing_DestroyFontCollection(fontCollection);
    EXPECT_EQ(Rosen::Drawing::FontCollectionMgr::GetInstance().Find(fontCollection), nullptr);
    OH_Drawing_FontCollection* collection = nullptr;
    OH_Drawing_DestroyFontCollection(collection);
}
} // namespace OHOS