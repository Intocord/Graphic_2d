/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "js_image_filter.h"

#include "native_value.h"

#include "js_drawing_utils.h"
#include "image/bitmap.h"
#include "utils/performanceCaculate.h"

namespace OHOS::Rosen {
namespace Drawing {
const std::string CLASS_NAME = "ImageFilter";
thread_local napi_ref JsImageFilter::constructor_ = nullptr;
constexpr size_t MATH_TWO = 2;
constexpr size_t MATH_THREE = 3;
napi_value JsImageFilter::Init(napi_env env, napi_value exportObj)
{
    napi_property_descriptor properties[] = {
        DECLARE_NAPI_STATIC_FUNCTION("createBlurImageFilter", JsImageFilter::CreateBlurImageFilter),
        DECLARE_NAPI_STATIC_FUNCTION("createComposeImageFilter", JsImageFilter::CreateComposeImageFilter),
        DECLARE_NAPI_STATIC_FUNCTION("createFromColorFilter", JsImageFilter::CreateFromColorFilter),
        DECLARE_NAPI_STATIC_FUNCTION("createFromBitmap", JsImageFilter::CreateFromBitmap),
        DECLARE_NAPI_STATIC_FUNCTION("createFromBlend", JsImageFilter::CreateFromBlend),
        DECLARE_NAPI_STATIC_FUNCTION("createOffsetImageFilter", JsImageFilter::CreateOffsetImageFilter),
        DECLARE_NAPI_STATIC_FUNCTION("createShaderImageFilter", JsImageFilter::CreateShaderImageFilter),
    };

    napi_value constructor = nullptr;
    napi_status status = napi_define_class(env, CLASS_NAME.c_str(), NAPI_AUTO_LENGTH, Constructor, nullptr,
                                           sizeof(properties) / sizeof(properties[0]), properties, &constructor);
    if (status != napi_ok) {
        ROSEN_LOGE("JsImageFilter::Init Failed to define jsImageFilter class");
        return nullptr;
    }

    status = napi_create_reference(env, constructor, 1, &constructor_);
    if (status != napi_ok) {
        ROSEN_LOGE("JsImageFilter::Init Failed to create reference of constructor");
        return nullptr;
    }

    status = napi_set_named_property(env, exportObj, CLASS_NAME.c_str(), constructor);
    if (status != napi_ok) {
        ROSEN_LOGE("JsImageFilter::Init Failed to set constructor");
        return nullptr;
    }

    status = napi_define_properties(env, exportObj, sizeof(properties) / sizeof(properties[0]), properties);
    if (status != napi_ok) {
        ROSEN_LOGE("JsImageFilter::Init Failed to define static function");
        return nullptr;
    }
    return exportObj;
}

void JsImageFilter::Finalizer(napi_env env, void* data, void* hint)
{
    std::unique_ptr<JsImageFilter>(static_cast<JsImageFilter*>(data));
}

JsImageFilter::~JsImageFilter()
{
    m_ImageFilter = nullptr;
}

napi_value JsImageFilter::Constructor(napi_env env, napi_callback_info info)
{
    size_t argCount = 0;
    napi_value jsThis = nullptr;
    napi_status status = napi_get_cb_info(env, info, &argCount, nullptr, &jsThis, nullptr);
    if (status != napi_ok) {
        ROSEN_LOGE("JsImageFilter::Constructor failed to napi_get_cb_info");
        return nullptr;
    }

    JsImageFilter *jsImageFilter = new JsImageFilter();

    status = napi_wrap(env, jsThis, jsImageFilter, JsImageFilter::Destructor, nullptr, nullptr);
    if (status != napi_ok) {
        delete jsImageFilter;
        ROSEN_LOGE("JsImageFilter::Constructor Failed to wrap native instance");
        return nullptr;
    }
    return jsThis;
}

void JsImageFilter::Destructor(napi_env env, void *nativeObject, void *finalize)
{
    (void)finalize;
    if (nativeObject != nullptr) {
        JsImageFilter *napi = reinterpret_cast<JsImageFilter *>(nativeObject);
        delete napi;
    }
}

napi_value JsImageFilter::CreateBlurImageFilter(napi_env env, napi_callback_info info)
{
    size_t argc = ARGC_FOUR;
    napi_value argv[ARGC_FOUR] = {nullptr};
    CHECK_PARAM_NUMBER_WITH_OPTIONAL_PARAMS(argv, argc, ARGC_THREE, ARGC_FOUR);

    double sigmaX = 0;
    GET_DOUBLE_CHECK_GT_ZERO_PARAM(ARGC_ZERO, sigmaX);

    double sigmaY = 0;
    GET_DOUBLE_CHECK_GT_ZERO_PARAM(ARGC_ONE, sigmaY);

    int32_t tMode = 0;
    GET_ENUM_PARAM(ARGC_TWO, tMode, 0, static_cast<int32_t>(TileMode::DECAL));

    JsImageFilter *jsImageFilter = nullptr;
    if (argc > ARGC_THREE) {
        GET_UNWRAP_PARAM_OR_NULL(ARGC_THREE, jsImageFilter);
    }

    std::shared_ptr<ImageFilter> imageFilter = (jsImageFilter == nullptr) ?
        nullptr : jsImageFilter->GetImageFilter();

    std::shared_ptr<ImageFilter> imgFilter = ImageFilter::CreateBlurImageFilter(sigmaX, sigmaY,
        static_cast<TileMode>(tMode), imageFilter, ImageBlurType::GAUSS);
    return JsImageFilter::Create(env, imgFilter);
}

napi_value JsImageFilter::CreateComposeImageFilter(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    napi_value argv[ARGC_TWO] = { nullptr };
    CHECK_PARAM_NUMBER_WITHOUT_OPTIONAL_PARAMS(argv, ARGC_TWO);

    JsImageFilter* jsOuter = nullptr;
    GET_UNWRAP_PARAM(ARGC_ZERO, jsOuter);

    JsImageFilter* jsInner = nullptr;
    GET_UNWRAP_PARAM(ARGC_ONE, jsInner);

    std::shared_ptr<ImageFilter> outer = jsOuter->GetImageFilter();
    if (outer == nullptr) {
        ROSEN_LOGE("JsImageFilter::CreateComposeImageFilter: Outer image filter is nullptr.");
        return nullptr;
    }
    std::shared_ptr<ImageFilter> inner = jsInner->GetImageFilter();
    if (inner == nullptr) {
        ROSEN_LOGE("JsImageFilter::CreateComposeImageFilter: Inner image filter is nullptr.");
        return nullptr;
    }
    DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
    std::shared_ptr<ImageFilter> imageFilter = ImageFilter::CreateComposeImageFilter(outer, inner);
    if (imageFilter == nullptr) {
        ROSEN_LOGE("JsImageFilter::CreateComposeImageFilter: imageFilter is nullptr.");
        return nullptr;
    }
    return JsImageFilter::Create(env, imageFilter);
}

napi_value JsImageFilter::CreateFromColorFilter(napi_env env, napi_callback_info info)
{
    size_t argc = ARGC_TWO;
    napi_value argv[ARGC_TWO] = {nullptr};
    CHECK_PARAM_NUMBER_WITH_OPTIONAL_PARAMS(argv, argc, ARGC_ONE, ARGC_TWO);

    JsColorFilter *jsColorFilter = nullptr;
    GET_UNWRAP_PARAM(ARGC_ZERO, jsColorFilter);

    JsImageFilter *jsImageFilter = nullptr;
    if (argc > ARGC_ONE) {
        GET_UNWRAP_PARAM_OR_NULL(ARGC_ONE, jsImageFilter);
    }

    std::shared_ptr<ColorFilter> colorFilter = jsColorFilter->GetColorFilter();
    std::shared_ptr<ImageFilter> imageFilter = (jsImageFilter == nullptr) ?
        nullptr : jsImageFilter->GetImageFilter();

    std::shared_ptr<ImageFilter> imgFilter = ImageFilter::CreateColorFilterImageFilter(*colorFilter, imageFilter);
    return JsImageFilter::Create(env, imgFilter);
}

napi_value JsImageFilter::CreateFromBitmap(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
#ifdef ROSEN_OHOS
    size_t argc = ARGC_THREE;
    napi_value argv[ARGC_THREE] = {nullptr};
    CHECK_PARAM_NUMBER_WITH_OPTIONAL_PARAMS(argv, argc, ARGC_ONE, ARGC_THREE);

    Media::PixelMapNapi* pixelMapNapi = nullptr;
    GET_UNWRAP_PARAM(ARGC_ZERO, pixelMapNapi);

    if (pixelMapNapi->GetPixelNapiInner() == nullptr) {
        ROSEN_LOGE("JsImageFilter::CreateFromBitmap GetPixelNapiInner failed!");
        return nullptr;
    }

    Bitmap bitmap;
    if (!ExtracetDrawingBitmap(pixelMapNapi->GetPixelNapiInner(), bitmap)) {
        ROSEN_LOGE("JsImageFilter::CreateFromBitmap ExtracetDrawingBitmap failed!");
        return nullptr;
    }
    auto image = bitmap.MakeImage();
    if (image == nullptr) {
        ROSEN_LOGE("JsImageFilter::CreateFromBitmap image is nullptr!");
        return nullptr;
    }
    Drawing::Rect srcRect = Drawing::Rect(0.0f, 0.0f, bitmap.GetWidth(), bitmap.GetHeight());
    Drawing::Rect dstRect = srcRect;
    if (argc > ARGC_TWO) {
        double srcLtrb[ARGC_FOUR] = {0};
        if (!ConvertFromJsRect(env, argv[ARGC_ONE], srcLtrb, ARGC_FOUR)) {
            return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
                "Incorrect parameter0 type. The type of left, top, right and bottom must be number.");
        }
        srcRect = Drawing::Rect(srcLtrb[ARGC_ZERO], srcLtrb[ARGC_ONE], srcLtrb[ARGC_TWO], srcLtrb[ARGC_THREE]);

        double dstLtrb[ARGC_FOUR] = {0};
        if (!ConvertFromJsRect(env, argv[ARGC_TWO], dstLtrb, ARGC_FOUR)) {
            return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
                "Incorrect parameter0 type. The type of left, top, right and bottom must be number.");
        }
        dstRect = Drawing::Rect(dstLtrb[ARGC_ZERO], dstLtrb[ARGC_ONE], dstLtrb[ARGC_TWO], dstLtrb[ARGC_THREE]);
    }

    DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
    std::shared_ptr<ImageFilter> imgFilter = ImageFilter::CreateBitmapImageFilter(bitmap.MakeImage(), srcRect, dstRect);
    return JsImageFilter::Create(env, imgFilter);
#else
    return nullptr;
#endif
}

napi_value JsImageFilter::CreateFromBlend(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    napi_value argv[ARGC_THREE] = { nullptr };
    CHECK_PARAM_NUMBER_WITHOUT_OPTIONAL_PARAMS(argv, ARGC_THREE);

    int32_t blendMode = 0;
    GET_ENUM_PARAM(ARGC_ZERO, blendMode, 0, static_cast<int32_t>(BlendMode::LUMINOSITY));

    JsImageFilter* jsBackground = nullptr;
    GET_UNWRAP_PARAM_OR_NULL(ARGC_ONE, jsBackground);

    JsImageFilter* jsForeground = nullptr;
    GET_UNWRAP_PARAM_OR_NULL(ARGC_ONE, jsForeground);

    std::shared_ptr<ImageFilter> background = (jsBackground == nullptr) ? nullptr : jsBackground->GetImageFilter();
    std::shared_ptr<ImageFilter> foreground = (jsForeground == nullptr) ? nullptr : jsForeground->GetImageFilter();

    DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
    std::shared_ptr<ImageFilter> imgFilter = ImageFilter::CreateBlendImageFilter(static_cast<BlendMode>(blendMode),
        background, foreground);
    return JsImageFilter::Create(env, imgFilter);
}

