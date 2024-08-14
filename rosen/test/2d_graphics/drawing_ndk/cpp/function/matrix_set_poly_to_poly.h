#ifndef MATRIX_SET_POLY_TO_POLY_H
#define MATRIX_SET_POLY_TO_POLY_H
#include "test_base.h"

class MatrixSetPloyToPoly : public TestBase {
public:
    MatrixSetPloyToPoly() : TestBase() {}
    ~MatrixSetPloyToPoly() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // MATRIX_SET_POLY_TO_POLY_H