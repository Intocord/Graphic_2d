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

#include "js_shader_effect.h"
#include "matrix_napi/js_matrix.h"

#include <cstdint>
#include "image/image.h"
#include "js_drawing_utils.h"
#ifdef ROSEN_OHOS
#include "pixel_map.h"
#include "pixel_map_napi.h"
#endif
#include "sampling_options_napi/js_sampling_options.h"
#include "utils/log.h"
#include "utils/performanceCaculate.h"

namespace OHOS::Rosen {
#ifdef ROSEN_OHOS
using namespace Media;
static std::shared_ptr<Drawing::ColorSpace> ColorSpaceToDrawingColorSpace(ColorSpace colorSpace)
{
    switch (colorSpace) {
        case ColorSpace::DISPLAY_P3:
            return Drawing::ColorSpace::CreateRGB(Drawing::CMSTransferFuncType::SRGB, Drawing::CMSMatrixType::DCIP3);
        case ColorSpace::LINEAR_SRGB:
            return Drawing::ColorSpace::CreateSRGBLinear();
        case ColorSpace::SRGB:
            return Drawing::ColorSpace::CreateSRGB();
        default:
            return Drawing::ColorSpace::CreateSRGB();
    }
}

static Drawing::ColorType PixelFormatToDrawingColorType(PixelFormat pixelFormat)
{
    switch (pixelFormat) {
        case PixelFormat::RGB_565:
            return Drawing::ColorType::COLORTYPE_RGB_565;
        case PixelFormat::RGBA_8888:
            return Drawing::ColorType::COLORTYPE_RGBA_8888;
        case PixelFormat::BGRA_8888:
            return Drawing::ColorType::COLORTYPE_BGRA_8888;
        case PixelFormat::ALPHA_8:
            return Drawing::ColorType::COLORTYPE_ALPHA_8;
        case PixelFormat::RGBA_F16:
            return Drawing::ColorType::COLORTYPE_RGBA_F16;
        case PixelFormat::UNKNOWN:
        case PixelFormat::ARGB_8888:
        case PixelFormat::RGB_888:
        case PixelFormat::NV21:
        case PixelFormat::NV12:
        case PixelFormat::CMYK:
        default:
            return Drawing::ColorType::COLORTYPE_UNKNOWN;
    }
}

static Drawing::AlphaType AlphaTypeToDrawingAlphaType(AlphaType alphaType)
{
    switch (alphaType) {
        case AlphaType::IMAGE_ALPHA_TYPE_UNKNOWN:
            return Drawing::AlphaType::ALPHATYPE_UNKNOWN;
        case AlphaType::IMAGE_ALPHA_TYPE_OPAQUE:
            return Drawing::AlphaType::ALPHATYPE_OPAQUE;
        case AlphaType::IMAGE_ALPHA_TYPE_PREMUL:
            return Drawing::AlphaType::ALPHATYPE_PREMUL;
        case AlphaType::IMAGE_ALPHA_TYPE_UNPREMUL:
            return Drawing::AlphaType::ALPHATYPE_UNPREMUL;
        default:
            return Drawing::AlphaType::ALPHATYPE_UNKNOWN;
    }
}

struct PixelMapReleaseContext {
    explicit PixelMapReleaseContext(std::shared_ptr<PixelMap> pixelMap) : pixelMap_(pixelMap) {}

