/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef SIMPLE_PERFORMANCE_MATRIX_TEST_H
#define SIMPLE_PERFORMANCE_MATRIX_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class SimplePerformanceMatrixReset : public TestBase {
public:
    explicit SimplePerformanceMatrixReset(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixReset";
    }
    ~SimplePerformanceMatrixReset() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixConcat : public TestBase {
public:
    explicit SimplePerformanceMatrixConcat(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixConcat";
    }
    ~SimplePerformanceMatrixConcat() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixInvert : public TestBase {
public:
    explicit SimplePerformanceMatrixInvert(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixInvert";
    }
    ~SimplePerformanceMatrixInvert() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixSetPolyToPoly : public TestBase {
public:
    explicit SimplePerformanceMatrixSetPolyToPoly(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixSetPolyToPoly";
    }
    ~SimplePerformanceMatrixSetPolyToPoly() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixPreRotate : public TestBase {
public:
    explicit SimplePerformanceMatrixPreRotate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixPreRotate";
    };
    ~SimplePerformanceMatrixPreRotate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixPostScale : public TestBase {
public:
    explicit SimplePerformanceMatrixPostScale(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixPostScale";
    };
    ~SimplePerformanceMatrixPostScale() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixPostTranslate : public TestBase {
public:
    explicit SimplePerformanceMatrixPostTranslate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixPostTranslate";
    };
    ~SimplePerformanceMatrixPostTranslate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixIsEqual : public TestBase {
public:
    explicit SimplePerformanceMatrixIsEqual(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixIsEqual";
    };
    ~SimplePerformanceMatrixIsEqual() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixCreate : public TestBase {
public:
    explicit SimplePerformanceMatrixCreate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixCreate";
    }
    ~SimplePerformanceMatrixCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixCreateRotation : public TestBase {
public:
    explicit SimplePerformanceMatrixCreateRotation(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixCreateRotation";
    }
    ~SimplePerformanceMatrixCreateRotation() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixCreateScale : public TestBase {
public:
    explicit SimplePerformanceMatrixCreateScale(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixCreateScale";
    }
    ~SimplePerformanceMatrixCreateScale() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixCreateTranslation : public TestBase {
public:
    explicit SimplePerformanceMatrixCreateTranslation(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixCreateTranslation";
    }
    ~SimplePerformanceMatrixCreateTranslation() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixSetMatrix : public TestBase {
public:
    explicit SimplePerformanceMatrixSetMatrix(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixSetMatrix";
    }
    ~SimplePerformanceMatrixSetMatrix() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixGetValue : public TestBase {
public:
    explicit SimplePerformanceMatrixGetValue(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixGetValue";
    }
    ~SimplePerformanceMatrixGetValue() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixRotate : public TestBase {
public:
    explicit SimplePerformanceMatrixRotate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixRotate";
    }
    ~SimplePerformanceMatrixRotate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixTranslate : public TestBase {
public:
    explicit SimplePerformanceMatrixTranslate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixTranslate";
    }
    ~SimplePerformanceMatrixTranslate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixScale : public TestBase {
public:
    explicit SimplePerformanceMatrixScale(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixScale";
    }
    ~SimplePerformanceMatrixScale() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixIsIdentity : public TestBase {
public:
    explicit SimplePerformanceMatrixIsIdentity(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixIsIdentity";
    }
    ~SimplePerformanceMatrixIsIdentity() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixSetRectToRect : public TestBase {
public:
    explicit SimplePerformanceMatrixSetRectToRect(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixSetRectToRect";
    }
    ~SimplePerformanceMatrixSetRectToRect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixPreScale : public TestBase {
public:
    explicit SimplePerformanceMatrixPreScale(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixPreScale";
    }
    ~SimplePerformanceMatrixPreScale() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixPreTranslate : public TestBase {
public:
    explicit SimplePerformanceMatrixPreTranslate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixPreTranslate";
    }
    ~SimplePerformanceMatrixPreTranslate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixPostRotate : public TestBase {
public:
    explicit SimplePerformanceMatrixPostRotate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixPostRotate";
    };
    ~SimplePerformanceMatrixPostRotate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixMapPoints : public TestBase {
public:
    explicit SimplePerformanceMatrixMapPoints(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixMapPoints";
    }
    ~SimplePerformanceMatrixMapPoints() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixMapRect : public TestBase {
public:
    explicit SimplePerformanceMatrixMapRect(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixMapRect";
    }
    ~SimplePerformanceMatrixMapRect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformanceMatrixGetAll : public TestBase {
public:
    explicit SimplePerformanceMatrixGetAll(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformanceMatrixGetAll";
    }
    ~SimplePerformanceMatrixGetAll() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // SIMPLE_PERFORMANCE_MATRIX_TEST_H