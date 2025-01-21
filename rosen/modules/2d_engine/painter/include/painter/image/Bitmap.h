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

#ifndef PAINTER_INCLUDE_PAINTER_IMAGE_BITMAP_H
#define PAINTER_INCLUDE_PAINTER_IMAGE_BITMAP_H

#include <functional>

#include "PixelRef.h"
#include "Pixmap.h"

enum class CopyStrategy {
    E_FLEXIBLE,
    E_ALWAYS,
    E_NEVER
};

class Bitmap {
public:
    Bitmap(const Bitmap& oth) = default;
    Bitmap(Bitmap&& oth) noexcept;
    ~Bitmap() = default;

    Bitmap& operator=(const Bitmap& oth);
    Bitmap& operator=(Bitmap&& oth) noexcept;

    const Pixmap& GetPixmap() const
    {
        return mPixmap;
    }

    const ImageInfo& GetImageInfo() const
    {
        return mPixmap.GetImageInfo();
    }

    uint32_t GetWidth() const
    {
        return mPixmap.GetWidth();
    }

    uint32_t GetHeight() const
    {
        return mPixmap.GetHeight();
    }

    ColorType GetColorType() const
    {
        return mPixmap.GetColorType();
    }

    AlphaType GetAlphaType() const
    {
        return mPixmap.GetAlphaType();
    }

    uint32_t GetRowBytes() const
    {
        return mPixmap.GetRowBytes();
    }

    size_t ComputeByteSize() const
    {
        return mPixmap.ComputeByteSize();
    }

    bool SetInfo(const ImageInfo& imageInfo, uint32_t rowBytes = 0);

    [[nodiscard]] bool TryAllocPixels(const ImageInfo& info, uint32_t rowBytes);

    [[nodiscard]] bool TryAllocPixels(const ImageInfo& info)
    {
        return this->TryAllocPixels(info, info.MinRowBytes());
    }

private:
    std::shared_ptr<PixelRef> mPixelRef;
    Pixmap mPixmap;
};
#endif // PAINTER_INCLUDE_PAINTER_IMAGE_BITMAP_H