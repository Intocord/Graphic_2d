#include "testcase/pen_get_miter_limit.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_shader_effect.h>
#include "common/log_common.h"

void PenGetMiterLimit::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xff00ff00);
    OH_Drawing_PenSetWidth(pen, 10);
    OH_Drawing_PenSetMiterLimit(pen, 0.01);
    DRAWING_LOGI("PenGetMiterLimit miterlimit is %{public}f", OH_Drawing_PenGetMiterLimit(pen));
    OH_Drawing_Rect* rect1 = OH_Drawing_RectCreate(400, 400, 500, 500);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRect(canvas, rect1);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenSetMiterLimit(pen, 20);
    OH_Drawing_Rect* rect2 = OH_Drawing_RectCreate(200, 200, 300, 300);
    OH_Drawing_PenSetAntiAlias(pen, false);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRect(canvas, rect2);
    OH_Drawing_CanvasDetachPen(canvas);
    
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_RectDestroy(rect2);
    OH_Drawing_PenDestroy(pen);
}
void PenGetMiterLimit::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}