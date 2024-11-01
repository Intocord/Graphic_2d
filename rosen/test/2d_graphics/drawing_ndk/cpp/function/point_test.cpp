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

#include "test_common.h"

#include "common/log_common.h"

const float NUMF_3 = 3.0f;
const float NUMF_10 = 10.0f;
const float NUMF_20 = 20.0f;

void FunctionPointEquals::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    float x = NUMF_10;
    float y = 1;
    OH_Drawing_Point* point1 = OH_Drawing_PointCreate(x, y);
    OH_Drawing_Point* point2 = OH_Drawing_PointCreate(x, y);
    bool isEqual = false;
    OH_Drawing_PointEquals(point1, point2, &isEqual);
    if (isEqual) {
        DRAWING_LOGI("point1 is equal point2");
    } else {
        DRAWING_LOGI("point1 isn't equal point2");
    }

    OH_Drawing_Point* point3 = OH_Drawing_PointCreate(x + 1, y);
    OH_Drawing_PointEquals(point1, point3, &isEqual);
    if (isEqual) {
        DRAWING_LOGI("point1 is equal point3");
    } else {
        DRAWING_LOGI("point1 isn't equal point3");
    }
    OH_Drawing_PointDestroy(point1);
    OH_Drawing_PointDestroy(point2);
    OH_Drawing_PointDestroy(point3);
}

void FunctionPointOffset::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    float x = NUMF_10;
    float y = 1;
    OH_Drawing_Point* point1 = OH_Drawing_PointCreate(x, y);
    float x1 = NUMF_20;
    float y1 = NUMF_3;

    OH_Drawing_PointOffset(point1, x1, y1);
    OH_Drawing_Point* point2 = OH_Drawing_PointCreate(x + x1, y + y1);
    bool isEqual = false;
    OH_Drawing_PointEquals(point1, point2, &isEqual);
    if (isEqual) {
        DRAWING_LOGI("OH_Drawing_PointOffset(x1, y1) is ok!");
    } else {
        DRAWING_LOGI("OH_Drawing_PointOffset(x1, y1) is error!");
    }

    OH_Drawing_PointSet(point1, x, y);
    OH_Drawing_PointOffset(point1, -x1, -y1);
    OH_Drawing_Point* point3 = OH_Drawing_PointCreate(-x1 + x, -y1 + y);
    OH_Drawing_PointEquals(point1, point3, &isEqual);
    if (isEqual) {
        DRAWING_LOGI("OH_Drawing_PointOffset(-x1, -y1) is ok!");
    } else {
        DRAWING_LOGI("OH_Drawing_PointOffset(-x1, -y1) is error!");
    }
    OH_Drawing_PointDestroy(point1);
    OH_Drawing_PointDestroy(point2);
    OH_Drawing_PointDestroy(point3);
}

void FunctionPointLength::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    float x = NUMF_10;
    float y = 1;
    float len = 0;
    OH_Drawing_Point* point1 = OH_Drawing_PointCreate(x, y);
    OH_Drawing_PointLength(point1, &len);
    if (abs(len - sqrt(x * x + y * y)) < 1e-6) {
        DRAWING_LOGI("OH_Drawing_PointLength 正确");
    } else {
        DRAWING_LOGI("OH_Drawing_PointLength 错误");
    }
    OH_Drawing_PointDestroy(point1);
}

void FunctionPointNegate::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    float x = NUMF_10;
    float y = 1;
    OH_Drawing_Point* point1 = OH_Drawing_PointCreate(x, y);
    OH_Drawing_PointNegate(point1);
    float getX = 0;
    float getY = 0;
    OH_Drawing_PointGetX(point1, &getX);
    OH_Drawing_PointGetY(point1, &getY);
    if (abs(getX + x) < 1e-6 && abs(getY + y) < 1e-6) {
        DRAWING_LOGI("point1 OH_Drawing_PointNegate 正确");
    } else {
        DRAWING_LOGI("point1 OH_Drawing_PointNegate 错误");
    }

    OH_Drawing_Point* point2 = OH_Drawing_PointCreate(-x, -y);
    OH_Drawing_PointNegate(point2);
    if (abs(getX + x) < 1e-6 && abs(getY + y) < 1e-6) {
        DRAWING_LOGI("point2 OH_Drawing_PointNegate 正确");
    } else {
        DRAWING_LOGI("point2 OH_Drawing_PointNegate 错误");
    }
    OH_Drawing_PointDestroy(point1);
    OH_Drawing_PointDestroy(point2);
}