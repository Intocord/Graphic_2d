//
// Created on 2024/7/18.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#include "sub_basic_graphics_special_performance_c_property.h"

#include <cstdint>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_region.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_text_blob.h>
#include <rawfile/raw_file.h>
#include "common/drawing_type.h"
#include "interface/sample_option_test.h"
#include "native_drawing/drawing_error_code.h"
#include "native_drawing/drawing_shadow_layer.h"
#include "native_drawing/drawing_pixel_map.h"
#include "test_common.h"
#include "hilog/log.h"
#include "common/log_common.h"
#include "performance.h"

void PerformanceCCanvasDrawVerticesOnTestPerformance(OH_Drawing_Canvas* canvas, DrawingType drawingType, int32_t testCount)
{
    DRAWING_LOGI("SubBasicGraphicsSpecialPerformanceCProperty OnTestPerformance OH_Drawing_CanvasDrawVertices");
    const int32_t itemWidth = 100;  // 256 绘图表面的宽度
    const int32_t itemHeight = 100; // 256 绘图表面的高度
    // 只能用gpu来画，用cpu会闪退
    const int32_t width = 256;  // 256 绘图表面的宽度
    const int32_t height = 256; // 256 绘图表面的高度
    if (!canvas) {
        
         DRAWING_LOGE("SubBasicGraphicsSpecialPerformanceCOpsWitch OnTestPerformance canvas ==nullptr");
        return;
    }
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    
    
    SET_PEN_AND_BRUSH_EFFECT;
    
    OH_Drawing_Font* titleFont = OH_Drawing_FontCreate();
    OH_Drawing_FontSetTextSize(titleFont, 12);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    static int func = 0;
    std::string funcTitles[] = {
        "OH_Drawing_CanvasDrawVertices",
    };
     OH_Drawing_SamplingOptions* samplingOptions = OH_Drawing_SamplingOptionsCreate(FILTER_MODE_NEAREST, MIPMAP_MODE_NEAREST);
    OH_Drawing_Image* image = OH_Drawing_ImageCreate();
    
    int32_t imageWidth = 100 *4;
    int32_t imageHeight = 100 *4;
   OH_Drawing_Image_Info imageInfo { imageWidth, imageHeight, COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_PREMUL }; // 100 用于宽高
    char* srcPixels = static_cast<char*>(malloc(imageWidth * imageHeight * 4)); // 100 4 用于像素计算
    if (srcPixels == nullptr)
        return;
    for (int i = 0; i < imageHeight * imageHeight; i++) {
        ((uint32_t *)srcPixels)[i] = 0xFF5500FF;
    }
     OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreateFromPixels(&imageInfo, srcPixels, imageWidth *4);
     ErrorCheck();
    if (!bitmap) {
        DRAWING_LOGE("SubBasicGraphicsSpecialPerformance create bitmap error");
    }
     ErrorCheck();
    OH_Drawing_ImageBuildFromBitmap(image, bitmap);
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_ShaderEffect *shaderEffect1 = OH_Drawing_ShaderEffectCreateImageShader(image, OH_Drawing_TileMode::CLAMP, OH_Drawing_TileMode::MIRROR, samplingOptions, matrix);
    
    OH_Drawing_BrushSetShaderEffect(brush, shaderEffect1);
        std::string str;
        str.append("brush");
        str.append(funcTitles[func]);
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString(str.c_str(), titleFont, TEXT_ENCODING_UTF8);
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, 300 , 600);
        OH_Drawing_TextBlobDestroy(textBlob);
        OH_Drawing_CanvasDetachPen(canvas);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
    
    OH_Drawing_FontDestroy(titleFont);
    OH_Drawing_VertexMode mode = VERTEX_MODE_TRIANGLES;
    const int32_t vertexCount = 1000;
    OH_Drawing_Point2D positions[vertexCount];
    for (int i = 0 ; i < vertexCount; i++) {
        positions[i] = {itemWidth + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX/500)), 
            itemHeight +static_cast <float> (rand()) / (static_cast <float> (RAND_MAX/500)) };
    }
    OH_Drawing_Point2D textures[vertexCount];

        for (int i = 0 ; i < vertexCount; i++) {
        textures[i] = {itemWidth + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX/500)), 
            itemHeight +static_cast <float> (rand()) / (static_cast <float> (RAND_MAX/500)) };
    }

    uint32_t colors[vertexCount];
    for (int i = 0 ; i < vertexCount; i++) {
        colors[i] = 0xFF000000 + (rand()%256)<<4 + (rand()%256) <<2 + (rand()%256);
    }
