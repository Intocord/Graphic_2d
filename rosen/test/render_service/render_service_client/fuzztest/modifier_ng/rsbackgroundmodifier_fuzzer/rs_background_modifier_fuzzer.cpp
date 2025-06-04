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

#include "rs_background_modifier_fuzzer.h"
#include "modifier_ng/background/rs_background_color_modifier.h"
#include "modifier_ng/background/rs_background_image_modifier.h"
#include "modifier_ng/background/rs_background_shader_modifier.h"

#include <cstddef>
#include <cstdint>
#include <securec.h>


namespace OHOS {
namespace Rosen {
namespace {
const uint8_t* g_data = nullptr;
size_t g_size = 0;
size_t g_pos;
} // namespace

/*
 * describe: get data from outside untrusted data(g_data) which size is according to sizeof(T)
 * tips: only support basic type
 */
template<class T>
T GetData()
{
    T object {};
    size_t objectSize = sizeof(object);
    if (g_data == nullptr || objectSize > g_size - g_pos) {
        return object;
    }
    errno_t ret = memcpy_s(&object, objectSize, g_data + g_pos, objectSize);
    if (ret != EOK) {
        return {};
    }
    g_pos += objectSize;
    return object;
}

bool BackgroundColorModifierFuzzTest(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    std::shared_ptr<ModifierNG::RSBackgroundColorModifier> modifier = std::make_shared<ModifierNG::RSBackgroundColorModifier>();

    Color bgColor(GetData<uint32_t>(), GetData<uint32_t>(), GetData<uint32_t>(), GetData<uint32_t>());
    modifier->SetBackgroundColor(bgColor);
    bool res = ROSEN_EQ(modifier->GetBackgroundColor(), bgColor);

    Vector4f bgBrightnessRates(GetData<float>(), GetData<float>(), GetData<float>(), GetData<float>());
    modifier->SetBgBrightnessRates(bgBrightnessRates);
    res = res && ROSEN_EQ(modifier->GetBgBrightnessRates(), bgBrightnessRates);

    float bgBrightnessSaturation = GetData<float>();
    modifier->SetBgBrightnessSaturation(bgBrightnessSaturation);
    res = res && ROSEN_EQ(modifier->GetBgBrightnessSaturation(), bgBrightnessSaturation);

    Vector4f bgBrightnessPosCoeff(GetData<float>(), GetData<float>(), GetData<float>(), GetData<float>());
    modifier->SetBgBrightnessPosCoeff(bgBrightnessPosCoeff);
    res = res && ROSEN_EQ(modifier->GetBgBrightnessPosCoeff(), bgBrightnessPosCoeff);
    
    Vector4f bgBrightnessNegCoeff(GetData<float>(), GetData<float>(), GetData<float>(), GetData<float>());
    modifier->SetBgBrightnessNegCoeff(bgBrightnessNegCoeff);
    res = res && ROSEN_EQ(modifier->GetBgBrightnessNegCoeff(), bgBrightnessNegCoeff);

    float bgBrightnessFract = GetData<float>();
    modifier->SetBgBrightnessFract(bgBrightnessFract);
    res = res && ROSEN_EQ(modifier->GetBgBrightnessFract(), bgBrightnessFract);

    return res;
}   

bool BackgroundImageModifierFuzzTest(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    std::shared_ptr<ModifierNG::RSBackgroundImageModifier> modifier = std::make_shared<ModifierNG::RSBackgroundImageModifier>();

    Vector4f innerRect(GetData<float>(), GetData<float>(), GetData<float>(), GetData<float>());
    modifier->SetBgImageInnerRect(innerRect);
    bool res = ROSEN_EQ(modifier->GetBgImageInnerRect(), innerRect);

    float width = GetData<float>();
    modifier->SetBgImageWidth(width);
    res = res && ROSEN_EQ(modifier->GetBgImageWidth(), width);

    float height = GetData<float>();
    modifier->SetBgImageHeight(height);
    res = res && ROSEN_EQ(modifier->GetBgImageHeight(), height);

    float positionX = GetData<float>();
    modifier->SetBgImagePositionX(positionX);
    res = res && ROSEN_EQ(modifier->GetBgImagePositionX(), positionX);

    float positionY = GetData<float>();
    modifier->SetBgImagePositionY(positionY);
    res = res && ROSEN_EQ(modifier->GetBgImagePositionY(), positionY);

    Vector4f dstRect(GetData<float>(), GetData<float>(), GetData<float>(), GetData<float>());
    modifier->SetBgImageDstRect(dstRect);
    res = res && ROSEN_EQ(modifier->GetBgImageDstRect(), dstRect);

    return res;
}

bool BackgroundShaderModifierFuzzTest(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    std::shared_ptr<ModifierNG::RSBackgroundShaderModifier> modifier = std::make_shared<ModifierNG::RSBackgroundShaderModifier>();

    float progress = GetData<float>();
    modifier->SetBackgroundShaderProgress(progress);
    bool res = ROSEN_EQ(modifier->GetBackgroundShaderProgress(), progress);

    std::vector<float> param = {GetData<float>()};
    modifier->SetComplexShaderParam(param);
    res = res && ROSEN_EQ(modifier->GetComplexShaderParam(), param);

    return res;
}


} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::BackgroundColorModifierFuzzTest(data, size);
    OHOS::Rosen::BackgroundImageModifierFuzzTest(data, size);
    OHOS::Rosen::BackgroundShaderModifierFuzzTest(data, size);
    return 0;
}

