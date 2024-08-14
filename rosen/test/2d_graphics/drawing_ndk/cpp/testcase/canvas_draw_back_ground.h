#ifndef CANVAS_DRAW_BACK_GROUND_H
#define CANVAS_DRAW_BACK_GROUND_H
#include "test_base.h"

class CanvasDrawBackGround : public TestBase {
public:
    CanvasDrawBackGround() : TestBase() {}
    ~CanvasDrawBackGround() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // CANVAS_DRAW_BACK_GROUND_H