//    
     uint16_t indexs[] = {0, 1, 2,3,4};
    for (int i = 0; i < testCount; i++) {
        OH_Drawing_CanvasDrawVertices(canvas, mode, vertexCount, positions, textures, colors,
           0, indexs, OH_Drawing_BlendMode::BLEND_MODE_SRC);
        ErrorCheck();
    }
    DESTROY_EFFECT;
    OH_Drawing_ShaderEffectDestroy(shaderEffect1);
    OH_Drawing_MatrixDestroy(matrix);
    OH_Drawing_BitmapDestroy(bitmap);
    free(srcPixels);
    OH_Drawing_ImageDestroy(image);
    OH_Drawing_SamplingOptionsDestroy(samplingOptions);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_PenDestroy(pen);

    OH_Drawing_BrushDestroy(brush);
}

void PerformanceCCanvasDrawVerticesBrush::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
   PerformanceCCanvasDrawVerticesOnTestPerformance(canvas, DrawingTypeAttachBrush, testCount_);
}

void PerformanceCCanvasReadPixelsOnTestPerformance(OH_Drawing_Canvas* canvas, DrawingType drawingType, int testCount)
{
     DRAWING_LOGI("SubBasicGraphicsSpecialPerformanceCOpsWitch OnTestPerformance OH_Drawing_CanvasReadPixels");
    const int32_t itemWidth = 100;  // 256 绘图表面的宽度
    const int32_t itemHeight = 100; // 256 绘图表面的高度
    // 只能用gpu来画，用cpu会闪退
    const int32_t width = 256;  // 256 绘图表面的宽度
    const int32_t height = 256; // 256 绘图表面的高度
    if (!canvas) {
        
         DRAWING_LOGE("SubBasicGraphicsSpecialPerformanceCOpsWitch OnTestPerformance canvas ==nullptr");
        return;
    }
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    
//     RawFile* rawFile64;
//     OH_rawf
//     void *buffer;
//     size_t length = 10;
//     RawFile
//     OH_ResourceManager_ReadRawFile(rawFile64, buffer, length);
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
//     SET_PEN_AND_BRUSH_EFFECT;
    OH_Drawing_SamplingOptions* samplingOptions = OH_Drawing_SamplingOptionsCreate(FILTER_MODE_NEAREST, MIPMAP_MODE_NEAREST);
    OH_Drawing_Image* image = OH_Drawing_ImageCreate();
    //画bitmap
    
    OH_Drawing_BitmapFormat bitmapFormat { COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_PREMUL };
    int32_t imageWidth = 1920 *4;
    int32_t imageHeight = 1080 *4;
   OH_Drawing_Image_Info imageInfo { imageWidth, imageHeight, COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_PREMUL }; // 100 用于宽高
    char* srcPixels = static_cast<char*>(malloc(imageWidth * imageHeight * 4)); // 100 4 用于像素计算
    if (srcPixels == nullptr)
        return;
    for (int i = 0; i < imageHeight * imageHeight; i++) {
        ((uint32_t *)srcPixels)[i] = 0xFF5500FF;
    }
     OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreateFromPixels(&imageInfo, srcPixels, imageWidth *4);
     ErrorCheck();
    if (!bitmap) {
        DRAWING_LOGE("SubBasicGraphicsSpecialPerformance create bitmap error");
    }
    OH_Drawing_CanvasDrawBitmap(canvas, bitmap, 500, 100);
     ErrorCheck();
    OH_Drawing_ImageBuildFromBitmap(image, bitmap);
     ErrorCheck();
    OH_Drawing_Rect *imageRectSrc = OH_Drawing_RectCreate(0, 0, 100, 100);
    OH_Drawing_Rect *imageRectDst = OH_Drawing_RectCreate(itemWidth *2, itemHeight*3, itemWidth *2 + 100, itemHeight*3+100);
    OH_Drawing_Rect *imageRect = OH_Drawing_RectCreate(itemWidth *3, itemHeight*3 , itemWidth *3 + 100, itemHeight*3 + 100);
    
    OH_Drawing_Font* titleFont = OH_Drawing_FontCreate();
    OH_Drawing_FontSetTextSize(titleFont, 12);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    static int func = 0;
    std::string funcTitles[] = {
        "OH_Drawing_CanvasReadPixels"
    };
    if (drawingType == DrawingTypeAttachBoth) {
        std::string str;
        str.append("pen&&brush");
        str.append(funcTitles[func]);
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString(str.c_str(), titleFont, TEXT_ENCODING_UTF8);
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, 300 , 600);
        OH_Drawing_TextBlobDestroy(textBlob);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
        OH_Drawing_CanvasAttachPen(canvas, pen);
        
    } else if (drawingType == DrawingTypeAttachPen) {
          std::string str;
        str.append("pen");
        str.append(funcTitles[func]);
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString(str.c_str(), titleFont, TEXT_ENCODING_UTF8);
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, 300 , 600);
        OH_Drawing_TextBlobDestroy(textBlob);
        OH_Drawing_CanvasAttachPen(canvas, pen);
      
    } else if (drawingType == DrawingTypeAttachBrush) {
          std::string str;
        str.append("brush");
        str.append(funcTitles[func]);
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString(str.c_str(), titleFont, TEXT_ENCODING_UTF8);
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, 300 , 600);
        OH_Drawing_TextBlobDestroy(textBlob);
        OH_Drawing_CanvasDetachPen(canvas);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
       
    }
    OH_Drawing_FontDestroy(titleFont);
    
    bool res;
    
    char* dstPixels = static_cast<char*>(malloc(imageWidth * imageHeight * 4)); // 100 4 用于像素计算
    if (dstPixels == nullptr)
        return;
    for (int i = 0; i < testCount; i++) {
        res = OH_Drawing_CanvasReadPixels(canvas, &imageInfo, dstPixels, imageWidth * 4, 500, 100); // 100, 4 用于像素计算
        
    }
    if (!res) {
        DRAWING_LOGE("SubBasicGraphicsSpecialPerformanceCOpsWitch OH_Drawing_CanvasReadPixels failed");
    }
    OH_Drawing_Bitmap* bitmap1 = OH_Drawing_BitmapCreateFromPixels(&imageInfo, dstPixels, imageWidth * 4);
    ErrorCheck();
    OH_Drawing_CanvasDrawBitmap(canvas, bitmap1, 500, 500);
    ErrorCheck();
    OH_Drawing_BitmapDestroy(bitmap1);
     ErrorCheck();
