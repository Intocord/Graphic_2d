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

#ifndef INTERFACE_MATRIX_TEST_H
#define INTERFACE_MATRIX_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class MatrixReset : public TestBase {
public:
    explicit MatrixReset(int type) : TestBase(type)
    {
        fileName_ = "MatrixReset";
    }
    ~MatrixReset() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixConcat : public TestBase {
public:
    explicit MatrixConcat(int type) : TestBase(type)
    {
        fileName_ = "MatrixConcat";
    }
    ~MatrixConcat() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixInvert : public TestBase {
public:
    explicit MatrixInvert(int type) : TestBase(type)
    {
        fileName_ = "MatrixInvert";
    }
    ~MatrixInvert() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixSetPolyToPoly : public TestBase {
public:
    explicit MatrixSetPolyToPoly(int type) : TestBase(type)
    {
        fileName_ = "MatrixSetPolyToPoly";
    }
    ~MatrixSetPolyToPoly() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixPreRotate : public TestBase {
public:
    explicit MatrixPreRotate(int type) : TestBase(type)
    {
        fileName_ = "MatrixPreRotate";
    };
    ~MatrixPreRotate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixPostScale : public TestBase {
public:
    explicit MatrixPostScale(int type) : TestBase(type)
    {
        fileName_ = "MatrixPostScale";
    };
    ~MatrixPostScale() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixPostTranslate : public TestBase {
public:
    explicit MatrixPostTranslate(int type) : TestBase(type)
    {
        fileName_ = "MatrixPostTranslate";
    };
    ~MatrixPostTranslate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixIsEqual : public TestBase {
public:
    explicit MatrixIsEqual(int type) : TestBase(type)
    {
        fileName_ = "MatrixIsEqual";
    };
    ~MatrixIsEqual() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixCreate : public TestBase {
public:
    explicit MatrixCreate(int type) : TestBase(type)
    {
        fileName_ = "MatrixCreate";
    }
    ~MatrixCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixCreateRotation : public TestBase {
public:
    explicit MatrixCreateRotation(int type) : TestBase(type)
    {
        fileName_ = "MatrixCreateRotation";
    }
    ~MatrixCreateRotation() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixCreateScale : public TestBase {
public:
    explicit MatrixCreateScale(int type) : TestBase(type)
    {
        fileName_ = "MatrixCreateScale";
    }
    ~MatrixCreateScale() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixCreateTranslation : public TestBase {
public:
    explicit MatrixCreateTranslation(int type) : TestBase(type)
    {
        fileName_ = "MatrixCreateTranslation";
    }
    ~MatrixCreateTranslation() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixSetMatrix : public TestBase {
public:
    explicit MatrixSetMatrix(int type) : TestBase(type)
    {
        fileName_ = "MatrixSetMatrix";
    }
    ~MatrixSetMatrix() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixGetValue : public TestBase {
public:
    explicit MatrixGetValue(int type) : TestBase(type)
    {
        fileName_ = "MatrixGetValue";
    }
    ~MatrixGetValue() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixRotate : public TestBase {
public:
    explicit MatrixRotate(int type) : TestBase(type)
    {
        fileName_ = "MatrixRotate";
    }
    ~MatrixRotate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixTranslate : public TestBase {
public:
    explicit MatrixTranslate(int type) : TestBase(type)
    {
        fileName_ = "MatrixTranslate";
    }
    ~MatrixTranslate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixScale : public TestBase {
public:
    explicit MatrixScale(int type) : TestBase(type)
    {
        fileName_ = "MatrixScale";
    }
    ~MatrixScale() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixIsIdentity : public TestBase {
public:
    explicit MatrixIsIdentity(int type) : TestBase(type)
    {
        fileName_ = "MatrixIsIdentity";
    }
    ~MatrixIsIdentity() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixSetRectToRect : public TestBase {
public:
    explicit MatrixSetRectToRect(int type) : TestBase(type)
    {
        fileName_ = "MatrixSetRectToRect";
    }
    ~MatrixSetRectToRect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixPreScale : public TestBase {
public:
    explicit MatrixPreScale(int type) : TestBase(type)
    {
        fileName_ = "MatrixPreScale";
    }
    ~MatrixPreScale() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixPreTranslate : public TestBase {
public:
    explicit MatrixPreTranslate(int type) : TestBase(type)
    {
        fileName_ = "MatrixPreTranslate";
    }
    ~MatrixPreTranslate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixPostRotate : public TestBase {
public:
    explicit MatrixPostRotate(int type) : TestBase(type)
    {
        fileName_ = "MatrixPostRotate";
    };
    ~MatrixPostRotate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixMapPoints : public TestBase {
public:
    explicit MatrixMapPoints(int type) : TestBase(type)
    {
        fileName_ = "MatrixMapPoints";
    }
    ~MatrixMapPoints() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixMapRect : public TestBase {
public:
    explicit MatrixMapRect(int type) : TestBase(type)
    {
        fileName_ = "MatrixMapRect";
    }
    ~MatrixMapRect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class MatrixGetAll : public TestBase {
public:
    explicit MatrixGetAll(int type) : TestBase(type)
    {
        fileName_ = "MatrixGetAll";
    }
    ~MatrixGetAll() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // INTERFACE_MATRIX_TEST_H