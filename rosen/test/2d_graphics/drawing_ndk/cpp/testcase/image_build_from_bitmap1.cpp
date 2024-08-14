#include "testcase/image_build_from_bitmap1.h"
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_bitmap.h>
#include <native_drawing/drawing_sampling_options.h>
#include "common/log_common.h"

void ImageBuildFromBitmap1::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Image *image = OH_Drawing_ImageCreate();
    OH_Drawing_Bitmap *bitmap = OH_Drawing_BitmapCreate();
    OH_Drawing_BitmapFormat format = {COLOR_FORMAT_BGRA_8888, ALPHA_FORMAT_OPAQUE};
    OH_Drawing_BitmapBuild(bitmap, 200, 200, &format);
    OH_Drawing_ImageBuildFromBitmap(image, bitmap);
    OH_Drawing_SamplingOptions* samplingOptions = OH_Drawing_SamplingOptionsCreate(FILTER_MODE_LINEAR, MIPMAP_MODE_NEAREST);
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, 256, 256);
    OH_Drawing_CanvasDrawImageRect(canvas, image, rect, samplingOptions);
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_ImageDestroy(image);
    OH_Drawing_BitmapDestroy(bitmap);
    OH_Drawing_SamplingOptionsDestroy(samplingOptions);
}
void ImageBuildFromBitmap1::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}