//     DESTROY_EFFECT;
    free(dstPixels);
    OH_Drawing_RectDestroy(imageRect);
    OH_Drawing_RectDestroy(imageRectDst);
    OH_Drawing_RectDestroy(imageRectSrc);
    free(srcPixels);
    OH_Drawing_BitmapDestroy(bitmap);
    OH_Drawing_ImageDestroy(image);
    OH_Drawing_SamplingOptionsDestroy(samplingOptions);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_PenDestroy(pen);

    OH_Drawing_BrushDestroy(brush);
}

void PerformanceCCanvasReadPixels::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCCanvasReadPixelsOnTestPerformance(canvas, DrawingTypeAttachBoth,testCount_);
}

void PerformanceCCanvasReadPixelsPen::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCCanvasReadPixelsOnTestPerformance(canvas, DrawingTypeAttachPen,testCount_);
}

void PerformanceCCanvasReadPixelsBrush::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCCanvasReadPixelsOnTestPerformance(canvas, DrawingTypeAttachBrush,testCount_);
}

void PerformanceCCanvasReadPixelsToBitmapOnTestPerformance(OH_Drawing_Canvas* canvas, DrawingType drawingType, int testCount)
{
//     bitmapWidth_ = 100;
//     bitmapHeight_ = 100;
     DRAWING_LOGI("SubBasicGraphicsSpecialPerformanceCProperty OnTestPerformance OH_Drawing_CanvasReadPixelsToBitmap");
    const int32_t itemWidth = 100;  // 256 绘图表面的宽度
    const int32_t itemHeight = 100; // 256 绘图表面的高度
    // 只能用gpu来画，用cpu会闪退
    const int32_t width = 256;  // 256 绘图表面的宽度
    const int32_t height = 256; // 256 绘图表面的高度
    if (!canvas) {
        
         DRAWING_LOGE("SubBasicGraphicsSpecialPerformanceCOpsWitch OnTestPerformance canvas ==nullptr");
        return;
    }
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    SET_PEN_AND_BRUSH_EFFECT
   
    OH_Drawing_SamplingOptions* samplingOptions = OH_Drawing_SamplingOptionsCreate(FILTER_MODE_NEAREST, MIPMAP_MODE_NEAREST);
//    
    OH_Drawing_Image* image = OH_Drawing_ImageCreate();
    //画bitmap
    ErrorCheck();
    OH_Drawing_BitmapFormat bitmapFormat { COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_PREMUL };
    int32_t imageWidth = 1920*4;
    int32_t imageHeight = 1080 *4;
   OH_Drawing_Image_Info imageInfo { imageWidth, imageHeight, COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_PREMUL }; // 100 用于宽高
    char* srcPixels = static_cast<char*>(malloc(imageWidth * imageHeight * 4)); // 100 4 用于像素计算
    
    if (srcPixels == nullptr)
        return;
    for (int i = 0; i < imageWidth * imageHeight; i++) {
        ((uint32_t *)srcPixels)[i] = 0xFF00FF00;
    }
     OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreateFromPixels(&imageInfo, srcPixels, imageWidth *4);
    if (!bitmap) {
        DRAWING_LOGE("SubBasicGraphicsSpecialPerformance create bitmap error");
    }
     
    void*data = OH_Drawing_BitmapGetPixels(bitmap);
    
    OH_Drawing_ImageBuildFromBitmap(image, bitmap);
    
    OH_Drawing_Rect *imageRect = OH_Drawing_RectCreate(itemWidth *3, itemHeight*3 , itemWidth *3 + imageWidth, itemHeight*3 + imageHeight);
    
    ErrorCheck();
    OH_Drawing_Font* titleFont = OH_Drawing_FontCreate();
    OH_Drawing_FontSetTextSize(titleFont, 12);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    static int func = 0;
    std::string funcTitles[] = {
        "OH_Drawing_CanvasReadPixelsToBitmap",
    };
    if (drawingType == DrawingTypeAttachBoth) {
        std::string str;
        str.append("pen &&brush");
        str.append(funcTitles[func]);
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString(str.c_str(), titleFont, TEXT_ENCODING_UTF8);
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, 300 , 100);
        OH_Drawing_TextBlobDestroy(textBlob);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
        OH_Drawing_CanvasAttachPen(canvas, pen);
    } else if (drawingType == DrawingTypeAttachPen) {
          std::string str;
        str.append("pen");
        str.append(funcTitles[func]);
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString(str.c_str(), titleFont, TEXT_ENCODING_UTF8);
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, 300 , 100);
        OH_Drawing_TextBlobDestroy(textBlob);
        OH_Drawing_CanvasAttachPen(canvas, pen);
   
    } else if (drawingType == DrawingTypeAttachBrush) {
          std::string str;
        str.append("brush");
        str.append(funcTitles[func]);
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString(str.c_str(), titleFont, TEXT_ENCODING_UTF8);
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, 300 , 100);
        OH_Drawing_TextBlobDestroy(textBlob);
        OH_Drawing_CanvasDetachPen(canvas);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
    }
    OH_Drawing_FontDestroy(titleFont);
    
    bool res;
    
     OH_Drawing_CanvasDrawImageRect(canvas, image, imageRect, samplingOptions);
    OH_Drawing_Bitmap* bitmap1 = OH_Drawing_BitmapCreate();
    OH_Drawing_BitmapBuild(bitmap1, imageWidth, imageHeight, &bitmapFormat);
    ErrorCheck();
  
    for (int i = 0; i < testCount; i++) {
        res = OH_Drawing_CanvasReadPixelsToBitmap(canvas, bitmap1, OH_Drawing_RectGetLeft(imageRect), OH_Drawing_RectGetTop(imageRect));
    }
    if (!res) {
        DRAWING_LOGE("SubBasicGraphicsSpecialPerformanceCOpsWitch OH_Drawing_CanvasReadPixelsToBitmap faild");
    }
    DESTROY_EFFECT;
    OH_Drawing_BitmapDestroy(bitmap1);
    ErrorCheck();
    free(srcPixels);
    OH_Drawing_BitmapDestroy(bitmap);
    OH_Drawing_ImageDestroy(image);
    OH_Drawing_RectDestroy(imageRect);
    
    OH_Drawing_SamplingOptionsDestroy(samplingOptions);

    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_PenDestroy(pen);

    OH_Drawing_BrushDestroy(brush);
}

