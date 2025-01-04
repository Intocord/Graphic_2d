/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "skia_document.h"
#include "skia_canvas.h"
#include "draw/canvas.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {

SkiaDocument::SkiaDocument() noexcept : skiaDocument_(nullptr) {}

const sk_sp<SkiaDocument> SkiaDocument::GetSkiaDocument() const
{
    return SkiaDocument_;
}

std::shared_ptr<Drawing::Canvas> SkiaDocument::BeginPage(float width, float height)
{
    if (skiaDocument_ == nullptr) {
        return nullptr;
    }
    auto skCanvas = skiaDocument_->beginPage(width, height);
    auto canvas = std::make_shared<Drawing::Canvas>();
    canvas->GetImpl<SkiaCanvas>()->ImportSkCanvas(skCanvas);
    return canvas;
}

void SkiaDocument::SetSkDocument(cosnt sk_sp<SkDocument>& SkDocument)
{
    skiaDocument_ = SkDocument;
}

void SkiaDocument::EndPage()
{
    if (skiaDocument_ == nullptr) {
        return nullptr;
    }
    skiaDocument_->endPage();
}

void SkiaDocument::Close()
{
    if (skiaDocument_ == nullptr) {
        return;
    }
    skiaDocument_->close();
}
} // Drawing
} // Rosen
} // OHOS
