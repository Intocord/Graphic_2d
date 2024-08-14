#include "testcase/canvas_draw_points1.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_point.h>
#include "common/log_common.h"

void CanvasDrawPoints1::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Pen *pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetColor(pen, 0xff0000ff);
    OH_Drawing_PenSetWidth(pen, 10.0);
    OH_Drawing_Point2D points[2]; // 2 点个数
    points[0].x = 50;
    points[0].y = 50;
    points[1].x = 100;
    points[1].y = 100;
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawPoints(canvas, OH_Drawing_PointMode::POINT_MODE_POINTS, 2, points); // 2 点个数
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
}
void CanvasDrawPoints1::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}