void PerformanceCCanvasReadPixelsToBitmap::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCCanvasReadPixelsToBitmapOnTestPerformance(canvas, DrawingTypeAttachBoth, testCount_);
}

void PerformanceCCanvasReadPixelsToBitmapPen::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCCanvasReadPixelsToBitmapOnTestPerformance(canvas, DrawingTypeAttachPen, testCount_);
}

void PerformanceCCanvasReadPixelsToBitmapBrush::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCCanvasReadPixelsToBitmapOnTestPerformance(canvas, DrawingTypeAttachBrush, testCount_);
}

void PerformanceCLargeImageLoadOnTestPerformance(OH_Drawing_Canvas* canvas, DrawingType drawingType, int testCount, int func)
{
    DRAWING_LOGI("PerformanceCLargeImageLoad OnTestPerformance");
    const int32_t itemWidth = 100;  // 256 绘图表面的宽度
    const int32_t itemHeight = 100; // 256 绘图表面的高度
    // 只能用gpu来画，用cpu会闪退
    const int32_t width = 256;  // 256 绘图表面的宽度
    const int32_t height = 256; // 256 绘图表面的高度
    if (!canvas) {
        DRAWING_LOGE("PerformanceCLargeImageLoad OnTestPerformance canvas ==nullptr");
        return;
    }
    OH_Drawing_CanvasClear(canvas, 0xFFFFFFFF);
    
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    SET_PEN_AND_BRUSH_EFFECT

    OH_Drawing_SamplingOptions* samplingOptions = OH_Drawing_SamplingOptionsCreate(FILTER_MODE_NEAREST, MIPMAP_MODE_NEAREST);
//    
    OH_Drawing_Image* image = OH_Drawing_ImageCreate();
    //画bitmap
     int32_t imageWidth = 1920*4;
    int32_t imageHeight = 1080 *4;
    OH_Drawing_BitmapFormat bitmapFormat { COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_PREMUL };
   OH_Drawing_Image_Info imageInfo { imageWidth, imageHeight, COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE }; // 100 用于宽高
    char* srcPixels = static_cast<char*>(malloc(imageWidth * imageHeight * 4)); // 100 4 用于像素计算
    if (srcPixels == nullptr)
        return;
    for (int i = 0; i < imageWidth * imageHeight; i++) {
        ((uint32_t *)srcPixels)[i] = 0xFF5500FF;
    }
     OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreateFromPixels(&imageInfo, srcPixels, imageWidth *4);
    if (!bitmap) {
        DRAWING_LOGE("SubBasicGraphicsSpecialPerformance create bitmap error");
    }
    OH_Drawing_CanvasDrawBitmap(canvas, bitmap, 500, 100);

    OH_Drawing_ImageBuildFromBitmap(image, bitmap);
    OH_Drawing_Rect *imageRectSrc = OH_Drawing_RectCreate(0, 0, imageWidth, imageHeight);
    OH_Drawing_Rect *imageRectDst = OH_Drawing_RectCreate(itemWidth *2, itemHeight*3, itemWidth *2 + imageWidth, itemHeight*3+imageHeight);
   
//
    OH_Drawing_Rect *imageRect = OH_Drawing_RectCreate(itemWidth *3, itemHeight*3 , itemWidth *3 + imageWidth, itemHeight*3 + imageHeight);
    
    
    OH_Drawing_Font* titleFont = OH_Drawing_FontCreate();
    OH_Drawing_FontSetTextSize(titleFont, 12);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    std::string funcTitles[] = {
        "OH_Drawing_CanvasDrawImageRectWithSrc",
        "OH_Drawing_CanvasDrawImageRect",
        "OH_Drawing_CanvasReadPixels"
    };
    if (drawingType == DrawingTypeAttachBoth) {
        std::string str;
        str.append("pen &&brush");
        str.append(funcTitles[func]);
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString(str.c_str(), titleFont, TEXT_ENCODING_UTF8);
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, 300 , 100);
        OH_Drawing_TextBlobDestroy(textBlob);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
        OH_Drawing_CanvasAttachPen(canvas, pen);

    } else if (drawingType == DrawingTypeAttachPen) {
          std::string str;
        str.append("pen");
        str.append(funcTitles[func]);
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString(str.c_str(), titleFont, TEXT_ENCODING_UTF8);
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, 300 , 100);
        OH_Drawing_TextBlobDestroy(textBlob);
        OH_Drawing_CanvasAttachPen(canvas, pen);

    } else if (drawingType == DrawingTypeAttachBrush) {
        std::string str;
        str.append("brush");
        str.append(funcTitles[func]);
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString(str.c_str(), titleFont, TEXT_ENCODING_UTF8);
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, 300 , 100);
        OH_Drawing_TextBlobDestroy(textBlob);
        OH_Drawing_CanvasDetachPen(canvas);
        OH_Drawing_CanvasAttachBrush(canvas, brush);
    }
    OH_Drawing_FontDestroy(titleFont);
    
    bool res;
    
    char* dstPixels = static_cast<char*>(malloc(imageWidth * imageHeight * 4)); // 100 4 用于像素计算
    if (dstPixels == nullptr)
        return;
    for (int i = 0; i < testCount; i++) {
        if (func == 0) {
            OH_Drawing_CanvasDrawImageRectWithSrc(canvas, image, imageRectSrc, imageRectDst,
        samplingOptions, STRICT_SRC_RECT_CONSTRAINT);
        } else if (func == 1){
            OH_Drawing_CanvasDrawImageRect(canvas, image, imageRect, samplingOptions);
        } else {
            res = OH_Drawing_CanvasReadPixels(canvas, &imageInfo, dstPixels, imageWidth * 4, 500, 100);
        }
    }
   OH_Drawing_Bitmap* bitmap1 = OH_Drawing_BitmapCreateFromPixels(&imageInfo, dstPixels, imageWidth * 4);
    OH_Drawing_CanvasDrawBitmap(canvas, bitmap1, 500, 500);
 
   OH_Drawing_BitmapDestroy(bitmap1);
    DESTROY_EFFECT;
     ErrorCheck();
    free(dstPixels);
    free(srcPixels);
    OH_Drawing_BitmapDestroy(bitmap);
    OH_Drawing_ImageDestroy(image);
    OH_Drawing_RectDestroy(imageRect);
    OH_Drawing_RectDestroy(imageRectDst);
    OH_Drawing_RectDestroy(imageRectSrc);
   
    OH_Drawing_SamplingOptionsDestroy(samplingOptions);
    
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_PenDestroy(pen);

    OH_Drawing_BrushDestroy(brush);
}

