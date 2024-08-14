#ifndef CANVAS_RESET_MATRIX1_H
#define CANVAS_RESET_MATRIX1_H
#include "test_base.h"

class CanvasResetMatrix1 : public TestBase {
public:
    CanvasResetMatrix1() : TestBase() {}
    ~CanvasResetMatrix1() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // CANVAS_RESET_MATRIX1_H