napi_value JsImageFilter::CreateOffsetImageFilter(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    size_t argc = ARGC_FOUR;
    napi_value argv[ARGC_FOUR] = { nullptr };
    CHECK_PARAM_NUMBER_WITH_OPTIONAL_PARAMS(argv, argc, ARGC_TWO, ARGC_FOUR);

    double dx = 0;
    GET_DOUBLE_PARAM(ARGC_ZERO, dx);
    double dy = 0;
    GET_DOUBLE_PARAM(ARGC_ONE, dy);

    JsImageFilter* jsInput = nullptr;
    std::shared_ptr<ImageFilter> input = nullptr;
    Drawing::Rect cropRect;
    std::shared_ptr<ImageFilter> imageFilter = nullptr;
    bool hasCropRect = false;
    if (argc == ARGC_TWO) {
        imageFilter = ImageFilter::CreateOffsetImageFilter(dx, dy, input);
    }
    if (argc > ARGC_TWO) {
        napi_valuetype valueType;
        if (napi_typeof(env, argv[ARGC_TWO], &valueType) != napi_ok ||
            (valueType != napi_null && valueType != napi_object)) {
            return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
                "Incorrect parameter type for third argument. Must be null or an object.");
        }
        if (valueType == napi_object) {
            GET_UNWRAP_PARAM(ARGC_TWO, jsInput);
            if (jsInput->GetImageFilter() != nullptr) {
                input = jsInput->GetImageFilter();
            }
        }
    }
    if (argc > ARGC_THREE) {
        napi_valuetype valueType;
        if (napi_typeof(env, argv[ARGC_THREE], &valueType) != napi_ok ||
            (valueType != napi_null && valueType != napi_object)) {
            return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
                "Incorrect parameter type for fourth argument. Must be null or an object.");
        }
        if (valueType == napi_object) {
            double cropRectBounds[ARGC_FOUR] = { 0 };
            if (!ConvertFromJsRect(env, argv[ARGC_THREE], cropRectBounds, ARGC_FOUR)) {
                return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
                    "Incorrect parameter0 type. The type of left, top, right and bottom must be number.");
            }
            cropRect = Drawing::Rect(cropRectBounds[0], cropRectBounds[1], cropRectBounds[MATH_TWO],
                cropRectBounds[MATH_THREE]);
            hasCropRect = true;
        }
    }
    if (hasCropRect) {
        DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
        imageFilter = ImageFilter::CreateOffsetImageFilter(dx, dy, input, cropRect);
    } else {
        imageFilter = ImageFilter::CreateOffsetImageFilter(dx, dy, input);
    }
    if (imageFilter == nullptr) {
        ROSEN_LOGE("JsImageFilter::CreateOffsetImageFilter: imageFilter is nullptr.");
        return nullptr;
    }
    return JsImageFilter::Create(env, imageFilter);
}

