#include "testcase/canvas_detach_brush_err.h"
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include "common/log_common.h"

void CanvasDetachBrushErr::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush *brush = OH_Drawing_BrushCreate(); 
    OH_Drawing_BrushSetColor(brush, 0xff0000ff);
    OH_Drawing_Rect* rect1 = OH_Drawing_RectCreate(100, 100, 200, 200);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRect(canvas, rect1);
    OH_Drawing_Rect* rect2 = OH_Drawing_RectCreate(300, 300, 400, 400);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_CanvasDrawRect(canvas, rect2);
    
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_RectDestroy(rect2);
    OH_Drawing_BrushDestroy(brush);
}
void CanvasDetachBrushErr::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}