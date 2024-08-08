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
#include "draw_recordcmd_test.h"

#include <thread>

#include "pipeline/rs_record_cmd_utils.h"
#include "recording/record_cmd.h"
#include "utils/log.h"

namespace OHOS {
namespace Rosen {
using namespace Drawing;

std::shared_ptr<Drawing::RecordCmd> threadFunction()
{
    LOGE("===lx=== threadFunction() start");
    RSRecordCmdUtils recordCmdUtils;
    int width = 1000;
    int height = 2000;
    Canvas* recording = recordCmdUtils.BeginRecording(Drawing::Rect{0, 0, width, height});
    Drawing::Font font = Drawing::Font();
    // for test 50
    font.SetSize(50);
    std::shared_ptr<Drawing::TextBlob> textblob = Drawing::TextBlob::MakeFromString("SubThread",
        font, Drawing::TextEncoding::UTF8);
    Drawing::Bitmap bitmap;
    Drawing::BitmapFormat bitmapFormat { Drawing::COLORTYPE_RGBA_8888, Drawing::ALPHATYPE_OPAQUE };
    // fot test 50
    bitmap.Build(50, 50, bitmapFormat);
    bitmap.ClearWithColor(Drawing::Color::COLOR_BLUE);

    Drawing::Image image;
    image.BuildFromBitmap(bitmap);
    Drawing::Pen pen;
    pen.SetAntiAlias(true);
    pen.SetColor(Drawing::Color::COLOR_BLUE);
    pen.SetWidth(10); // The thickness of the pen is 10
    recording->AttachPen(pen);
    int px = 500;
    int py1 = 60;
    int py2 = 360;
    int py3 = 660; 
    recording->DrawImage(image, px, py1, Drawing::SamplingOptions());
    recording->DrawBitmap(bitmap, px, py2);
    recording->DrawTextBlob(textblob.get(), px, py3);
    auto rect = Drawing::Rect(500, 500, 700, 700);
    recording->DrawRect(rect);
    std::shared_ptr<Drawing::RecordCmd> recordCmd = recordCmdUtils.FinishRecording();
    LOGE("===lx=== threadFunction() end");
    return recordCmd;
}

void DrawRecordCmdTest::OnTestFunction(Drawing::Canvas* canvas)
{
    LOGE("===lx=== OnTestFunction() start");
    std::shared_ptr<Drawing::RecordCmd> recordCmd;

    std::thread thread([&recordCmd]() {
        recordCmd = threadFunction();
    });
    Drawing::Font font = Drawing::Font();
    // for test 100
    font.SetSize(100);
    std::shared_ptr<Drawing::TextBlob> textblob = Drawing::TextBlob::MakeFromString("MainThread",
        font, Drawing::TextEncoding::UTF8);
    Drawing::Bitmap bitmap;
    Drawing::BitmapFormat bitmapFormat { Drawing::COLORTYPE_RGBA_8888, Drawing::ALPHATYPE_OPAQUE };
    // for test 100
    bitmap.Build(100, 100, bitmapFormat);
    bitmap.ClearWithColor(Drawing::Color::COLOR_YELLOW);

    Drawing::Image image;
    image.BuildFromBitmap(bitmap);

    Drawing::Pen pen;
    pen.SetAntiAlias(true);
    pen.SetColor(Drawing::Color::COLOR_YELLOW);
    pen.SetWidth(10);
    canvas->AttachPen(pen);
    int px = 100;
    int py1 = 60;
    int py2 = 360;
    int py3 = 660;
    canvas->DrawImage(image, px, py1, Drawing::SamplingOptions());
    canvas->DrawBitmap(bitmap, px, py2);
    canvas->DrawTextBlob(textblob.get(), px, py3);
    auto rect = Drawing::Rect(100, 100, 700, 700);
    canvas->DrawRect(rect);
    thread.join();

    if (recordCmd != nullptr) {
        std::cout<<"recordCmd is not nullptr"<<std::endl;
        LOGE("===lx=== recordCmd is not nullptr");
        canvas->DrawRecordCmd(recordCmd, nullptr);
        Matrix matrix;
        matrix.Translate(-200, 50);
        canvas->DrawRecordCmd(recordCmd, &matrix);
        matrix.Translate(-300, 0);
        Brush brush;
        brush.SetAlpha(127);
        // brush.SetBlendMode(BlendMode::DST_OVER);
        canvas->DrawRecordCmd(recordCmd, nullptr, &brush);
        Brush brush2;
        brush2.SetAlpha(127);
        // canvas->DetachPen();
        canvas->AttachBrush(brush2);
        canvas->DrawCircle(Point{500, 500}, 30.f);
        // canvas->DrawCircle(Point{500, 500}, 30.f);
        canvas->DetachBrush();
    }

    LOGE("===lx=== OnTestFunction() end");
}

void DrawRecordCmdTest::OnTestPerformance(Drawing::Canvas* canvas)
{
    Font font = Font();
    font.SetSize(60); // text size 60
    std::shared_ptr<TextBlob> textblob = TextBlob::MakeFromString("Hello",
        font, TextEncoding::UTF8);
    // test drawtextblob performance with BlurDrawLooper
    Brush brush;
    brush.SetColor(0xFFFF0000); // color:red
    auto blurDrawLooper = BlurDrawLooper::CreateBlurDrawLooper(3.f,
        3.f, 3.f, Color{0xFF00FF00}); // radius:3.f, offset(3.f, 3.f), color:green
    brush.SetLooper(blurDrawLooper);
    canvas->AttachBrush(brush);
    for (uint32_t i = 0; i < testCount_; i++) {
        canvas->DrawTextBlob(textblob.get(), 300, 200); // Screen coordinates(300, 200)
    }
    canvas->DetachBrush();
}
} // namespace Rosen
} // namespace OHOS