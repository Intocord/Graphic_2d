#ifndef MATRIX_SET_MATRIX_H
#define MATRIX_SET_MATRIX_H
#include "test_base.h"

class MatrixSetMatrix : public TestBase {
public:
    MatrixSetMatrix() : TestBase() {}
    ~MatrixSetMatrix() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // MATRIX_SET_MATRIX_H