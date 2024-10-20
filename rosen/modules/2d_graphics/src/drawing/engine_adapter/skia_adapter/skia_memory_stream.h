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

#ifndef SKIA_MEMORY_STREAM_H
#define SKIA_MEMORY_STREAM_H

#include <memory>

#include "include/core/SkStream.h"

#include "impl_interface/memory_stream_impl.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {
class SkiaMemoryStream : public MemoryStreamImpl {
public:
    static inline constexpr AdapterType TYPE = AdapterType::SKIA_ADAPTER;

    SkiaMemoryStream();
    SkiaMemoryStream(const void* data, size_t length, bool copyData);
    ~SkiaMemoryStream() override = default;

    AdapterType GetType() const override
    {
        return AdapterType::SKIA_ADAPTER;
    }

    std::unique_ptr<SkMemoryStream> GetSkMemoryStream();

private:
    std::unique_ptr<SkMemoryStream> skMemoryStream_;
};

/**
  * Provide a stream wrapper to memory allocated by someone else
  */
class SkMemoryWStream final : public SkWStream {
public:
    SkMemoryWStream(char* data, size_t size);

    // The SkWStream interface:
    ~SkMemoryWStream() override;
    bool write(const void*, size_t) override;
    size_t bytesWritten() const override;

private:
   char* fData;
   const size_t fSize;
   size_t fFreeSize;
};

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
#endif