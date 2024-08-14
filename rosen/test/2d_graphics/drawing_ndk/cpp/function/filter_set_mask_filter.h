#ifndef FILTER_SET_MASK_FILTER_H
#define FILTER_SET_MASK_FILTER_H
#include "test_base.h"

class FilterSetMaskFilter : public TestBase {
public:
    FilterSetMaskFilter() : TestBase() {}
    ~FilterSetMaskFilter() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // FILTER_SET_MASK_FILTER_H