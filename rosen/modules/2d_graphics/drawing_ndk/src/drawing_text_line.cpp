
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

#include "drawing_text_line.h"

#include <string>

#include "drawing_rect.h"
#include "object_mgr.h"
#include "skia_txt/txt/paragraph.h"

using namespace OHOS::Rosen;

static OHOS::Rosen::ObjectMgr<ObjectArray> g_lineArrayMgr;
static OHOS::Rosen::ObjectMgr<ObjectArray> g_runArrayMgr;

OH_Drawing_Array* OH_Drawing_TypographyGetTextLines(OH_Drawing_Typography* typography)
{
    if (typography == nullptr) {
        return nullptr;
    }

    auto paragraph = reinterpret_cast<Typography*>(typography)->GetParagraph();
    if (paragraph == nullptr) {
        return nullptr;
    }

    auto textLines = reinterpret_cast<SPText::Paragraph*>(paragraph)->GetTextLines();
    if (textLines.size() == 0) {
        return nullptr;
    }

    LineImpl* textLinesArr = new (std::nothrow) LineImpl[textLines.size()];
    if (textLinesArr == nullptr) {
        return nullptr;
    }
    for (size_t i = 0; i < textLines.size(); ++i) {
        textLinesArr[i].SetSpTextLineBase(textLines[i]);
    }

    std::shared_ptr<ObjectArray> array = std::make_shared<ObjectArray>();
    if (array == nullptr) {
        return nullptr;
    }
    array->ptr = textLinesArr;
    array->num = textLines.size();
    array->type = TEXT_LINE;

    g_lineArrayMgr.AddObject(array, true);
    return reinterpret_cast<OH_Drawing_Array*>(array.get());
}

void OH_Drawing_DestroyTextLines(OH_Drawing_Array* lines)
{
    if (lines == nullptr) {
        return;
    }

    auto arrayLines = reinterpret_cast<ObjectArray*>(lines);
    {
        OBJECTMGR_MODIFY_OBJECT(g_lineArrayMgr, arrayLines, return);

        if (arrayLines != nullptr && arrayLines->type == TEXT_LINE) {
            LineImpl* textLinesArr = reinterpret_cast<LineImpl*>(arrayLines->ptr);
            for (size_t i = 0; i < arrayLines->num; ++i) {
                GetLineMgr().RemoveObject(reinterpret_cast<void*>(&textLinesArr[i]));
            }
            delete[] textLinesArr;
            arrayLines->ptr = nullptr;
            arrayLines->num = 0;
        }
    }
    g_lineArrayMgr.RemoveObject(reinterpret_cast<void*>(arrayLines), true);
}

void OH_Drawing_DestroyTextLine(OH_Drawing_TextLine* line)
{
    if (line != nullptr) {
        {
            OBJECTMGR_MODIFY_OBJECT(GetLineMgr(), line, return);
        }
        GetLineMgr().RemoveObject(reinterpret_cast<void*>(line));
    }
}

OH_Drawing_TextLine* OH_Drawing_GetTextLinesIndex(OH_Drawing_Array* lines, size_t index)
{
    if (lines == nullptr) {
        return nullptr;
    }

    auto arrayLines = reinterpret_cast<ObjectArray*>(lines);
    OBJECTMGR_QUERY_OBJECT(g_lineArrayMgr, arrayLines, return nullptr);
    if (arrayLines != nullptr &&  arrayLines->ptr != nullptr &&
        arrayLines->type == TEXT_LINE && index < arrayLines->num) {
        LineImpl* textLine = reinterpret_cast<LineImpl*>(arrayLines->ptr);
        GetLineMgr().AddObject(std::shared_ptr<LineImpl>(&textLine[index], [](LineImpl* del) {}), false, true);
        return reinterpret_cast<OH_Drawing_TextLine*>(&textLine[index]);
    }

    return nullptr;
}

double OH_Drawing_TextLineGetGlyphCount(OH_Drawing_TextLine* line)
{
    if (line == nullptr) {
        return 0.0;
    }

    auto textLine = reinterpret_cast<LineImpl*>(line);
    OBJECTMGR_QUERY_OBJECT(GetLineMgr(), textLine, return 0.0);
    return textLine->GetGlyphCount();
}

void OH_Drawing_TextLineGetTextRange(OH_Drawing_TextLine* line, size_t* start, size_t* end)
{
    if (line == nullptr || start == nullptr || end == nullptr) {
        return;
    }

    auto textLine = reinterpret_cast<LineImpl*>(line);
    OBJECTMGR_QUERY_OBJECT(GetLineMgr(), textLine, return);
    Boundary range = textLine->GetTextRange();
    *start = range.leftIndex;
    *end = range.rightIndex;
}

