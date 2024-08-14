#include "testcase/canvas_clip_region.h"
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_region.h>
#include "common/log_common.h"
#include "dm/drawbitmaprect.h"

void CanvasClipRegion::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush *brush = OH_Drawing_BrushCreate(); 
    OH_Drawing_BrushSetColor(brush, 0xff0000ff);
    OH_Drawing_Rect *rect = OH_Drawing_RectCreate(100, 100, 200, 200);
    OH_Drawing_Region* region = OH_Drawing_RegionCreate();
    OH_Drawing_RegionSetRect(region, rect);
    OH_Drawing_CanvasClipRegion(canvas, region, OH_Drawing_CanvasClipOp::INTERSECT);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRegion(canvas, region);
    OH_Drawing_CanvasDetachBrush(canvas);
    
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_RegionDestroy(region);
    OH_Drawing_BrushDestroy(brush);
}
void CanvasClipRegion::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}