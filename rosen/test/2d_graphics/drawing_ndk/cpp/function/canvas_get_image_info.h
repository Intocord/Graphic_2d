#ifndef CANVAS_GET_IMAGE_INFO_H
#define CANVAS_GET_IMAGE_INFO_H
#include "test_base.h"

class CanvasGetImageInfo : public TestBase {
public:
    CanvasGetImageInfo() : TestBase() {}
    ~CanvasGetImageInfo() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // CANVAS_GET_IMAGE_INFO_H