OH_Drawing_Array* OH_Drawing_TextLineGetGlyphRuns(OH_Drawing_TextLine* line)
{
    if (line == nullptr) {
        return nullptr;
    }

    OBJECTMGR_QUERY_OBJECT(GetLineMgr(), reinterpret_cast<ObjectArray*>(line), return nullptr);
    auto spTextLines = reinterpret_cast<LineImpl*>(line)->GetSpTextLineBase();
    if (spTextLines == nullptr) {
        return nullptr;
    }

    auto runs = reinterpret_cast<SPText::TextLineBase*>(spTextLines)->GetGlyphRuns();
    if (runs.size() == 0) {
        return nullptr;
    }

    RunImpl* runsArr = new (std::nothrow) RunImpl[runs.size()];
    if (runsArr == nullptr) {
        return nullptr;
    }
    for (size_t i = 0; i < runs.size(); ++i) {
        runsArr[i].SetSpRunBase(runs[i]);
    }

    std::shared_ptr<ObjectArray> array = std::make_shared<ObjectArray>();
    if (array == nullptr) {
        return nullptr;
    }
    array->ptr = runsArr;
    array->num = runs.size();
    array->type = TEXT_RUN;
    g_runArrayMgr.AddObject(array, true);
    return reinterpret_cast<OH_Drawing_Array*>(array.get());
}

void OH_Drawing_DestroyRuns(OH_Drawing_Array* runs)
{
    if (runs == nullptr) {
        return;
    }

    auto arrayRuns = reinterpret_cast<ObjectArray*>(runs);
    {
        OBJECTMGR_MODIFY_OBJECT(g_runArrayMgr, arrayRuns, return);

        if (arrayRuns && arrayRuns->type == TEXT_RUN) {
            RunImpl* runsArr = reinterpret_cast<RunImpl*>(arrayRuns->ptr);
            for (size_t i = 0; i < arrayRuns->num; ++i) {
                GetRunMgr().RemoveObject(reinterpret_cast<void*>(&runsArr[i]));
            }
            delete[] runsArr;
            arrayRuns->ptr = nullptr;
            arrayRuns->num = 0;
        }
    }
    g_runArrayMgr.RemoveObject(reinterpret_cast<void*>(arrayRuns), true);
}

OH_Drawing_Run* OH_Drawing_GetRunsIndex(OH_Drawing_Array* runs, size_t index)
{
    if (runs == nullptr) {
        return nullptr;
    }

    auto arrayRuns = reinterpret_cast<ObjectArray*>(runs);
    OBJECTMGR_QUERY_OBJECT(g_runArrayMgr, arrayRuns, return nullptr);
    if (arrayRuns!= nullptr &&  arrayRuns->ptr != nullptr &&
        arrayRuns->type == TEXT_RUN && index < arrayRuns->num) {
        RunImpl* run = reinterpret_cast<RunImpl*>(arrayRuns->ptr);
        GetRunMgr().AddObject(std::shared_ptr<RunImpl>(&run[index], [](RunImpl* del) {}), false, true);
        return reinterpret_cast<OH_Drawing_Run*>(&run[index]);
    }

    return nullptr;
}

void OH_Drawing_TextLinePaint(OH_Drawing_TextLine* line, OH_Drawing_Canvas* canvas, double x, double y)
{
    if (line == nullptr || canvas == nullptr) {
        return;
    }

    auto textLine = reinterpret_cast<LineImpl*>(line);
    OBJECTMGR_QUERY_OBJECT(GetLineMgr(), textLine, return);
    textLine->Paint(reinterpret_cast<OHOS::Rosen::Drawing::Canvas*>(canvas), x, y);
}

OH_Drawing_TextLine* OH_Drawing_TextLineCreateTruncatedLine(OH_Drawing_TextLine* line, double width, int mode,
    const char* ellipsis)
{
    if (line == nullptr || ellipsis == nullptr) {
        return nullptr;
    }

    auto textLine = reinterpret_cast<LineImpl*>(line);
    OBJECTMGR_QUERY_OBJECT(GetLineMgr(), textLine, return nullptr);
    auto spTextLines = textLine->GetSpTextLineBase();
    if (spTextLines == nullptr) {
        return nullptr;
    }

    std::string ellipsisStr(ellipsis);
    auto truncatedTextLine = reinterpret_cast<SPText::TextLineBase*>(spTextLines)->CreateTruncatedLine(
        width, static_cast<EllipsisModal>(mode), ellipsisStr);
    if (truncatedTextLine == nullptr) {
        return nullptr;
    }

    std::shared_ptr<LineImpl> truncatedLine = std::make_shared<LineImpl>(std::move(truncatedTextLine));
    if (truncatedLine == nullptr) {
        return nullptr;
    }

    GetLineMgr().AddObject(truncatedLine);
    return reinterpret_cast<OH_Drawing_TextLine*>(truncatedLine.get());
}

