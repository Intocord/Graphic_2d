#ifndef CANVAS_SKEW1_H
#define CANVAS_SKEW1_H
#include "test_base.h"

class CanvasSkew1 : public TestBase {
public:
    CanvasSkew1() : TestBase() {}
    ~CanvasSkew1() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // CANVAS_SKEW1_H