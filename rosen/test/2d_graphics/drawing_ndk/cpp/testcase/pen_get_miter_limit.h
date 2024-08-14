#ifndef PEN_GET_MITER_LIMIT_H
#define PEN_GET_MITER_LIMIT_H
#include "test_base.h"

class PenGetMiterLimit : public TestBase {
public:
    PenGetMiterLimit() : TestBase() {}
    ~PenGetMiterLimit() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // PEN_GET_MITER_LIMIT_H