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

#ifndef PAINTER_INCLUDE_PAINTER_IMAGE_IMAGE_H
#define PAINTER_INCLUDE_PAINTER_IMAGE_IMAGE_H

#include <set>
#include <memory>

// current sk struct is necessary
#include "include/core/SkImage.h"

#include "data_stream/DataRef.h"
#include "painter/context/GrContext.h"
#include "painter/geometry/Rect.h"
#include "painter/Types.h"
#include "painter/image/BackendTexture.h"
#include "painter/image/Bitmap.h"
#include "painter/image/ImageInfo.h"
#include "painter/image/YUVAInfo.h"
#include "painter/ColorSpace.h"
#include "utils/GetterSetter.h"
#include "utils/UniqueID.h"

using PixmapReleaseCallbackType = void(*)(const void*, void*);
using PixmapReleaseContextType = void*;

class Texture;

class Image : public std::enable_shared_from_this<Image> {
public:
    virtual ~Image() = default;

    // Use sk-style release callback for easy forwarding, maybe use painter-style std::function later
    [[nodiscard]] static std::shared_ptr<Image> MakeFromPixmap(const Pixmap& pixmap,
        PixmapReleaseCallbackType releaseCallback = nullptr, PixmapReleaseContextType releaseContext = nullptr);
    [[nodiscard]] static std::shared_ptr<Image> MakeFromBitmap(const Bitmap& bitmap,
        CopyStrategy strategy = CopyStrategy::E_FLEXIBLE);
    [[nodiscard]] static std::shared_ptr<Image> MakeFromYUVAPixmaps(
        GrContext* context, const YUVInfo& info, const void* memory);
    // No release callback needed, data will be copied and uploaded
    [[nodiscard]] static std::shared_ptr<Image> MakeFromBitmap(GrContext* context, const Bitmap& bitmap);
    [[nodiscard]] static std::shared_ptr<Image> MakeFromPixmap(GrContext* context, const Pixmap& pixmap);

    [[nodiscard]] static std::shared_ptr<Image> MakeFromCompressed(GrContext* context, std::shared_ptr<DataRef> data,
        int width, int height, CompressedType type, std::shared_ptr<ColorSpace> colorSpace = nullptr);
#ifdef OHOS_PLATFORM
    /**
     * @brief Create a compressed type image with data from OH_NativeBuffer(non-copy by Inter-Process Communication)
     * @param context       related GrContext it will create and upload
     * @param data          where data comes from
     * @param size          data's size
     * @param width, height width and height of the image
     * @param type          compressed type of the image
     * @param colorSpace    colorspace of the image
     * @return              a compressed type image
     * @version 1.0
     */
    [[nodiscard]] static std::shared_ptr<Image> MakeFromCompressed(GrContext* context, OH_NativeBuffer* data, int size,
        int width, int height, CompressedType type, std::shared_ptr<ColorSpace> colorSpace = nullptr);
#endif
    /**
     * @brief Create an encoded type image with jpg, png, etc. data
     * @param encodedData encoded data of jpg, png, etc. type
     * @return            an encoded type image
     * @version 1.0
     */
    [[nodiscard]] static std::shared_ptr<Image> MakeFromEncoded(const std::shared_ptr<DataRef>& encodedData);

    /**
     * @brief Create an image from a backend texture.
     * @param context           A GrContext object, providing an interface for interacting with the GPU.
     * @param origin            The starting point of the image, which can be the top left or bottom left.
     * @param backendTexture    A backend texture object, containing specific information about the texture.
     * @param colortype         The color type, defining the color format of the image.
     * @param alphatype         The alpha type, defining the alpha format of the image.
     * @param colorSpace        The color space object, an optional parameter, default is nullptr.
     * @param releaseCallback   The release callback function, an optional parameter, default is an empty function.
     * @return                  A shared_ptr of the created image object.
     * @version 1.0
     */
    [[nodiscard]] static std::shared_ptr<Image> MakeFromBackendTexture(GrContext *context, Origin origin,
        const BackendTexture &backendTexture, ColorType colortype, AlphaType alphatype,
        std::shared_ptr<ColorSpace> colorSpace = nullptr, const std::function<void()> &releaseCallback = {});

    [[nodiscard]] static std::shared_ptr<Image> MakeRasterData(const ImageInfo& info,
        std::shared_ptr<DataRef> data, size_t rowBytes);

    /**
     * @brief Serialize image's data to a raw memory
     * @return  a DataRef object with a raw memory
     * @version 1.0
     */
    [[nodiscard]] virtual std::shared_ptr<DataRef> Serialize() const;
    /**
     * @brief Deserialize a DataRef Object to an image
     * @param data the DataRef Object to be deserialized
     * @return     an image
     * @version 1.0
     */
    [[nodiscard]] static std::shared_ptr<Image> Deserialize(const std::shared_ptr<DataRef>& data);
    /**
     * @brief Deserialize a raw memory to an image
     * @param data the raw memory pointer
     * @param size the raw memory size
     * @return     an image
     * @version 1.0
     */
    [[nodiscard]] static std::shared_ptr<Image> Deserialize(const void* data, size_t size);

