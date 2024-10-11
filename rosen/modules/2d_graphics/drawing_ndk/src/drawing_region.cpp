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

#include "drawing_region.h"

#include "drawing_canvas_utils.h"

#include "utils/region.h"

using namespace OHOS;
using namespace Rosen;
using namespace Drawing;

static const Path* CastToPath(const OH_Drawing_Path* cPath)
{
    return reinterpret_cast<const Path*>(cPath);
}

static Region* CastToRegion(OH_Drawing_Region* cRegion)
{
    return reinterpret_cast<Region*>(cRegion);
}

static Rect* CastToRect(OH_Drawing_Rect* cRect)
{
    return reinterpret_cast<Rect*>(cRect);
}

OH_Drawing_Region* OH_Drawing_RegionCreate()
{
    return (OH_Drawing_Region*)new Region();
}

bool OH_Drawing_RegionEquals(OH_Drawing_Region* from, OH_Drawing_Region* to)
{
    if (from == to) {
        return true;
    }
    if (from == nullptr || to == nullptr) {
        return false;
    }
    Region* r1 = CastToRegion(from);
    Region* r2 = CastToRegion(to);
    return *r1 == *r2;
}

bool OH_Drawing_RegionContains(OH_Drawing_Region* cRegion, int32_t x, int32_t y)
{
    Region* region = CastToRegion(cRegion);
    if (region == nullptr) {
        g_drawingErrorCode = OH_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return region->Contains(x, y);
}

bool OH_Drawing_RegionQuickContains(OH_Drawing_Region* cRegion, const OH_Drawing_Rect* cRect)
{
    if (cRegion == nullptr || cRect == nullptr) {
        g_drawingErrorCode = OH_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    Region* region = CastToRegion(cRegion);
    Rect* rect = CastToRect(const_cast<OH_Drawing_Rect*>(cRect));
    RectI rectI(rect->GetLeft(), rect->GetTop(), rect->GetRight(), rect->GetBottom());
    return region->QuickContains(rectI);
}

bool OH_Drawing_RegionQuickReject(OH_Drawing_Region* cRegion, const OH_Drawing_Region* cOther)
{
    if (cRegion == nullptr || cOther == nullptr) {
        g_drawingErrorCode = OH_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    Region* region = CastToRegion(cRegion);
    Region* other = CastToRegion(const_cast<OH_Drawing_Region*>(cOther));
    return region->QuickReject(*other);
}

bool OH_Drawing_RegionOp(OH_Drawing_Region* cRegion, const OH_Drawing_Region* cDst, OH_Drawing_RegionOpMode op)
{
    Region* region = CastToRegion(cRegion);
    Region* dst = CastToRegion(const_cast<OH_Drawing_Region*>(cDst));
    if (region == nullptr || dst == nullptr) {
        g_drawingErrorCode = OH_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    if (op < REGION_OP_MODE_DIFFERENCE || op > REGION_OP_MODE_REPLACE) {
        g_drawingErrorCode = OH_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return false;
    }
    return region->Op(*dst, static_cast<RegionOp>(op));
}

bool OH_Drawing_RegionOpWithRect(OH_Drawing_Region* cRegion, const OH_Drawing_Rect* cRect,
    const OH_Drawing_Region* cDst, OH_Drawing_RegionOpMode op)
{
    if (cRegion == nullptr || cRect == nullptr || cDst == nullptr) {
        g_drawingErrorCode = OH_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    Region* region = CastToRegion(cRegion);
    Region* dst = CastToRegion(const_cast<OH_Drawing_Region*>(cDst));
    Rect* rect = CastToRect(const_cast<OH_Drawing_Rect*>(cRect));
    RectI rectI(rect->GetLeft(), rect->GetTop(), rect->GetRight(), rect->GetBottom());
    if (op < REGION_OP_MODE_DIFFERENCE || op > REGION_OP_MODE_REPLACE) {
        g_drawingErrorCode = OH_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return false;
    }
    return region->Op(rectI, *dst, static_cast<RegionOp>(op));
}

OH_Drawing_ErrorCode OH_Drawing_RegionGetBounds(OH_Drawing_Region* cRegion, OH_Drawing_Rect* cRect)
{
    if (cRegion == nullptr || cRect == nullptr) {
        return OH_DRAWING_ERROR_INVALID_PARAMETER;
    }
    Region* region = CastToRegion(cRegion);
    Rect* rect = CastToRect(cRect);
    RectI src = region->GetBounds();
    rect->SetLeft(src.GetLeft());
    rect->SetTop(src.GetTop());
    rect->SetRight(src.GetRight());
    rect->SetBottom(src.GetBottom());
    return OH_DRAWING_SUCCESS;
}

bool OH_Drawing_RegionSetRect(OH_Drawing_Region* cRegion, const OH_Drawing_Rect* cRect)
{
    if (cRegion == nullptr || cRect == nullptr) {
        g_drawingErrorCode = OH_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    Region* region = CastToRegion(cRegion);
    Rect* rect = CastToRect(const_cast<OH_Drawing_Rect*>(cRect));
    RectI rectI(rect->GetLeft(), rect->GetTop(), rect->GetRight(), rect->GetBottom());
    return region->SetRect(rectI);
}

bool OH_Drawing_RegionSetPath(OH_Drawing_Region* cRegion, const OH_Drawing_Path* cPath, const OH_Drawing_Region* cClip)
{
    Region* region = CastToRegion(cRegion);
    const Path* path = CastToPath(cPath);
    Region* clip = CastToRegion(const_cast<OH_Drawing_Region*>(cClip));
    if (region == nullptr || path == nullptr || clip == nullptr) {
        g_drawingErrorCode = OH_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return region->SetPath(*path, *clip);
}

OH_Drawing_ErrorCode OH_Drawing_RegionTranslate(OH_Drawing_Region* cRegion, int32_t x, int32_t y, OH_Drawing_Region* cDst)
{
    if (cRegion == nullptr || cDst == nullptr) {
        return OH_DRAWING_ERROR_INVALID_PARAMETER;
    }
    Region* region = CastToRegion(cRegion);
    Region* dst = CastToRegion(cDst);
    region->Translate(x, y, *dst);
    return OH_DRAWING_SUCCESS;
}

void OH_Drawing_RegionDestroy(OH_Drawing_Region* cRegion)
{
    if (cRegion == nullptr) {
        return;
    }
    delete CastToRegion(cRegion);
}
