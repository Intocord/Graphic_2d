#ifndef CANVAS_CLIP_REGION_H
#define CANVAS_CLIP_REGION_H
#include "test_base.h"

class CanvasClipRegion : public TestBase {
public:
    CanvasClipRegion() : TestBase() {}
    ~CanvasClipRegion() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // CANVAS_CLIP_REGION_H