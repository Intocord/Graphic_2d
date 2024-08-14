#ifndef CANVAS_GET_SAVE_COUNT1_H
#define CANVAS_GET_SAVE_COUNT1_H
#include "test_base.h"

class CanvasGetSaveCount1 : public TestBase {
public:
    CanvasGetSaveCount1() : TestBase() {}
    ~CanvasGetSaveCount1() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // CANVAS_GET_SAVE_COUNT1_H