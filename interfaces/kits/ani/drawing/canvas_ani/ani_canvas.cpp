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

#include "ani_canvas.h"

#include "draw/brush.h"
#include "image/bitmap.h"

namespace OHOS::Rosen {
namespace Drawing {
const char* ANI_CLASS_CANVAS_NAME = "L@ohos/graphics/drawing/drawing/Canvas;";

ani_status AniCanvas::AniInit(ani_env *env)
{
    ani_class cls = nullptr;
    ani_status ret = env->FindClass(ANI_CLASS_CANVAS_NAME, &cls);
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] can't find class: %{public}s", ANI_CLASS_CANVAS_NAME);
        return ANI_NOT_FOUND;
    }

    std::array methods = {
        ani_native_function { "<ctor>", "L@ohos/multimedia/image/image/PixelMap;:V",
            reinterpret_cast<void*>(Constructor) },
        ani_native_function { "attachBrush", "L@ohos/graphics/drawing/drawing/Brush;:V",
            reinterpret_cast<void*>(AttachBrush) },
        ani_native_function { "detachBrush", ":V",
            reinterpret_cast<void*>(DetachBrush) },
        ani_native_function { "restore", ":V",
            reinterpret_cast<void*>(Restore) },
        ani_native_function { "rotate", "DDD:V",
            reinterpret_cast<void*>(Rotate) },
        ani_native_function { "saveLayer", nullptr,
            reinterpret_cast<void*>(SaveLayer) },
    };

    ret = env->Class_BindNativeMethods(cls, methods.data(), methods.size());
    if (ret != ANI_OK) {
        ROSEN_LOGE("[ANI] bind methods fail: %{public}s", ANI_CLASS_CANVAS_NAME);
        return ANI_NOT_FOUND;
    }

    return ANI_OK;
}

bool ExtracetDrawingBitmap(std::shared_ptr<Media::PixelMap> pixelMap, Drawing::Bitmap& bitmap)
{
    if (!pixelMap) {
        ROSEN_LOGE("Drawing_napi ::pixelMap fail");
        return false;
    }
    ImageInfo imageInfo;
    pixelMap->GetImageInfo(imageInfo);
    Drawing::ImageInfo drawingImageInfo { imageInfo.size.width, imageInfo.size.height,
        PixelFormatToDrawingColorType(imageInfo.pixelFormat),
        AlphaTypeToDrawingAlphaType(imageInfo.alphaType),
        ColorSpaceToDrawingColorSpace(imageInfo.colorSpace) };
    bitmap.Build(drawingImageInfo, pixelMap->GetRowStride());
    bitmap.SetPixels(const_cast<void*>(reinterpret_cast<const void*>(pixelMap->GetPixels())));
    return true;
}

void AniCanvas::Constructor(ani_env* env, ani_object obj, ani_object aniPixelmapObj)
{
    auto pixelMap = std::make_shared<Media::PixelMap>(GetNativeFromObj(env, aniPixelmapObj)->nativePixelMap_.get());
    Bitmap bitmap;
    if (!ExtracetDrawingBitmap(pixelMap, bitmap)) {
        return;
    }

    Canvas canvas;
    canvas.Bind(bitmap);
    AniCanvas* newAniCanvas = new AniCanvas(canvas, true);
    newAniCanvas->mPixelMap_ = pixelMap;
    if (ANI_OK != env->Object_SetFieldByName_Long(obj, NATIVE_OBJ, reinterpret_cast<ani_long>(newAniCanvas))) {
        ROSEN_LOGE("AniCanvas::Constructor failed create aniCanvas");
        return;
    }
}

void AniCanvas::AttachBrush(ani_env* env, ani_object obj, ani_object aniBrushObj)
{
    auto aniCanvas = GetNativeFromObj<AniCanvas>(env, obj);
    if (aniCanvas == nullptr) {
        AniThrowError(env, "Invalid params.");
        return;
    }

    auto aniBrush = GetNativeFromObj<AniBrush>(env, aniBrushObj);
    if (aniBrush == nullptr) {
        AniThrowError(env, "Invalid params.");
        return;
    }

    aniCanvas->GetCanvas().AttachBrush(aniBrush->GetBrush());
}

void AniCanvas::Restore(ani_env* env, ani_object obj)
{
    auto aniCanvas = GetNativeFromObj<AniCanvas>(env, obj);
    if (aniCanvas == nullptr) {
        AniThrowError(env, "Invalid params.");
        return;
    }

    aniCanvas->GetCanvas().Restore();
}

void AniCanvas::DetachBrush(ani_env* env, ani_object obj)
{
    auto aniCanvas = GetNativeFromObj<AniCanvas>(env, obj);
    if (aniCanvas == nullptr) {
        AniThrowError(env, "Invalid params.");
        return;
    }

    aniCanvas->GetCanvas().DetachBrush();
}

void AniCanvas::Rotate(ani_env* env, ani_object obj, ani_double degrees, ani_double sx, ani_double sy)
{
    auto aniCanvas = GetNativeFromObj<AniCanvas>(env, obj);
    if (aniCanvas == nullptr) {
        AniThrowError(env, "Invalid params.");
        return;
    }

    aniCanvas->GetCanvas().Rotate(degrees, sx, sy);
}

// void AniCanvas::SaveLayer(ani_env* env, ani_object obj, ani_object rectObj, ani_object brushObj)
// {
//     auto aniCanvas = GetNativeFromObj<AniCanvas>(env, obj);
//     if (aniCanvas == nullptr) {
//         AniThrowError(env, "Invalid params.");
//         return;
//     }

//     ani_ref rectRef;
//     if (ANI_OK != env->Object_GetFieldByName_Ref(rectObj, "Rect", &rectRef)) {

//     }

//     ani_boolean isUndefined;
//     if (ANI_OK != env->Reference_IsUndefined(rectRef, &isUndefined)) {
//         return;
//     }
//     if (isUndefined) {

//     }

//     ani_boolean isNull;
//     if (ANI_OK != env->Reference_IsNull(rectRef, &isNull)) {
//         return;
//     }
//     Drawing::Rect* drawingRectPtr = nullptr;
//     if (!isNull) {

//     }





//     aniCanvas->GetCanvas().Rotate(degrees, sx, sy);
// }

Canvas& AniCanvas::GetCanvas()
{
    return canvas_;
}
} // namespace Drawing
} // namespace OHOS::Rosen