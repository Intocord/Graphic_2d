#include "testcase/canvas_clip_round_rect1.h"
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_round_rect.h>
#include "common/log_common.h"
#include "dm/drawbitmaprect.h"

void CanvasClipRoundRect1::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush *brush = OH_Drawing_BrushCreate(); 
    OH_Drawing_BrushSetColor(brush, 0xff0000ff);
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(100, 100, 200, 200);
    OH_Drawing_RoundRect* roundrect = OH_Drawing_RoundRectCreate(rect, 20, 20);
    OH_Drawing_CanvasClipRoundRect(canvas, roundrect, DIFFERENCE, true);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRoundRect(canvas, roundrect);
    OH_Drawing_CanvasDetachBrush(canvas);
    
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RoundRectDestroy(roundrect);
    OH_Drawing_BrushDestroy(brush);
}
void CanvasClipRoundRect1::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}