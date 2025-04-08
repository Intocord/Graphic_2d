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
#include "painter/ColorSpace.h"
#include "painter/image/SamplerInfo.h"
#include "painter/image/ColorType.h"

class ColorInfo {
public:
/**
     * @brief default constructor of ColorInfo
     * @version 1.0
     */
    ColorInfo() = default;

    /**
     * @brief constructor of ColorInfo
     * @param ct colorType of ColorInfo
     * @param at alphaType of ColorInfo
     * @param colorSpace colorSpace of ColorInfo
     * @version 1.0
     */
    ColorInfo(ColorType ct, AlphaType at, std::shared_ptr<ColorSpace> colorSpace = nullptr)
        : mColorType(ct), mAlphaType(at), mColorSpace(std::move(colorSpace)) {}

    /**
     * @brief default copy constructor of ColorInfo
     * @version 1.0
     */
    ColorInfo(const ColorInfo&) = default;
    /**
     * @brief default move constructor of ColorInfo
     * @version 1.0
     */
    ColorInfo(ColorInfo&&) = default;

    /**
     * @brief default assign operator of ColorInfo
     * @return reference of *this
     * @version 1.0
     */
    ColorInfo& operator=(const ColorInfo&) = default;
    /**
     * @brief default move assign operator of ColorInfo
     * @return reference of *this
     * @version 1.0
     */
    ColorInfo& operator=(ColorInfo&&) = default;

    /**
     * @brief equal operator of ColorInfo
     * @param oth *this == oth
     * @return if *this == oth
     * @version 1.0
     */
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
    /**
     * @brief default constructor of ImageInfo
     * @version 1.0
     */
    ImageInfo() = default;

    /**
     * @brief Make an ImageInfo
     * @param w width of imageInfo
     * @param h height of imageInfo
     * @param colorInfo colorInfo of imageInfo
     * @return the imageInfo
     * @version 1.0
     */
    static ImageInfo Make(uint32_t w, uint32_t h, ColorInfo colorInfo)
    {
        return ImageInfo(w, h, colorInfo);
    }

    /**
     * @brief Make an ImageInfo of unknown colorType and unknown alphaType
     * @param w width of imageInfo
     * @param h height of imageInfo
     * @return the imageInfo
     * @version 1.0
     */
    static ImageInfo MakeUnknown(uint32_t w, uint32_t h)
    {
        return ImageInfo(w, h, ColorInfo(ColorType::E_UNKNOWN, AlphaType::E_UNKNOWN));
    }

    /**
     * @brief Make a ImageInfo of new width and height(other members are same as *this's)
     * @param w width of imageInfo
     * @param h height of imageInfo
     * @return the imageInfo
     * @version 1.0
     */
    ImageInfo MakeWH(int w, int h) const
    {
        return ImageInfo(static_cast<uint32_t>(w), static_cast<uint32_t>(h), ColorInfo(mColorInfo));
    }

    /**
     * @brief Make a ImageInfo of new alphaType(other members are same as *this's)
     * @param alphaType alphaType of imageInfo
     * @return the imageInfo
     * @version 1.0
     */
    ImageInfo MakeAlphaType(AlphaType alphaType) const;

    /**
     * @brief Make a ImageInfo of new colorType(other members are same as *this's)
     * @param colorType colorType of imageInfo
     * @return the imageInfo
     * @version 1.0
     */
    ImageInfo MakeColorType(ColorType colorType) const;

    /**
     * @brief Make a ImageInfo of new colorSpace(other members are same as *this's)
     * @param colorSpace colorSpace of imageInfo
     * @return the imageInfo
     * @version 1.0
     */
    ImageInfo MakeColorSpace(std::shared_ptr<ColorSpace> colorSpace) const;

    /**
     * @brief equal operator of ImageInfo
     * @param that *this == that
     * @return if *this == that
     * @version 1.0
     */
    bool operator == (const ImageInfo& that) const
    {
        return mWidth == that.mWidth && mHeight == that.mHeight && mColorInfo == that.mColorInfo;
    }

    /**
     * @brief nequal operator of ImageInfo
     * @param that *this != that
     * @return if *this != that
     * @version 1.0
     */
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

    /**
     * @brief calculate imageInfo's bytes per pixel.
     * @return imageInfo's bytes per pixel
     * @version 1.0
     */
    size_t BytesPerPixel() const;

    /**
     * @brief Compute the minimum size it needs with required rowBytes
     * @param rowBytes user input rowBytes(it should be greater than width * BytesPerPixel()!!)
     * @return         the minimum size
     * @version 1.0
     */
    size_t ComputeByteSize(size_t rowBytes) const;

    /**
     * @brief calculate imageInfo's min row bytes.
     * @return imageInfo's min row bytes
     * @version 1.0
     */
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