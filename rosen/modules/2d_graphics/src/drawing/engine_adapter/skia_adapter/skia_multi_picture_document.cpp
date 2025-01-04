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

#include "skia_multi_picture_document.h"
#include "include/core/SkSerialProcs.h"
#include "tools/SkSharingProc.h"
#include "utils/document.h"
#include "image/picture.h"
#include "utils/file_w_stream.h"
#include "skia_document.h"
#include "skia_sharing_serial_context.h"
#include "skia_serial_procs.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {

SkiaMultiPictureDocument::SkiaMultiPictureDocument() {}

std::shared_ptr<Drawing::Document> SkiaMultiPictureDocument::MakeMultiPictureDocument(FileWStream* fileStream,
        SerialProcs* procs, std::unique_ptr<Drawing::SharingSerialContext>& serialContext)
{
    std::unique_ptr<SkSharingSerialContext>& serialContext_ = serialContext->GetImpl<SkiaSharingSerialContext>()->GetSkSharingSerialContext();
    auto skProc = proc->GetImpl<SkiaSerialProcs>()->GetSkSerialProcs();
    skProc->fImageProc = SkSharingSerialContext::serializeImage;
    skProc->fImageCtx = serialContext_.get();
    skProc->fTypefaceProc = [](SkTypeface* tf, void* ctx) {
        return tf->serialize(SkTypeface::SerializeBehavior::kDoIncludeData);
    };
    SkFILEWStream* dst = fileStream->GetImpl<SkiaFileWStream>()->getSkFileWStream();
    auto skDocument = SkMakeMultiPictureDocument(dst, skProc, [sharingCtx = serialContext_.get()](const SkPicture* *pic) {
        SkSharingSerialContext::collectNonTextureImagesFromPicture(pic, sharingCtx);
    });
    auto document = std::make_shared<Drawing::Document>();
    document->GetImpl<SkiaDocument>()->SetSkDocument(skDocument);
    return document;
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS