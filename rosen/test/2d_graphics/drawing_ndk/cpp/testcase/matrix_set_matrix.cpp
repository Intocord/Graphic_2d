#include "testcase/matrix_set_matrix.h"
#include <native_drawing/drawing_matrix.h>
#include "common/log_common.h"

void MatrixSetMatrix::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Matrix *matrix = OH_Drawing_MatrixCreate();
    OH_Drawing_MatrixSetMatrix(matrix, 1, 2, 3, 4, 5, 6, 7, 8, 9);
    for (int i = 0; i < 9; i++) {
        DRAWING_LOGI("MatrixSetMatrix Each parameter sequentially = %{public}f\n", OH_Drawing_MatrixGetValue(matrix, i));
    }
}
void MatrixSetMatrix::OnTestPerformance(OH_Drawing_Canvas* canvas)
{
    
}