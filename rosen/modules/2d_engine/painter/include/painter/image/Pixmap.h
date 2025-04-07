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

#ifndef PAINTER_INCLUDE_PAINTER_IMAGE_PIXMAP_H
#define PAINTER_INCLUDE_PAINTER_IMAGE_PIXMAP_H

#include "ImageInfo.h"
#include "SamplerInfo.h"

class Pixmap {
public:
    Pixmap() : mPixels(nullptr), mRowBytes(0), mImageInfo(ImageInfo::MakeUnknown(0, 0)) {}
    Pixmap(const ImageInfo& info, uint32_t rowBytes, const void* addr)
        : mPixels(addr), mRowBytes(rowBytes), mImageInfo(info)
    {}
    ~Pixmap() = default;

    void Reset();
    void Reset(const ImageInfo& info, uint32_t rowBytes, const void* addr);

    uint32_t GetWidth() const
    {
        return mImageInfo.GetWidth();
    }

    uint32_t GetHeight() const
    {
        return mImageInfo.GetHeight();
    }

    ColorType GetColorType() const
    {
        return mImageInfo.GetColorType();
    }

    AlphaType GetAlphaType() const
    {
        return mImageInfo.GetAlphaType();
    }

    uint32_t GetRowBytes() const
    {
        return mRowBytes;
    }

    const ImageInfo& GetImageInfo() const
    {
        return mImageInfo;
    }

    uint32_t BytesPerPixel() const
    {
        return mImageInfo.BytesPerPixel();
    }

    size_t ComputeByteSize() const
    {
        return mImageInfo.ComputeByteSize(mRowBytes);
    }

    Color GetColor(uint32_t x, uint32_t y) const;
    float GetAlpha(uint32_t x, uint32_t y) const;

    const void* Data() const
    {
        return mPixels;
    }

    const std::byte* Bytes() const
    {
        return static_cast<const std::byte*>(mPixels);
    }

    void* WritableData() const
    {
        return const_cast<void*>(mPixels);
    }

    std::byte* WritableBytes() const
    {
        return const_cast<std::byte*>(Bytes());
    }

    const void* Data(uint32_t x, uint32_t y) const;
    const std::byte* Bytes(uint32_t x, uint32_t y) const;
    void* WritableData(uint32_t x, uint32_t y) const;
    std::byte* WritableBytes(uint32_t x, uint32_t y) const;

    bool ReadPixels(const ImageInfo& dstInfo, void* dstPixels, uint32_t dstRowBytes, int srcX, int srcY) const;
    /**
     * @brief scale the pixels from this pixmap with `samplerInfo` to `dst`
     * @param dst         ImageInfo and pixel address to write to
     * @param samplerInfo the scale samplerInfo
     * @return            true if pixels are scaled to fit dst
     * @version 1.0
     */
    bool ScalePixels(const Pixmap& dst, const SamplerInfo& samplerInfo) const;

    bool Erase(Color color, const IRect* subset = nullptr) const;

private:
    const void* mPixels;
    uint32_t mRowBytes;
    ImageInfo mImageInfo;
};
#endif // PAINTER_INCLUDE_PAINTER_IMAGE_PIXMAP_H