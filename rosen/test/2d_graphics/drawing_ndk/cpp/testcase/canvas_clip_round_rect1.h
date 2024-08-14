#ifndef CANVAS_CLIP_ROUND_RECT_H
#define CANVAS_CLIP_ROUND_RECT_H
#include "test_base.h"

class CanvasClipRoundRect1 : public TestBase {
public:
    CanvasClipRoundRect1() : TestBase() {}
    ~CanvasClipRoundRect1() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // CANVAS_CLIP_ROUND_RECT_H