#ifndef CANVAS_DRAW_COLOR_H
#define CANVAS_DRAW_COLOR_H
#include "test_base.h"

class CanvasDrawColor : public TestBase {
public:
    CanvasDrawColor() : TestBase() {}
    ~CanvasDrawColor() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // CANVAS_DRAW_COLOR_H