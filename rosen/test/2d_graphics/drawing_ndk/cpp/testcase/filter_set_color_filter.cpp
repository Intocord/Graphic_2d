#include "testcase/filter_set_color_filter.h"
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_mask_filter.h>
#include <native_drawing/drawing_rect.h>
#include "common/log_common.h"

void FilterSetColorFilter::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetColor(brush, 0xff00ff00);
    OH_Drawing_Filter *filter = OH_Drawing_FilterCreate();
    OH_Drawing_ColorFilter *colorFilter = OH_Drawing_ColorFilterCreateBlendMode(0xffffeeee, OH_Drawing_BlendMode::BLEND_MODE_COLOR);
    OH_Drawing_FilterSetColorFilter(filter, colorFilter);
    OH_Drawing_BrushSetFilter(brush, filter);
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(100, 100, 200, 200);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_CanvasDetachBrush(canvas);
    
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_BrushDestroy(brush);
}

void FilterSetColorFilter::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}