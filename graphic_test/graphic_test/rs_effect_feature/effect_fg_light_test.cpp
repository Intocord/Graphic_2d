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

#include "rs_graphic_test_img.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {

class ForegroundTest02 : public RSGraphicTest {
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

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightIntensity_Test_1)
{
    float intensityList[] = { -1, 5, 10, 100 };
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(intensityList[i / 3]);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightIntensity_Test_2)
{
    float intensityList[] = { 1, 5, 10, 200 };
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(intensityList[i / 3]);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightIntensity_Test_3)
{
    float intensityList[] = { 0, 10, 50, 100 };
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(intensityList[i / 3]);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightIntensity_Test_4)
{
    float intensityList[] = { 0, 1, 50, 100 };
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(intensityList[i / 3]);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightIntensity_Test_5)
{
    float intensityList[] = { 40, 30, 20, 10 };
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(intensityList[i / 3]);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightIntensity_Test_6)
{
    float intensityList[] = { 0.1, 0.1, 0.3, 0.4 };
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(intensityList[i / 3]);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightIntensity_Test_7)
{
    float intensityList[] = { 15, 30, 50, 80 };
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(intensityList[i / 3]);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightIntensity_Test_8)
{
    float intensityList[] = { 1, 2, 3, 4 };
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(intensityList[i / 3]);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightIntensity_Test_9)
{
    float intensityList[] = { 20, 40, 60, 80 };
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(intensityList[i / 3]);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightIntensity_Test_10)
{
    float intensityList[] = { 0, 2, 6, 10 };
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(intensityList[i / 3]);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightColor_Test_1)
{
    uint32_t colorNum = 0xffffffff;
    for (int i = 0; i < 18; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(colorNum);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightColor_Test_2)
{
    uint32_t colorNum = 0xff000000;
    for (int i = 0; i < 18; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(colorNum);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightColor_Test_3)
{
    uint32_t colorNum = 0xffff0000;
    for (int i = 0; i < 18; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(colorNum);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightColor_Test_4)
{
    uint32_t colorNum = 0xff00ff00;
    for (int i = 0; i < 18; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(colorNum);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightColor_Test_5)
{
    uint32_t colorNum = 0xff0000ff;
    for (int i = 0; i < 18; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(colorNum);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightColor_Test_6)
{
    uint32_t colorNum = 0xff000000;
    for (int i = 0; i < 18; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(colorNum);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightColor_Test_7)
{
    uint32_t colorNum = 0x7d000000;
    for (int i = 0; i < 18; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(colorNum);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightColor_Test_8)
{
    uint32_t colorNum = 0xffff00ff;
    for (int i = 0; i < 18; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(colorNum);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightColor_Test_9)
{
    uint32_t colorNum = 0x0fffffff;
    for (int i = 0; i < 18; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(colorNum);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightColor_Test_10)
{
    uint32_t colorNum = 0x0ff0f00f;
    for (int i = 0; i < 18; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(colorNum);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedType_Test_1)
{
    uint32_t typeNum = -1;
    for (int i = 0; i < 21; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 380;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 30, y + 10, 360, 360 });
        testNode->SetClipRRect({ 0, 0, 360, 360 }, { 180, 180, 180, 180 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(typeNum);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            if (i / 3 >= 5)
                testNode->SetBloom(1);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedType_Test_2)
{
    uint32_t typeNum = 0;
    for (int i = 0; i < 21; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 380;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 30, y + 10, 360, 360 });
        testNode->SetClipRRect({ 0, 0, 360, 360 }, { 180, 180, 180, 180 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(typeNum);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            if (i / 3 >= 5)
                testNode->SetBloom(1);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedType_Test_3)
{
    uint32_t typeNum = 1;
    for (int i = 0; i < 21; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 380;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 30, y + 10, 360, 360 });
        testNode->SetClipRRect({ 0, 0, 360, 360 }, { 180, 180, 180, 180 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(typeNum);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            if (i / 3 >= 5)
                testNode->SetBloom(1);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedType_Test_4)
{
    uint32_t typeNum = 2;
    for (int i = 0; i < 21; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 380;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 30, y + 10, 360, 360 });
        testNode->SetClipRRect({ 0, 0, 360, 360 }, { 180, 180, 180, 180 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(typeNum);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            if (i / 3 >= 5)
                testNode->SetBloom(1);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedType_Test_5)
{
    uint32_t typeNum = 3;
    for (int i = 0; i < 21; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 380;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 30, y + 10, 360, 360 });
        testNode->SetClipRRect({ 0, 0, 360, 360 }, { 180, 180, 180, 180 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(typeNum);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            if (i / 3 >= 5)
                testNode->SetBloom(1);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedType_Test_6)
{
    uint32_t typeNum = 4;
    for (int i = 0; i < 21; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 380;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 30, y + 10, 360, 360 });
        testNode->SetClipRRect({ 0, 0, 360, 360 }, { 180, 180, 180, 180 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(typeNum);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            if (i / 3 >= 5)
                testNode->SetBloom(1);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedType_Test_7)
{
    uint32_t typeNum = 5;
    for (int i = 0; i < 21; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 380;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 30, y + 10, 360, 360 });
        testNode->SetClipRRect({ 0, 0, 360, 360 }, { 180, 180, 180, 180 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(typeNum);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            if (i / 3 >= 5)
                testNode->SetBloom(1);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedType_Test_8)
{
    uint32_t typeNum = 10;
    for (int i = 0; i < 21; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 380;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 30, y + 10, 360, 360 });
        testNode->SetClipRRect({ 0, 0, 360, 360 }, { 180, 180, 180, 180 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(typeNum);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            if (i / 3 >= 5)
                testNode->SetBloom(1);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedType_Test_9)
{
    uint32_t typeNum = 30;
    for (int i = 0; i < 21; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 380;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 30, y + 10, 360, 360 });
        testNode->SetClipRRect({ 0, 0, 360, 360 }, { 180, 180, 180, 180 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(typeNum);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            if (i / 3 >= 5)
                testNode->SetBloom(1);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedType_Test_10)
{
    uint32_t typeNum = 100;
    for (int i = 0; i < 21; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 380;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 30, y + 10, 360, 360 });
        testNode->SetClipRRect({ 0, 0, 360, 360 }, { 180, 180, 180, 180 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(typeNum);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            if (i / 3 >= 5)
                testNode->SetBloom(1);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightPosition_Test_1)
{
    float positionList[] = { 0, 200, 400 };
    float zList[] = { 0, 0.5, 1 };
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(positionList[0], positionList[0], zList[0]);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightPosition_Test_2)
{
    float positionList[] = { 0, 200, 400 };
    float zList[] = { 0, 0.5, 1 };
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(positionList[0], positionList[0], zList[1]);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightPosition_Test_3)
{
    float positionList[] = { 0, 200, 400 };
    float zList[] = { 0, 0.5, 1 };
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(positionList[0], positionList[0], zList[2]);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightPosition_Test_4)
{
    float positionList[] = { 0, 200, 400 };
    float zList[] = { 0, 0.5, 1 };
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(positionList[1], positionList[1], zList[0]);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightPosition_Test_5)
{
    float positionList[] = { 0, 200, 400 };
    float zList[] = { 0, 0.5, 1 };
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(positionList[1], positionList[1], zList[1]);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightPosition_Test_6)
{
    float positionList[] = { 0, 200, 400 };
    float zList[] = { 0, 0.5, 1 };
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(positionList[1], positionList[1], zList[2]);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightPosition_Test_7)
{
    float positionList[] = { 0, 200, 400 };
    float zList[] = { 0, 0.5, 1 };
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(positionList[2], positionList[2], zList[1]);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightPosition_Test_8)
{
    float positionList[] = { 0, 200, 400 };
    float zList[] = { 0, 0.5, 1 };
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(positionList[2], positionList[2], zList[1]);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightPosition_Test_9)
{
    float positionList[] = { 0, 200, 400 };
    float zList[] = { 0, 0.5, 1 };
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(positionList[2], positionList[2], zList[2]);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_LightPosition_Test_10)
{
    float positionList[] = { -1, 200, 400 };
    float zList[] = { -1, 0.5, 1 };
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(positionList[0], positionList[0], zList[0]);
            testNode->SetIlluminatedBorderWidth(5);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedBorderWidth_Test_1)
{
    float widthNum = -1.0;
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(widthNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedBorderWidth_Test_2)
{
    float widthNum = 0.0;
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(widthNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedBorderWidth_Test_3)
{
    float widthNum = 1.0;
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(widthNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedBorderWidth_Test_4)
{
    float widthNum =  3.0;
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(widthNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedBorderWidth_Test_5)
{
    float widthNum = 5.0;
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(widthNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedBorderWidth_Test_6)
{
    float widthNum = 10.0;
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(widthNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedBorderWidth_Test_7)
{
    float widthNum = 30.0;
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(widthNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedBorderWidth_Test_8)
{
    float widthNum = 50.0;
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(widthNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedBorderWidth_Test_9)
{
    float widthNum = 100.0;
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(widthNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_IlluminatedBorderWidth_Test_10)
{
    float widthNum = 2.0;
    for (int i = 0; i < 9; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(2);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(2);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(widthNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_Fg_Light_Bloom_Test_1)
{
    float bloomNum = -1.0;
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(4);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            testNode->SetBloom(bloomNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_Fg_Light_Bloom_Test_2)
{
    float bloomNum = 0;
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(4);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            testNode->SetBloom(bloomNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_Fg_Light_Bloom_Test_3)
{
    float bloomNum = 0.5;
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(4);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            testNode->SetBloom(bloomNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_Fg_Light_Bloom_Test_4)
{
    float bloomNum = 1.0;
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(4);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            testNode->SetBloom(bloomNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_Fg_Light_Bloom_Test_5)
{
    float bloomNum = 10.0;
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(4);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            testNode->SetBloom(bloomNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_Fg_Light_Bloom_Test_6)
{
    float bloomNum = 20.0;
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(4);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            testNode->SetBloom(bloomNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_Fg_Light_Bloom_Test_7)
{
    float bloomNum = 50.0;
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(4);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            testNode->SetBloom(bloomNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_Fg_Light_Bloom_Test_8)
{
    float bloomNum = 100.0;
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(1);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(4);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            testNode->SetBloom(bloomNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_Fg_Light_Bloom_Test_9)
{
    float bloomNum = 5.0;
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(5);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(5);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(5);
            testNode->SetBloom(bloomNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(ForegroundTest02, EFFECT_TEST, Set_Fg_Light_Bloom_Test_10)
{
    float bloomNum = 1.0;
    for (int i = 0; i < 12; i++) {
        int x = (i % 3) * 420;
        int y = (i / 3) * 420;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/fg_test.jpg", { x + 10, y + 10, 400, 400 });
        testNode->SetClipRRect({ 0, 0, 400, 400 }, { 200, 200, 200, 200 });
        testNode->SetClipToBounds(true);
        if (i % 3 == 1) {
            testNode->SetLightIntensity(10);
            testNode->SetLightColor(0xffffffff);
            testNode->SetIlluminatedType(10);
            testNode->SetLightColor(0xffffffff);
            testNode->SetLightPosition(200, 200, 0);
            testNode->SetIlluminatedBorderWidth(10);
            testNode->SetBloom(bloomNum);
        }
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

} // namespace OHOS::Rosen