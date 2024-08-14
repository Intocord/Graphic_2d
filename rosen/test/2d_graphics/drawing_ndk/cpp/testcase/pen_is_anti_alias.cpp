#include "testcase/pen_is_anti_alias.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include "common/log_common.h"

void PenIsAntialias::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xff00ff00);
    OH_Drawing_PenSetWidth(pen, 10);
    OH_Drawing_PenSetAntiAlias(pen, true);
    DRAWING_LOGI("PenIsAntiAlias antialias1 is %{public}d", OH_Drawing_PenIsAntiAlias(pen));
    OH_Drawing_Rect* rect1 = OH_Drawing_RectCreate(400, 400, 500, 500);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRect(canvas, rect1);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenSetAntiAlias(pen, false);
    DRAWING_LOGI("PenIsAntiAlias antialias2 is %{public}d", OH_Drawing_PenIsAntiAlias(pen));
    OH_Drawing_Rect* rect2 = OH_Drawing_RectCreate(200, 200, 300, 300);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRect(canvas, rect2);
    OH_Drawing_CanvasDetachPen(canvas);
    
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_RectDestroy(rect2);
    OH_Drawing_PenDestroy(pen);
}
void PenIsAntialias::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}