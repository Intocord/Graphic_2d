#ifndef PEN_SET_SHADER_EFFECT_H
#define PEN_SET_SHADER_EFFECT_H
#include "test_base.h"

class PenSetShaderEffect : public TestBase {
public:
    PenSetShaderEffect() : TestBase() {}
    ~PenSetShaderEffect() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // PEN_SET_SHADER_EFFECT_H