napi_value JsImageFilter::CreateShaderImageFilter(napi_env env, napi_callback_info info)
{
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    size_t argc = ARGC_TWO;
    napi_value argv[ARGC_TWO] = { nullptr };
    CHECK_PARAM_NUMBER_WITH_OPTIONAL_PARAMS(argv, argc, ARGC_ONE, ARGC_TWO);

    JsShaderEffect* jsShader = nullptr;
    GET_UNWRAP_PARAM(ARGC_ZERO, jsShader);
    std::shared_ptr<ShaderEffect> shader = jsShader->GetShaderEffect();
    if (shader == nullptr) {
        ROSEN_LOGE("JsImageFilter::CreateShaderImageFilter: shader is nullptr.");
        return nullptr;
    }
    std::shared_ptr<ImageFilter> imageFilter = nullptr;
    if (argc == ARGC_ONE) {
        imageFilter = ImageFilter::CreateShaderImageFilter(shader);
    }
    Drawing::Rect cropRect;
    bool hasCropRect = false;
    if (argc > ARGC_ONE) {
        napi_valuetype valueType;
        if (napi_typeof(env, argv[ARGC_ONE], &valueType) != napi_ok ||
            (valueType != napi_null && valueType != napi_object)) {
            return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
                "Incorrect parameter type for fourth argument. Must be null or an object.");
        }
        if (valueType == napi_object) {
            double cropRectBounds[ARGC_FOUR] = { 0 };
            if (!ConvertFromJsRect(env, argv[ARGC_ONE], cropRectBounds, ARGC_FOUR)) {
                return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
                    "Incorrect parameter0 type. The type of left, top, right and bottom must be number.");
            }
            cropRect = Drawing::Rect(cropRectBounds[0], cropRectBounds[1], cropRectBounds[MATH_TWO],
                cropRectBounds[MATH_THREE]);
            hasCropRect = true;
        }
    }
    if (hasCropRect) {
        DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
        imageFilter = ImageFilter::CreateShaderImageFilter(shader, cropRect);
    } else {
        imageFilter = ImageFilter::CreateShaderImageFilter(shader);
    }
    if (imageFilter == nullptr) {
        ROSEN_LOGE("JsImageFilter::CreateShaderImageFilter: imageFilter is nullptr.");
        return nullptr;
    }
    return JsImageFilter::Create(env, imageFilter);
}

napi_value JsImageFilter::Create(napi_env env, const std::shared_ptr<ImageFilter> imageFilter)
{
    napi_value objValue = nullptr;
    napi_create_object(env, &objValue);
    if (objValue == nullptr) {
        ROSEN_LOGE("JsImageFilter::Create objValue is null!");
        return nullptr;
    }

    std::unique_ptr<JsImageFilter> jsImageFilter = std::make_unique<JsImageFilter>(imageFilter);
    napi_wrap(env, objValue, jsImageFilter.release(), JsImageFilter::Finalizer, nullptr, nullptr);

    return objValue;
}

std::shared_ptr<ImageFilter> JsImageFilter::GetImageFilter()
{
    return m_ImageFilter;
}
} // namespace Drawing
} // namespace OHOS::Rosen
