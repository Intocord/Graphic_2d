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

#ifndef SIMPLE_PERFORMANCE_PATH_TEST_H
#define SIMPLE_PERFORMANCE_PATH_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class SimplePerformancePathTransformWithPerspectiveClip : public TestBase {
public:
    SimplePerformancePathTransformWithPerspectiveClip(int type, bool bClip)
        : TestBase(type), applyPerspectiveClip(bClip)
    {
        fileName_ = "SimplePerformancePathTransformWithPerspectiveClip";
    }
    ~SimplePerformancePathTransformWithPerspectiveClip() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
    bool applyPerspectiveClip;
};

class SimplePerformancePathSetFillType : public TestBase {
public:
    SimplePerformancePathSetFillType(int type, OH_Drawing_PathFillType fillType) : TestBase(type), fType(fillType)
    {
        fileName_ = "SimplePerformancePathSetFillType";
    }
    ~SimplePerformancePathSetFillType() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
    OH_Drawing_PathFillType fType;
};

class SimplePerformancePathGetLength : public TestBase {
public:
    SimplePerformancePathGetLength(int type, bool bForceClosed) : TestBase(type), bClosed(bForceClosed)
    {
        fileName_ = "SimplePerformancePathGetLength";
    }
    ~SimplePerformancePathGetLength() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
    bool bClosed;
};

