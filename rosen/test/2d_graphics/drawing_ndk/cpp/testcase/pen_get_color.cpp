#include "testcase/pen_get_color.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_shader_effect.h>
#include "common/log_common.h"

void PenGetColor::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xffff0000);
    OH_Drawing_PenSetWidth(pen, 10);
    OH_Drawing_PenSetAlpha(pen, 255);
    DRAWING_LOGI("PenGetColor color is %{public}x", OH_Drawing_PenGetColor(pen));
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100, 100, 200, 200);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_CanvasDetachPen(canvas);
    
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PenDestroy(pen);
}
void PenGetColor::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}