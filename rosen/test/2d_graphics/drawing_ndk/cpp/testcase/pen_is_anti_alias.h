#ifndef PEN_IS_ANTIALIAS_H
#define PEN_IS_ANTIALIAS_H
#include "test_base.h"

class PenIsAntialias : public TestBase {
public:
    PenIsAntialias() : TestBase() {}
    ~PenIsAntialias() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // PEN_IS_ANTIALIAS_H