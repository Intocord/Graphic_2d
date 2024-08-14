#ifndef CANVAS_DETACH_PEN_ERR_H
#define CANVAS_DETACH_PEN_ERR_H
#include "test_base.h"

class CanvasDetachPenErr : public TestBase {
public:
    CanvasDetachPenErr() : TestBase() {}
    ~CanvasDetachPenErr() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // CANVAS_DETACH_PEN_ERR_H