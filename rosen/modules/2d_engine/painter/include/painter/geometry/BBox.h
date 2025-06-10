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

#ifndef PAINTER_INCLUDE_PAINTER_GEOMETRY_BBOX_H
#define PAINTER_INCLUDE_PAINTER_GEOMETRY_BBOX_H

#include "painter/geometry/Rect.h"
#include "utils/VectorX.h"

struct BBox {
    Rect rect = {};
    bool startRecording = false;

    void AddPoint(const Vector2 &p)
    {
        if (!startRecording) {
            rect.SetLTRB(p.x, p.y, p.x, p.y);
            startRecording = true;
        } else {
            rect = Rect::Union(rect, { p.x, p.y, p.x, p.y }, false);
        }
    }

    void Reset()
    {
        rect = {};
        startRecording = false;
    }
};
#endif // PAINTER_INCLUDE_PAINTER_GEOMETRY_BBOX_H
