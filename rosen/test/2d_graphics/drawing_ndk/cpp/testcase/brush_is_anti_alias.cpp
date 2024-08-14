#include "testcase/brush_is_anti_alias.h"
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include "common/log_common.h"

void BrushIsAntiAlias::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetColor(brush, 0xff00ff00);
    OH_Drawing_BrushSetAntiAlias(brush, true);
    DRAWING_LOGI("BrushIsAntiAlias antialias1 is %{public}d", OH_Drawing_BrushIsAntiAlias(brush));
    OH_Drawing_Rect* rect1 = OH_Drawing_RectCreate(400, 200, 500, 300); // 400, 400, 500, 500 矩形参数
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRect(canvas, rect1);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_BrushSetAntiAlias(brush, false);
    DRAWING_LOGI("BrushIsAntiAlias antialias2 is %{public}d", OH_Drawing_BrushIsAntiAlias(brush));
    OH_Drawing_Rect* rect2 = OH_Drawing_RectCreate(200, 200, 300, 300); // 200, 200, 300, 300 矩形参数
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRect(canvas, rect2);
    OH_Drawing_CanvasDetachBrush(canvas);
    
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_RectDestroy(rect2);
    OH_Drawing_BrushDestroy(brush);
}
void BrushIsAntiAlias::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}