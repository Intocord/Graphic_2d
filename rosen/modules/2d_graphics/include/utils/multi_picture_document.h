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

#ifndef MULTIPICTUREDOCUMENT_H
#define MULTIPICTUREDOCUMENT_H

#include "image/picture.h"
#include "utils/document.h"
#include "utils/seria_procs.h"
#include "utils/file_w_stream.h"
#inlcude "impl_interface/multi_picture_docuemnt_impl.h"
#include "utils/sharing_serial_context.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {

class DRAWING_API MultiPictureDocument {
public:
    MultiPictureDocument() noexcept;
    virtual ~MultiPictureDocument() {}
    template <typename T>
     T* GetImpl() const
    {
        return multiPictureDocumentImplPtr->DowncastingTo<T>();
    }
    std::shared_ptr<Drawing::Document> MakeMultiPictureDocument(FileWStream* fileStream, SerialProcs* procs,
    std::unique_ptr<Drawing::SharingSerialContext>& serialContext);
private:
     std::shared_ptr<MultiPictureDocumentImpl>  multiPictureDocumentImplPtr;
};

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
#endif
