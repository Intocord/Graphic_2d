#include "testcase/brush_set_shader_effect.h"
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_shader_effect.h>
#include "common/log_common.h"

void BrushSetShaderEffect::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetColor(brush, 0xff00ff00);
    OH_Drawing_ShaderEffect *shaderEffect = OH_Drawing_ShaderEffectCreateColorShader(0xff0000ff);
    OH_Drawing_BrushSetShaderEffect(brush, shaderEffect);
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(400, 400, 500, 500);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_CanvasDetachBrush(canvas);
    
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_BrushDestroy(brush);
}
void BrushSetShaderEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}