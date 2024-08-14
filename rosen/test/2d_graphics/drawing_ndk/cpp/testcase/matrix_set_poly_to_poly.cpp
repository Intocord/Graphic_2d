#include "testcase/matrix_set_poly_to_poly.h"
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include "common/log_common.h"

void MatrixSetPloyToPoly::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    int count = 4;
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_PathAddRect(path, 0, 0, 100, 100, OH_Drawing_PathDirection::PATH_DIRECTION_CW); // 100 宽高
    OH_Drawing_Matrix* matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_Point2D src[] = { { 0, 0 }, { 100, 0 }, { 0, 100 }, { 100, 100 } }; // 0, 100 坐标值
    OH_Drawing_Point2D dst[] = { { 100, 100 }, { 300, 100 }, { 100, 300 }, { 300, 300 } }; // 20, 200 坐标值
    OH_Drawing_MatrixSetPolyToPoly(matrix, src, dst, count);
    OH_Drawing_PathTransform(path, matrix);
    OH_Drawing_CanvasDrawPath(canvas, path);
    OH_Drawing_MatrixDestroy(matrix);
    OH_Drawing_PathDestroy(path);
}
void MatrixSetPloyToPoly::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}