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

#include "maskfilter_fuzzer.h"
#include <cstddef>
#include <cstdint>
#include "get_object.h"
#include "effect/mask_filter.h"
#include "utils/data.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {
constexpr size_t BLURTYPE_SIZE = 4;
constexpr size_t FILTERTYPE_SIZE = 3;
constexpr size_t MAX_SIZE = 5000;
constexpr size_t TABLE_SIZE = 3;

bool MaskFilterFuzzTest001(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    uint32_t blurType = GetObject<uint32_t>();
    float sigma = GetObject<float>();
    bool respectCTM = GetObject<bool>();
    std::shared_ptr<MaskFilter> maskFilter = MaskFilter::CreateBlurMaskFilter(
        static_cast<BlurType>(blurType % BLURTYPE_SIZE), sigma, respectCTM);
    maskFilter->GetType();
    maskFilter->GetDrawingType();
    uint32_t t = GetObject<uint32_t>();
    blurType = GetObject<uint32_t>();
    sigma = GetObject<float>();
    respectCTM = GetObject<bool>();
    MaskFilter(static_cast<MaskFilter::FilterType>(t % FILTERTYPE_SIZE),
        static_cast<BlurType>(blurType % BLURTYPE_SIZE), sigma, respectCTM);
    MaskFilter(static_cast<MaskFilter::FilterType>(t % FILTERTYPE_SIZE));
    maskFilter->Serialize();
    auto dataVal = std::make_shared<Data>();
    size_t length = GetObject<size_t>() % MAX_SIZE + 1;
    char* dataText = new char[length];
    for (size_t i = 0; i < length; i++) {
        dataText[i] = GetObject<char>();
    }
    dataText[length - 1] = '\0';
    dataVal->BuildWithoutCopy(dataText, length);
    maskFilter->Deserialize(dataVal);
    if (dataText != nullptr) {
        delete [] dataText;
        dataText = nullptr;
    }
    return true;
}

bool MaskFilterFuzzTest002(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;
    uint8_t table[256];
    for (size_t i = 0; i < TABLE_SIZE; i++) {
        table[i] = GetObject<uint8_t>();
    }
    std::shared_ptr<MaskFilter> maskFilter = MaskFilter::CreateTableMaskFilter(table);
    maskFilter->GetType();
    maskFilter->GetDrawingType();
    uint32_t t = GetObject<uint32_t>();
    MaskFilter(static_cast<MaskFilter::FilterType>(t % FILTERTYPE_SIZE), table);
    maskFilter->Serialize();
    maskFilter->Deserialize(nullptr);
    return true;
}


bool MaskFilterFuzzTest003(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    uint8_t min = GetObject<uint8_t>();
    uint8_t max = GetObject<uint8_t>();
    std::shared_ptr<MaskFilter> maskFilter = MaskFilter::CreateClipTableMaskFilter(min, max);
    maskFilter->GetType();
    maskFilter->GetDrawingType();
    uint32_t t = GetObject<uint32_t>();
    MaskFilter(static_cast<MaskFilter::FilterType>(t % FILTERTYPE_SIZE), min, max);
    maskFilter->Serialize();
    maskFilter->Deserialize(nullptr);
    return true;
}


bool MaskFilterFuzzTest004(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    float gamma = GetObject<float>();
    std::shared_ptr<MaskFilter> maskFilter = MaskFilter::CreateGammaTableMaskFilter(gamma);
    maskFilter->GetType();
    maskFilter->GetDrawingType();
    uint32_t t = GetObject<uint32_t>();
    MaskFilter(static_cast<MaskFilter::FilterType>(t % FILTERTYPE_SIZE), gamma);
    maskFilter->Serialize();
    maskFilter->Deserialize(nullptr);
    return true;
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::Drawing::MaskFilterFuzzTest001(data, size);
    OHOS::Rosen::Drawing::MaskFilterFuzzTest002(data, size);
    OHOS::Rosen::Drawing::MaskFilterFuzzTest003(data, size);
    OHOS::Rosen::Drawing::MaskFilterFuzzTest004(data, size);
    return 0;
}
