#ifndef CANVAS_DRAW_OVAL1_H
#define CANVAS_DRAW_OVAL1_H
#include "test_base.h"

class CanvasDrawOval1 : public TestBase {
public:
    CanvasDrawOval1() : TestBase() {}
    ~CanvasDrawOval1() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // CANVAS_DRAW_OVAL1_H