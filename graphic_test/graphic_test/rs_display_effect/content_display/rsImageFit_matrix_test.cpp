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

#include "rs_graphic_test.h"
#include "rs_graphic_test_img.h"

#include "ui/rs_effect_node.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Rosen {

class rsImageFitMatrixTest : public RSGraphicTest {
private:
    const int screenWidth = 1200;
    const int screenHeight = 2000;
    Drawing::Matrix mat;
    Drawing::SamplingOptions sampling;
    Drawing::Rect frameRect;
    std::shared_ptr<Media::PixelMap> bgpixelmap 
        = DecodePixelMap("/data/local/tmp/fg_test.jpg", Media::AllocatorType::SHARE_MEM_ALLOC);

public:
    // called before each tests
    void BeforeEach() override
    {
        SetScreenSurfaceBounds({ 0, 0, screenWidth, screenHeight });
    }

    void setNode(std::shared_ptr<RSCanvasNode>& node, float alpha)
    {
        int radius = 30;
        int borderstyle = 0;
        Vector4f borderWidth = { 5, 5, 5, 5 };
        node->SetBackgroundBlurRadius(radius);
        node->SetBorderStyle(borderstyle);
        node->SetBorderWidth(borderWidth);
        node->SetBorderColor(Vector4<Color>(RgbPalette::Red()));
        node->SetAlpha(alpha);
    };
};

GRAPHIC_TEST(rsImageFitMatrixTest, CONTENT_DISPLAY_TEST, RSIMAGEFIT_MATRIX_TEST1)
{
    auto canvasNode = RSCanvasNode::Create();
    canvasNode->SetBounds({0, 0, 600, 600 });
    canvasNode->SetFrame({0, 0, 600, 600 });
    canvasNode->SetBackgroundColor(0xFFFFFFFF);
    GetRootNode()->AddChild(canvasNode);
    auto drawing = canvasNode->BeginRecording(600, 600);
    auto rosenImage = std::make_shared<Rosen::RSImage>();

    if (bgpixelmap == nullptr) {
        return;
    }

    Drawing::scalar testScaleX = 2;
    Drawing::scalar testScaleY = 3;
    Drawing::scalar testTranslateX = 100;
    Drawing::scalar testTranslateY = 200;
    mat.SetScaleTranslate(testScaleX, testScaleY, testTranslateX, testTranslateY);
    rosenImage->SetFitMatrix(mat);
    rosenImage->SetImageFit(static_cast<int>(ImageFit::MATRIX));
    auto imageInfo = rosenImage->GetAdaptiveImageInfoWithCustomizedFrameRect(frameRect);
    drawing->DrawPixelMapWithParm(bgpixelmap, imageInfo, sampling);
    canvasNode->FinishRecording();
    RSTransactionProxy::GetInstance()->FlushImplicitTransaction();
    RegisterNode(canvasNode);
}

GRAPHIC_TEST(rsImageFitMatrixTest, CONTENT_DISPLAY_TEST, RSIMAGEFIT_MATRIX_TEST2)
{
    auto canvasNode = RSCanvasNode::Create();
    canvasNode->SetBounds({0, 0, 600, 600 });
    canvasNode->SetFrame({0, 0, 600, 600 });
    canvasNode->SetBackgroundColor(0xFFFFFFFF);
    GetRootNode()->AddChild(canvasNode);
    auto drawing = canvasNode->BeginRecording(600, 600);
    auto rosenImage = std::make_shared<Rosen::RSImage>();

    if (bgpixelmap == nullptr) {
        return;
    }

    Drawing::scalar testTranslateX = 300;
    Drawing::scalar testTranslateY = 300;
    Drawing::scalar testRotateNum = 270;
    mat.Rotate(testRotateNum, testTranslateX, testTranslateY);
    rosenImage->SetFitMatrix(mat);
    rosenImage->SetImageFit(static_cast<int>(ImageFit::MATRIX));
    auto imageInfo = rosenImage->GetAdaptiveImageInfoWithCustomizedFrameRect(frameRect);
    drawing->DrawPixelMapWithParm(bgpixelmap, imageInfo, sampling);
    canvasNode->FinishRecording();
    RSTransactionProxy::GetInstance()->FlushImplicitTransaction();
    RegisterNode(canvasNode);
}

GRAPHIC_TEST(rsImageFitMatrixTest, CONTENT_DISPLAY_TEST, RSIMAGEFIT_MATRIX_TEST3)
{
    auto canvasNode = RSCanvasNode::Create();
    canvasNode->SetBounds({0, 0, 600, 600 });
    canvasNode->SetFrame({0, 0, 600, 600 });
    canvasNode->SetBackgroundColor(0xFFFFFFFF);
    GetRootNode()->AddChild(canvasNode);
    auto drawing = canvasNode->BeginRecording(600, 600);
    auto rosenImage = std::make_shared<Rosen::RSImage>();

    if (bgpixelmap == nullptr) {
        return;
    }

    Drawing::scalar testSetSkewX = 2;
    Drawing::scalar testSetSkewY = 4;
    mat.SetSkew(testSetSkewX, testSetSkewY);
    rosenImage->SetFitMatrix(mat);
    rosenImage->SetImageFit(static_cast<int>(ImageFit::MATRIX));
    auto imageInfo = rosenImage->GetAdaptiveImageInfoWithCustomizedFrameRect(frameRect);
    drawing->DrawPixelMapWithParm(bgpixelmap, imageInfo, sampling);
    canvasNode->FinishRecording();
    RSTransactionProxy::GetInstance()->FlushImplicitTransaction();
    RegisterNode(canvasNode);
}

GRAPHIC_TEST(rsImageFitMatrixTest, CONTENT_DISPLAY_TEST, RSIMAGEFIT_MATRIX_TEST4)
{
    auto canvasNode = RSCanvasNode::Create();
    canvasNode->SetBounds({0, 0, 600, 600 });
    canvasNode->SetFrame({0, 0, 600, 600 });
    canvasNode->SetBackgroundColor(0xFFFFFFFF);
    GetRootNode()->AddChild(canvasNode);
    auto drawing = canvasNode->BeginRecording(600, 600);
    auto rosenImage = std::make_shared<Rosen::RSImage>();

    if (bgpixelmap == nullptr) {
        return;
    }

    Drawing::Point p1 = {0, 0};
    Drawing::Point p2 = {100, 0};
    Drawing::Point p3 = {0, 100};
    Drawing::Point p4 = {100, 100};
    Drawing::Point src[] = {p1, p2, p3, p4};
    Drawing::Point p5 = {0, 0};
    Drawing::Point p6 = {100, 0};
    Drawing::Point p7 = {0, 100};
    Drawing::Point p8 = {75, 100};
    Drawing::Point dst[] = {p5, p6, p7, p8};
    uint32_t cnt = 4;
    mat.SetPolyToPoly(src, dst, cnt);
    rosenImage->SetFitMatrix(mat);
    rosenImage->SetImageFit(static_cast<int>(ImageFit::MATRIX));
    auto imageInfo = rosenImage->GetAdaptiveImageInfoWithCustomizedFrameRect(frameRect);
    drawing->DrawPixelMapWithParm(bgpixelmap, imageInfo, sampling);
    canvasNode->FinishRecording();
    RSTransactionProxy::GetInstance()->FlushImplicitTransaction();
    RegisterNode(canvasNode);
}
} // namespace OHOS::Rosen