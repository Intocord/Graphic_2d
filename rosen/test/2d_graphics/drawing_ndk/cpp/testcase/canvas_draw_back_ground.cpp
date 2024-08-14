#include "testcase/canvas_draw_back_ground.h"
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include "common/log_common.h"

void CanvasDrawBackGround::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush *brush = OH_Drawing_BrushCreate(); 
    OH_Drawing_BrushSetColor(brush, 0xff00ff00);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawBackground(canvas, brush);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_BrushDestroy(brush);
}
void CanvasDrawBackGround::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}