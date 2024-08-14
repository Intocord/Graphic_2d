#ifndef PEN_GET_COLOR_H
#define PEN_GET_COLOR_H
#include "test_base.h"

class PenGetColor : public TestBase {
public:
    PenGetColor() : TestBase() {}
    ~PenGetColor() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // PEN_GET_COLOR_H