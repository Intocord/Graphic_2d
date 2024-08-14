#ifndef IMAGE_BUILD_FROM_BITMAP1_H
#define IMAGE_BUILD_FROM_BITMAP1_H
#include "test_base.h"

class ImageBuildFromBitmap1 : public TestBase {
public:
    ImageBuildFromBitmap1() : TestBase() {}
    ~ImageBuildFromBitmap1() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // IMAGE_BUILD_FROM_BITMAP1_H