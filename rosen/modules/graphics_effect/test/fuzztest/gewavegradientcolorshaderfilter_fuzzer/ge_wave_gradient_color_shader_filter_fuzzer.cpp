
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

#include "ge_wave_gradient_color_shader_filter_fuzzer.h"
#include "ge_wave_gradient_color_shader_filter.h"
#include "get_object.h"

namespace OHOS {
namespace Rosen {

std::shared_ptr<Drawing::Image> ProcessImageFuzzTest(const uint8_t *data, size_t size)
{
    if (data == nullptr) {
        return nullptr;
    }
    // initialize
    GETest::g_data = data;
    GETest::g_size = size;
    GETest::g_pos = 0;

    float radius = GETest::GetPlainData<float>();
    float centerTranX = GETest::GetPlainData<float>();
    float centerTranY = GETest::GetPlainData<float>();
    std::vector<std::pair<uint32_t, float>> colorFractionStops =
        {{GETest::GetPlainData<uint32_t>(), GETest::GetPlainData<float>()},
        {GETest::GetPlainData<uint32_t>(), GETest::GetPlainData<float>()}};
    int direction = GETest::GetPlainData<int>();
    float geoWidth = GETest::GetPlainData<float>();
    float geoHeight = GETest::GetPlainData<float>();
    Drawing::Matrix mat;
    float tranX = GETest::GetPlainData<float>();
    float tranY = GETest::GetPlainData<float>();
    bool isOffscreenCanvas = GETest::GetPlainData<bool>();

    Drawing::GEWaveGradientColorShaderFilterParams params{radius, centerTranX, centerTranY,
        colorFractionStops, direction, geoWidth, geoHeight, mat, tranX, tranY, isOffscreenCanvas};
    std::unique_ptr<GEWaveGradientColorShaderFilter> shaderFilter =
        std::make_unique<GEWaveGradientColorShaderFilter>(params);

    Drawing::Rect src { 1.0f, 1.0f, 2.0f, 2.0f };
    Drawing::Rect dst { 1.0f, 1.0f, 2.0f, 2.0f };
    Drawing::Canvas canvas;
    std::shared_ptr<Drawing::Image> image { nullptr };
    auto res = shaderFilter->ProcessImage(canvas, image, src, dst);

    canvas.Restore();
    Drawing::Bitmap bmp;
    Drawing::BitmapFormat format { Drawing::COLORTYPE_RGBA_8888, Drawing::ALPHATYPE_PREMUL };
    bmp.Build(50, 50, format); // 50, 50  bitmap size
    bmp.ClearWithColor(Drawing::Color::COLOR_BLUE);
    image = bmp.MakeImage();
    res = shaderFilter->ProcessImage(canvas, image, src, dst);
    return res;
}

std::string GetDescriptionFuzzTest(const uint8_t *data, size_t size)
{
    if (data == nullptr) {
        return nullptr;
    }
    // initialize
    GETest::g_data = data;
    GETest::g_size = size;
    GETest::g_pos = 0;

    float radius = GETest::GetPlainData<float>();
    float centerTranX = GETest::GetPlainData<float>();
    float centerTranY = GETest::GetPlainData<float>();
    std::vector<std::pair<uint32_t, float>> colorFractionStops =
        {{GETest::GetPlainData<uint32_t>(), GETest::GetPlainData<float>()},
        {GETest::GetPlainData<uint32_t>(), GETest::GetPlainData<float>()}};
    int direction = GETest::GetPlainData<int>();
    float geoWidth = GETest::GetPlainData<float>();
    float geoHeight = GETest::GetPlainData<float>();
    Drawing::Matrix mat;
    float tranX = GETest::GetPlainData<float>();
    float tranY = GETest::GetPlainData<float>();
    bool isOffscreenCanvas = GETest::GetPlainData<bool>();

    Drawing::GEWaveGradientColorShaderFilterParams params{radius, centerTranX, centerTranY,
        colorFractionStops, direction, geoWidth, geoHeight, mat, tranX, tranY, isOffscreenCanvas};
    std::unique_ptr<GEWaveGradientColorShaderFilter> shaderFilter =
        std::make_unique<GEWaveGradientColorShaderFilter>(params);
    std::string res = shaderFilter->GetDescription();
    res = shaderFilter->GetDetailedDescription();
    return res;
}
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::ProcessImageFuzzTest(data, size);
    OHOS::Rosen::GetDescriptionFuzzTest(data, size);
    return 0;
}