    ~PixelMapReleaseContext()
    {
        pixelMap_ = nullptr;
    }

private:
    std::shared_ptr<PixelMap> pixelMap_;
};

static void PixelMapReleaseProc(const void* /* pixels */, void* context)
{
    PixelMapReleaseContext* ctx = static_cast<PixelMapReleaseContext*>(context);
    if (ctx) {
        delete ctx;
        ctx = nullptr;
    }
}

std::shared_ptr<Drawing::Image> ExtractDrawingImage(std::shared_ptr<Media::PixelMap> pixelMap)
{
    if (!pixelMap) {
        ROSEN_LOGE("Drawing_napi::pixelMap fail");
        return nullptr;
    }
    ImageInfo imageInfo;
    pixelMap->GetImageInfo(imageInfo);
    Drawing::ImageInfo drawingImageInfo { imageInfo.size.width, imageInfo.size.height,
        PixelFormatToDrawingColorType(imageInfo.pixelFormat), AlphaTypeToDrawingAlphaType(imageInfo.alphaType),
        ColorSpaceToDrawingColorSpace(imageInfo.colorSpace) };
    Drawing::Pixmap imagePixmap(
        drawingImageInfo, reinterpret_cast<const void*>(pixelMap->GetPixels()), pixelMap->GetRowStride());
    PixelMapReleaseContext* releaseContext = new PixelMapReleaseContext(pixelMap);
    auto image = Drawing::Image::MakeFromRaster(imagePixmap, PixelMapReleaseProc, releaseContext);
    if (!image) {
        ROSEN_LOGE("Drawing_napi :RSPixelMapUtil::ExtractDrawingImage fail");
        delete releaseContext;
        releaseContext = nullptr;
    }
    return image;
}
#endif

namespace Drawing {
thread_local napi_ref JsShaderEffect::constructor_ = nullptr;
const std::string CLASS_NAME = "ShaderEffect";
napi_value JsShaderEffect::Init(napi_env env, napi_value exportObj)
{
    napi_property_descriptor properties[] = {
        DECLARE_NAPI_STATIC_FUNCTION("createColorShader", JsShaderEffect::CreateColorShader),
        DECLARE_NAPI_STATIC_FUNCTION("createImageShader", JsShaderEffect::CreateImageShader),
        DECLARE_NAPI_STATIC_FUNCTION("createLinearGradient", JsShaderEffect::CreateLinearGradient),
        DECLARE_NAPI_STATIC_FUNCTION("createRadialGradient", JsShaderEffect::CreateRadialGradient),
        DECLARE_NAPI_STATIC_FUNCTION("createSweepGradient", JsShaderEffect::CreateSweepGradient),
        DECLARE_NAPI_STATIC_FUNCTION("createConicalGradient", JsShaderEffect::CreateConicalGradient),
    };
    napi_value constructor = nullptr;
    napi_status status = napi_define_class(env, CLASS_NAME.c_str(), NAPI_AUTO_LENGTH, Constructor, nullptr,
                                           sizeof(properties) / sizeof(properties[0]), properties, &constructor);
    if (status != napi_ok) {
        ROSEN_LOGE("JsShaderEffect::Init failed to define shadowLayer class");
        return nullptr;
    }

    status = napi_create_reference(env, constructor, 1, &constructor_);
    if (status != napi_ok) {
        ROSEN_LOGE("JsShaderEffect::Init failed to create reference of constructor");
        return nullptr;
    }

    status = napi_set_named_property(env, exportObj, CLASS_NAME.c_str(), constructor);
    if (status != napi_ok) {
        ROSEN_LOGE("JsShaderEffect::Init failed to set constructor");
        return nullptr;
    }

    return exportObj;
}

napi_value JsShaderEffect::Constructor(napi_env env, napi_callback_info info)
{
    size_t argCount = 0;
    napi_value jsThis = nullptr;
    napi_status status = napi_get_cb_info(env, info, &argCount, nullptr, &jsThis, nullptr);
    if (status != napi_ok) {
        ROSEN_LOGE("failed to napi_get_cb_info");
        return nullptr;
    }

    auto shaderEffect = std::make_shared<ShaderEffect>();
    JsShaderEffect *jsShaderEffect = new JsShaderEffect(shaderEffect);
    status = napi_wrap(env, jsThis, jsShaderEffect, JsShaderEffect::Destructor, nullptr, nullptr);
    if (status != napi_ok) {
        delete jsShaderEffect;
        ROSEN_LOGE("failed to wrap native instance");
        return nullptr;
    }
    return jsThis;
}

void JsShaderEffect::Destructor(napi_env env, void* nativeObject, void* finalize)
{
    (void)finalize;
    if (nativeObject != nullptr) {
        JsShaderEffect* napi = reinterpret_cast<JsShaderEffect*>(nativeObject);
        delete napi;
    }
}

JsShaderEffect::~JsShaderEffect()
{
    m_shaderEffect = nullptr;
}

napi_value JsShaderEffect::CreateColorShader(napi_env env, napi_callback_info info)
{
    napi_value argv[ARGC_ONE] = {nullptr};
    CHECK_PARAM_NUMBER_WITHOUT_OPTIONAL_PARAMS(argv, ARGC_ONE);
    uint32_t color = 0;
    GET_UINT32_PARAM(ARGC_ZERO, color);

    std::shared_ptr<ShaderEffect> colorShader = ShaderEffect::CreateColorShader(color);
    return JsShaderEffect::Create(env, colorShader);
}

napi_value JsShaderEffect::CreateImageShader(napi_env env, napi_callback_info info)
{
#ifdef ROSEN_OHOS
    DRAWING_PERFORMANCE_TEST_JS_RETURN(nullptr);
    size_t argc = ARGC_FIVE;
    napi_value argv[ARGC_FIVE] = { nullptr };
    CHECK_PARAM_NUMBER_WITH_OPTIONAL_PARAMS(argv, argc, ARGC_THREE, ARGC_FIVE);

    PixelMapNapi* pixelMapNapi = nullptr;
    GET_UNWRAP_PARAM(ARGC_ZERO, pixelMapNapi);
    auto pixel = pixelMapNapi->GetPixelNapiInner();
    if (pixel == nullptr) {
        ROSEN_LOGE("JsShaderEffect::CreateImageShader pixelmap GetPixelNapiInner is nullptr");
        return nullptr;
    }
    std::shared_ptr<Drawing::Image> image = ExtractDrawingImage(pixel);
    if (image == nullptr) {
        ROSEN_LOGE("JsShaderEffect::CreateImageShader image is nullptr");
        return nullptr;
    }
    int32_t jsTileModeX = 0;
    int32_t jsTileModeY = 0;
    GET_ENUM_PARAM(ARGC_ONE, jsTileModeX, 0, static_cast<int32_t>(TileMode::DECAL));
    GET_ENUM_PARAM(ARGC_TWO, jsTileModeY, 0, static_cast<int32_t>(TileMode::DECAL));
    Drawing::Matrix* drawingMatrixPtr = nullptr;
    JsSamplingOptions* jsSamplingOptions = nullptr;
    GET_UNWRAP_PARAM(ARGC_THREE, jsSamplingOptions);
    std::shared_ptr<SamplingOptions> samplingOptions = jsSamplingOptions->GetSamplingOptions();
    if (samplingOptions == nullptr) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "Incorrect samplingOptions parameter.");
    }

    if (argc == ARGC_FOUR) {
        DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
        std::shared_ptr<ShaderEffect> imageShader =
            ShaderEffect::CreateImageShader(*image, static_cast<TileMode>(jsTileModeX),
                static_cast<TileMode>(jsTileModeY), *samplingOptions.get(), Drawing::Matrix());
        return JsShaderEffect::Create(env, imageShader);
    } else if (argc == ARGC_FIVE) {
        JsMatrix* jsMatrix = nullptr;
        GET_UNWRAP_PARAM(ARGC_FOUR, jsMatrix);
        if (jsMatrix->GetMatrix() != nullptr) {
            drawingMatrixPtr = jsMatrix->GetMatrix().get();
        }
        DRAWING_PERFORMANCE_TEST_NAP_RETURN(nullptr);
        std::shared_ptr<ShaderEffect> imageShader =
            ShaderEffect::CreateImageShader(*image, static_cast<TileMode>(jsTileModeX),
                static_cast<TileMode>(jsTileModeY), *samplingOptions.get(), *drawingMatrixPtr);
        return JsShaderEffect::Create(env, imageShader);
    } else { // argc > 5:
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM, "More than 5 parameters are not supported");
    }
#endif
    return nullptr;
}

napi_value JsShaderEffect::CreateLinearGradient(napi_env env, napi_callback_info info)
{
    size_t argc = ARGC_SIX;
    napi_value argv[ARGC_SIX] = {nullptr};
    CHECK_PARAM_NUMBER_WITH_OPTIONAL_PARAMS(argv, argc, ARGC_FOUR, ARGC_SIX);
    Drawing::Point drawingStartPoint;
    double startPoint[ARGC_TWO] = {0};
    if (!ConvertFromJsPoint(env, argv[ARGC_ZERO], startPoint, ARGC_TWO)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter0 type. The type of x, y be number.");
    }
    drawingStartPoint = Drawing::Point(startPoint[ARGC_ZERO], startPoint[ARGC_ONE]);
    Drawing::Point drawingEndPoint;
    double endPoint[ARGC_TWO] = {0};
    if (!ConvertFromJsPoint(env, argv[ARGC_ONE], endPoint, ARGC_TWO)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter1 type. The type of x, y be number.");
    }
    drawingEndPoint = Drawing::Point(endPoint[ARGC_ZERO], endPoint[ARGC_ONE]);
    napi_value arrayColors = argv[ARGC_TWO];
    uint32_t size = 0;
    napi_get_array_length(env, arrayColors, &size);
    std::vector<ColorQuad> colors;
    colors.reserve(size);
    for (uint32_t i = 0; i < size; i++) {
        napi_value element;
        napi_get_element(env, arrayColors, i, &element);
        int32_t value = 0;
        napi_get_value_int32(env, element, &value);
        colors.emplace_back(value);
    }
    int32_t jsTileMode = 0;
    GET_ENUM_PARAM(ARGC_THREE, jsTileMode, 0, static_cast<int32_t>(TileMode::DECAL));

    std::vector<scalar> pos;
    Drawing::Matrix* drawingMatrixPtr = nullptr;

    if (argc == ARGC_FOUR) {
        std::shared_ptr<ShaderEffect> linearGradient = ShaderEffect::CreateLinearGradient(drawingStartPoint,
            drawingEndPoint, colors, pos, static_cast<TileMode>(jsTileMode), drawingMatrixPtr);
        return JsShaderEffect::Create(env, linearGradient);
    }
    napi_valuetype valueType = napi_undefined;
    if (napi_typeof(env, argv[ARGC_FOUR], &valueType) != napi_ok ||
        (valueType != napi_null && valueType != napi_object)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect CreateLinearGradient parameter4 type.");
    }
    if (valueType != napi_null) {
        napi_value arrayPos = argv[ARGC_FOUR];
        napi_get_array_length(env, arrayPos, &size);
        pos.reserve(size);
        for (uint32_t i = 0; i < size; i++) {
            napi_value element;
            napi_get_element(env, arrayPos, i, &element);
            double value = 0;
            napi_get_value_double(env, element, &value);
            pos.emplace_back(value);
        }
    }
    if (argc == ARGC_FIVE) {
        std::shared_ptr<ShaderEffect> linearGradient = ShaderEffect::CreateLinearGradient(drawingStartPoint,
            drawingEndPoint, colors, pos, static_cast<TileMode>(jsTileMode), drawingMatrixPtr);
        return JsShaderEffect::Create(env, linearGradient);
    }

    if (napi_typeof(env, argv[ARGC_FIVE], &valueType) != napi_ok ||
        (valueType != napi_null && valueType != napi_object)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect CreateLinearGradient parameter5 type.");
    }
    if (valueType == napi_object) {
        JsMatrix* jsMatrix = nullptr;
        GET_UNWRAP_PARAM(ARGC_FIVE, jsMatrix);
        if (jsMatrix->GetMatrix() != nullptr) {
            drawingMatrixPtr = jsMatrix->GetMatrix().get();
        }
    }

    std::shared_ptr<ShaderEffect> linearGradient = ShaderEffect::CreateLinearGradient(drawingStartPoint,
        drawingEndPoint, colors, pos, static_cast<TileMode>(jsTileMode), drawingMatrixPtr);
    return JsShaderEffect::Create(env, linearGradient);
}

