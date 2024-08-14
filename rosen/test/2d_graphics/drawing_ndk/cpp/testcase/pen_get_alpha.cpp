#include "testcase/pen_get_alpha.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_shader_effect.h>
#include "common/log_common.h"

void PenGetAlpha::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xffff0000);
    OH_Drawing_PenSetWidth(pen, 10);
    OH_Drawing_PenSetAlpha(pen, 255);
    DRAWING_LOGI("PenGetAlpha alpha is %{public}d", OH_Drawing_PenGetAlpha(pen));
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(400, 400, 500, 500);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_CanvasDetachPen(canvas);
    
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PenDestroy(pen);
}
void PenGetAlpha::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}