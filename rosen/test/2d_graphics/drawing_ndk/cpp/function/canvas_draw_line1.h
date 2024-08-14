#ifndef CANVAS_DRAW_LINE1_H
#define CANVAS_DRAW_LINE1_H
#include "test_base.h"

class CanvasDrawLine1 : public TestBase {
public:
    CanvasDrawLine1() : TestBase() {}
    ~CanvasDrawLine1() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // CANVAS_DRAW_LINE1_H