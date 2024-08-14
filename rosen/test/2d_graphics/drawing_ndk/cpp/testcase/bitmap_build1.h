#ifndef BITMAP_BUILD1_H
#define BITMAP_BUILD1_H
#include "test_base.h"

class BitmapBuild1 : public TestBase {
public:
    BitmapBuild1() : TestBase() {}
    ~BitmapBuild1() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // BITMAP_BUILD1_H