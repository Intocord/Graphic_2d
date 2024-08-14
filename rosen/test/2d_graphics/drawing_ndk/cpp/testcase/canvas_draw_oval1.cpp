#include "testcase/canvas_draw_oval1.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_path.h>
#include "common/log_common.h"

void CanvasDrawOval1::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(100, 100, 300, 300);
    OH_Drawing_Path *path = OH_Drawing_PathCreate();
    OH_Drawing_PathAddOval(path, rect, PATH_DIRECTION_CW);
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate(); 
    OH_Drawing_PenSetColor(pen, 0xff0000ff);
    OH_Drawing_PenSetWidth(pen, 10.0);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawOval(canvas, rect);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
}
void CanvasDrawOval1::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}