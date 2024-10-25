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
    DRAWING_LOGI("RectCreateStability OnTestStability");
    TestRend rand = TestRend();
    float sMin = 0;     // 0 for test
    float sMax = 100;   // 100 for test
    float endMin = 200; // 200 for test
    float endMax = 300; // 300 for test
    float left = rand.nextRangeF(sMin, sMax);
    float top = rand.nextRangeF(sMin, sMax);
    float right = rand.nextRangeF(endMin, endMax);
    float bottom = rand.nextRangeF(endMin, endMax);
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Rect* rect = OH_Drawing_RectCreate(left, top, right, bottom);
        OH_Drawing_RectDestroy(rect);
    }
}
// RectCopy-RectDestroy循环
void RectCopyStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("RectCopyStability OnTestStability");
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_Rect* rect = OH_Drawing_RectCreate(0, 0, 200, 200);        // 0, 0, 200,200 for test
        OH_Drawing_Rect* rectDst = OH_Drawing_RectCreate(200, 200, 500, 500); // 200, 200, 500, 500 for test
        OH_Drawing_RectCopy(rect, rectDst);
        OH_Drawing_RectDestroy(rect);
        OH_Drawing_RectDestroy(rectDst);
    }
}
// RectCreate-相关配置接口全调用-RectDestroy循环
void RectAllStability::RectCreateTest(OH_Drawing_Rect* rect)
{
    float sMin = 0;
    float sMax = 100;   // 100 for test
    float endMin = 200; // 200 for test
    float endMax = 300; // 300 for test
    float left = rand_.nextRangeF(sMin, sMax);
    float top = rand_.nextRangeF(sMin, sMax);
    float right = rand_.nextRangeF(endMin, endMax);
    float bottom = rand_.nextRangeF(endMin, endMax);
    rect = OH_Drawing_RectCreate(left, top, right, bottom);
}
void RectAllStability::RectSetLeftTest(OH_Drawing_Rect* rect)
{
    float leftPos = 560; // 560 for test
    OH_Drawing_RectSetLeft(rect, leftPos);
}
void RectAllStability::RectSetTopTest(OH_Drawing_Rect* rect)
{
    float topPos = 560; // 560 for test
    OH_Drawing_RectSetTop(rect, topPos);
}
void RectAllStability::RectSetRightTest(OH_Drawing_Rect* rect)
{
    float rightPos = 580; // 580 for test
    OH_Drawing_RectSetRight(rect, rightPos);
}
void RectAllStability::RectSetBottomTest(OH_Drawing_Rect* rect)
{
    float bottomPos = 600; // 600 for test
    OH_Drawing_RectSetBottom(rect, bottomPos);
}
void RectAllStability::RectCopyTest(OH_Drawing_Rect* rect)
{
    OH_Drawing_RectCopy(rect, rect);
}
void RectAllStability::RectDestroyTest(OH_Drawing_Rect* rect)
{
    OH_Drawing_RectDestroy(rect);
}
void RectAllStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("RectAllStability OnTestStability");
    for (int i = 0; i < testCount_; i++) {
        index_ = i;
        uint32_t funcIndexMax = SETTING_FUNCTION_RECT_SET_DESTROY;
        for (int j = 0; j <= funcIndexMax; j++) {
            handlers_[j](rect_);
        }
    }
}
// Rect相关操作接口随机循环调用
void RectRandomStability::RectIntersectTest(OH_Drawing_Rect* rect)
{
    bool rectIsIntersect = OH_Drawing_RectIntersect(rect, other_);
}
void RectRandomStability::RectJoinTest(OH_Drawing_Rect* rect)
{
    bool rectIsJoin = OH_Drawing_RectJoin(rect, other_);
}
void RectRandomStability::RectGetLeftTest(OH_Drawing_Rect* rect)
{
    float getLeft = OH_Drawing_RectGetLeft(rect);
}
void RectRandomStability::RectGetTopTest(OH_Drawing_Rect* rect)
{
    float getTop = OH_Drawing_RectGetTop(rect);
}
void RectRandomStability::RectGetRightTest(OH_Drawing_Rect* rect)
{
    float getRight = OH_Drawing_RectGetRight(rect);
}
void RectRandomStability::RectGetBottomTest(OH_Drawing_Rect* rect)
{
    float getBottom = OH_Drawing_RectGetBottom(rect);
}
void RectRandomStability::RectGetHeightTest(OH_Drawing_Rect* rect)
{
    float getHeight = OH_Drawing_RectGetHeight(rect);
}
void RectRandomStability::RectGetWidthTest(OH_Drawing_Rect* rect)
{
    float getWidth = OH_Drawing_RectGetWidth(rect);
}
void RectRandomStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("RectRandomStability OnTestStability");
    TestRend rand = TestRend();
    for (int i = 0; i < testCount_; i++) {
        uint32_t funcIndexMax = OPERATION_FUNCTION_RECT_GET_WIDTH;
        uint32_t index = rand.nextRangeU(0, funcIndexMax);
        handlers_[index](rect_);
    }
}