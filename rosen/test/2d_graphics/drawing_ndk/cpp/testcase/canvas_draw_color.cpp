#include "testcase/canvas_draw_color.h"
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include "common/log_common.h"

void CanvasDrawColor::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_CanvasDrawColor(canvas, 0xffff0000, OH_Drawing_BlendMode::BLEND_MODE_SRC_OVER);
}
void CanvasDrawColor::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}