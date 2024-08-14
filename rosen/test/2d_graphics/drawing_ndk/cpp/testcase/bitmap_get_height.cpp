#include "testcase/bitmap_get_height.h"
#include <native_drawing/drawing_rect.h>
#include "common/log_common.h"

void BitmapGetHeight::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    int32_t w = 256;
    int32_t h = 256;
    OH_Drawing_Bitmap* bitmap = OH_Drawing_BitmapCreate();
    void* pixels = OH_Drawing_BitmapGetPixels(bitmap);
    OH_Drawing_Image_Info imageInfo = { w, h, COLOR_FORMAT_ARGB_4444, ALPHA_FORMAT_OPAQUE };
    OH_Drawing_BitmapFormat cFormat = { COLOR_FORMAT_ARGB_4444, ALPHA_FORMAT_OPAQUE };
    OH_Drawing_BitmapBuild(bitmap, w, h, &cFormat);
    OH_Drawing_Bitmap* cPixels = 0;
    cPixels = OH_Drawing_BitmapCreateFromPixels(&imageInfo, pixels, w);
    OH_Drawing_CanvasBind(canvas, cPixels);  // 将画布与bitmap绑定
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, w, h);
    OH_Drawing_CanvasDrawOval(canvas, rect); // 画一个椭圆
    DRAWING_LOGI("BitmapGetHeight height is %{public}d", OH_Drawing_BitmapGetHeight(bitmap));
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_BitmapDestroy(cPixels);
    OH_Drawing_BitmapDestroy(bitmap);
}

void BitmapGetHeight::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}