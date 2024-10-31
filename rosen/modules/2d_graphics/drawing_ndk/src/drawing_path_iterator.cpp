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

#include "drawing_path_iterator.h"

#include "drawing_canvas_utils.h"

#include "draw/path.h"
#include "draw/path_iterator.h"

using namespace OHOS;
using namespace Rosen;
using namespace Drawing;

static Path* CastToPath(OH_Drawing_Path* cPath)
{
    return reinterpret_cast<Path*>(cPath);
}

static Point* CastToPoint(OH_Drawing_Point2D* cPoint)
{
    return reinterpret_cast<Point*>(cPoint);
}

static PathIterator* CastToPathIterator(OH_Drawing_PathIterator* cIter)
{
    return reinterpret_cast<PathIterator*>(cIter);
}

OH_Drawing_PathIterator* OH_Drawing_PathIteratorCreate()
{
    return (OH_Drawing_PathIterator*)new PathIterator;
}

void OH_Drawing_PathIteratorDestroy(OH_Drawing_PathIterator* cIter)
{
    if (!cIter) {
        return;
    }
    delete CastToPathIterator(cIter);
}

OH_Drawing_PathIterator* OH_Drawing_PathIteratorCreateWithPath(OH_Drawing_Path* cPath)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = OH_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    return (OH_Drawing_PathIterator*)new PathIterator(*path);
}

OH_Drawing_ErrorCode OH_Drawing_PathIteratorNext(OH_Drawing_PathIterator* cIter,
    OH_Drawing_Point2D* cPoints, const uint32_t count, OH_Drawing_PathIteratorVerb* cVerb)
{
    PathIterator* iter = CastToPathIterator(cIter);
    Point* points = CastToPoint(cPoints);
    if (cIter == nullptr || points == nullptr || cVerb == nullptr || count < 4) {
        return OH_DRAWING_ERROR_INVALID_PARAMETER;
    }
    switch (iter->Next(points))
    {
        case PathVerb::Move:
            *cVerb = OH_Drawing_PathIteratorVerb::PATHITERATOR_VERB_MOVE;
            break;
        case PathVerb::Line:
            *cVerb = OH_Drawing_PathIteratorVerb::PATHITERATOR_VERB_LINE;
            break;
        case PathVerb::Quad:
            *cVerb = OH_Drawing_PathIteratorVerb::PATHITERATOR_VERB_QUAD;
            break;
        case PathVerb::Conic:
            *cVerb = OH_Drawing_PathIteratorVerb::PATHITERATOR_VERB_CONIC;
            break;
        case PathVerb::Cubic:
            *cVerb = OH_Drawing_PathIteratorVerb::PATHITERATOR_VERB_CUBIC;
            break;
        case PathVerb::Close: 
            *cVerb = OH_Drawing_PathIteratorVerb::PATHITERATOR_VERB_CLOSE;
            break;
        case PathVerb::Done: 
            *cVerb = OH_Drawing_PathIteratorVerb::PATHITERATOR_VERB_DONE;
            break;
        default:
            break;
    }
    return OH_DRAWING_SUCCESS;
}

OH_Drawing_ErrorCode OH_Drawing_PathIteratorPeek(OH_Drawing_PathIterator* cIter, OH_Drawing_PathIteratorVerb* cVerb)
{
    PathIterator* iter = CastToPathIterator(cIter);
    if (cIter == nullptr || cVerb == nullptr) {
        return OH_DRAWING_ERROR_INVALID_PARAMETER;
    }
    switch (iter->Peek())
    {
        case PathVerb::Move:
            *cVerb = OH_Drawing_PathIteratorVerb::PATHITERATOR_VERB_MOVE;
            break;
        case PathVerb::Line:
            *cVerb = OH_Drawing_PathIteratorVerb::PATHITERATOR_VERB_LINE;
            break;
        case PathVerb::Quad:
            *cVerb = OH_Drawing_PathIteratorVerb::PATHITERATOR_VERB_QUAD;
            break;
        case PathVerb::Conic:
            *cVerb = OH_Drawing_PathIteratorVerb::PATHITERATOR_VERB_CONIC;
            break;
        case PathVerb::Cubic:
            *cVerb = OH_Drawing_PathIteratorVerb::PATHITERATOR_VERB_CUBIC;
            break;
        case PathVerb::Close: 
            *cVerb = OH_Drawing_PathIteratorVerb::PATHITERATOR_VERB_CLOSE;
            break;
        case PathVerb::Done: 
            *cVerb = OH_Drawing_PathIteratorVerb::PATHITERATOR_VERB_DONE;
            break;
        default:
            break;
    }
    return OH_DRAWING_SUCCESS;
}