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
 #include "draw/surface.h"
 #include "recording/cmd_list_helper.h"
 #include "recording/draw_cmd_list.h"
 #include "render/rs_pixel_map_filter.h"
 #include "pixel_map.h"
 
 using namespace testing;
 using namespace testing::ext;
 
 namespace OHOS::Rosen {
 class RSPixelMapFilterTest : public testing::Test {
 public:
     static void SetUpTestCase();
     static void TearDownTestCase();
     void SetUp() override;
     void TearDown() override;
 };
 
 void RSPixelMapFilterTest::SetUpTestCase() {}
 void RSPixelMapFilterTest::TearDownTestCase() {}
 void RSPixelMapFilterTest::SetUp() {}
 void RSPixelMapFilterTest::TearDown() {}
 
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
  * @tc.name: CreateRSPixelMapFilterTest001
  * @tc.desc:
  * @tc.type: FUNC
  */
 HWTEST_F(RSPixelMapFilterTest, CreateRSPixelMapFilterTest001, TestSize.Level1)
 {
     RSPixelMapFilter* rsPixelMapFilter = new RSPixelMapFilter();
     ASSERT_NE(rsPixelMapFilter, nullptr);
     delete rsPixelMapFilter;
 }
 
 /**
  * @tc.name: CreateRSPixelMapFilterTest002
  * @tc.desc:
  * @tc.type: FUNC
  */
 HWTEST_F(RSPixelMapFilterTest, CreateRSPixelMapFilterTest002, TestSize.Level1)
 {
     int width = 200;
     int height = 300;
     std::shared_ptr<Media::PixelMap> pixelMap = CreatePixelMap(width, height);
     RSPixelMapFilter* rsPixelMapFilter = new RSPixelMapFilter(pixelMap,
        Drawing::Rect(), Drawing::Rect());
     ASSERT_NE(rsPixelMapFilter, nullptr);
     ASSERT_EQ(rsPixelMapFilter->GetType(), Drawing::ExtendObject::ExtendObjectType::IMAGE_FILTER);
     delete rsPixelMapFilter;
 }
 
 /**
  * @tc.name: CreateRSPixelMapFilterTest003
  * @tc.desc:
  * @tc.type: FUNC
  */
 HWTEST_F(RSPixelMapFilterTest, CreateRSPixelMapFilterTest003, TestSize.Level1)
 {
     RSPixelMapFilter* rsPixelMapFilter = new RSPixelMapFilter(nullptr, Drawing::Rect(),
         Drawing::Rect());
     ASSERT_NE(rsPixelMapFilter, nullptr);
     delete rsPixelMapFilter;
 }
 
 /**
  * @tc.name: MarshallingTest
  * @tc.desc:
  * @tc.type: FUNC
  */
 HWTEST_F(RSPixelMapFilterTest, MarshallingTest, TestSize.Level1)
 {
     Parcel parcel;
     RSPixelMapFilter* rsPixelMapFilter1 = new RSPixelMapFilter();
     ASSERT_NE(rsPixelMapFilter1, nullptr);
     ASSERT_EQ(rsPixelMapFilter1->Marshalling(parcel), true);
     delete rsPixelMapFilter1;
 
     int width = 200;
     int height = 300;
     std::shared_ptr<Media::PixelMap> pixelMap = CreatePixelMap(width, height);
     RSPixelMapFilter* rsPixelMapFilter2 = new RSPixelMapFilter(pixelMap, Drawing::Rect(),
         Drawing::Rect());
     ASSERT_NE(rsPixelMapFilter2, nullptr);
     ASSERT_EQ(rsPixelMapFilter2->Marshalling(parcel), true);
     delete rsPixelMapFilter2;
 
     RSPixelMapFilter* rsPixelMapFilter3 = new RSPixelMapFilter(nullptr, Drawing::Rect(),
         Drawing::Rect());
     ASSERT_NE(rsPixelMapFilter3, nullptr);
     ASSERT_EQ(rsPixelMapFilter3->Marshalling(parcel), true);
     delete rsPixelMapFilter3;
 }
 
 /**
  * @tc.name: UnmarshallingTest
  * @tc.desc:
  * @tc.type: FUNC
  */
 HWTEST_F(RSPixelMapFilterTest, UnmarshallingTest, TestSize.Level1)
 {
     Parcel parcel;
     int width = 200;
     int height = 300;
     std::shared_ptr<Media::PixelMap> pixelMap = CreatePixelMap(width, height);
     RSPixelMapFilter* rsPixelMapFilter1 = new RSPixelMapFilter(pixelMap, Drawing::Rect(),
         Drawing::Rect());
     ASSERT_NE(rsPixelMapFilter1, nullptr);
     ASSERT_EQ(rsPixelMapFilter1->Marshalling(parcel), true);
     delete rsPixelMapFilter1;
 
     RSPixelMapFilter* rsPixelMapFilter2 = new RSPixelMapFilter();
     ASSERT_NE(rsPixelMapFilter2, nullptr);
     ASSERT_EQ(rsPixelMapFilter2->Unmarshalling(parcel), true);
     delete rsPixelMapFilter2;
 }
 
 /**
  * @tc.name: GenerateBaseObjectTest
  * @tc.desc:
  * @tc.type: FUNC
  */
 HWTEST_F(RSPixelMapFilterTest, GenerateBaseObjectTest, TestSize.Level1)
 {
     RSPixelMapFilter* rsPixelMapFilter1 = new RSPixelMapFilter();
     ASSERT_NE(rsPixelMapFilter1, nullptr);
     std::shared_ptr<void> base1 = rsPixelMapFilter1->GenerateBaseObject();
     ASSERT_EQ(base1, nullptr);
     delete rsPixelMapFilter1;
 
     int width = 200;
     int height = 300;
     std::shared_ptr<Media::PixelMap> pixelMap = CreatePixelMap(width, height);
     RSPixelMapFilter* rsPixelMapFilter2 = new RSPixelMapFilter(pixelMap, Drawing::Rect(),
         Drawing::Rect());
     ASSERT_NE(rsPixelMapFilter2, nullptr);
     std::shared_ptr<void> base2 = rsPixelMapFilter2->GenerateBaseObject();
     ASSERT_NE(base2, nullptr);
     std::shared_ptr<Drawing::ImageFilter> imageFiter
         = std::static_pointer_cast<Drawing::ImageFilter>(base2);
     delete rsPixelMapFilter2;
 
     RSPixelMapFilter* rsPixelMapFilter3 = new RSPixelMapFilter(nullptr, Drawing::Rect(),
         Drawing::Rect());
     ASSERT_NE(rsPixelMapFilter3, nullptr);
     std::shared_ptr<void> base3 = rsPixelMapFilter3->GenerateBaseObject();
     ASSERT_EQ(base3, nullptr);
     delete rsPixelMapFilter3;
 }
 
 /**
  * @tc.name: ExtendFilterTest
  * @tc.desc:
  * @tc.type: FUNC
  */
 HWTEST_F(RSPixelMapFilterTest, ExtendFilterTest, TestSize.Level1)
 {
     int width = 200;
     int height = 300;
     std::shared_ptr<Media::PixelMap> pixelMap = CreatePixelMap(width, height);
     std::shared_ptr<RSPixelMapFilter> rsPixelMapFilter = std::make_shared<RSPixelMapFilter>(
         pixelMap, Drawing::Rect(), Drawing::Rect());
     ASSERT_NE(rsPixelMapFilter, nullptr);
     std::shared_ptr<Drawing::ImageFilter> imageFilter = Drawing::ImageFilter::CreateExtendImageFilter(rsPixelMapFilter);
     ASSERT_NE(imageFilter, nullptr);
     ASSERT_EQ(imageFilter->GetExtendObject(), rsPixelMapFilter);
 
     auto cmdList = Drawing::DrawCmdList::CreateFromData({ nullptr, 0 }, false);
     Drawing::FlattenableHandle handle = Drawing::CmdListHelper::AddImageFilterToCmdList(*cmdList, imageFilter);
     EXPECT_EQ(handle.size, 1);
     std::shared_ptr<Drawing::ImageFilter> filter_ =
         Drawing::CmdListHelper::GetImageFilterFromCmdList(*cmdList, handle);
     ASSERT_NE(filter_, nullptr);
 }
 } // namespace OHOS::Rosen