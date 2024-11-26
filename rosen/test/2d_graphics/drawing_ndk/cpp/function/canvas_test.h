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

/*
 * OH_Drawing_CanvasDrawLine接口绘制在画布外
 * OH_Drawing_CanvasDrawLine接口绘制在一半画布内一半画布外
 */
class FunctionCanvasDrawLine : public TestBase {
public:
    FunctionCanvasDrawLine(float x1, float y1, float x2, float y2)
    {
        fileName_ = "FunctionCanvasDrawLine";
        startX_ = x1;
        startY_ = y1;
        endX_ = x2;
        endY_ = y2;
    }
    ~FunctionCanvasDrawLine() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    float startX_ = 0.0f;
    float startY_ = 0.0f;
    float endX_ = 0.0f;
    float endY_ = 0.0f;
};

/*
 * OH_Drawing_CanvasDrawRegion绘制在画布外
 * OH_Drawing_CanvasDrawRegion一半绘制在画布内一半绘制在画布外
 */
class FunctionCanvasDrawRegion : public TestBase {
public:
    FunctionCanvasDrawRegion(float left, float top, float right, float bottom)
    {
        fileName_ = "FunctionCanvasDrawRegion";
        left_ = left;
        top_ = top;
        right_ = right;
        bottom_ = bottom;
    }
    ~FunctionCanvasDrawRegion() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    float left_ = 0.0f;
    float top_ = 0.0f;
    float right_ = 0.0f;
    float bottom_ = 0.0f;
};

