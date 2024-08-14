#ifndef CANVAS_DRAW_VERTICES1_H
#define CANVAS_DRAW_VERTICES1_H
#include "test_base.h"

class CanvasDrawVertices1 : public TestBase {
public:
    CanvasDrawVertices1(int count) : i(count){};
    ~CanvasDrawVertices1() override {};
protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
private:
    int i = 0;
};

#endif // CANVAS_DRAW_VERTICES1_H