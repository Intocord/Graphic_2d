#ifndef BITMAP_CREATE_FROM_PIXELS1_H
#define BITMAP_CREATE_FROM_PIXELS1_H
#include "test_base.h"

class BitmapCreateFromPixels1 : public TestBase {
public:
    BitmapCreateFromPixels1() : TestBase() {}
    ~BitmapCreateFromPixels1() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // BITMAP_CREATE_FROM_PIXELS1_H