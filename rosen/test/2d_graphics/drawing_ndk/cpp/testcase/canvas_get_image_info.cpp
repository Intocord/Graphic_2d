#include "testcase/canvas_get_image_info.h"
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include "common/log_common.h"

void CanvasGetImageInfo::OnTestFunction(OH_Drawing_Canvas* canvas)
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
    OH_Drawing_Image_Info canvasImageInfo;
    OH_Drawing_CanvasGetImageInfo(canvas, &canvasImageInfo);
    DRAWING_LOGI("CanvasGetImageInfo width is %{public}d", canvasImageInfo.width);
    DRAWING_LOGI("CanvasGetImageInfo height is %{public}d", canvasImageInfo.height);
    DRAWING_LOGI("CanvasGetImageInfo colorType is %{public}d", canvasImageInfo.colorType);
    DRAWING_LOGI("CanvasGetImageInfo alphaType is %{public}d", canvasImageInfo.alphaType);
    OH_Drawing_BitmapDestroy(cPixels);
    OH_Drawing_BitmapDestroy(bitmap);
}

void CanvasGetImageInfo::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}