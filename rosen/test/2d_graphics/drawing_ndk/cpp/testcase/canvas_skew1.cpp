#include "testcase/canvas_skew1.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include "common/log_common.h"

void CanvasSkew1::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_CanvasSkew(canvas, 0.5, 0);
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100, 100, 400, 400); // 0, 0, 100, 100 创建矩形
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_RectDestroy(rect);
}

void CanvasSkew1::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}