#ifndef CANVAS_DRAW_IMAGE_RECT_WITH_SRC1_H
#define CANVAS_DRAW_IMAGE_RECT_WITH_SRC1_H
#include "test_base.h"

class CanvasDrawImageRectWithSrc1 : public TestBase {
public:
    CanvasDrawImageRectWithSrc1() : TestBase() {}
    ~CanvasDrawImageRectWithSrc1() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // CANVAS_DRAW_IMAGE_RECT_WITH_SRC1_H