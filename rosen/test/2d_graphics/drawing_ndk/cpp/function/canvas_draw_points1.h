#ifndef CANVAS_DRAW_POINTS1_H
#define CANVAS_DRAW_POINTS1_H
#include "test_base.h"

class CanvasDrawPoints1 : public TestBase {
public:
    CanvasDrawPoints1() : TestBase() {}
    ~CanvasDrawPoints1() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // CANVAS_DRAW_POINTS1_H