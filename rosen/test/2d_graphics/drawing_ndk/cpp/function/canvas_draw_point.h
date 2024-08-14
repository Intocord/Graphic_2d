#ifndef CANVAS_DRAW_POINT_H
#define CANVAS_DRAW_POINT_H
#include "test_base.h"

class CanvasDrawPoint : public TestBase {
public:
    CanvasDrawPoint() : TestBase() {}
    ~CanvasDrawPoint() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // CANVAS_DRAW_POINT_H