#ifndef BRUSH_SET_SHADER_EFFECT_H
#define BRUSH_SET_SHADER_EFFECT_H
#include "test_base.h"

class BrushSetShaderEffect : public TestBase {
public:
    BrushSetShaderEffect() : TestBase() {}
    ~BrushSetShaderEffect() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // BRUSH_SET_SHADER_EFFECT_H