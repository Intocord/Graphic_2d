#include "testcase/canvas_reset_matrix1.h"
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_matrix.h>
#include "common/log_common.h"

void CanvasResetMatrix1::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate(); 
    OH_Drawing_PenSetColor(pen, 0xff0000ff);
    OH_Drawing_PenSetWidth(pen, 10.0);
    OH_Drawing_Matrix *matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_MatrixPreRotate(matrix, 45, 100, 100);
    OH_Drawing_CanvasSetMatrix(canvas, matrix);
    OH_Drawing_Rect *rect1 = OH_Drawing_RectCreate(100, 100, 200, 200);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawRect(canvas, rect1);
    OH_Drawing_CanvasResetMatrix(canvas);
    OH_Drawing_Rect *rect2 = OH_Drawing_RectCreate(200, 100, 300, 200);
    OH_Drawing_CanvasDrawRect(canvas, rect2);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_MatrixDestroy(matrix);
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_RectDestroy(rect2);
    OH_Drawing_PenDestroy(pen);
}

void CanvasResetMatrix1::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}