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

#ifndef PAINTER_INCLUDE_PAINTER_IMAGE_PIXELREF_H
#define PAINTER_INCLUDE_PAINTER_IMAGE_PIXELREF_H

#include <atomic>

#include "data_stream/DataRef.h"
#include "painter/geometry/Rect.h"

class PixelRef : public DataRef {
public:
    PixelRef(uint32_t width, uint32_t height, void* pixels, uint32_t rowBytes,
        std::function<void()> callback = nullptr);
    virtual ~PixelRef() = default;

    IRect Dimensions() const
    {
        return IRect::MakeWH(mWidth, mHeight);
    }
    uint32_t GetWidth() const
    {
        return mWidth;
    }
    uint32_t GetHeight() const
    {
        return mHeight;
    }
    void* GetPixels()
    {
        return WritableData();
    }
    uint32_t GetRowBytes() const
    {
        return mRowBytes;
    }

    /**
     * @brief Get UniqueId of PixelRef
     * @return  UniqueId of PixelRef
     * @version 1.0
     */
    uint64_t GetId() const
    {
        return mId;
    }

protected:
    [[nodiscard]] static std::shared_ptr<PixelRef> Allocate(uint32_t width, uint32_t height, uint32_t rowBytes);
    PixelRef(uint32_t width, uint32_t height, uint32_t rowBytes);

private:
    friend class Bitmap;
    uint32_t mWidth;
    uint32_t mHeight;
    uint32_t mRowBytes;
    uint64_t mId;
};
#endif // PAINTER_INCLUDE_PAINTER_IMAGE_PIXELREF_H