double OH_Drawing_TextLineGetTypographicBounds(OH_Drawing_TextLine* line, double* ascent, double* descent,
    double* leading)
{
    if (line == nullptr || ascent == nullptr || descent == nullptr || leading == nullptr) {
        return 0.0;
    }

    auto textLine = reinterpret_cast<LineImpl*>(line);
    OBJECTMGR_QUERY_OBJECT(GetLineMgr(), textLine, return 0.0);
    return textLine->GetTypographicBounds(ascent, descent, leading);
}

OH_Drawing_Rect* OH_Drawing_TextLineGetImageBounds(OH_Drawing_TextLine* line)
{
    if (line == nullptr) {
        return nullptr;
    }

    auto textLine = reinterpret_cast<LineImpl*>(line);
    OBJECTMGR_QUERY_OBJECT(GetLineMgr(), textLine, return nullptr);
    auto skRect = textLine->GetImageBounds();
    OH_Drawing_Rect* rect = OH_Drawing_RectCreate(skRect.x(), skRect.y(), skRect.right(), skRect.bottom());
    return rect;
}

double OH_Drawing_TextLineGetTrailingSpaceWidth(OH_Drawing_TextLine* line)
{
    if (line == nullptr) {
        return 0.0;
    }

    auto textLine = reinterpret_cast<LineImpl*>(line);
    OBJECTMGR_QUERY_OBJECT(GetLineMgr(), textLine, return 0.0);
    return textLine->GetTrailingSpaceWidth();
}

int32_t OH_Drawing_TextLineGetIndexForCharacterPosition(OH_Drawing_TextLine* line, OH_Drawing_Point* point)
{
    if (line == nullptr || point == nullptr) {
        return 0;
    }

    auto textLine = reinterpret_cast<LineImpl*>(line);
    OBJECTMGR_QUERY_OBJECT(GetLineMgr(), textLine, return 0);
    return textLine->GetIndexForCharacterPosition(*reinterpret_cast<SkPoint*>(point));
}

double OH_Drawing_TextLineGetOffsetForCharacterIndex(OH_Drawing_TextLine* line, int32_t index, double* secondOffset)
{
    if (line == nullptr) {
        return 0.0;
    }

    auto textLine = reinterpret_cast<LineImpl*>(line);
    OBJECTMGR_QUERY_OBJECT(GetLineMgr(), textLine, return 0.0);
    return textLine->GetOffsetForCharacterIndex(index, secondOffset);
}

void OH_Drawing_TextLineTraversalCharacterOffsetAndIndex(OH_Drawing_TextLine* line, CustomCallback callback)
{
    if (line == nullptr || callback == nullptr) {
        return;
    }

    auto textLine = reinterpret_cast<LineImpl*>(line);
    OBJECTMGR_QUERY_OBJECT(GetLineMgr(), textLine, return);
    bool isHardBreak = false;
    std::map<int32_t, double> offsetMap = textLine->GetIndexAndOffsets(isHardBreak);
    double leftOffset = 0.0;
    const size_t twoNum = 2;
    for (auto it = offsetMap.begin(); it != offsetMap.end(); ++it) {
        for (size_t i = 0; i < twoNum; i++) {
            double offset = (i == 0) ? leftOffset: it->second;
            bool leadingEdge = (i == 0) ? true : false;
            if (callback(offset, it->first, leadingEdge)) {
                return;
            }
        }
        leftOffset = it->second;
    }
    if (isHardBreak && offsetMap.size() > 0) {
        if (!callback(leftOffset, offsetMap.rbegin()->first + 1, true)) {
            callback(leftOffset, offsetMap.rbegin()->first + 1, false);
        }
    }
}

double OH_Drawing_TextLineGetAlignmentOffset(OH_Drawing_TextLine* line, double alignmentFactor, double alignmentWidth)
{
    if (line == nullptr) {
        return 0.0;
    }

    auto textLine = reinterpret_cast<LineImpl*>(line);
    OBJECTMGR_QUERY_OBJECT(GetLineMgr(), textLine, return 0.0);
    return textLine->GetAlignmentOffset(alignmentFactor, alignmentWidth);
}