napi_value JsShaderEffect::CreateRadialGradient(napi_env env, napi_callback_info info)
{
    size_t argc = ARGC_SIX;
    napi_value argv[ARGC_SIX] = {nullptr};
    CHECK_PARAM_NUMBER_WITH_OPTIONAL_PARAMS(argv, argc, ARGC_FOUR, ARGC_SIX);
    Drawing::Point drawingCenterPoint;
    double centerPoint[ARGC_TWO] = {0};
    if (!ConvertFromJsPoint(env, argv[ARGC_ZERO], centerPoint, ARGC_TWO)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter0 type. The type of x, y be number.");
    }
    drawingCenterPoint = Drawing::Point(centerPoint[ARGC_ZERO], centerPoint[ARGC_ONE]);

    double radius = 0.0;
    GET_DOUBLE_PARAM(ARGC_ONE, radius);

    napi_value arrayColors = argv[ARGC_TWO];
    uint32_t size = 0;
    napi_get_array_length(env, arrayColors, &size);
    std::vector<ColorQuad> colors;
    colors.reserve(size);
    for (uint32_t i = 0; i < size; i++) {
        napi_value element;
        napi_get_element(env, arrayColors, i, &element);
        int32_t value = 0;
        napi_get_value_int32(env, element, &value);
        colors.emplace_back(value);
    }

    int32_t jsTileMode = 0;
    GET_ENUM_PARAM(ARGC_THREE, jsTileMode, 0, static_cast<int32_t>(TileMode::DECAL));

    std::vector<scalar> pos;
    Drawing::Matrix* drawingMatrixPtr = nullptr;

    if (argc == ARGC_FOUR) {
        std::shared_ptr<ShaderEffect> radialGradient = ShaderEffect::CreateRadialGradient(drawingCenterPoint,
            radius, colors, pos, static_cast<TileMode>(jsTileMode), drawingMatrixPtr);
        return JsShaderEffect::Create(env, radialGradient);
    }
    napi_valuetype valueType = napi_undefined;
    if (napi_typeof(env, argv[ARGC_FOUR], &valueType) != napi_ok ||
        (valueType != napi_null && valueType != napi_object)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect CreateRadialGradient parameter4 type.");
    }
    if (valueType != napi_null) {
        napi_value arrayPos = argv[ARGC_FOUR];
        napi_get_array_length(env, arrayPos, &size);
        pos.reserve(size);
        for (uint32_t i = 0; i < size; i++) {
            napi_value element;
            napi_get_element(env, arrayPos, i, &element);
            double value = 0;
            napi_get_value_double(env, element, &value);
            pos.emplace_back(value);
        }
    }
    if (argc == ARGC_FIVE) {
        std::shared_ptr<ShaderEffect> radialGradient = ShaderEffect::CreateRadialGradient(drawingCenterPoint,
            radius, colors, pos, static_cast<TileMode>(jsTileMode), drawingMatrixPtr);
        return JsShaderEffect::Create(env, radialGradient);
    }

    if (napi_typeof(env, argv[ARGC_FIVE], &valueType) != napi_ok ||
        (valueType != napi_null && valueType != napi_object)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect CreateRadialGradient parameter5 type.");
    }
    if (valueType == napi_object) {
        JsMatrix* jsMatrix = nullptr;
        GET_UNWRAP_PARAM(ARGC_FIVE, jsMatrix);
        if (jsMatrix->GetMatrix() != nullptr) {
            drawingMatrixPtr = jsMatrix->GetMatrix().get();
        }
    }

    std::shared_ptr<ShaderEffect> radialGradient = ShaderEffect::CreateRadialGradient(drawingCenterPoint,
        radius, colors, pos, static_cast<TileMode>(jsTileMode), drawingMatrixPtr);
    return JsShaderEffect::Create(env, radialGradient);
}