    bool ReadPixels(const Pixmap& dst, int srcX, int srcY) const;
    bool ScalePixels(const Pixmap& dst, const SamplerInfo& samplerInfo) const;
    bool PeekPixels(Pixmap* pixmap) const;
    std::shared_ptr<Image> MakeRasterImage() const;
    bool GetROPixels(Bitmap* bitmap) const;
    bool AsLegacyBitmap(Bitmap* bitmap) const;
    std::shared_ptr<Image> MakeTextureImage(GrContext* context) const;
    std::shared_ptr<Image> MakeSubset(const IRect& subset, GrContext* context = nullptr) const;
    /**
     * @brief                       Convert the image to encoded data in a specified format.
     * @param encodedImageFormat    The format in which the image is to be encoded.
     * @param quality               The quality of the image.
     * @return                      A shared_ptr of a DataRef containing the encoded image data.
     * @version 1.0
     */
    std::shared_ptr<DataRef> EncodeToData(EncodedImageFormat encodedImageFormat, int quality) const;

    /**
     * @brief the image's bounds(width and height)
     * @return the image's bounds
     * @version 1.0
     */
    IRect GetBounds() const
    {
        return IRect::MakeWH(GetWidth(), GetHeight());
    }

    bool IsOpaque() const
    {
        return GetAlphaType() == AlphaType::E_OPAQUE;
    }

    /**
     * @brief Writes text representation of Image to string.
     * @param indentNum     The number of spaces preceding each line.
     * @return              A string that has already been written into Image's information.
     */
    std::string DumpInfo(uint32_t indentNum = 0) const;

    /**
     * @brief: Get texture.
     * @param
     * @return A shared_ptr of texture
     * @version: 1.0
     */
    std::shared_ptr<Texture> GetTexture() const;
    virtual void SetTexture(std::shared_ptr<Texture> texture) {};
    /**
     * @brief: Get backend texture.
     * @param origin    Pointer to the target Origin, default is nullptr.
     * @return          Backend texture handle, invalid on failure.
     * @version: 1.0
     */
    BackendTexture GetBackendTexture(Origin* origin = nullptr) const;

    virtual Origin GetOrigin() const = 0;

    bool IsGpuImage() const;
    bool IsLazyGenerated() const;
    bool IsValid() const;
    bool IsValid(GrContext* context) const;
    virtual bool TryToUpload(GrContext* context, bool needMipmap = false) = 0;
    virtual std::shared_ptr<Image> GetTile(const IRect& iTileR, GrContext* owner) = 0;
    virtual bool ShouldTile(const Rect& surface, int* tileSize, GrContext* owner) = 0;
    void HintCacheGpuResource();

    GETTER(GetUniqueID, IDType, mUniqueId)

    /**
     * @brief Get image info.
     * @return Const reference of image info.
     * @version 1.0
     */
    CONST_REF_GETTER(GetImageInfo, ImageInfo, mImageInfo)
    /**
     * @brief Get image's width.
     * @return image's width.
     * @version 1.0
     */
    GETTER(GetWidth, uint32_t, mImageInfo.GetWidth())
    /**
     * @brief Get image's height.
     * @return image's height.
     * @version 1.0
     */
    GETTER(GetHeight, uint32_t, mImageInfo.GetHeight())
    /**
     * @brief Get image's colorType.
     * @return image's colorType.
     * @version 1.0
     */
    GETTER(GetColorType, ColorType, mImageInfo.GetColorType())
    /**
     * @brief Get image's alphaType.
     * @return image's alphaType.
     * @version 1.0
     */
    GETTER(GetAlphaType, AlphaType, mImageInfo.GetAlphaType())

    /**
     * @brief Get color space.
     * @return Const reference of color space pointer.
     * @version 1.0
     */
    CONST_REF_GETTER(GetColorSpace, std::shared_ptr<ColorSpace>, mImageInfo.GetColorSpace())
#ifdef PAINTER_IMAGE_DEBUG
    vk::Image GetVkHandle();
#endif

protected:
    explicit Image(const ImageInfo& imageInfo = {}, IDType uniqueId = 0);
    virtual BackendTexture OnGetBackendTexture(Origin* origin = nullptr) const = 0;
    virtual std::shared_ptr<Texture> OnGetTexture() const = 0;
    virtual bool OnPeekPixels(Pixmap* pixmap) const = 0;
    virtual bool OnReadPixels(const Pixmap& dst, int srcX, int srcY) const = 0;
    virtual bool OnScalePixels(const Pixmap& dst, const SamplerInfo&) const = 0;
    virtual bool OnIsGpuImage() const = 0;
    virtual bool OnIsValid() const = 0;
    virtual bool OnIsValid(GrContext* context) const = 0;
    virtual bool OnIsLazyGenerated() const = 0;
    virtual std::shared_ptr<Image> OnMakeRasterImage() const;
    virtual std::shared_ptr<Image> OnMakeSubset(const IRect& subset, GrContext* context) const = 0;
    virtual bool OnGetROPixels(Bitmap& bitmap) const = 0;
    virtual bool OnAsLegacyBitmap(Bitmap& pixmap) const = 0;
    virtual std::shared_ptr<Image> OnMakeTextureImage(GrContext* context) const = 0;
    virtual void OnHintCacheGpuResource() {};
    REF_GETTER(GetImageInfoRef, ImageInfo, mImageInfo)

private:
    ImageInfo mImageInfo;
    IDType mUniqueId;
};

#endif // PAINTER_INCLUDE_PAINTER_IMAGE_IMAGE_H
