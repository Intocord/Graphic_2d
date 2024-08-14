#ifndef FILTER_SET_COLOR_FILTER_H
#define FILTER_SET_COLOR_FILTER_H
#include "test_base.h"

class FilterSetColorFilter : public TestBase {
public:
    FilterSetColorFilter() : TestBase() {}
    ~FilterSetColorFilter() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // FILTER_SET_COLOR_FILTER_H