/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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
 
#ifndef PAINTER_INCLUDE_UTILS_RSXFORM_H
#define PAINTER_INCLUDE_UTILS_RSXFORM_H

#include <cmath>
#include "painter/Point.h"
#include "painter/Types.h"

struct RSXform {
    static RSXform Make(float scos, float ssin, float tx, float ty)
    {
        return {scos, ssin, tx, ty};
    }

    float mSCos = 0.f;
    float mSSin = 0.f;
    float mTx = 0.f;
    float mTy = 0.f;

    Point MapXYToPoint(float x, float y) const
    {
        return Point(x * mSCos - y * mSSin + mTx, x * mSSin + y * mSCos + mTy);
    }
};

#endif // PAINTER_INCLUDE_UTILS_RSXFORM_H
