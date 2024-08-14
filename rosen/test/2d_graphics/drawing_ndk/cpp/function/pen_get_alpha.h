#ifndef PEN_GET_ALPHA_H
#define PEN_GET_ALPHA_H
#include "test_base.h"

class PenGetAlpha : public TestBase {
public:
    PenGetAlpha() : TestBase() {}
    ~PenGetAlpha() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // PEN_GET_ALPHA_H