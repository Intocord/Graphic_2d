#include "testcase/bitmap_create_from_pixels1.h"
#include <native_drawing/drawing_rect.h>
#include "common/log_common.h"

void BitmapCreateFromPixels1::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    int32_t w = 256;
    int32_t h = 256;
    OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreate();
    void* pixels = OH_Drawing_BitmapGetPixels(bitmap);
    OH_Drawing_Image_Info imageInfo = { w, h, COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_PREMUL };
    OH_Drawing_BitmapFormat cFormat = { COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_PREMUL };
    OH_Drawing_BitmapBuild(bitmap, w, h, &cFormat);
    OH_Drawing_Bitmap* cPixels = 0;
    cPixels = OH_Drawing_BitmapCreateFromPixels(&imageInfo, pixels, w);
    OH_Drawing_CanvasBind(canvas, cPixels);  // 将画布与bitmap绑定
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, w, h);
    OH_Drawing_CanvasDrawOval(canvas, rect); // 画一个椭圆
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_BitmapDestroy(cPixels);
    OH_Drawing_BitmapDestroy(bitmap);
}

void BitmapCreateFromPixels1::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}