napi_value JsShaderEffect::CreateSweepGradient(napi_env env, napi_callback_info info)
{
    size_t argc = ARGC_SEVEN;
    napi_value argv[ARGC_SEVEN] = {nullptr};
    CHECK_PARAM_NUMBER_WITH_OPTIONAL_PARAMS(argv, argc, ARGC_FIVE, ARGC_SEVEN);

    Drawing::Point drawingCenterPoint;
    double centerPoint[ARGC_TWO] = {0};
    if (!ConvertFromJsPoint(env, argv[ARGC_ZERO], centerPoint, ARGC_TWO)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter0 type. The type of x, y be number.");
    }
    drawingCenterPoint = Drawing::Point(centerPoint[ARGC_ZERO], centerPoint[ARGC_ONE]);

    napi_value arrayColors = argv[ARGC_ONE];
    uint32_t size = 0;
    napi_get_array_length(env, arrayColors, &size);
    std::vector<ColorQuad> colors;
    colors.reserve(size);
    for (uint32_t i = 0; i < size; i++) {
        napi_value element;
        napi_get_element(env, arrayColors, i, &element);
        int32_t value = 0;
        napi_get_value_int32(env, element, &value);
        colors.emplace_back(value);
    }

    int32_t jsTileMode = 0;
    GET_ENUM_PARAM(ARGC_TWO, jsTileMode, 0, static_cast<int32_t>(TileMode::DECAL));
    double startAngle = 0.0;
    GET_DOUBLE_PARAM(ARGC_THREE, startAngle);
    double endAngle = 0.0;
    GET_DOUBLE_PARAM(ARGC_FOUR, endAngle);
    std::vector<scalar> pos;
    Drawing::Matrix* drawingMatrixPtr = nullptr;

    if (argc == ARGC_FIVE) {
        std::shared_ptr<ShaderEffect> sweepGradient = ShaderEffect::CreateSweepGradient(drawingCenterPoint,
            colors, pos, static_cast<TileMode>(jsTileMode), startAngle, endAngle, drawingMatrixPtr);
        return JsShaderEffect::Create(env, sweepGradient);
    }
    napi_valuetype valueType = napi_undefined;
    if (napi_typeof(env, argv[ARGC_FIVE], &valueType) != napi_ok ||
        (valueType != napi_null && valueType != napi_object)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect CreateRadialGradient parameter5 type.");
    }
    if (valueType != napi_null) {
        napi_value arrayPos = argv[ARGC_FIVE];
        napi_get_array_length(env, arrayPos, &size);
        pos.reserve(size);
        for (uint32_t i = 0; i < size; i++) {
            napi_value element;
            napi_get_element(env, arrayPos, i, &element);
            double value = 0;
            napi_get_value_double(env, element, &value);
            pos.emplace_back(value);
        }
    }
    if (argc == ARGC_SIX) {
        std::shared_ptr<ShaderEffect> sweepGradient = ShaderEffect::CreateSweepGradient(drawingCenterPoint,
            colors, pos, static_cast<TileMode>(jsTileMode), startAngle, endAngle, drawingMatrixPtr);
        return JsShaderEffect::Create(env, sweepGradient);
    }

    if (napi_typeof(env, argv[ARGC_SIX], &valueType) != napi_ok ||
        (valueType != napi_null && valueType != napi_object)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect CreateRadialGradient parameter6 type.");
    }
    if (valueType == napi_object) {
        JsMatrix* jsMatrix = nullptr;
        GET_UNWRAP_PARAM(ARGC_SIX, jsMatrix);
        if (jsMatrix->GetMatrix() != nullptr) {
            drawingMatrixPtr = jsMatrix->GetMatrix().get();
        }
    }
    std::shared_ptr<ShaderEffect> sweepGradient = ShaderEffect::CreateSweepGradient(drawingCenterPoint,
        colors, pos, static_cast<TileMode>(jsTileMode), startAngle, endAngle, drawingMatrixPtr);
    return JsShaderEffect::Create(env, sweepGradient);
}

