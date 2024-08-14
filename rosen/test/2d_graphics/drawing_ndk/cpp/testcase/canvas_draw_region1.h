#ifndef CANVAS_DRAW_REGION1_H
#define CANVAS_DRAW_REGION1_H
#include "test_base.h"

class CanvasDrawRegion1 : public TestBase {
public:
    CanvasDrawRegion1() : TestBase() {}
    ~CanvasDrawRegion1() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // CANVAS_DRAW_REGION1_H