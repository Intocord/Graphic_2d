#include "testcase/canvas_is_clip_empty.h"
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_round_rect.h>
#include "common/log_common.h"

void CanvasIsClipEmpty::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Rect* rect1 = OH_Drawing_RectCreate(100, 100, 200, 200);
    OH_Drawing_RoundRect *roundrect1 = OH_Drawing_RoundRectCreate(rect1, 20, 20);
    bool isClipEmpty1 = false;
    OH_Drawing_CanvasClipRoundRect(canvas, roundrect1, OH_Drawing_CanvasClipOp::DIFFERENCE, true);
    DRAWING_LOGI("CanvasIsClipEmpty isClipEmpty1 is %{public}d", OH_Drawing_CanvasIsClipEmpty(canvas, &isClipEmpty1));
    OH_Drawing_Rect* rect2 = OH_Drawing_RectCreate(400, 400, 500, 500);
    OH_Drawing_RoundRect *roundrect2 = OH_Drawing_RoundRectCreate(rect2, 20, 20);
    bool isClipEmpty2 = true;
    OH_Drawing_CanvasClipRoundRect(canvas, roundrect2, OH_Drawing_CanvasClipOp::INTERSECT, true);
    DRAWING_LOGI("CanvasIsClipEmpty isClipEmpty2 is %{public}d", OH_Drawing_CanvasIsClipEmpty(canvas, &isClipEmpty2));
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_RectDestroy(rect2);
    OH_Drawing_RoundRectDestroy(roundrect1);
    OH_Drawing_RoundRectDestroy(roundrect2);
}

void CanvasIsClipEmpty::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}