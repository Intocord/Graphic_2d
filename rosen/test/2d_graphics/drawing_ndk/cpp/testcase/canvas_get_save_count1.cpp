#include "testcase/canvas_get_save_count1.h"
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include "common/log_common.h"

void CanvasGetSaveCount1::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetColor(brush, 0xff00ff00);
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(400, 400, 500, 500);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_CanvasSave(canvas);
    OH_Drawing_CanvasTranslate(canvas, 10, 10);
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_CanvasSave(canvas);
    DRAWING_LOGI("CanvasGetSaveCount1 count is %{public}d", OH_Drawing_CanvasGetSaveCount(canvas));
    
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_BrushDestroy(brush);
}

void CanvasGetSaveCount1::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}