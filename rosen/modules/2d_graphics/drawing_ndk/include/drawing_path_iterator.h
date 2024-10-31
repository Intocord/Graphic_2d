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

#ifndef C_INCLUDE_DRAWING_PATH_ITERATOR_H
#define C_INCLUDE_DRAWING_PATH_ITERATOR_H

/**
 * @addtogroup Drawing
 * @{
 *
 * @brief Provides functions such as 2D graphics rendering, text drawing, and image display.
 * 
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 *
 * @since 8
 * @version 1.0
 */

/**
 * @file drawing_path_iterator.h
 *
 * @brief Declares functions related to the <b>path</b> object in the drawing module.
 *
 * @since 14
 * @version 1.0
 */

#include "drawing_error_code.h"
#include "drawing_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Types of operation for the path.
 *
 * @since 14
 * @version 1.0
 */
typedef enum {
    /** move operation */
    PATHITERATOR_VERB_MOVE,
    /** line operation */
    PATHITERATOR_VERB_LINE,
    /** quad operation */
    PATHITERATOR_VERB_QUAD,
    /** conic operation */
    PATHITERATOR_VERB_CONIC,
    /** cubic operation */
    PATHITERATOR_VERB_CUBIC,
    /** close operation */
    PATHITERATOR_VERB_CLOSE,
    /** all operations done */
    PATHITERATOR_VERB_DONE  = PATHITERATOR_VERB_CLOSE + 1
} OH_Drawing_PathIteratorVerb;

/**
 * @brief Creates an <b>OH_Drawing_PathIterator</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @return Returns the pointer to the <b>OH_Drawing_PathIterator</b> object created.
 * @since 14
 * @version 1.0
 */
OH_Drawing_PathIterator* OH_Drawing_PathIteratorCreate(void);

/**
 * @brief Creates an <b>OH_Drawing_PathIterator</b> object with path.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param path Indicates the pointer to an <b>OH_Drawing_Path</b> object.
 * @return Returns the pointer to the <b>OH_Drawing_PathIterator</b> object created.
 * @since 14
 * @version 1.0
 */
OH_Drawing_PathIterator* OH_Drawing_PathIteratorCreateWithPath(OH_Drawing_Path* path);

/**
 * @brief Destroys an <b>OH_Drawing_PathIterator</b> object and reclaims the memory occupied by the object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param iter Indicates the pointer to an <b>OH_Drawing_PathIterator</b> object.
 * @since 14
 * @version 1.0
 */
void OH_Drawing_PathIteratorDestroy(OH_Drawing_PathIterator* iter);

/**
 * @brief Get next verb in this iterator's path, and fill entries in the point2D array
 * with point data (if any) for that operation, the point2D array size must be 4 or more.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param iter Indicates the pointer to an <b>OH_Drawing_PathIterator</b> object.
 * @param points Indicates the pointer to an <b>OH_Drawing_Point2D</b> object.
 * @param count Indicates the array size of the point2D.
 * @param verb Indicates the next verb in this iterator's path.
 * @return Returns the error code.
 *         Returns {@link OH_DRAWING_SUCCESS} if the operation is successful.
 *         Returns {@link OH_DRAWING_ERROR_INVALID_PARAMETER} if count < 4, iter, points or verb is nullptr.
 * @since 14
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_PathIteratorNext(OH_Drawing_PathIterator* iter,
    OH_Drawing_Point2D* points, const uint32_t count, OH_Drawing_PathIteratorVerb* verb);

/**
 * @brief Ger the next verb in the iteration, or PATHITERATOR_VERB_DONE if there are no more elements.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param iter Indicates the pointer to an <b>OH_Drawing_PathIterator</b> object.
 * @param verb Indicates the next verb in the iteration.
 * @return Returns the error code.
 *         Returns {@link OH_DRAWING_SUCCESS} if the operation is successful.
 *         Returns {@link OH_DRAWING_ERROR_INVALID_PARAMETER} if iter or verb is nullptr.
 * @since 14
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_PathIteratorPeek(OH_Drawing_PathIterator* iter, OH_Drawing_PathIteratorVerb* verb);

#ifdef __cplusplus
}
#endif
/** @} */
#endif
