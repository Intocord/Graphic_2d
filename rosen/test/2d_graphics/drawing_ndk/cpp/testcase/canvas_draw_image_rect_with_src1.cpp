#include "testcase/canvas_draw_image_rect_with_src1.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_bitmap.h>
#include <native_drawing/drawing_sampling_options.h>
#include "common/log_common.h"

void CanvasDrawImageRectWithSrc1::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate(); 
    OH_Drawing_PenSetColor(pen, 0xffff0000);
    OH_Drawing_PenSetWidth(pen, 10.0);
    
    OH_Drawing_Image *image = OH_Drawing_ImageCreate();
    OH_Drawing_Bitmap *bitmap = OH_Drawing_BitmapCreate();
    OH_Drawing_BitmapFormat format = {COLOR_FORMAT_BGRA_8888, ALPHA_FORMAT_OPAQUE};
    OH_Drawing_BitmapBuild(bitmap, 200, 200, &format);
    OH_Drawing_ImageBuildFromBitmap(image, bitmap);
    OH_Drawing_SamplingOptions *samplingOptions= OH_Drawing_SamplingOptionsCreate(FILTER_MODE_LINEAR, MIPMAP_MODE_NEAREST);
    OH_Drawing_Rect *src = OH_Drawing_RectCreate(0, 0, 200, 200);
    OH_Drawing_Rect *dst = OH_Drawing_RectCreate(100, 100, 200, 200);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawImageRectWithSrc(canvas, image, src, dst, samplingOptions, FAST_SRC_RECT_CONSTRAINT);
    OH_Drawing_CanvasDrawRect(canvas, src);
    OH_Drawing_CanvasDrawRect(canvas, dst);
    OH_Drawing_CanvasDetachPen(canvas);
    
    OH_Drawing_RectDestroy(src);
    OH_Drawing_RectDestroy(dst);
    OH_Drawing_ImageDestroy(image);
    OH_Drawing_BitmapDestroy(bitmap);
    OH_Drawing_SamplingOptionsDestroy(samplingOptions);
    OH_Drawing_PenDestroy(pen);
}
void CanvasDrawImageRectWithSrc1::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}