class SimplePerformancePathClose : public TestBase {
public:
    explicit SimplePerformancePathClose(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathClose";
    }
    ~SimplePerformancePathClose() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathOffset : public TestBase {
public:
    explicit SimplePerformancePathOffset(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathOffset";
    }
    ~SimplePerformancePathOffset() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathReset : public TestBase {
public:
    explicit SimplePerformancePathReset(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathReset";
    }
    ~SimplePerformancePathReset() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathCubicTo : public TestBase {
public:
    explicit SimplePerformancePathCubicTo(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathCubicTo";
    }
    ~SimplePerformancePathCubicTo() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathRMoveTo : public TestBase {
public:
    explicit SimplePerformancePathRMoveTo(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathRMoveTo";
    }
    ~SimplePerformancePathRMoveTo() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathRLineTo : public TestBase {
public:
    explicit SimplePerformancePathRLineTo(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathRLineTo";
    }
    ~SimplePerformancePathRLineTo() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathRQuadTo : public TestBase {
public:
    explicit SimplePerformancePathRQuadTo(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathRQuadTo";
    }
    ~SimplePerformancePathRQuadTo() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathRConicTo : public TestBase {
public:
    explicit SimplePerformancePathRConicTo(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathRConicTo";
    }
    ~SimplePerformancePathRConicTo() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathRCubicTo : public TestBase {
public:
    explicit SimplePerformancePathRCubicTo(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathRCubicTo";
    }
    ~SimplePerformancePathRCubicTo() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathAddRect : public TestBase {
public:
    explicit SimplePerformancePathAddRect(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathAddRect";
    }
    ~SimplePerformancePathAddRect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathAddRectWithInitialCorner : public TestBase {
public:
    explicit SimplePerformancePathAddRectWithInitialCorner(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathAddRectWithInitialCorner";
    }
    ~SimplePerformancePathAddRectWithInitialCorner() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathAddRoundRect : public TestBase {
public:
    explicit SimplePerformancePathAddRoundRect(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathAddRoundRect";
    }
    ~SimplePerformancePathAddRoundRect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathAddPath : public TestBase {
public:
    explicit SimplePerformancePathAddPath(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathAddPath";
    }
    ~SimplePerformancePathAddPath() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathAddPathWithMode : public TestBase {
public:
    SimplePerformancePathAddPathWithMode(int type, OH_Drawing_PathAddMode mode) : TestBase(type), addMode(mode)
    {
        fileName_ = "SimplePerformancePathAddPathWithMode";
    }
    ~SimplePerformancePathAddPathWithMode() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
    OH_Drawing_PathAddMode addMode;
};

class SimplePerformancePathAddPathWithOffsetAndMode : public TestBase {
public:
    SimplePerformancePathAddPathWithOffsetAndMode(int type, OH_Drawing_PathAddMode mode) : TestBase(type), addMode(mode)
    {
        fileName_ = "SimplePerformancePathAddPathWithOffsetAndMode";
    }
    ~SimplePerformancePathAddPathWithOffsetAndMode() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
    OH_Drawing_PathAddMode addMode;
};

class SimplePerformancePathCreate : public TestBase {
public:
    explicit SimplePerformancePathCreate(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathCreate";
    };
    ~SimplePerformancePathCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathLineTo : public TestBase {
public:
    explicit SimplePerformancePathLineTo(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathLineTo";
    };
    ~SimplePerformancePathLineTo() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathArcTo : public TestBase {
public:
    explicit SimplePerformancePathArcTo(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathArcTo";
    };
    ~SimplePerformancePathArcTo() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathQuadTo : public TestBase {
public:
    explicit SimplePerformancePathQuadTo(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathQuadTo";
    };
    ~SimplePerformancePathQuadTo() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathCopy : public TestBase {
public:
    explicit SimplePerformancePathCopy(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathCopy";
    };
    ~SimplePerformancePathCopy() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathConicTo : public TestBase {
public:
    explicit SimplePerformancePathConicTo(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathConicTo";
    };
    ~SimplePerformancePathConicTo() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathAddPathWithMatrixAndMode : public TestBase {
public:
    explicit SimplePerformancePathAddPathWithMatrixAndMode(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathAddPathWithMatrixAndMode";
    };
    ~SimplePerformancePathAddPathWithMatrixAndMode() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathAddOvalWithInitialPoint : public TestBase {
public:
    explicit SimplePerformancePathAddOvalWithInitialPoint(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathAddOvalWithInitialPoint";
    };
    ~SimplePerformancePathAddOvalWithInitialPoint() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathAddArc : public TestBase {
public:
    explicit SimplePerformancePathAddArc(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathAddArc";
    };
    ~SimplePerformancePathAddArc() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathTransform : public TestBase {
public:
    explicit SimplePerformancePathTransform(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathTransform";
    };
    ~SimplePerformancePathTransform() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathAddOval : public TestBase {
public:
    explicit SimplePerformancePathAddOval(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathAddOval";
    };
    ~SimplePerformancePathAddOval() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathContains : public TestBase {
public:
    explicit SimplePerformancePathContains(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathContains";
    };
    ~SimplePerformancePathContains() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathMoveTo : public TestBase {
public:
    explicit SimplePerformancePathMoveTo(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathMoveTo";
    };
    ~SimplePerformancePathMoveTo() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathAddCircle : public TestBase {
public:
    explicit SimplePerformancePathAddCircle(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathAddCircle";
    };
    ~SimplePerformancePathAddCircle() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathAddPolygon : public TestBase {
public:
    explicit SimplePerformancePathAddPolygon(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathAddPolygon";
    };
    ~SimplePerformancePathAddPolygon() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathGetBounds : public TestBase {
public:
    explicit SimplePerformancePathGetBounds(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathGetBounds";
    };
    ~SimplePerformancePathGetBounds() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathIsClosed : public TestBase {
public:
    explicit SimplePerformancePathIsClosed(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathIsClosed";
    };
    ~SimplePerformancePathIsClosed() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathGetPositionTangent : public TestBase {
public:
    explicit SimplePerformancePathGetPositionTangent(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathGetPositionTangent";
    };
    ~SimplePerformancePathGetPositionTangent() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathOp : public TestBase {
public:
    explicit SimplePerformancePathOp(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathOp";
    };
    ~SimplePerformancePathOp() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathGetMatrix : public TestBase {
public:
    explicit SimplePerformancePathGetMatrix(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathGetMatrix";
    };
    ~SimplePerformancePathGetMatrix() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class SimplePerformancePathBuildFromSvgString : public TestBase {
public:
    explicit SimplePerformancePathBuildFromSvgString(int type) : TestBase(type)
    {
        fileName_ = "SimplePerformancePathBuildFromSvgString";
    };
    ~SimplePerformancePathBuildFromSvgString() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // PERFORMANCE_PATH_TEST_H
