#ifndef CANVAS_DETACH_BRUSH_ERR_H
#define CANVAS_DETACH_BRUSH_ERR_H
#include "test_base.h"

class CanvasDetachBrushErr : public TestBase {
public:
    CanvasDetachBrushErr() : TestBase() {}
    ~CanvasDetachBrushErr() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // CANVAS_DETACH_BRUSH_ERR_H