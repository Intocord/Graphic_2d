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

#include "rs_graphic_test.h"
#include "rs_graphic_test_img.h"

#include "render/rs_blur_filter.h"
#include "render/rs_filter.h"
#include "render/rs_gradient_blur_para.h"
#include "render/rs_material_filter.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {

class ForegroundBlurTest : public RSGraphicTest {
private:
    const int screenWidth = 1200;
    const int screenHeight = 2000;
    const int sizeX = screenWidth;
    const int sizeY = screenHeight;
    const int x = 0;
    const int y = 0;

public:
    // called before each tests
    void BeforeEach() override
    {
        SetScreenSize(screenWidth, screenHeight);
    }
};

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Effect_Radius_Test_1)
{
    float radius = 1;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundEffectRadius(radius);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Effect_Radius_Test_2)
{
    float radius = 10;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundEffectRadius(radius);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Saturation_Test_1)
{
    float radius = 10.0;
    float degree = -1.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurSaturation(degree);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Saturation_Test_2)
{
    float radius = 10.0;
    float degree = 0.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurSaturation(degree);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Saturation_Test_3)
{
    float radius = 10.0;
    float degree = 0.5;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurSaturation(degree);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Saturation_Test_4)
{
    float radius = 10.0;
    float degree = 1.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurSaturation(degree);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Saturation_Test_5)
{
    float radius = 10.0;
    float degree = 10.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurSaturation(degree);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Saturation_Test_6)
{
    float radius = 10.0;
    float degree = 100.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurSaturation(degree);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Saturation_Test_7)
{
    float radius = 10.0;
    float degree = 10000.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurSaturation(degree);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Saturation_Test_8)
{
    float radius = 0.0;
    float degree = 0.5;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurSaturation(degree);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Brightness_Test_1)
{
    float radius = 10.0;
    float degree = -1.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurBrightness(degree);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Brightness_Test_2)
{
    float radius = 10.0;
    float degree = 0.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurBrightness(degree);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Brightness_Test_3)
{
    float radius = 10.0;
    float degree = 0.5;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurBrightness(degree);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Brightness_Test_4)
{
    float radius = 10.0;
    float degree = 1.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurBrightness(degree);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Brightness_Test_5)
{
    float radius = 10.0;
    float degree = 10.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurBrightness(degree);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Brightness_Test_6)
{
    float radius = 0.0;
    float degree = 0.5;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurBrightness(degree);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Mask_Color_Test_1)
{
    float radius = 10.0;
    auto color = Color(0xff000000);
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurMaskColor(color);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Mask_Color_Test_2)
{
    float radius = 10.0;
    auto color = Color(0xffffffff);
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurMaskColor(color);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Mask_Color_Test_3)
{
    float radius = 10.0;
    auto color = Color(0x2dff0000);
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurMaskColor(color);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Mask_Color_Test_4)
{
    float radius = 10.0;
    auto color = Color(0x4d00ff00);
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurMaskColor(color);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Mask_Color_Test_5)
{
    float radius = 10.0;
    auto color = Color(0x6d0000ff);
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurMaskColor(color);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Mask_Color_Test_6)
{
    float radius = 10.0;
    auto color = Color(0x8d00ffff);
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurMaskColor(color);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Mask_Color_Test_7)
{
    float radius = 10.0;
    auto color = Color(0xad444444);
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurMaskColor(color);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Mask_Color_Test_8)
{
    float radius = 10.0;
    auto color = Color(0xcdff00ff);
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurMaskColor(color);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Mask_Color_Test_9)
{
    float radius = 10.0;
    auto color = Color(0x00000000);
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurMaskColor(color);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Mask_Color_Test_10)
{
    float radius = 10.0;
    auto color = Color(0x10000000);
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurMaskColor(color);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Mask_Color_Test_11)
{
    float radius = 10.0;
    auto color = Color(0x20000000);
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurMaskColor(color);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Mask_Color_Test_12)
{
    float radius = 10.0;
    auto color = Color(0xff00ff00);
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurMaskColor(color);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Mask_Color_Test_13)
{
    float radius = 0.0;
    auto color = Color(0x2dff0000);
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    testNode->SetForegroundBlurMaskColor(color);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Color_Mode_Test_1)
{
    int columnCount = 2;
    int rowCount = 3;
    auto imageWidth = screenWidth / columnCount - 10;
    auto imageHeight = screenHeight / rowCount - 10;
    std::vector<int> colorModeList = { -1, 0, 1, 2, 3, 100 };
    for (int i = 0; i < colorModeList.size(); i++) {
        int posX = (i % columnCount) * imageWidth;
        int posY = (i / columnCount) * imageHeight;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { posX, posY, imageWidth, imageHeight });
        testNode->SetBorderStyle(0, 0, 0, 0);
        testNode->SetBorderWidth(5, 5, 5, 5);
        testNode->SetBorderColor(Vector4<Color>(RgbPalette::Red()));
        testNode->SetForegroundBlurRadius(10);
        testNode->SetForegroundBlurColorMode(colorModeList[i]);
        testNode->SetForegroundBlurMaskColor(RSColor::FromArgbInt(0xff000000));
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Color_Mode_Test_2)
{
    int columnCount = 2;
    int rowCount = 3;
    auto imageWidth = screenWidth / columnCount - 10;
    auto imageHeight = screenHeight / rowCount - 10;
    std::vector<int> colorModeList = { -1, 0, 1, 2, 3, 100 };
    for (int i = 0; i < colorModeList.size(); i++) {
        int posX = (i % columnCount) * imageWidth;
        int posY = (i / columnCount) * imageHeight;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { posX, posY, imageWidth, imageHeight });
        testNode->SetBorderStyle(0, 0, 0, 0);
        testNode->SetBorderWidth(5, 5, 5, 5);
        testNode->SetBorderColor(Vector4<Color>(RgbPalette::Red()));
        testNode->SetForegroundBlurRadius(10);
        testNode->SetForegroundBlurColorMode(colorModeList[i]);
        testNode->SetForegroundBlurMaskColor(RSColor::FromArgbInt(0xffffffff));
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Color_Mode_Test_3)
{
    int columnCount = 2;
    int rowCount = 3;
    auto imageWidth = screenWidth / columnCount - 10;
    auto imageHeight = screenHeight / rowCount - 10;
    std::vector<int> colorModeList = { -1, 0, 1, 2, 3, 100 };
    for (int i = 0; i < colorModeList.size(); i++) {
        int posX = (i % columnCount) * imageWidth;
        int posY = (i / columnCount) * imageHeight;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { posX, posY, imageWidth, imageHeight });
        testNode->SetBorderStyle(0, 0, 0, 0);
        testNode->SetBorderWidth(5, 5, 5, 5);
        testNode->SetBorderColor(Vector4<Color>(RgbPalette::Red()));
        testNode->SetForegroundBlurRadius(10);
        testNode->SetForegroundBlurColorMode(colorModeList[i]);
        testNode->SetForegroundBlurMaskColor(RSColor::FromArgbInt(0x2dff0000));
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Color_Mode_Test_4)
{
    int columnCount = 2;
    int rowCount = 3;
    auto imageWidth = screenWidth / columnCount - 10;
    auto imageHeight = screenHeight / rowCount - 10;
    std::vector<int> colorModeList = { -1, 0, 1, 2, 3, 100 };
    for (int i = 0; i < colorModeList.size(); i++) {
        int posX = (i % columnCount) * imageWidth;
        int posY = (i / columnCount) * imageHeight;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { posX, posY, imageWidth, imageHeight });
        testNode->SetBorderStyle(0, 0, 0, 0);
        testNode->SetBorderWidth(5, 5, 5, 5);
        testNode->SetBorderColor(Vector4<Color>(RgbPalette::Red()));
        testNode->SetForegroundBlurRadius(10);
        testNode->SetForegroundBlurColorMode(colorModeList[i]);
        testNode->SetForegroundBlurMaskColor(RSColor::FromArgbInt(0x4d00ff00));
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Color_Mode_Test_5)
{
    int columnCount = 2;
    int rowCount = 3;
    auto imageWidth = screenWidth / columnCount - 10;
    auto imageHeight = screenHeight / rowCount - 10;
    std::vector<int> colorModeList = { -1, 0, 1, 2, 3, 100 };
    for (int i = 0; i < colorModeList.size(); i++) {
        int posX = (i % columnCount) * imageWidth;
        int posY = (i / columnCount) * imageHeight;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { posX, posY, imageWidth, imageHeight });
        testNode->SetBorderStyle(0, 0, 0, 0);
        testNode->SetBorderWidth(5, 5, 5, 5);
        testNode->SetBorderColor(Vector4<Color>(RgbPalette::Red()));
        testNode->SetForegroundBlurRadius(10);
        testNode->SetForegroundBlurColorMode(colorModeList[i]);
        testNode->SetForegroundBlurMaskColor(RSColor::FromArgbInt(0x6d0000ff));
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Radius_Test_1)
{
    float radius = 1.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Radius_Test_2)
{
    float radius = 10.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Radius_Test_3)
{
    float radius = 20.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Radius_Test_4)
{
    float radius = 50.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Radius_Test_5)
{
    float radius = 100.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadius(radius);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Radius_X_Test_1)
{
    float radius = 1.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadiusX(radius);
    testNode->SetForegroundBlurRadiusY(20);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Radius_X_Test_2)
{
    float radius = 10.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadiusX(radius);
    testNode->SetForegroundBlurRadiusY(20);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Radius_X_Test_3)
{
    float radius = 20.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadiusX(radius);
    testNode->SetForegroundBlurRadiusY(20);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Radius_X_Test_4)
{
    float radius = 50.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadiusX(radius);
    testNode->SetForegroundBlurRadiusY(20);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Radius_X_Test_5)
{
    float radius = 100.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadiusX(radius);
    testNode->SetForegroundBlurRadiusY(20);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Radius_Y_Test_1)
{
    float radius = 1.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadiusX(20);
    testNode->SetForegroundBlurRadiusY(radius);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Radius_Y_Test_2)
{
    float radius = 10.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadiusX(20);
    testNode->SetForegroundBlurRadiusY(radius);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Radius_Y_Test_3)
{
    float radius = 20.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadiusX(20);
    testNode->SetForegroundBlurRadiusY(radius);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Radius_Y_Test_4)
{
    float radius = 50.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadiusX(20);
    testNode->SetForegroundBlurRadiusY(radius);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Foreground_Blur_Radius_Y_Test_5)
{
    float radius = 100.0;
    auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x, y, sizeX, sizeY });
    testNode->SetForegroundBlurRadiusX(20);
    testNode->SetForegroundBlurRadiusY(radius);
    GetRootNode()->AddChild(testNode);
    RegisterNode(testNode);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Filter_Test1)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    testNodeForeground->SetFilter(nullptr);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Filter_Test2)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    MaterialParam materialParam = { 50, 0.8, 0.8, Color(0x2dff0000), false };
    std::shared_ptr<RSMaterialFilter> matFilter =
        std::make_shared<RSMaterialFilter>(materialParam, BLUR_COLOR_MODE::PRE_DEFINED);
    testNodeForeground->SetFilter(matFilter);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Filter_Test3)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    std::shared_ptr<RSBlurFilter> blurFilter = std::make_shared<RSBlurFilter>(30, 30, false);
    testNodeForeground->SetFilter(blurFilter);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Filter_Test4)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    MaterialParam materialParam = { -50, -0.5, -0.5, Color(0x9fff0000), false };
    std::shared_ptr<RSMaterialFilter> matFilter =
        std::make_shared<RSMaterialFilter>(materialParam, BLUR_COLOR_MODE::PRE_DEFINED);
    testNodeForeground->SetFilter(matFilter);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Fg_Blur_Disable_System_Adaptation_Test1)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    testNodeForeground->SetFilter(nullptr);
    testNodeForeground->SetFgBlurDisableSystemAdaptation(false);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Fg_Blur_Disable_System_Adaptation_Test2)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    MaterialParam materialParam = { 50, 0.8, 0.8, Color(0x2dff0000), false };
    std::shared_ptr<RSMaterialFilter> matFilter =
        std::make_shared<RSMaterialFilter>(materialParam, BLUR_COLOR_MODE::PRE_DEFINED);
    testNodeForeground->SetFilter(matFilter);
    testNodeForeground->SetFgBlurDisableSystemAdaptation(false);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Fg_Blur_Disable_System_Adaptation_Test3)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    std::shared_ptr<RSBlurFilter> blurFilter = std::make_shared<RSBlurFilter>(30, 30, false);
    testNodeForeground->SetFilter(blurFilter);
    testNodeForeground->SetFgBlurDisableSystemAdaptation(false);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Fg_Blur_Disable_System_Adaptation_Test4)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    MaterialParam materialParam = { -50, -0.5, -0.5, Color(0x9fff0000), false };
    std::shared_ptr<RSMaterialFilter> matFilter =
        std::make_shared<RSMaterialFilter>(materialParam, BLUR_COLOR_MODE::PRE_DEFINED);
    testNodeForeground->SetFilter(matFilter);
    testNodeForeground->SetFgBlurDisableSystemAdaptation(false);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Fg_Blur_Disable_System_Adaptation_Test5)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    testNodeForeground->SetFilter(nullptr);
    testNodeForeground->SetFgBlurDisableSystemAdaptation(true);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Fg_Blur_Disable_System_Adaptation_Test6)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    MaterialParam materialParam = { 50, 0.8, 0.8, Color(0x2dff0000), false };
    std::shared_ptr<RSMaterialFilter> matFilter =
        std::make_shared<RSMaterialFilter>(materialParam, BLUR_COLOR_MODE::PRE_DEFINED);
    testNodeForeground->SetFilter(matFilter);
    testNodeForeground->SetFgBlurDisableSystemAdaptation(true);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Fg_Blur_Disable_System_Adaptation_Test7)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    std::shared_ptr<RSBlurFilter> blurFilter = std::make_shared<RSBlurFilter>(30, 30, false);
    testNodeForeground->SetFilter(blurFilter);
    testNodeForeground->SetFgBlurDisableSystemAdaptation(true);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Fg_Blur_Disable_System_Adaptation_Test8)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    MaterialParam materialParam = { -50, -0.5, -0.5, Color(0x9fff0000), false };
    std::shared_ptr<RSMaterialFilter> matFilter =
        std::make_shared<RSMaterialFilter>(materialParam, BLUR_COLOR_MODE::PRE_DEFINED);
    testNodeForeground->SetFilter(matFilter);
    testNodeForeground->SetFgBlurDisableSystemAdaptation(true);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Attraction_Effect_Test1)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    float fraction = -1;
    Vector2f destinationPoint(-1, -1);
    testNodeForeground->SetAttractionEffect(fraction, destinationPoint);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Attraction_Effect_Test2)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    float fraction = 0;
    Vector2f destinationPoint(0, 0);
    testNodeForeground->SetAttractionEffect(fraction, destinationPoint);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Attraction_Effect_Test3)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    float fraction = 0.1f;
    Vector2f destinationPoint(100, 100);
    testNodeForeground->SetAttractionEffect(fraction, destinationPoint);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Attraction_Effect_Test4)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    float fraction = 0.2;
    Vector2f destinationPoint(200, 200);
    testNodeForeground->SetAttractionEffect(fraction, destinationPoint);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Attraction_Effect_Test5)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    float fraction = 0.3f;
    Vector2f destinationPoint(300, 300);
    testNodeForeground->SetAttractionEffect(fraction, destinationPoint);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Attraction_Effect_Test6)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    float fraction = 0.4f;
    Vector2f destinationPoint(400, 400);
    testNodeForeground->SetAttractionEffect(fraction, destinationPoint);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}

GRAPHIC_TEST(ForegroundBlurTest, EFFECT_TEST, Set_Attraction_Effect_Test7)
{
    auto testNodeForeground =
        SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX, sizeY });
    float fraction = 0.5f;
    Vector2f destinationPoint(500, 500);
    testNodeForeground->SetAttractionEffect(fraction, destinationPoint);
    GetRootNode()->AddChild(testNodeForeground);
    RegisterNode(testNodeForeground);
}
} // namespace OHOS::Rosen