napi_value JsShaderEffect::CreateConicalGradient(napi_env env, napi_callback_info info)
{
    size_t argc = ARGC_EIGHT;
    napi_value argv[ARGC_EIGHT] = {nullptr};
    CHECK_PARAM_NUMBER_WITH_OPTIONAL_PARAMS(argv, argc, ARGC_SIX, ARGC_EIGHT);

    Drawing::Point drawingStartPoint;
    double startPoint[ARGC_TWO] = {0};
    if (!ConvertFromJsPoint(env, argv[ARGC_ZERO], startPoint, ARGC_TWO)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter0 type. The type of x, y be number.");
    }
    drawingStartPoint = Drawing::Point(startPoint[ARGC_ZERO], startPoint[ARGC_ONE]);

    double startRadius = 0.0;
    GET_DOUBLE_PARAM(ARGC_ONE, startRadius);

    Drawing::Point drawingEndPoint;
    double endPoint[ARGC_TWO] = {0};
    if (!ConvertFromJsPoint(env, argv[ARGC_TWO], endPoint, ARGC_TWO)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect parameter2 type. The type of x, y be number.");
    }
    drawingEndPoint = Drawing::Point(endPoint[ARGC_ZERO], endPoint[ARGC_ONE]);
    double endRadius = 0.0;
    GET_DOUBLE_PARAM(ARGC_THREE, endRadius);

    napi_value arrayColors = argv[ARGC_FOUR];
    uint32_t size = 0;
    napi_get_array_length(env, arrayColors, &size);
    std::vector<ColorQuad> colors;
    colors.reserve(size);
    for (uint32_t i = 0; i < size; i++) {
        napi_value element;
        napi_get_element(env, arrayColors, i, &element);
        int32_t value = 0;
        napi_get_value_int32(env, element, &value);
        colors.emplace_back(value);
    }

    int32_t jsTileMode = 0;
    GET_ENUM_PARAM(ARGC_FIVE, jsTileMode, 0, static_cast<int32_t>(TileMode::DECAL));
    std::vector<scalar> pos;
    Drawing::Matrix* drawingMatrixPtr = nullptr;

    if (argc == ARGC_SIX) {
        std::shared_ptr<ShaderEffect> twoPointConicalGradient = ShaderEffect::CreateTwoPointConical(drawingStartPoint,
            startRadius, drawingEndPoint, endRadius, colors, pos, static_cast<TileMode>(jsTileMode), drawingMatrixPtr);
        return JsShaderEffect::Create(env, twoPointConicalGradient);
    }
    napi_valuetype valueType = napi_undefined;
    if (napi_typeof(env, argv[ARGC_SIX], &valueType) != napi_ok ||
        (valueType != napi_null && valueType != napi_object)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect CreateConicalGradient parameter6 type.");
    }
    if (valueType != napi_null) {
        napi_value arrayPos = argv[ARGC_SIX];
        napi_get_array_length(env, arrayPos, &size);
        pos.reserve(size);
        for (uint32_t i = 0; i < size; i++) {
            napi_value element;
            napi_get_element(env, arrayPos, i, &element);
            double value = 0;
            napi_get_value_double(env, element, &value);
            pos.emplace_back(value);
        }
    }
    if (argc == ARGC_SEVEN) {
        std::shared_ptr<ShaderEffect> twoPointConicalGradient = ShaderEffect::CreateTwoPointConical(
            drawingStartPoint, startRadius, drawingEndPoint, endRadius, colors, pos,
            static_cast<TileMode>(jsTileMode), drawingMatrixPtr);
        return JsShaderEffect::Create(env, twoPointConicalGradient);
    }

    if (napi_typeof(env, argv[ARGC_SEVEN], &valueType) != napi_ok ||
        (valueType != napi_null && valueType != napi_object)) {
        return NapiThrowError(env, DrawingErrorCode::ERROR_INVALID_PARAM,
            "Incorrect CreateConicalGradient parameter7 type.");
    }
    if (valueType == napi_object) {
        JsMatrix* jsMatrix = nullptr;
        GET_UNWRAP_PARAM(ARGC_SEVEN, jsMatrix);
        if (jsMatrix->GetMatrix() != nullptr) {
            drawingMatrixPtr = jsMatrix->GetMatrix().get();
        }
    }

    std::shared_ptr<ShaderEffect> twoPointConicalGradient = ShaderEffect::CreateTwoPointConical(
        drawingStartPoint, startRadius, drawingEndPoint, endRadius, colors, pos,
        static_cast<TileMode>(jsTileMode), drawingMatrixPtr);
    return JsShaderEffect::Create(env, twoPointConicalGradient);
}

napi_value JsShaderEffect::Create(napi_env env, const std::shared_ptr<ShaderEffect> gradient)
{
    napi_value objValue = nullptr;
    napi_create_object(env, &objValue);
    if (objValue == nullptr || gradient == nullptr) {
        ROSEN_LOGE("[NAPI]Object or JsShaderEffect is null!");
        return nullptr;
    }

    std::unique_ptr<JsShaderEffect> jsShaderEffect = std::make_unique<JsShaderEffect>(gradient);
    napi_wrap(env, objValue, jsShaderEffect.release(), JsShaderEffect::Finalizer, nullptr, nullptr);

    if (objValue == nullptr) {
        ROSEN_LOGE("[NAPI]objValue is null!");
        return nullptr;
    }
    return objValue;
}

void JsShaderEffect::Finalizer(napi_env env, void* data, void* hint)
{
    std::unique_ptr<JsShaderEffect>(static_cast<JsShaderEffect*>(data));
}

std::shared_ptr<ShaderEffect> JsShaderEffect::GetShaderEffect()
{
    return m_shaderEffect;
}

} // namespace Drawing
} // namespace OHOS::Rosen
