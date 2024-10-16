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

#include "point_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>

#include "test_common.h"

#include "common/log_common.h"
// PointCreate-PointDestroy循环
void PointCreateStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    TestRend rand = TestRend();
    // 10 for test
    float min = 10;
    // 200 for test
    float max = 200;
    for (int i = 0; i < testCount_; i++) {
        float x = rand.nextRangeF(min, max);
        float y = rand.nextRangeF(min, max);
        OH_Drawing_Point* point = OH_Drawing_PointCreate(x, y);
        OH_Drawing_PointDestroy(point);
        DRAWING_LOGI("PointCreateStability OnTestStability %{public}d", i);
    }
}
