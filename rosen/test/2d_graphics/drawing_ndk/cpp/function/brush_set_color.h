#ifndef BRUSH_SET_COLOR_H
#define BRUSH_SET_COLOR_H
#include "test_base.h"

class BrushSetColor : public TestBase {
public:
    BrushSetColor() : TestBase() {}
    ~BrushSetColor() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // BRUSH_SET_COLOR_H