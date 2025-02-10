/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.. All rights reserved.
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
#ifndef SKIA_UTILS
#define SKIA_UTILS

#include <vector>
#include <string>
#include <algorithm>
#include "text_types.h"
#include "txt/text_style.h"
#include "text/font_style.h"
#include "SkFontArguments.h"
#include "modules/skparagraph/include/TextStyle.h"

namespace OHOS {
namespace Rosen {
namespace SPText {
namespace skt = skia::textlayout;

FontWeight GetTxtFontWeight(int fontWeight);

FontStyle GetTxtFontStyle(RSFontStyle::Slant slant);

RSFontStyle::Weight GetSkiaFontWeight(FontWeight spFontWeight);

RSFontStyle::Slant GetSkiaFontSlant(FontStyle spSlant);

RSFontStyle::Width GetSkiaFontWidth(FontWidth spFontWidth);

std::vector<SkString> GetSkiaFontfamilies(const std::vector<std::string>& spFontFamiles);

void MakeFontArguments(skt::TextStyle& skStyle, const FontVariations& fontVariations);

skt::TextShadow MakeTextShadow(const TextShadow& txtShadow);

RSFontStyle::Slant ConvertToRSFontSlant(FontStyle fontStyle);

int ConvertToSkFontWeight(FontWeight fontWeight);

RSFontStyle MakeFontStyle(FontWeight fontWeight, FontWidth fontWidth, FontStyle fontStyle);

}  // namespace SPText
}  // namespace Rosen
}  // namespace OHOS

#endif // SKIA_UTILS_H