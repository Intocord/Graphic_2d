/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#ifndef FUNCTION_CANVAS_TEST_H
#define FUNCTION_CANVAS_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>
#include "test_base.h"
#include "test_common.h"
class FunctionCanvasDrawLine1 : public TestBase {
public:
    FunctionCanvasDrawLine1()
    {
        fileName_ = "FunctionCanvasDrawLine1";
    }
    ~FunctionCanvasDrawLine1() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};
class FunctionCanvasDrawLine2 : public TestBase {
public:
    FunctionCanvasDrawLine2()
    {
        fileName_ = "FunctionCanvasDrawLine2";
    }
    ~FunctionCanvasDrawLine2() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};
class FunctionCanvasDrawRegion : public TestBase {
public:
    FunctionCanvasDrawRegion()
    {
        fileName_ = "FunctionCanvasDrawRegion";
    }
    ~FunctionCanvasDrawRegion() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawRegion2 : public TestBase {
public:
    FunctionCanvasDrawRegion2()
    {
        fileName_ = "FunctionCanvasDrawRegion2";
    }
    ~FunctionCanvasDrawRegion2() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawPoint : public TestBase {
public:
    FunctionCanvasDrawPoint()
    {
        fileName_ = "FunctionCanvasDrawPoint";
    }
    ~FunctionCanvasDrawPoint() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};
class FunctionCanvasDrawPoints : public TestBase {
public:
    FunctionCanvasDrawPoints()
    {
        fileName_ = "FunctionCanvasDrawPoints";
    }
    ~FunctionCanvasDrawPoints() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawPoints2 : public TestBase {
public:
    FunctionCanvasDrawPoints2()
    {
        fileName_ = "FunctionCanvasDrawPoints2";
    }
    ~FunctionCanvasDrawPoints2() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawOval : public TestBase {
public:
    FunctionCanvasDrawOval()
    {
        fileName_ = "FunctionCanvasDrawOval";
    }
    ~FunctionCanvasDrawOval() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawOval2 : public TestBase {
public:
    FunctionCanvasDrawOval2()
    {
        fileName_ = "FunctionCanvasDrawOval2";
    }
    ~FunctionCanvasDrawOval2() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasClipRoundRect : public TestBase {
public:
    FunctionCanvasClipRoundRect()
    {
        fileName_ = "FunctionCanvasClipRoundRect";
    }
    ~FunctionCanvasClipRoundRect() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasClipRoundRect2 : public TestBase {
public:
    FunctionCanvasClipRoundRect2()
    {
        fileName_ = "FunctionCanvasClipRoundRect2";
    }
    ~FunctionCanvasClipRoundRect2() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasSkew : public TestBase {
public:
    FunctionCanvasSkew()
    {
        fileName_ = "FunctionCanvasSkew";
    }
    ~FunctionCanvasSkew() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasSkew2 : public TestBase {
public:
    FunctionCanvasSkew2()
    {
        fileName_ = "FunctionCanvasSkew2";
    }
    ~FunctionCanvasSkew2() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};
class FunctionCanvasSkew3 : public TestBase {
public:
    FunctionCanvasSkew3()
    {
        fileName_ = "FunctionCanvasSkew3";
    }
    ~FunctionCanvasSkew3() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawImageRectWithSrc : public TestBase {
public:
    FunctionCanvasDrawImageRectWithSrc()
    {
        fileName_ = "FunctionCanvasDrawImageRectWithSrc";
    }
    ~FunctionCanvasDrawImageRectWithSrc() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawImageRectWithSrc2 : public TestBase {
public:
    FunctionCanvasDrawImageRectWithSrc2()
    {
        fileName_ = "FunctionCanvasDrawImageRectWithSrc2";
    }
    ~FunctionCanvasDrawImageRectWithSrc2() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawImageRectWithSrc3 : public TestBase {
public:
    FunctionCanvasDrawImageRectWithSrc3()
    {
        fileName_ = "FunctionCanvasDrawImageRectWithSrc3";
    }
    ~FunctionCanvasDrawImageRectWithSrc3() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawImageRectWithSrc4 : public TestBase {
public:
    FunctionCanvasDrawImageRectWithSrc4()
    {
        fileName_ = "FunctionCanvasDrawImageRectWithSrc4";
    }
    ~FunctionCanvasDrawImageRectWithSrc4() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices : public TestBase {
public:
    FunctionCanvasDrawVertices()
    {
        fileName_ = "FunctionCanvasDrawVertices";
    }
    ~FunctionCanvasDrawVertices() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices2 : public TestBase {
public:
    FunctionCanvasDrawVertices2()
    {
        fileName_ = "FunctionCanvasDrawVertices2";
    }
    ~FunctionCanvasDrawVertices2() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices3 : public TestBase {
public:
    FunctionCanvasDrawVertices3()
    {
        fileName_ = "FunctionCanvasDrawVertices3";
    }
    ~FunctionCanvasDrawVertices3() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices4 : public TestBase {
public:
    FunctionCanvasDrawVertices4()
    {
        fileName_ = "FunctionCanvasDrawVertices4";
    }
    ~FunctionCanvasDrawVertices4() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices5 : public TestBase {
public:
    FunctionCanvasDrawVertices5()
    {
        fileName_ = "FunctionCanvasDrawVertices5";
    }
    ~FunctionCanvasDrawVertices5() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices6 : public TestBase {
public:
    FunctionCanvasDrawVertices6()
    {
        fileName_ = "FunctionCanvasDrawVertices6";
    }
    ~FunctionCanvasDrawVertices6() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices7 : public TestBase {
public:
    FunctionCanvasDrawVertices7()
    {
        fileName_ = "FunctionCanvasDrawVertices7";
    }
    ~FunctionCanvasDrawVertices7() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices8 : public TestBase {
public:
    FunctionCanvasDrawVertices8()
    {
        fileName_ = "FunctionCanvasDrawVertices8";
    }
    ~FunctionCanvasDrawVertices8() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices9 : public TestBase {
public:
    FunctionCanvasDrawVertices9()
    {
        fileName_ = "FunctionCanvasDrawVertices9";
    }
    ~FunctionCanvasDrawVertices9() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices10 : public TestBase {
public:
    FunctionCanvasDrawVertices10()
    {
        fileName_ = "FunctionCanvasDrawVertices10";
    }
    ~FunctionCanvasDrawVertices10() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices11 : public TestBase {
public:
    FunctionCanvasDrawVertices11()
    {
        fileName_ = "FunctionCanvasDrawVertices11";
    }
    ~FunctionCanvasDrawVertices11() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices12 : public TestBase {
public:
    FunctionCanvasDrawVertices12()
    {
        fileName_ = "FunctionCanvasDrawVertices12";
    }
    ~FunctionCanvasDrawVertices12() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices13 : public TestBase {
public:
    FunctionCanvasDrawVertices13()
    {
        fileName_ = "FunctionCanvasDrawVertices13";
    }
    ~FunctionCanvasDrawVertices13() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices14 : public TestBase {
public:
    FunctionCanvasDrawVertices14()
    {
        fileName_ = "FunctionCanvasDrawVertices14";
    }
    ~FunctionCanvasDrawVertices14() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices15 : public TestBase {
public:
    FunctionCanvasDrawVertices15()
    {
        fileName_ = "FunctionCanvasDrawVertices15";
    }
    ~FunctionCanvasDrawVertices15() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};
class FunctionCanvasDrawVertices16 : public TestBase {
public:
    FunctionCanvasDrawVertices16()
    {
        fileName_ = "FunctionCanvasDrawVertices16";
    }
    ~FunctionCanvasDrawVertices16() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices17 : public TestBase {
public:
    FunctionCanvasDrawVertices17()
    {
        fileName_ = "FunctionCanvasDrawVertices17";
    }
    ~FunctionCanvasDrawVertices17() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices18 : public TestBase {
public:
    FunctionCanvasDrawVertices18()
    {
        fileName_ = "FunctionCanvasDrawVertices18";
    }
    ~FunctionCanvasDrawVertices18() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices19 : public TestBase {
public:
    FunctionCanvasDrawVertices19()
    {
        fileName_ = "FunctionCanvasDrawVertices19";
    }
    ~FunctionCanvasDrawVertices19() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices20 : public TestBase {
public:
    FunctionCanvasDrawVertices20()
    {
        fileName_ = "FunctionCanvasDrawVertices20";
    }
    ~FunctionCanvasDrawVertices20() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};
class FunctionCanvasDrawVertices21 : public TestBase {
public:
    FunctionCanvasDrawVertices21()
    {
        fileName_ = "FunctionCanvasDrawVertices21";
    }
    ~FunctionCanvasDrawVertices21() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices22 : public TestBase {
public:
    FunctionCanvasDrawVertices22()
    {
        fileName_ = "FunctionCanvasDrawVertices22";
    }
    ~FunctionCanvasDrawVertices22() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices23 : public TestBase {
public:
    FunctionCanvasDrawVertices23()
    {
        fileName_ = "FunctionCanvasDrawVertices23";
    }
    ~FunctionCanvasDrawVertices23() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices24 : public TestBase {
public:
    FunctionCanvasDrawVertices24()
    {
        fileName_ = "FunctionCanvasDrawVertices24";
    }
    ~FunctionCanvasDrawVertices24() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices25 : public TestBase {
public:
    FunctionCanvasDrawVertices25()
    {
        fileName_ = "FunctionCanvasDrawVertices25";
    }
    ~FunctionCanvasDrawVertices25() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices26 : public TestBase {
public:
    FunctionCanvasDrawVertices26()
    {
        fileName_ = "FunctionCanvasDrawVertices26";
    }
    ~FunctionCanvasDrawVertices26() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices27 : public TestBase {
public:
    FunctionCanvasDrawVertices27()
    {
        fileName_ = "FunctionCanvasDrawVertices27";
    }
    ~FunctionCanvasDrawVertices27() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasDrawVertices28 : public TestBase {
public:
    FunctionCanvasDrawVertices28()
    {
        fileName_ = "FunctionCanvasDrawVertices28";
    }
    ~FunctionCanvasDrawVertices28() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasIsClipEmpty : public TestBase {
public:
    FunctionCanvasIsClipEmpty()
    {
        fileName_ = "FunctionCanvasIsClipEmpty";
    }
    ~FunctionCanvasIsClipEmpty() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};

class FunctionCanvasClipRegion : public TestBase {
public:
    FunctionCanvasClipRegion()
    {
        fileName_ = "FunctionCanvasClipRegion";
    }
    ~FunctionCanvasClipRegion() override{};

protected:
    void OnTestFunction(OH_Drawing_Canvas *canvas) override;
};
#endif // FUNCTION_CANVAS_TEST_H
