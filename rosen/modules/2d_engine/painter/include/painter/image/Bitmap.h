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
#include "utils/UniqueID.h"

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

    /**
     * @brief Get pixel map.
     * @return Const reference of pixel map.
     * @version 1.0
     */
    const Pixmap& GetPixmap() const
    {
        return mPixmap;
    }

    /**
     * @brief Get image info.
     * @return Const reference of image info.
     * @version 1.0
     */
    const ImageInfo& GetImageInfo() const
    {
        return mPixmap.GetImageInfo();
    }

    /**
     * @brief Get width of pixel map.
     * @return Const width of pixel map.
     * @version 1.0
     */
    uint32_t GetWidth() const
    {
        return mPixmap.GetWidth();
    }

    /**
     * @brief Get height of pixel map.
     * @return Const height of pixel map.
     * @version 1.0
     */
    uint32_t GetHeight() const
    {
        return mPixmap.GetHeight();
    }

    /**
     * @brief Get color type of pixel map.
     * @return Const color type of pixel map.
     * @version 1.0
     */
    ColorType GetColorType() const
    {
        return mPixmap.GetColorType();
    }

    /**
     * @brief Get alpha type of pixel map.
     * @return Const alpha type of pixel map.
     * @version 1.0
     */
    AlphaType GetAlphaType() const
    {
        return mPixmap.GetAlphaType();
    }

    /**
     * @brief Get shared pointer of ColorSpace.
     * @return Const shared pointer of ColorSpace.
     * @version 1.0
     */
    std::shared_ptr<ColorSpace> GetColorSpace() const
    {
        return mPixmap.GetColorSpace();
    }

    /**
     * @brief Get row bytes of pixel map.
     * @return Const row bytes of pixel map.
     * @version 1.0
     */
    uint32_t GetRowBytes() const
    {
        return mPixmap.GetRowBytes();
    }

    /**
     * @brief Get UniqueId of Bitmap
     * @return  UniqueId of Bitmap
     * @version 1.0
     */
    IDType GetUniqueID() const
    {
        return mPixelRef ? mPixelRef->GetId() : 0;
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