#ifndef BRUSH_GET_ALPHA_H
#define BRUSH_GET_ALPHA_H
#include "test_base.h"

class BrushGetAlpha : public TestBase {
public:
    BrushGetAlpha() : TestBase() {}
    ~BrushGetAlpha() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // BRUSH_GET_ALPHA_H