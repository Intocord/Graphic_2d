#include "testcase/canvas_draw_line1.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_canvas.h>
#include "common/log_common.h"

void CanvasDrawLine1::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate(); 
    OH_Drawing_PenSetColor(pen, 0xff0000ff);
    OH_Drawing_PenSetWidth(pen, 10.0);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawLine(canvas, 0, 0, 200, 200);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    
}
void CanvasDrawLine1::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}