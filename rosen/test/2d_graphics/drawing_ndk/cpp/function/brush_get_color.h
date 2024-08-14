#ifndef BRUSH_GET_COLOR_H
#define BRUSH_GET_COLOR_H
#include "test_base.h"

class BrushGetColor : public TestBase {
public:
    BrushGetColor() : TestBase() {}
    ~BrushGetColor() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // BRUSH_GET_COLOR_H