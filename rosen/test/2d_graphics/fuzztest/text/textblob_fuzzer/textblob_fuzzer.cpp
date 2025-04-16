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

#include "textblob_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <securec.h>

#include "get_object.h"
#include "text/font.h"
#include "text/text_blob.h"

namespace OHOS {
namespace Rosen {
namespace {
constexpr size_t TEXTCONTRAST_SIZE = 3;
} // namespace
namespace Drawing {
void TextBlobFuzzTest000(const uint8_t* data, size_t size)
{
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Font font;
    TextContrast textContrast = static_cast<TextContrast>(GetObject<uint32_t>() % TEXTCONTRAST_SIZE)
    auto textBlob1 = TextBlob::MakeFromString("11", font, TextEncoding::UTF8);
    textBlob1->GetTextContrast();
    ProcessTextConstrast::Instance().SetTextContrast(textContrast);
    auto textBlob2 = TextBlob::MakeFromString("11", font, TextEncoding::UTF8);
    textBlob2->GetTextContrast();
    ProcessTextConstrast::Instance().GetTextContrast();
    textBlob2->SetTextContrast(textContrast);
    textBlob2->GetTextContrast();
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::Drawing::TextBlobFuzzTest000(data, size);
    
    return 0;
}