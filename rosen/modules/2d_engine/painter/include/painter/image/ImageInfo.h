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

#ifndef PAINTER_INCLUDE_PAINTER_IMAGE_IMAGEINFO_H
#define PAINTER_INCLUDE_PAINTER_IMAGE_IMAGEINFO_H

#include <cstdint>
#include "ColorType.h"
#include "painter/ColorSpace.h"

class ColorInfo {
public:
    ColorInfo() = default;

    ColorInfo(ColorType ct, AlphaType at)
        : mColorType(ct), mAlphaType(at) {}

    ColorInfo(const ColorInfo&) = default;
    ColorInfo(ColorInfo&&) = default;
    ColorInfo& operator=(const ColorInfo&) = default;
    ColorInfo& operator=(ColorInfo&&) = default;

    bool operator==(const ColorInfo& oth) const
    {
        return mColorType == oth.mColorType && mAlphaType == oth.mAlphaType;
    }

    /**
     * @brief Get colorType of ColorInfo
     * @return colorType of ColorInfo
     * @version 1.0
     */
    ColorType GetColorType() const
    {
        return mColorType;
    }
    /**
     * @brief Get alphaType of ColorInfo
     * @return alphaType of ColorInfo
     * @version 1.0
     */
    AlphaType GetAlphaType() const
    {
        return mAlphaType;
    }
    /**
     * @brief Get colorSpace of ColorInfo
     * @return const reference of colorSpace of ColorInfo
     * @version 1.0
     */
    const std::shared_ptr<ColorSpace> &GetColorSpace() const
    {
        return mColorSpace;
    }


private:
    ColorType mColorType = ColorType::E_UNKNOWN;
    AlphaType mAlphaType = AlphaType::E_UNKNOWN;
    std::shared_ptr<ColorSpace> mColorSpace = nullptr;
};

class ImageInfo {
public:
    ImageInfo() = default;
    static ImageInfo Make(uint32_t w, uint32_t h, ColorInfo colorInfo)
    {
        return ImageInfo(w, h, colorInfo);
    }
    static ImageInfo MakeUnknown(uint32_t w, uint32_t h)
    {
        return ImageInfo(w, h, ColorInfo(ColorType::E_UNKNOWN, AlphaType::E_UNKNOWN));
    }
    ImageInfo MakeWH(int w, int h) const
    {
        return ImageInfo(static_cast<uint32_t>(w), static_cast<uint32_t>(h), ColorInfo(mColorInfo));
    }
    bool operator == (const ImageInfo& that) const
    {
        return mWidth == that.mWidth && mHeight == that.mHeight && mColorInfo == that.mColorInfo;
    }
    bool operator != (const ImageInfo& that) const
    {
        return !(operator == (that));
    }

    /**
     * @brief Get imageInfo's width.
     * @return imageInfo's width.
     * @version 1.0
     */
    uint32_t GetWidth() const
    {
        return mWidth;
    }
    /**
     * @brief Get imageInfo's height.
     * @return imageInfo's height.
     * @version 1.0
     */
    uint32_t GetHeight() const
    {
        return mHeight;
    }
    /**
     * @brief Get imageInfo's colorType.
     * @return imageInfo's colorType.
     * @version 1.0
     */
    ColorType GetColorType() const
    {
        return mColorInfo.GetColorType();
    }
    /**
     * @brief Get imageInfo's alphaType.
     * @return imageInfo's alphaType.
     * @version 1.0
     */
    AlphaType GetAlphaType() const
    {
        return mColorInfo.GetAlphaType();
    }
    /**
     * @brief Get imageInfo's colorSpace.
     * @return const reference of imageInfo's colorSpace.
     * @version 1.0
     */
    const std::shared_ptr<ColorSpace> &GetColorSpace() const
    {
        return mColorInfo.GetColorSpace();
    }

    size_t BytesPerPixel() const;

    size_t ComputeByteSize(size_t rowBytes) const;

    size_t MinRowBytes() const
    {
        return mWidth * BytesPerPixel();
    }

private:
    ImageInfo(uint32_t width, uint32_t height, ColorInfo colorInfo)
        : mWidth(width), mHeight(height), mColorInfo(colorInfo) {}
    uint32_t mWidth = 0;
    uint32_t mHeight = 0;
    ColorInfo mColorInfo;
};
#endif // PAINTER_INCLUDE_PAINTER_IMAGE_IMAGEINFO_H