void PerformanceCCanvasLargeImageLoadDrawImageRect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCLargeImageLoadOnTestPerformance(canvas, DrawingTypeAttachBoth, testCount_, 1);
}

void PerformanceCCanvasLargeImageLoadDrawImageRectPen::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCLargeImageLoadOnTestPerformance(canvas, DrawingTypeAttachPen, testCount_, 1);
}

void PerformanceCCanvasLargeImageLoadDrawImageRectBrush::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCLargeImageLoadOnTestPerformance(canvas, DrawingTypeAttachBrush, testCount_, 1);
}

void PerformanceCCanvasLargeImageLoadDrawImageRectWithSrc::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCLargeImageLoadOnTestPerformance(canvas, DrawingTypeAttachBoth, testCount_, 0);
}

void PerformanceCCanvasLargeImageLoadDrawImageRectWithSrcPen::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCLargeImageLoadOnTestPerformance(canvas, DrawingTypeAttachPen, testCount_, 0);
}

void PerformanceCCanvasLargeImageLoadDrawImageRectWithSrcBrush::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCLargeImageLoadOnTestPerformance(canvas, DrawingTypeAttachBrush, testCount_, 0);
}

void PerformanceCCanvasLargeImageLoadReadPixels::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCLargeImageLoadOnTestPerformance(canvas, DrawingTypeAttachBoth, testCount_, 2);
}

void PerformanceCCanvasLargeImageLoadReadPixelsPen::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCLargeImageLoadOnTestPerformance(canvas, DrawingTypeAttachPen, testCount_, 2);
}

void PerformanceCCanvasLargeImageLoadReadPixelsBrush::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    PerformanceCLargeImageLoadOnTestPerformance(canvas, DrawingTypeAttachBrush, testCount_, 2);
}