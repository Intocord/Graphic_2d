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

#include "rect_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_rect.h>

#include "test_common.h"

#include "common/log_common.h"

// RectCreate-RectDestroy循环
void RectCreateStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetColor(brush, DRAW_COLORGREEN);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    TestRend rand = TestRend();
    for (int i = 0; i < testCount_; i++) {
        float sMin = 0;
        float sMax = 100;
        float endMin = 200;
        float endMax = 300;
        float left = rand.nextRangeF(sMin, sMax);
        float top = rand.nextRangeF(sMin, sMax);
        float right = rand.nextRangeF(endMin, endMax);
        float bottom = rand.nextRangeF(endMin, endMax);
        OH_Drawing_Rect* rect = OH_Drawing_RectCreate(left, top, right, bottom);
        OH_Drawing_CanvasDrawRect(canvas, rect);
        OH_Drawing_RectDestroy(rect);
        DRAWING_LOGI("RectCreateStability OnTestStability %{public}d", i);
    }
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_BrushDestroy(brush);
}
// RectCopy-RectDestroy循环
void RectCopyStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetColor(brush, DRAW_COLORGREEN);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    OH_Drawing_Rect* rectSrc = OH_Drawing_RectCreate(0, 0, 200, 200);
    OH_Drawing_Rect* rectDst = OH_Drawing_RectCreate(200, 200, 500, 500);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_RectCopy(rectSrc, rectDst);
        DRAWING_LOGI("RectCopyStability OnTestStability %{public}d", i);
    }
    OH_Drawing_CanvasDrawRect(canvas, rectDst);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_RectDestroy(rectSrc);
    OH_Drawing_RectDestroy(rectDst);
    OH_Drawing_BrushDestroy(brush);
}
// RectCreate-相关配置接口全调用-RectDestroy循环
void RectAllStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetColor(brush, DRAW_COLORGREEN);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    TestRend rand = TestRend();
    for (int i = 0; i < testCount_; i++) {
        float sMin = 0;
        float sMax = 100;
        float endMin = 200;
        float endMax = 300;
        float left = rand.nextRangeF(sMin, sMax);
        float top = rand.nextRangeF(sMin, sMax);
        float right = rand.nextRangeF(endMin, endMax);
        float bottom = rand.nextRangeF(endMin, endMax);
        OH_Drawing_Rect* rectSrc = OH_Drawing_RectCreate(left, top, right, bottom);
        OH_Drawing_CanvasDrawRect(canvas, rectSrc);
        float sMin1 = 250;
        float sMax1 = 350;
        float endMin1 = 450;
        float endMax1 = 550;
        float left1 = rand.nextRangeF(sMin1, sMax1);
        float top1 = rand.nextRangeF(sMin1, sMax1);
        float right1 = rand.nextRangeF(endMin1, endMax1);
        float bottom1 = rand.nextRangeF(endMin1, endMax1);
        OH_Drawing_Rect* rectDst = OH_Drawing_RectCreate(left1, top1, right1, bottom1);
        OH_Drawing_CanvasDrawRect(canvas, rectDst);
        OH_Drawing_RectCopy(rectSrc, rectDst);
        bool rectIsIntersect = OH_Drawing_RectIntersect(rectSrc, rectDst);
        bool rectIsJoin = OH_Drawing_RectJoin(rectSrc, rectDst);
        float leftPos = 560;
        float topPos = 560;
        float rightPos = 580;
        float bottomPos = 600;
        OH_Drawing_RectSetLeft(rectDst, leftPos);
        OH_Drawing_RectSetTop(rectDst, topPos);
        OH_Drawing_RectSetRight(rectDst, rightPos);
        OH_Drawing_RectSetBottom(rectDst, bottomPos);
        float getLeft = OH_Drawing_RectGetLeft(rectDst);
        float getTop = OH_Drawing_RectGetTop(rectDst);
        float getRight = OH_Drawing_RectGetRight(rectDst);
        float getBottom = OH_Drawing_RectGetBottom(rectDst);
        float getHeight = OH_Drawing_RectGetHeight(rectDst);
        float getWidth = OH_Drawing_RectGetWidth(rectDst);
        DRAWING_LOGI("RectAllStability OnTestStability %{public}d", i);
        OH_Drawing_RectDestroy(rectSrc);
        OH_Drawing_RectDestroy(rectDst);
    }
    OH_Drawing_CanvasDetachBrush(canvas);
    OH_Drawing_BrushDestroy(brush);
}
// Rec相关操作接口随机循环调用
void RectRandomStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    int InterfaceCount = 13;
    TestRend rand = TestRend();
    OH_Drawing_Brush* brush = OH_Drawing_BrushCreate();
    OH_Drawing_BrushSetColor(brush, DRAW_COLORGREEN);
    OH_Drawing_CanvasAttachBrush(canvas, brush);
    for (int i = 0; i < testCount_; i++) {
        float sMin = 0;
        float sMax = 100;
        float endMin = 200;
        float endMax = 300;
        float left = rand.nextRangeF(sMin, sMax);
        float top = rand.nextRangeF(sMin, sMax);
        float right = rand.nextRangeF(endMin, endMax);
        float bottom = rand.nextRangeF(endMin, endMax);
        float sMin1 = 250;
        float sMax1 = 350;
        float endMin1 = 450;
        float endMax1 = 550;
        float left1 = rand.nextRangeF(sMin1, sMax1);
        float top1 = rand.nextRangeF(sMin1, sMax1);
        float right1 = rand.nextRangeF(endMin1, endMax1);
        float bottom1 = rand.nextRangeF(endMin1, endMax1);
        OH_Drawing_Rect* rectSrc = OH_Drawing_RectCreate(left, top, right, bottom);
        OH_Drawing_Rect* rectDst = OH_Drawing_RectCreate(left1, top1, right1, bottom1);
        switch (rand.nextRangeU(0, InterfaceCount)) {
            case 0: {
                OH_Drawing_CanvasDrawRect(canvas, rectSrc);
                OH_Drawing_CanvasDrawRect(canvas, rectDst);
                break;
            }
            case 1: {
                bool rectIsIntersect = OH_Drawing_RectIntersect(rectSrc, rectDst);
                break;
            }
            case 2: {
                bool rectIsJoin = OH_Drawing_RectJoin(rectSrc, rectDst);
                break;
            }
            case 3: {
                float leftPos = 560;
                OH_Drawing_RectSetLeft(rectDst, leftPos);
                break;
            }
            case 4: {
                float rightPos = 580;
                OH_Drawing_RectSetRight(rectDst, rightPos);
                break;
            }
            case 5: {
                float rightPos = 580;
                OH_Drawing_RectSetRight(rectDst, rightPos);
                break;
            }
            case 6: {
                float bottomPos = 600;
                OH_Drawing_RectSetBottom(rectDst, bottomPos);
                break;
            }
            case 7: {
                float getLeft = OH_Drawing_RectGetLeft(rectDst);
                break;
            }
            case 8: {
                float getTop = OH_Drawing_RectGetTop(rectDst);
                break;
            }
            case 9: {
                float getRight = OH_Drawing_RectGetRight(rectDst);
                break;
            }
            case 10: {
                float getBottom = OH_Drawing_RectGetBottom(rectDst);
                break;
            }
            case 11: {
                float getHeight = OH_Drawing_RectGetHeight(rectDst);
                break;
            }
            case 12: {
                float getWidth = OH_Drawing_RectGetWidth(rectDst);
                break;
            }
            case 13: {
                OH_Drawing_RectCopy(rectSrc, rectDst);
                break;
            }
        }
        OH_Drawing_CanvasDetachBrush(canvas);
        OH_Drawing_BrushDestroy(brush);
        OH_Drawing_RectDestroy(rectSrc);
        OH_Drawing_RectDestroy(rectDst);
        DRAWING_LOGI("RectRandomStability OnTestStability %{public}d", i);
    }
}