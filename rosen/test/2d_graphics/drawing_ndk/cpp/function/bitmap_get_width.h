#ifndef BITMAP_GET_WIDTH_H
#define BITMAP_GET_WIDTH_H
#include "test_base.h"

class BitmapGetWidth : public TestBase {
public:
    BitmapGetWidth() : TestBase() {}
    ~BitmapGetWidth() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // BITMAP_GET_WIDTH_H