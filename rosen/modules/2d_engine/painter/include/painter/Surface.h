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

#ifndef PAINTER_INCLUDE_PAINTER_SURFACE_H
#define PAINTER_INCLUDE_PAINTER_SURFACE_H

// META_BEGIN
// FIELD: BASIC_PIPELINE
// META_END
#include <functional>
#include <memory>

#include "ColorSpace.h"

#include "painter/Canvas.h"
#include "painter/context/GrContext.h"
#include "painter/image/Bitmap.h"

class Surface {
public:
    virtual ~Surface() = default;

    static std::shared_ptr<Surface> MakeFromPixels(const ImageInfo& imageInfo, size_t rowBytes, void* pixels);

    static std::shared_ptr<Surface> MakeRaster(const ImageInfo& imageInfo);

    static std::shared_ptr<Surface> MakeRasterN32Premul(uint32_t width, uint32_t height);

    uint32_t Width()
    {
        return mWidth;
    }

    uint32_t Height()
    {
        return mHeight;
    }

    void WritePixels(const Pixmap& src, int dstX, int dstY);

    bool ReadPixels(const Pixmap& dst, int srcX, int srcY);

    std::shared_ptr<Surface> MakeSurface(const ImageInfo& imageInfo);

    std::shared_ptr<Surface> MakeSurface(int width, int height)
    {
        return this->MakeSurface(this->GetImageInfo().MakeWH(width, height));
    }

    virtual ImageInfo GetImageInfo()
    {
        return {};
    }

protected:
    Surface(uint32_t width, uint32_t height) : mWidth(width), mHeight(height) {}

    uint32_t mWidth = 0;
    uint32_t mHeight = 0;

private:
};

#endif // PAINTER_INCLUDE_PAINTER_SURFACE_H
