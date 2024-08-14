#include "testcase/canvas_detach_pen_err.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include "common/log_common.h"

void CanvasDetachPenErr::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate(); 
    OH_Drawing_PenSetColor(pen, 0xff0000ff);
    OH_Drawing_PenSetWidth(pen, 10.0);
    OH_Drawing_Rect* rect1 = OH_Drawing_RectCreate(100, 100, 200, 200);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRect(canvas, rect1);
    OH_Drawing_Rect* rect2 = OH_Drawing_RectCreate(300, 300, 400, 400);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_CanvasDrawRect(canvas, rect2);
    
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_RectDestroy(rect2);
    OH_Drawing_PenDestroy(pen);
}
void CanvasDetachPenErr::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}