// OH_Drawing_CanvasDrawPoint点绘制在画布外
class FunctionCanvasDrawPoint : public TestBase {
public:
    FunctionCanvasDrawPoint()
    {
        fileName_ = "FunctionCanvasDrawPoint";
    }
    ~FunctionCanvasDrawPoint() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

/*
 * OH_Drawing_CanvasDrawPoints点绘制在画布外
 * OH_Drawing_CanvasDrawPoints点个数一半绘制在画布内一半绘制在画布外
 */
class FunctionCanvasDrawPoints : public TestBase {
public:
    FunctionCanvasDrawPoints(float pts1X, float pts1Y, float pts2X, float pts2Y)
    {
        fileName_ = "FunctionCanvasDrawPoints";
        pts1X_ = pts1X;
        pts1Y_ = pts1Y;
        pts2X_ = pts2X;
        pts2Y_ = pts2Y;
    }
    ~FunctionCanvasDrawPoints() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    float pts1X_ = 0.0f;
    float pts1Y_ = 0.0f;
    float pts2X_ = 0.0f;
    float pts2Y_ = 0.0f;
};

/*
 * OH_Drawing_CanvasDrawOval绘制在画布外
 * OH_Drawing_CanvasDrawOval一半绘制在画布内一半绘制在画布外
 */
class FunctionCanvasDrawOval : public TestBase {
public:
    FunctionCanvasDrawOval(float left, float top, float right, float bottom)
    {
        fileName_ = "FunctionCanvasDrawOval";
        left_ = left;
        top_ = top;
        right_ = right;
        bottom_ = bottom;
    }
    ~FunctionCanvasDrawOval() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    float left_ = 0.0f;
    float top_ = 0.0f;
    float right_ = 0.0f;
    float bottom_ = 0.0f;
};

// OH_Drawing_CanvasClipRoundRect接口clipop传入INTERSECT
class FunctionCanvasClipRoundRect : public TestBase {
public:
    FunctionCanvasClipRoundRect()
    {
        fileName_ = "FunctionCanvasClipRoundRect";
    }
    ~FunctionCanvasClipRoundRect() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

// OH_Drawing_CanvasClipRoundRect接口doAntialias遍历验证
class FunctionCanvasClipRoundRect2 : public TestBase {
public:
    FunctionCanvasClipRoundRect2()
    {
        fileName_ = "FunctionCanvasClipRoundRect2";
    }
    ~FunctionCanvasClipRoundRect2() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

/*
 * OH_Drawing_CanvasSkew参数sx设置为负数
 * OH_Drawing_CanvasSkew参数sy设置为正数
 * OH_Drawing_CanvasSkew参数sy设置为负数
 */
class FunctionCanvasSkew : public TestBase {
public:
    FunctionCanvasSkew(float sx, float sy)
    {
        fileName_ = "FunctionCanvasSkew";
        sx_ = sx;
        sy_ = sy;
    }
    ~FunctionCanvasSkew() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    float sx_ = 0.0f;
    float sy_ = 0.0f;
};

/*
 * OH_Drawing_CanvasDrawImageRectWithSrc参数src设置在画布外
 * OH_Drawing_CanvasDrawImageRectWithSrc参数src设置为一半画布内一半画布外
 * OH_Drawing_CanvasDrawImageRectWithSrc参数dst设置在画布外
 * OH_Drawing_CanvasDrawImageRectWithSrc参数dst设置为一半画布内一半画布外
 */
class FunctionCanvasDrawImageRectWithSrc : public TestBase {
public:
    FunctionCanvasDrawImageRectWithSrc(float srcLeft, float srcTop, float srcRight, float srcBottom, float dstLeft,
        float dstTop, float dstRight, float dstBottom)
    {
        fileName_ = "FunctionCanvasDrawImageRectWithSrc";
        srcLeft_ = srcLeft;
        srcTop_ = srcTop;
        srcRight_ = srcRight;
        srcBottom_ = srcBottom;
        dstLeft_ = dstLeft;
        dstTop_ = dstTop;
        dstRight_ = dstRight;
        dstBottom_ = dstBottom;
    }
    ~FunctionCanvasDrawImageRectWithSrc() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    float srcLeft_ = 0.0f;
    float srcTop_ = 0.0f;
    float srcRight_ = 0.0f;
    float srcBottom_ = 0.0f;
    float dstLeft_ = 0.0f;
    float dstTop_ = 0.0f;
    float dstRight_ = 0.0f;
    float dstBottom_ = 0.0f;
};

/*
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_SRC
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_DST
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_SRC_OVER
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_DST_OVER
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_SRC_IN
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_DST_IN
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_SRC_OUT
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_DST_OUT
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_SRC_ATOP
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_DST_ATOP
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_XOR
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_PLUS
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_MODULATE
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_SCREEN
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_OVERLAY
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_DARKEN
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_LIGHTEN
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_COLOR_DODGE
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_COLOR_BURN
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_HARD_LIGHT
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_SOFT_LIGHT
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_DIFFERENCE
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_EXCLUSION
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_MULTIPLY
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_HUE
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_SATURATION
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_COLOR
 * OH_Drawing_CanvasDrawVertices参数blendMode传BLEND_MODE_LUMINOSITY
 */
class FunctionCanvasDrawVertices : public TestBase {
public:
    FunctionCanvasDrawVertices(OH_Drawing_BlendMode mode)
    {
        fileName_ = "FunctionCanvasDrawVertices";
        mode_ = mode;
    }
    ~FunctionCanvasDrawVertices() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
    OH_Drawing_BlendMode mode_;
};

// OH_Drawing_CanvasIsClipEmpty参数isClipEmpty获取为true
class FunctionCanvasIsClipEmpty : public TestBase {
public:
    FunctionCanvasIsClipEmpty()
    {
        fileName_ = "FunctionCanvasIsClipEmpty";
    }
    ~FunctionCanvasIsClipEmpty() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};

// OH_Drawing_CanvasClipRegion参数clipop传入DIFFERENCE
class FunctionCanvasClipRegion : public TestBase {
public:
    FunctionCanvasClipRegion()
    {
        fileName_ = "FunctionCanvasClipRegion";
    }
    ~FunctionCanvasClipRegion() override {};

protected:
    void OnTestFunction(OH_Drawing_Canvas* canvas) override;
};
#endif // FUNCTION_CANVAS_TEST_H
