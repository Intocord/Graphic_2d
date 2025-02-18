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

    ColorType GetColorType() const
    {
        return mColorType;
    }

    AlphaType GetAlphaType() const
    {
        return mAlphaType;
    }

private:
    ColorType mColorType = ColorType::E_UNKNOWN;
    AlphaType mAlphaType = AlphaType::E_UNKNOWN;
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

    uint32_t GetWidth() const
    {
        return mWidth;
    }

    uint32_t GetHeight() const
    {
        return mHeight;
    }

    ColorType GetColorType() const
    {
        return mColorInfo.GetColorType();
    }

    AlphaType GetAlphaType() const
    {
        return mColorInfo.GetAlphaType();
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