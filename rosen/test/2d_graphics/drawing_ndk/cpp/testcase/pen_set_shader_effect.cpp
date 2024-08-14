#include "testcase/pen_set_shader_effect.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_shader_effect.h>
#include "common/log_common.h"

void PenSetShaderEffect::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xff00ff00);
    OH_Drawing_PenSetWidth(pen, 10);
    OH_Drawing_ShaderEffect *shaderEffect = OH_Drawing_ShaderEffectCreateColorShader(0xff0000ff);
    OH_Drawing_PenSetShaderEffect(pen, shaderEffect);
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(400, 400, 500, 500);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRect(canvas, rect);
    OH_Drawing_CanvasDetachPen(canvas);
    
    OH_Drawing_RectDestroy(rect);
    OH_Drawing_PenDestroy(pen);
}
void PenSetShaderEffect::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}