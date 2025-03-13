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

class GeometryTest : public RSGraphicTest {
private:
    const int screenWidth = 1200;
    const int screenHeight = 2000;

public:
    // called before each tests
    void BeforeEach() override
    {
        SetScreenSurfaceBounds({ 0, 0, screenWidth, screenHeight });
    }
};

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_TranslationXY_Test_1)
{
    float transList[] = { 0, 250, 500 };
    for (int i = 0; i < 3; i++) {
        int x = (i % 2) * 510;
        int y = (i / 2) * 510;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", { x, y, 500, 500 });
        testNode->SetPivot(Vector2f(0, 0));
        testNode->SetTranslate(Vector2f(transList[i], transList[i]));
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_TranslationZ_Test_2)
{
    float transList[] = { 0, 250, 500 };
    for (int i = 0; i < 3; i++) {
        int x = (i % 2) * 510;
        int y = (i / 2) * 510;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", { x, y, 500, 500 });
        testNode->SetPivot(Vector2f(0, 0));
        testNode->SetTranslateX(transList[i]);
        testNode->SetTranslateY(transList[i]);
        testNode->SetTranslateZ(transList[i]);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_SetPositionZ_Test_1)
{
    int columnCount = 2;
    int rowCount = 4;
    auto sizeX = screenWidth / columnCount;
    auto sizeY = screenHeight / rowCount;

    float transList[] = { -100, 0, 250, 500 };

    for (int i = 0; i < columnCount * rowCount; i++) {
        int x = (i % columnCount) * sizeX;
        int y = (i / columnCount) * sizeY;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", { x, y, sizeX - 10, sizeY - 10 });
        testNode->SetPivot(Vector2f(0, 0));
        testNode->SetPositionZ(transList[i / 2]);
        bool flag = i % 2 == 0 ? true : false;
        testNode->SetPositionZApplicableCamera3D(flag);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_SetPositionX_Test_1)
{
    std::array<float, 3> translateData = { 0.f, 20.f, -20.f};
    for (int i = 0; i < translateData.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetRotation(Quaternion(0.0, 0.0, 0.382, 0.923));
        testNode->SetTranslate(translateData[i], 0.5, 0.0);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_SetPositionX_Test_2)
{
    std::array<float, 3> translateData = { 0.f, 20.f, -20.f};
    for (int i = 0; i < translateData.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetPivot(Vector2f(0.5, 0.5));
        testNode->SetRotation(0.0, 0, 45.0);
        testNode->SetTranslate(translateData[i], 0.5, 0.0);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_SetPositionX_Test_3)
{
    std::array<float, 3> translateData = { 0.f, 20.f, -20.f};
    for (int i = 0; i < translateData.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetPivot(Vector2f(0.5, 0.5));
        testNode->SetRotation(45.0, 0, 0.0);
        testNode->SetTranslate(translateData[i], 0.5, 0.0);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_SetPosition_linear_Test_1)
{
    int row = 5;
    int col = 3;
    int nodeSize[2] = {screenWidth / col, screenHeight / row};
    int nodeSpace[2] = {150, 250}; // col space , row space
    float translates[3] = {0.0, 0.0, 0.0};  // {0.0, 0.0, 0.0} -> x, y, z
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg",
                {j * nodeSize[0], i * nodeSize[1], nodeSize[0] - nodeSpace[0], nodeSize[1] - nodeSpace[1]});
            testNode->SetScaleY(0.5);
            testNode->SetScaleY(0.7);
            testNode->SetTranslate(translates[0], translates[1], translates[2]);
            GetRootNode()->AddChild(testNode);
            RegisterNode(testNode);
        }
        translates[0] += (nodeSpace[0] / row);
        translates[1] += ((nodeSpace[1] / row) + 20);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_PositionZ_test_01)
{
    vector<float> vecs = {-50, -49.8, -49.4, 0, 5, 9.8, 10, 10.2, 50};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetPivot(Vector2f(0.5, 0.5));
        testNode->SetRotation(45.0, 0, 0.0);
        testNode->SetPositionZ(vecs[i]);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_Pivot_test_01)
{
    vector<Vector2f> vecs = {{-1.25, 0}, {-0.75, 0}, {0, 0}, {0.25, 0}, {1, 0}, {1.25, 0}};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetPivot(vecs[i]);
        testNode->SetRotation(30);
        testNode->SetPositionZ(10);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_Pivot_test_02)
{
    vector<Vector2f> vecs = {{0, -1.25}, {0, -0.75}, {0, 0}, {0, 0.25}, {0, 1}, {0, 1.25}};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetPivot(vecs[i]);
        testNode->SetRotation(30);
        testNode->SetPositionZ(10);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_Pivot_test_03)
{
    vector<Vector2f> vecs = {{0.5, -1.25}, {-1.25, 0.75}, {0.5, 0.5}, {0.5, 0.25}, {-0.5, -0.5}, {1.25, 1.25}};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetPivot(vecs[i]);
        testNode->SetRotation(30);
        testNode->SetPositionZ(10);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_Pivot_test_04)
{
    vector<Vector2f> vecs = {{0.5, -1.25}, {-1.25, 0.75}, {0.5, 0.5}, {0.5, 0.25}, {-0.5, -0.5}, {1.25, 1.25}};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetPivot(vecs[i]);
        testNode->SetRotationY(30);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_Pivot_test_05)
{
    vector<Vector2f> vecs = {{0.5, -1.25}, {-1.25, 0.75}, {0.5, 0.5}, {0.5, 0.25}, {-0.5, -0.5}, {1.25, 1.25}};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetPivot(vecs[i]);
        testNode->SetRotationY(30);
        testNode->SetRotation(Quaternion(0.0, 0.0, 0.382, 0.923));
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_PositionZApplicableCamera3D_test_01)
{
    vector<bool> vecs = {true, false};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetPivot(Vector2f(0.5, 0.5));
        testNode->SetRotationY(30);
        testNode->SetPositionZ(100);
        testNode->SetPositionZApplicableCamera3D(vecs[i]);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_PivotZ_test_01)
{
    vector<float> vecs = {-100, -1, -0.1, 0, 0.1, 1, 100};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetPivotX(0.5);
        testNode->SetPivotY(0.5);
        testNode->SetPivotZ(vecs[i]);
        testNode->SetRotation(0, 45.0, 0);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_Rotation_test_01)
{
    vector<float> vecs = {-405, -90, 0, 30, 90, 180, 405};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetPivot(Vector2f(0.5, 0.5));
        testNode->SetRotation(vecs[i]);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_Rotation_test_02)
{
    vector<float> vecs = {-405, -90, 0, 30, 90, 180, 405};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetPivot(Vector2f(0.5, 0.5));
        testNode->SetRotationX(vecs[i]);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_Rotation_test_03)
{
    vector<float> vecs = {-405, -90, 0, 30, 90, 180, 405};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetPivot(Vector2f(0.5, 0.5));
        testNode->SetRotationY(vecs[i]);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_Rotation_test_04)
{
    vector<vector<float>> vecs = {{-45, -45, -45}, {-30, 30, -30}, {10, 20, 30}, {30, 30, 0},
        {30, 0, 30}, {0, 30, 30}, {90, 90, 90}, {30, 150, 45}, {405, 405, 405}, };
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetPivot(Vector2f(0.5, 0.5));
        testNode->SetRotation(vecs[i][0], vecs[i][1], vecs[i][2]);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_ScaleZ_test_01)
{
    vector<float> vecs = {-0.5, 0.0, 0.5, 1, 100.0};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetRotation(Quaternion(0.0, 0.0, 0.382, 0.923));
        testNode->SetPivot(Vector2f(0.5, 0.5));
        testNode->SetRotationY(30);
        testNode->SetScaleZ(vecs[i]);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_TranslationZ_test_01)
{
    vector<float> vecs = {-250, 0, 250, 500};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetPivot(Vector2f(0.5, 0.5));
        testNode->SetRotationY(30);
        testNode->SetTranslateZ(vecs[i]);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_TranslationZ_test_03)
{
    vector<float> vecs = {-250, 0, 250, 500};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetRotation(Quaternion(0.0, 0.0, 0.382, 0.923));
        testNode->SetPivot(Vector2f(0.5, 0.5));
        testNode->SetTranslateZ(vecs[i]);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Appearance_CornerRadius_test_01)
{
    vector<float> vecs = {-20, 0, 20, 150, 160};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetBounds({380, i * 350 + 20, 400, 300});
        testNode->SetCornerRadius(vecs[i]);
        testNode->SetPivot(Vector2f(0.5, 0.5));
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Appearance_CornerRadius_test_02)
{
    vector<Vector4f> vecs = {{0, 20, 50, 80}, {50, 100, 50, 80}};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetBounds({380, i * 350 + 20, 400, 300});
        testNode->SetCornerRadius(vecs[i]);
        testNode->SetPivot(Vector2f(0.5, 0.5));
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Appearance_Outline_Radius_test_01)
{
    vector<float> vecs = {-20, 0, 20, 150, 500};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetBounds({380, i * 350 + 20, 400, 300});
        testNode->SetOutlineRadius(vecs[i]);
        testNode->SetOutlineWidth(5);
        testNode->SetPivot(Vector2f(0.5, 0.5));
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Appearance_Outline_Radius_test_02)
{
    vector<Vector4f> vecs = {{0, 20, 50, 80}, {50, 100, 50, 80}};
    for (int i = 0; i < vecs.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetBounds({380, i * 350 + 20, 400, 300});
        testNode->SetOutlineRadius(vecs[i]);
        testNode->SetOutlineWidth(5);
        testNode->SetPivot(Vector2f(0.5, 0.5));
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Appearance_CornerRadius_OutlineRadius_test_01)
{
    vector<float> vecs1 = {20, 150, 500};
    vector<float> vecs2 = {20, 500, 150};
    for (int i = 0; i < vecs1.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetBounds({380, i * 350 + 20, 400, 300});
        testNode->SetOutlineRadius(vecs1[i]);
        testNode->SetCornerRadius(vecs2[i]);
        testNode->SetOutlineWidth(5);
        testNode->SetPivot(Vector2f(0.5, 0.5));
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Appearance_CornerRadius_OutlineRadius_test_02)
{
    vector<Vector4f> vecs1 = {{0, 20, 50, 80}, {50, 100, 50, 80}};
    vector<Vector4f> vecs2 = {{0, 20, 50, 80}, {100, 50, 80, 50}};
    for (int i = 0; i < vecs1.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetBounds({380, i * 350 + 20, 400, 300});
        testNode->SetOutlineRadius(vecs1[i]);
        testNode->SetCornerRadius(vecs2[i]);
        testNode->SetOutlineWidth(5);
        testNode->SetPivot(Vector2f(0.5, 0.5));
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Appearance_BorderWidth_OutlineWidth_test_01)
{
    vector<float> vecs1 = {0, 5, 20, 500, 120};
    vector<float> vecs2 = {5, 0, 20, 120, 500};
    for (int i = 0; i < vecs1.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetBounds({380, i * 350 + 20, 400, 300});
        testNode->SetBorderWidth(vecs1[i]);
        testNode->SetOutlineWidth(vecs2[i]);
        testNode->SetPivot(Vector2f(0.5, 0.5));
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Appearance_Border_BackgroundColor_test_01)
{
    vector<float> vecs1 = {0, 0, 1, 1, 2, 2};
    vector<float> vecs2 = {0, 0, 20, 20, 20, 20};
    vector<float> vecs3 = {0, 0, 20, 20, 20, 20};
    vector<float> vecs4 = {0, 40, 0, 40, 0, 40};
    for (int i = 0; i < vecs1.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetBackgroundColor(0x8F0000FF);
        testNode->SetBorderColor(0x8F00FF00);
        testNode->SetBorderWidth(20);
        testNode->SetBorderStyle(vecs1[i]);
        testNode->SetBorderDashWidth(vecs2[i]);
        testNode->SetBorderDashGap(vecs3[i]);
        testNode->SetCornerRadius(vecs4[i]);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Appearance_Outline_BackgroundColor_test_01)
{
    vector<float> vecs1 = {0, 0, 1, 1, 2, 2};
    vector<float> vecs2 = {0, 0, 20, 20, 20, 20};
    vector<float> vecs3 = {0, 0, 20, 20, 20, 20};
    vector<float> vecs4 = {0, 40, 0, 40, 0, 40};
    vector<float> vecs5 = {0, 40, 0, 40, 0, 40};
    for (int i = 0; i < vecs1.size(); i++) {
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", {380, i * 350 + 20, 300, 300});
        testNode->SetBackgroundColor(0x8F0000FF);
        testNode->SetBorderColor(0x8F00FF00);
        testNode->SetOutlineWidth(20);
        Vector4<BorderStyle> style = Vector4<BorderStyle>((BorderStyle)vecs1[i]);
        testNode->SetOutlineStyle(style);
        testNode->SetOutlineDashWidth(vecs2[i]);
        testNode->SetOutlineDashGap(vecs3[i]);
        testNode->SetOutlineRadius(vecs4[i]);
        testNode->SetCornerRadius(vecs5[i]);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Background_BackgroundImage_InnerRect_Test_02)
{
    int columnCount = 2;
    int rowCount = 2;
    auto sizeX = screenWidth / columnCount;
    auto sizeY = screenHeight / rowCount;

    std::vector<Vector2f> positionList = {{sizeX - 200, sizeY - 200}, {sizeX + 20, sizeY + 20},
        {sizeX + 100, sizeY + 100}, {sizeX + 445, sizeY + 445}, {sizeX + 500, sizeY + 500}};

    for (int i = 0; i < positionList.size(); i++) {
        int x = (i % columnCount) * sizeX;
        int y = (i / columnCount) * sizeY;
        auto testNodeBackGround =
            SetUpNodeBgImage("/data/local/tmp/Images/backGroundImage.jpg", { x, y, sizeX - 10, sizeY - 10 });
        testNodeBackGround->SetBorderStyle(0, 0, 0, 0);
        testNodeBackGround->SetBorderWidth(5, 5, 5, 5);
        testNodeBackGround->SetBorderColor(Vector4<Color>(RgbPalette::Red()));
        testNodeBackGround->SetBgImageInnerRect({positionList[i][0], positionList[i][1], sizeX, sizeY});
        GetRootNode()->AddChild(testNodeBackGround);
        RegisterNode(testNodeBackGround);
    }
}

GRAPHIC_TEST(GeometryTest, CONTENT_DISPLAY_TEST, Geometry_Skew_Test_9)
{
    int columnCount = 2;
    int rowCount = 4;
    auto sizeX = screenWidth / columnCount;
    auto sizeY = screenHeight / rowCount;

    std::vector<std::vector<float>> skewValues = {{-0.5, -0.1, -0.5}, {0.1, 0.5, 0.5}, {0.2, 0.3, 0.2},
        {1.5, 0.5, 1}, {0.5, 1.5, 1}, {10, 20, 10}, {0.5, 0.5, 0.5}, {1.2, 1.2, 1.2}};
    for (int i = 0; i < skewValues.size(); ++i) {
        int x = (i % columnCount) * sizeX;
        int y = (i / columnCount) * sizeY;
        auto testNode = SetUpNodeBgImage("/data/local/tmp/geom_test.jpg", { x, y, sizeX - 10, sizeY - 10 });
        testNode->SetPivot(Vector2f(0.0, 0.0));
        testNode->SetSkew(skewValues[i][0], skewValues[i][1], skewValues[i][2]);
        testNode->SetSkewZ(skewValues[i][0]);
        GetRootNode()->AddChild(testNode);
        RegisterNode(testNode);
    }
}
} // namespace OHOS::Rosen