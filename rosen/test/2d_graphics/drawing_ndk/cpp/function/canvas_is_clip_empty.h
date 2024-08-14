#ifndef CANVAS_IS_CLIP_EMPTY_H
#define CANVAS_IS_CLIP_EMPTY_H
#include "test_base.h"

class CanvasIsClipEmpty : public TestBase {
public:
    CanvasIsClipEmpty() : TestBase() {}
    ~CanvasIsClipEmpty() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // CANVAS_IS_CLIP_EMPTY_H