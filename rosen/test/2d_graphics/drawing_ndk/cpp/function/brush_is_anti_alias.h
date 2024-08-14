#ifndef BRUSH_IS_ANTI_ALIAS_H
#define BRUSH_IS_ANTI_ALIAS_H
#include "test_base.h"

class BrushIsAntiAlias : public TestBase {
public:
    BrushIsAntiAlias() : TestBase() {}
    ~BrushIsAntiAlias() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // BRUSH_IS_ANTI_ALIAS_H