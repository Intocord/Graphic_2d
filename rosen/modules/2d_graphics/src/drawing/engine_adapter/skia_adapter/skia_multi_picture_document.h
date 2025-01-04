/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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

#ifndef SKIAMULTIPICTUREDOCUMENT_H
#define SKIAMULTIPICTUREDOCUMENT_H

#include "impl_interface/multi_picture_document_impl.h"
#include "src/utils/SkMultiPictureDocument.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {

class SkiaMultiPictureDocument : public MultiPictureDocumentImpl {
public:
    SkiaMultiPictureDocument() noexcept;
    static inline constexpr AdapterType TYPE = AdapterType::SKIA_ADAPTER;
    ~SkiaMultiPictureDocument() override {}
    AdapterType GetType() const override
    {
        return AdapterType::SKIA_ADAPTER;
    }
    std::shared_ptr<Drawing::Document> MakeMultiPictureDocument(FileWStream* fileStream,
        SerialProcs* procs, std::unique_ptr<Drawing::SharingSerialContext>& serialContext) override;
};
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
#endif