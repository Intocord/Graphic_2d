#ifndef COLOR_SET_ARGB_H
#define COLOR_SET_ARGB_H
#include "test_base.h"

class ColorSetArgb : public TestBase {
public:
    ColorSetArgb() : TestBase() {}
    ~ColorSetArgb() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // COLOR_SET_ARGB_H