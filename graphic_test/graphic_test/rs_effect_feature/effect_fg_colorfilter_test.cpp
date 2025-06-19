/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "parameters_defination.h"
#include "rs_graphic_test.h"
#include "rs_graphic_test_img.h"

#include "render/rs_material_filter.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {

class ForegroundTest01 : public RSGraphicTest {
private:
    const int screenWidth = 1200;
    const int screenHeight = 2000;

public:
    // called before each tests
    void BeforeEach() override
    {
        SetScreenSize(screenWidth, screenHeight);
        SetSurfaceColor(RSColor(0xff000000));
    }
};

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_GrayScale_Test_1)
{
    float grayScaleNum = 0.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetGrayScale(grayScaleNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_GrayScale_Test_2)
{
    float grayScaleNum = -1.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetGrayScale(grayScaleNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_GrayScale_Test_3)
{
    float grayScaleNum = 5.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetGrayScale(grayScaleNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_GrayScale_Test_4)
{
    float grayScaleNum = 10.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetGrayScale(grayScaleNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_GrayScale_Test_5)
{
    float grayScaleNum = 50.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetGrayScale(grayScaleNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_GrayScale_Test_6)
{
    float grayScaleNum = 10.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetGrayScale(grayScaleNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_GrayScale_Test_7)
{
    float grayScaleNum = 100.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetGrayScale(grayScaleNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_GrayScale_Test_8)
{
    float grayScaleNum = 1.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * ONE_HUNDRED_;
        int y = (i / TWO_) * ONE_HUNDRED_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetGrayScale(grayScaleNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_GrayScale_Test_9)
{
    float grayScaleNum = 40.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * ONE_THOUSAND_;
        int y = (i / TWO_) * ONE_THOUSAND_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetGrayScale(grayScaleNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_GrayScale_Test_10)
{
    float grayScaleNum = 10.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * ONE_THOUSAND_;
        int y = (i / TWO_) * ONE_THOUSAND_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetGrayScale(grayScaleNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Brightness_Test_1)
{
    float brightnessNum = -1.0,;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetBrightness(brightnessNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Brightness_Test_2)
{
    float brightnessNum = 0.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetBrightness(brightnessNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Brightness_Test_3)
{
    float brightnessNum = 0.5;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetBrightness(brightnessNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Brightness_Test_4)
{
    float brightnessNum = 1.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetBrightness(brightnessNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Brightness_Test_5)
{
    float brightnessNum = 2.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetBrightness(brightnessNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Brightness_Test_6)
{
    float brightnessNum = 5.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetBrightness(brightnessNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Brightness_Test_7)
{
    float brightnessNum = 10.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetBrightness(brightnessNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Brightness_Test_8)
{
    float brightnessNum = 50.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetBrightness(brightnessNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Brightness_Test_9)
{
    float brightnessNum = 100.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetBrightness(brightnessNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Brightness_Test_10)
{
    float brightnessNum = 1.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * ONE_THOUSAND_;
        int y = (i / TWO_) * ONE_THOUSAND_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetBrightness(brightnessNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Contrast_Test_1)
{
    float contrastNum = -1.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetContrast(contrastNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Contrast_Test_2)
{
    float contrastNum = 0.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetContrast(contrastNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Contrast_Test_3)
{
    float contrastNum = 0.5;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetContrast(contrastNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Contrast_Test_4)
{
    float contrastNum = 5.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetContrast(contrastNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Contrast_Test_5)
{
    float contrastNum = 20.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetContrast(contrastNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Contrast_Test_6)
{
    float contrastNum = 100.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetContrast(contrastNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Contrast_Test_7)
{
    float contrastNum = 30.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * ONE_THOUSAND_;
        int y = (i / TWO_) * ONE_THOUSAND_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetContrast(contrastNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Contrast_Test_8)
{
    float contrastNum = 1.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * ONE_THOUSAND_;
        int y = (i / TWO_) * ONE_THOUSAND_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetContrast(contrastNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Contrast_Test_9)
{
    float contrastNum = 5.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * ONE_THOUSAND_;
        int y = (i / TWO_) * ONE_THOUSAND_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetContrast(contrastNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Contrast_Test_10)
{
    float contrastNum = 5.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * ONE_THOUSAND_;
        int y = (i / TWO_) * ONE_THOUSAND_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetContrast(contrastNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Saturate_Test_1)
{
    float saturateNum = -1.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSaturate(saturateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Saturate_Test_2)
{
    float saturateNum = 0.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSaturate(saturateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Saturate_Test_3)
{
    float saturateNum = 0.5;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSaturate(saturateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Saturate_Test_4)
{
    float saturateNum = 1.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSaturate(saturateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Saturate_Test_5)
{
    float saturateNum = 10.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSaturate(saturateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Saturate_Test_6)
{
    float saturateNum = 100.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSaturate(saturateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Saturate_Test_7)
{
    float saturateNum = 50.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSaturate(saturateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Saturate_Test_8)
{
    float saturateNum = 1.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * ONE_THOUSAND_;
        int y = (i / TWO_) * ONE_THOUSAND_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSaturate(saturateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Saturate_Test_9)
{
    float saturateNum = 1.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * ONE_HUNDRED_;
        int y = (i / TWO_) * ONE_HUNDRED_T;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSaturate(saturateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Saturate_Test_10)
{
    float saturateNum = 1.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * THREE_HUNDRED_TEN_;
        int y = (i / TWO_) * THREE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSaturate(saturateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Sepia_Test_1)
{
    float sepiaNum = -1.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSepia(sepiaNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Sepia_Test_2)
{
    float sepiaNum = 0.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSepia(sepiaNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Sepia_Test_3)
{
    float sepiaNum = 0.5;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSepia(sepiaNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Sepia_Test_4)
{
    float sepiaNum = 1.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSepia(sepiaNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Sepia_Test_5)
{
    float sepiaNum = 2.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSepia(sepiaNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Sepia_Test_6)
{
    float sepiaNum = 50.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSepia(sepiaNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Sepia_Test_7)
{
    float sepiaNum = 1.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * ONE_HUNDRED_;
        int y = (i / TWO_) * ONE_HUNDRED_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSepia(sepiaNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Sepia_Test_8)
{
    float sepiaNum = 1.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * ONE_THOUSAND_;
        int y = (i / TWO_) * ONE_THOUSAND_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSepia(sepiaNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Sepia_Test_9)
{
    float sepiaNum = 1.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FOUR_HUNDRED_TEN_;
        int y = (i / TWO_) * FOUR_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSepia(sepiaNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Sepia_Test_10)
{
    float sepiaNum = 1.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIFTY_;
        int y = (i / TWO_) * FIFTY_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetSepia(sepiaNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_Invert_Test_1)
{
    float invertNum = -1.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetInvert(invertNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_Invert_Test_2)
{
    float invertNum = 0.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetInvert(invertNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_Invert_Test_3)
{
    float invertNum = 0.5;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetInvert(invertNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_Invert_Test_4)
{
    float invertNum = 1.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetInvert(invertNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_Invert_Test_5)
{
    float invertNum = 2.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetInvert(invertNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_Invert_Test_6)
{
    float invertNum = 10.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetInvert(invertNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_Invert_Test_7)
{
    float invertNum = 100.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetInvert(invertNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_Invert_Test_8)
{
    float invertNum = 1.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * ONE_THOUSAND_;
        int y = (i / TWO_) * ONE_THOUSAND_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetInvert(invertNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_Invert_Test_9)
{
    float invertNum = 1.0;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * FOUR_HUNDRED_;
        int y = (i / TWO_) * FOUR_HUNDRED_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetInvert(invertNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_Invert_Test_10)
{
    float invertNum = 1.5;
    for (int i = 0; i < FOUR_; i++) {
        int x = (i % TWO_) * TWO_HUNDRED_;
        int y = (i / TWO_) * TWO_HUNDRED_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetInvert(invertNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_HueRotate_Test_1)
{
    float hueRotateNum = -1.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetHueRotate(hueRotateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_HueRotate_Test_2)
{
    float hueRotateNum = 0.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetHueRotate(hueRotateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_HueRotate_Test_3)
{
    float hueRotateNum = 90.;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetHueRotate(hueRotateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_HueRotate_Test_4)
{
    float hueRotateNum = 180.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetHueRotate(hueRotateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_HueRotate_Test_5)
{
    float hueRotateNum = 270.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetHueRotate(hueRotateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_HueRotate_Test_6)
{
    float hueRotateNum = 360.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetHueRotate(hueRotateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_HueRotate_Test_7)
{
    float hueRotateNum = 1.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * ONE_THOUSAND_;
        int y = (i / TWO_) * ONE_THOUSAND_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetHueRotate(hueRotateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_HueRotate_Test_8)
{
    float hueRotateNum = 100.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * THREE_HUNDRED_;
        int y = (i / TWO_) * THREE_HUNDRED_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetHueRotate(hueRotateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_HueRotate_Test_9)
{
    float hueRotateNum = { 0.0, 90.0, 180.0, 270.0, 360.0 };
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * SIX_HUNDRED_;
        int y = (i / TWO_) * SIX_HUNDRED_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetHueRotate(hueRotateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_HueRotate_Test_10)
{
    float hueRotateNum = 90.0;
    for (int i = 0; i < FIVE_; i++) {
        int x = (i % TWO_) * FOUR_HUNDRED_;
        int y = (i / TWO_) * FOUR_HUNDRED_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetHueRotate(hueRotateNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_ColorBlend_Test_1)
{
    uint32_t colorNum = 0xffffffff;
    for (int i = 0; i < SIX_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetColorBlend(colorNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_ColorBlend_Test_2)
{
    uint32_t colorNum = 0xff000000;
    for (int i = 0; i < SIX_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetColorBlend(colorNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_ColorBlend_Test_3)
{
    uint32_t colorNum = 0xffff0000;
    for (int i = 0; i < SIX_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetColorBlend(colorNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_ColorBlend_Test_4)
{
    uint32_t colorNum = 0xff00ff00;
    for (int i = 0; i < SIX_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetColorBlend(colorNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_ColorBlend_Test_5)
{
    uint32_t colorNum = 0xff0000ff;
    for (int i = 0; i < SIX_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetColorBlend(colorNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_ColorBlend_Test_6)
{
    uint32_t colorNum = 0x00000000;
    for (int i = 0; i < SIX_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetColorBlend(colorNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_ColorBlend_Test_7)
{
    uint32_t colorNum = 0xffffff00;
    for (int i = 0; i < SIX_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetColorBlend(colorNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_ColorBlend_Test_8)
{
    uint32_t colorNum = 0xffff00ff;
    for (int i = 0; i < SIX_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetColorBlend(colorNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_ColorBlend_Test_9)
{
    uint32_t colorNum = 0x0f00ff00 };
    for (int i = 0; i < SIX_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetColorBlend(colorNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_ColorBlend_Test_10)
{
    uint32_t colorNum = 0xf00000ff;
    for (int i = 0; i < SIX_; i++) {
        int x = (i % TWO_) * FIVE_HUNDRED_TEN_;
        int y = (i / TWO_) * FIVE_HUNDRED_TEN_;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, FIVE_HUNDRED_, FIVE_HUNDRED_ });
        testNode->SetColorBlend(colorNum);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_AiInvert_Test_1)
{
    auto testFaNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { 0, 0, 1000, 1000 });
    GetRootNode()->AddChild(testFaNode);
    RegisterNode(testFaNode);
    Vector4f param_Num = { 0.0, 1.0, 0.5, 0.2 };
    for (int i = 0; i < THREE_; i++) {
        int y = i * THREE_HUNDRED_TEN_;
        auto testNode = RSCanvasNode::Create();
        testNode->SetBounds({ 0.0, y, ONE_THOUSAND_, THREE_HUNDRED_TEN_ });
        testNode->SetAiInvert(param_Num);
        testFaNode->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_AiInvert_Test_2)
{
    auto testFaNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { 0, 0, 1000, 1000 });
    GetRootNode()->AddChild(testFaNode);
    RegisterNode(testFaNode);
    Vector4f param_Num = { 0.2, 0.5, 0.2, 0.2 };
    for (int i = 0; i < THREE_; i++) {
        int y = i * THREE_HUNDRED_TEN_;
        auto testNode = RSCanvasNode::Create();
        testNode->SetBounds({ 0.0, y, ONE_THOUSAND_, THREE_HUNDRED_TEN_ });
        testNode->SetAiInvert(param_Num);
        testFaNode->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_AiInvert_Test_3)
{
    auto testFaNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { 0, 0, 1000, 1000 });
    GetRootNode()->AddChild(testFaNode);
    RegisterNode(testFaNode);
    Vector4f param_Num = { 0.0, 1.0, 0.5, 0.0 };
    for (int i = 0; i < THREE_; i++) {
        int y = i * THREE_HUNDRED_TEN_;
        auto testNode = RSCanvasNode::Create();
        testNode->SetBounds({ 0.0, y, ONE_THOUSAND_, THREE_HUNDRED_TEN_ });
        testNode->SetAiInvert(param_Num);
        testFaNode->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_AiInvert_Test_4)
{
    auto testFaNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { 0, 0, 1000, 1000 });
    GetRootNode()->AddChild(testFaNode);
    RegisterNode(testFaNode);
    Vector4f param_Num = { -1.0, 1.0, 0.5, 0.0 };
    for (int i = 0; i < THREE_; i++) {
        int y = i * THREE_HUNDRED_TEN_;
        auto testNode = RSCanvasNode::Create();
        testNode->SetBounds({ 0.0, y, ONE_THOUSAND_, THREE_HUNDRED_TEN_ });
        testNode->SetAiInvert(param_Num);
        testFaNode->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_AiInvert_Test_5)
{
    auto testFaNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { 0, 0, 1000, 1000 });
    GetRootNode()->AddChild(testFaNode);
    RegisterNode(testFaNode);
    Vector4f param_Num = { 0.0, 2.0, 1.5, 0.0 };
    for (int i = 0; i < THREE_; i++) {
        int y = i * THREE_HUNDRED_TEN_;
        auto testNode = RSCanvasNode::Create();
        testNode->SetBounds({ 0.0, y, ONE_THOUSAND_, THREE_HUNDRED_TEN_ });
        testNode->SetAiInvert(param_Num);
        testFaNode->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_AiInvert_Test_6)
{
    auto testFaNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { 0, 0, 1000, 1000 });
    GetRootNode()->AddChild(testFaNode);
    RegisterNode(testFaNode);
    Vector4f param_Num = {10.0, 10.0, 10.0, 10.0 };
    for (int i = 0; i < THREE_; i++) {
        int y = i * THREE_HUNDRED_TEN_;
        auto testNode = RSCanvasNode::Create();
        testNode->SetBounds({ 0.0, y, ONE_THOUSAND_, THREE_HUNDRED_TEN_ });
        testNode->SetAiInvert(param_Num);
        testFaNode->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_AiInvert_Test_7)
{
    auto testFaNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { 0, 0, 1000, 1000 });
    GetRootNode()->AddChild(testFaNode);
    RegisterNode(testFaNode);
    Vector4f param_Num = { 5.0, 5.0, 0.5, 0.8 };
    for (int i = 0; i < THREE_; i++) {
        int y = i * THREE_HUNDRED_TEN_;
        auto testNode = RSCanvasNode::Create();
        testNode->SetBounds({ 0.0, y, ONE_THOUSAND_, THREE_HUNDRED_TEN_ });
        testNode->SetAiInvert(param_Num);
        testFaNode->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_AiInvert_Test_8)
{
    auto testFaNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { 0, 0, 1000, 1000 });
    GetRootNode()->AddChild(testFaNode);
    RegisterNode(testFaNode);
    Vector4f param_Num = { 1.0, 1.0, 1.5, 1.2 };
    for (int i = 0; i < THREE_; i++) {
        int y = i * THREE_HUNDRED_TEN_;
        auto testNode = RSCanvasNode::Create();
        testNode->SetBounds({ 0.0, y, ONE_THOUSAND_, THREE_HUNDRED_TEN_ });
        testNode->SetAiInvert(param_Num);
        testFaNode->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_AiInvert_Test_9)
{
    auto testFaNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { 0, 0, 1000, 1000 });
    GetRootNode()->AddChild(testFaNode);
    RegisterNode(testFaNode);
    Vector4f param_Num = { 1.2, 1.5, 1.2, 1.2 };
    for (int i = 0; i < THREE_; i++) {
        int y = i * THREE_HUNDRED_TEN_;
        auto testNode = RSCanvasNode::Create();
        testNode->SetBounds({ 0.0, y, ONE_THOUSAND_, THREE_HUNDRED_TEN_ });
        testNode->SetAiInvert(param_Num);
        testFaNode->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Color_AiInvert_Test_10)
{
    auto testFaNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { 0, 0, 1000, 1000 });
    GetRootNode()->AddChild(testFaNode);
    RegisterNode(testFaNode);
    Vector4f param_Num = { 0.0, 0.0, 5.5, 2.0 };
    for (int i = 0; i < THREE_; i++) {
        int y = i * THREE_HUNDRED_TEN_;
        auto testNode = RSCanvasNode::Create();
        testNode->SetBounds({ 0.0, y, ONE_THOUSAND_, THREE_HUNDRED_TEN_ });
        testNode->SetAiInvert(param_Num);
        testFaNode->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Foreground_Filter_Test_1)
{
    int columnCount = 2;
    int rowCount = 2;
    auto sizeX = screenWidth / columnCount;
    auto sizeY = screenHeight / rowCount;

    std::vector<float> radiusList = { 0.1, 0.5, 2.9, 100 };
    std::vector<float> saturateList = { 0.5, 0.6, 2.8, 100.0 };
    std::vector<float> brightnessList = { 0.1, 0.2, 2.9, 50.0 };
    std::vector<uint32_t> maskColorList = { 0xff000000, 0xffff0000, 0xff00ff00, 0xff0000ff };

    for (int i = 0; i < radiusList.size(); i++) {
        int x = (i % columnCount) * sizeX;
        int y = (i / columnCount) * sizeY;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX - 10, sizeY - 10 });
        testNode->SetBorderStyle(0, 0, 0, 0);
        testNode->SetBorderWidth(5, 5, 5, 5);
        testNode->SetBorderColor(Vector4<Color>(RgbPalette::Red()));

        MaterialParam materialParam;
        materialParam.brightness = brightnessList[0];
        materialParam.maskColor = Color::FromArgbInt(maskColorList[0]);
        materialParam.radius = radiusList[1];
        materialParam.saturation = saturateList[1];
        auto materialFilter = std::make_shared<RSMaterialFilter>(
            materialParam, BLUR_COLOR_MODE::AVERAGE); // BLUR_COLOR_MODE::AVERAGE == 1
        testNode->SetFilter(materialFilter);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Foreground_Filter_Test_2)
{
    int columnCount = 2;
    int rowCount = 2;
    auto sizeX = screenWidth / columnCount;
    auto sizeY = screenHeight / rowCount;

    std::vector<float> radiusList = { 0.1, 0.5, 2.9, 100 };
    std::vector<float> saturateList = { 0.5, 0.6, 2.8, 100.0 };
    std::vector<float> brightnessList = { 0.1, 0.2, 2.9, 50.0 };
    std::vector<uint32_t> maskColorList = { 0xff000000, 0xffff0000, 0xff00ff00, 0xff0000ff };

    for (int i = 0; i < radiusList.size(); i++) {
        int x = (i % columnCount) * sizeX;
        int y = (i / columnCount) * sizeY;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX - 10, sizeY - 10 });
        testNode->SetBorderStyle(0, 0, 0, 0);
        testNode->SetBorderWidth(5, 5, 5, 5);
        testNode->SetBorderColor(Vector4<Color>(RgbPalette::Red()));

        MaterialParam materialParam;
        materialParam.brightness = brightnessList[2];
        materialParam.maskColor = Color::FromArgbInt(maskColorList[2]);
        materialParam.radius = radiusList[2];
        materialParam.saturation = saturateList[2];
        auto materialFilter = std::make_shared<RSMaterialFilter>(
            materialParam, BLUR_COLOR_MODE::AVERAGE); // BLUR_COLOR_MODE::AVERAGE == 1
        testNode->SetFilter(materialFilter);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Foreground_Filter_Test_3)
{
    int columnCount = 2;
    int rowCount = 2;
    auto sizeX = screenWidth / columnCount;
    auto sizeY = screenHeight / rowCount;

    std::vector<float> radiusList = { 0.1, 0.5, 2.9, 100 };
    std::vector<float> saturateList = { 0.5, 0.6, 2.8, 100.0 };
    std::vector<float> brightnessList = { 0.1, 0.2, 2.9, 50.0 };
    std::vector<uint32_t> maskColorList = { 0xff000000, 0xffff0000, 0xff00ff00, 0xff0000ff };

    for (int i = 0; i < radiusList.size(); i++) {
        int x = (i % columnCount) * sizeX;
        int y = (i / columnCount) * sizeY;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX - 10, sizeY - 10 });
        testNode->SetBorderStyle(0, 0, 0, 0);
        testNode->SetBorderWidth(5, 5, 5, 5);
        testNode->SetBorderColor(Vector4<Color>(RgbPalette::Red()));

        MaterialParam materialParam;
        materialParam.brightness = brightnessList[3];
        materialParam.maskColor = Color::FromArgbInt(maskColorList[3]);
        materialParam.radius = radiusList[3];
        materialParam.saturation = saturateList[3];
        auto materialFilter = std::make_shared<RSMaterialFilter>(
            materialParam, BLUR_COLOR_MODE::AVERAGE); // BLUR_COLOR_MODE::AVERAGE == 1
        testNode->SetFilter(materialFilter);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Foreground_Filter_Test_4)
{
    int columnCount = 2;
    int rowCount = 2;
    auto sizeX = screenWidth / columnCount;
    auto sizeY = screenHeight / rowCount;

    std::vector<float> radiusList = { 0.1, 0.5, 2.9, 100 };
    std::vector<float> saturateList = { 0.5, 0.6, 2.8, 100.0 };
    std::vector<float> brightnessList = { 0.1, 0.2, 2.9, 50.0 };
    std::vector<uint32_t> maskColorList = { 0xff000000, 0xffff0000, 0xff00ff00, 0xff0000ff };

    for (int i = 0; i < radiusList.size(); i++) {
        int x = (i % columnCount) * sizeX;
        int y = (i / columnCount) * sizeY;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX - 10, sizeY - 10 });
        testNode->SetBorderStyle(0, 0, 0, 0);
        testNode->SetBorderWidth(5, 5, 5, 5);
        testNode->SetBorderColor(Vector4<Color>(RgbPalette::Red()));

        MaterialParam materialParam;
        materialParam.brightness = brightnessList[0];
        materialParam.maskColor = Color::FromArgbInt(maskColorList[0]);
        materialParam.radius = radiusList[0];
        materialParam.saturation = saturateList[0];
        auto materialFilter = std::make_shared<RSMaterialFilter>(
            materialParam, BLUR_COLOR_MODE::AVERAGE); // BLUR_COLOR_MODE::AVERAGE == 1
        testNode->SetFilter(materialFilter);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Foreground_Filter_Test_5)
{
    int columnCount = 5;
    int rowCount = 5;
    auto sizeX = screenWidth / columnCount;
    auto sizeY = screenHeight / rowCount;

    std::vector<float> radiusList = { 0.1, 0.5, 2.9, 100 };
    std::vector<float> saturateList = { 0.5, 0.6, 2.8, 100.0 };
    std::vector<float> brightnessList = { 0.1, 0.2, 2.9, 50.0 };
    std::vector<uint32_t> maskColorList = { 0xff000000, 0xffff0000, 0xff00ff00, 0xff0000ff };

    for (int i = 0; i < radiusList.size(); i++) {
        int x = (i % columnCount) * sizeX;
        int y = (i / columnCount) * sizeY;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX - 10, sizeY - 10 });
        testNode->SetBorderStyle(0, 0, 0, 0);
        testNode->SetBorderWidth(5, 5, 5, 5);
        testNode->SetBorderColor(Vector4<Color>(RgbPalette::Red()));

        MaterialParam materialParam;
        materialParam.brightness = brightnessList[0];
        materialParam.maskColor = Color::FromArgbInt(maskColorList[0]);
        materialParam.radius = radiusList[0];
        materialParam.saturation = saturateList[0];
        auto materialFilter = std::make_shared<RSMaterialFilter>(
            materialParam, BLUR_COLOR_MODE::AVERAGE); // BLUR_COLOR_MODE::AVERAGE == 1
        testNode->SetFilter(materialFilter);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Foreground_Filter_Test_6)
{
    int columnCount = 2;
    int rowCount = 2;
    auto sizeX = screenWidth / columnCount;
    auto sizeY = screenHeight / rowCount;

    std::vector<float> radiusList = { 0.1, 0.5, 2.9, 100 };
    std::vector<float> saturateList = { 0.5, 0.6, 2.8, 100.0 };
    std::vector<float> brightnessList = { 0.1, 0.2, 2.9, 50.0 };
    std::vector<uint32_t> maskColorList = { 0xff000000, 0xffff0000, 0xff00ff00, 0xff0000ff };

    for (int i = 0; i < radiusList.size(); i++) {
        int x = (i % columnCount) * sizeX;
        int y = (i / columnCount) * sizeY;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX - 10, sizeY - 10 });
        testNode->SetBorderStyle(0, 0, 0, 0);
        testNode->SetBorderWidth(5, 5, 5, 5);
        testNode->SetBorderColor(Vector4<Color>(RgbPalette::Red()));

        MaterialParam materialParam;
        materialParam.brightness = brightnessList[3];
        materialParam.maskColor = Color::FromArgbInt(maskColorList[2]);
        materialParam.radius = radiusList[1];
        materialParam.saturation = saturateList[0];
        auto materialFilter = std::make_shared<RSMaterialFilter>(
            materialParam, BLUR_COLOR_MODE::AVERAGE); // BLUR_COLOR_MODE::AVERAGE == 1
        testNode->SetFilter(materialFilter);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Foreground_Filter_Test_7)
{
    int columnCount = 2;
    int rowCount = 2;
    auto sizeX = screenWidth / columnCount;
    auto sizeY = screenHeight / rowCount;

    std::vector<float> radiusList = { 0.1, 0.5, 2.9, 100 };
    std::vector<float> saturateList = { 0.5, 0.6, 2.8, 100.0 };
    std::vector<float> brightnessList = { 0.1, 0.2, 2.9, 50.0 };
    std::vector<uint32_t> maskColorList = { 0xff000000, 0xffff0000, 0xff00ff00, 0xff0000ff };

    for (int i = 0; i < radiusList.size(); i++) {
        int x = (i % columnCount) * sizeX;
        int y = (i / columnCount) * sizeY;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX - 10, sizeY - 10 });
        testNode->SetBorderStyle(0, 0, 0, 0);
        testNode->SetBorderWidth(5, 5, 5, 5);
        testNode->SetBorderColor(Vector4<Color>(RgbPalette::Gray()));

        MaterialParam materialParam;
        materialParam.brightness = brightnessList[1];
        materialParam.maskColor = Color::FromArgbInt(maskColorList[1]);
        materialParam.radius = radiusList[1];
        materialParam.saturation = saturateList[1];
        auto materialFilter = std::make_shared<RSMaterialFilter>(
            materialParam, BLUR_COLOR_MODE::AVERAGE); // BLUR_COLOR_MODE::AVERAGE == 1
        testNode->SetFilter(materialFilter);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Foreground_Filter_Test_8)
{
    int columnCount = 2;
    int rowCount = 2;
    auto sizeX = screenWidth / columnCount;
    auto sizeY = screenHeight / rowCount;

    std::vector<float> radiusList = { 0.1, 0.5, 2.9, 100 };
    std::vector<float> saturateList = { 0.5, 0.6, 2.8, 100.0 };
    std::vector<float> brightnessList = { 0.1, 0.2, 2.9, 50.0 };
    std::vector<uint32_t> maskColorList = { 0xff000000, 0xffff0000, 0xff00ff00, 0xff0000ff };

    for (int i = 0; i < radiusList.size(); i++) {
        int x = (i % columnCount) * sizeX;
        int y = (i / columnCount) * sizeY;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX - 10, sizeY - 10 });
        testNode->SetBorderStyle(0, 0, 0, 0);
        testNode->SetBorderWidth(5, 5, 5, 5);
        testNode->SetBorderColor(Vector4<Color>(RgbPalette::Green()));

        MaterialParam materialParam;
        materialParam.brightness = brightnessList[i];
        materialParam.maskColor = Color::FromArgbInt(maskColorList[i]);
        materialParam.radius = radiusList[i];
        materialParam.saturation = saturateList[i];
        auto materialFilter = std::make_shared<RSMaterialFilter>(
            materialParam, BLUR_COLOR_MODE::AVERAGE); // BLUR_COLOR_MODE::AVERAGE == 1
        testNode->SetFilter(materialFilter);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Foreground_Filter_Test_9)
{
    int columnCount = 2;
    int rowCount = 2;
    auto sizeX = screenWidth / columnCount;
    auto sizeY = screenHeight / rowCount;

    std::vector<float> radiusList = { 0.1, 0.5, 2.9, 100 };
    std::vector<float> saturateList = { 0.5, 0.6, 2.8, 100.0 };
    std::vector<float> brightnessList = { 0.1, 0.2, 2.9, 50.0 };
    std::vector<uint32_t> maskColorList = { 0xff000000, 0xffff0000, 0xff00ff00, 0xff0000ff };

    for (int i = 0; i < radiusList.size(); i++) {
        int x = (i % columnCount) * sizeX;
        int y = (i / columnCount) * sizeY;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX - 10, sizeY - 10 });
        testNode->SetBorderStyle(0, 0, 0, 0);
        testNode->SetBorderWidth(5, 5, 5, 5);
        testNode->SetBorderColor(Vector4<Color>(RgbPalette::Blue()));

        MaterialParam materialParam;
        materialParam.brightness = brightnessList[i];
        materialParam.maskColor = Color::FromArgbInt(maskColorList[i]);
        materialParam.radius = radiusList[i];
        materialParam.saturation = saturateList[i];
        auto materialFilter = std::make_shared<RSMaterialFilter>(
            materialParam, BLUR_COLOR_MODE::AVERAGE); // BLUR_COLOR_MODE::AVERAGE == 1
        testNode->SetFilter(materialFilter);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest01, EFFECT_TEST, Set_Foreground_Filter_Test_10)
{
    int columnCount = 2;
    int rowCount = 2;
    auto sizeX = screenWidth / columnCount;
    auto sizeY = screenHeight / rowCount;

    std::vector<float> radiusList = { 0.1, 0.5, 2.9, 100 };
    std::vector<float> saturateList = { 0.5, 0.6, 2.8, 100.0 };
    std::vector<float> brightnessList = { 0.1, 0.2, 2.9, 50.0 };
    std::vector<uint32_t> maskColorList = { 0xff000000, 0xffff0000, 0xff00ff00, 0xff0000ff };

    for (int i = 0; i < radiusList.size(); i++) {
        int x = (i % columnCount) * sizeX;
        int y = (i / columnCount) * sizeY;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX - 10, sizeY - 10 });
        testNode->SetBorderStyle(0, 0, 0, 0);
        testNode->SetBorderWidth(5, 5, 5, 5);
        testNode->SetBorderColor(Vector4<Color>(RgbPalette::DarkGray()));

        MaterialParam materialParam;
        materialParam.brightness = brightnessList[i];
        materialParam.maskColor = Color::FromArgbInt(maskColorList[i]);
        materialParam.radius = radiusList[i];
        materialParam.saturation = saturateList[i];
        auto materialFilter = std::make_shared<RSMaterialFilter>(
            materialParam, BLUR_COLOR_MODE::AVERAGE); // BLUR_COLOR_MODE::AVERAGE == 1
        testNode->SetFilter(materialFilter);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

} // namespace OHOS::Rosen