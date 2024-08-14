#ifndef BITMAP_GET_HEIGHT_H
#define BITMAP_GET_HEIGHT_H
#include "test_base.h"

class BitmapGetHeight : public TestBase {
public:
    BitmapGetHeight() : TestBase() {}
    ~BitmapGetHeight() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // BITMAP_GET_HEIGHT_H