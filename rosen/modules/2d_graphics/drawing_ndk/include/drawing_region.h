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

#ifndef C_INCLUDE_DRAWING_REGION_H
#define C_INCLUDE_DRAWING_REGION_H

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
 * @file drawing_region.h
 *
 * @brief Declares functions related to the <b>region</b> object in the drawing module.
 *
 * @since 12
 * @version 1.0
 */

#include "drawing_error_code.h"
#include "drawing_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Enumerates of operations when two regions are combined.
 *
 * @since 12
 * @version 1.0
 */
typedef enum {
    /**
     * Difference operation.
     */
    REGION_OP_MODE_DIFFERENCE,
    /**
     * Intersect operation.
     */
    REGION_OP_MODE_INTERSECT,
    /**
     * Union operation.
     */
    REGION_OP_MODE_UNION,
    /**
     * Xor operation.
     */
    REGION_OP_MODE_XOR,
    /**
     * Reverse difference operation.
     */
    REGION_OP_MODE_REVERSE_DIFFERENCE,
    /**
     * Replace operation.
     */
    REGION_OP_MODE_REPLACE,
} OH_Drawing_RegionOpMode;

/**
 * @brief Creates an <b>OH_Drawing_Region</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @return Returns the pointer to the <b>OH_Drawing_Region</b> object created.
 * @since 12
 * @version 1.0
 */
OH_Drawing_Region* OH_Drawing_RegionCreate(void);

/**
 * @brief Overriding the class Region equals operator.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param from Indicates source of comparison object.
 * @param to Indicates comparison object.
 * @param res Indicates whether the the two regions are equal.
 * @return Returns the error code.
 *         Returns {@link OH_DRAWING_SUCCESS} if the operation is successful.
 *         Returns {@link OH_DRAWING_ERROR_INVALID_PARAMETER} if any of from, to or res is nullptr.
 * @since 16
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_RegionEquals(OH_Drawing_Region* from, OH_Drawing_Region* to, bool* res);

/**
 * @brief Determines whether the region contains the specified coordinates.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param region Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param int32_t x-coordinate.
 * @param int32_t y-coordinate.
 * @return Returns <b>true</b> if (x, y) is inside region; returns <b>false</b> otherwise.
 * @since 12
 * @version 1.0
 */
bool OH_Drawing_RegionContains(OH_Drawing_Region* region, int32_t x, int32_t y);

/**
 * @brief Determines whether region is empty.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param cRegion Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param isEmpty Indicates whether the region is empty.It is <b>true</b> if region is empty;
 *                it is <b>false</b> otherwise.
 * @return Returns the error code {@link OH_Drawing_ErrorCode}.
 *         Returns {@link OH_DRAWING_SUCCESS} if the operation is successful.
 *         Returns {@link OH_DRAWING_ERROR_INVALID_PARAMETER} if cRegion or isEmpty is nullptr.
 * @since 16
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_RegionIsEmpty(OH_Drawing_Region* cRegion, bool* isEmpty);

/**
 * @brief Determines if the area contains multiple rectangles.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param region Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param contain Indicates whether the region contains multiple rectangles.
 * @return Returns the error code.
 *         Returns {@link OH_DRAWING_SUCCESS} if the operation is successful.
 *         Returns {@link OH_DRAWING_ERROR_INVALID_PARAMETER} if any of region or contain is nullptr.
 * @since 16
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_RegionIsComplex(const OH_Drawing_Region* region, bool* contain);

/**
 * @brief Determines whether the region contains the rect.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param region Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param rect Indicates the pointer to an <b>OH_Drawing_Rect</b> object.
 * @param res Indicates whether the the region is equal contains the rect.
 * @return Returns the error code.
 *         Returns {@link OH_DRAWING_SUCCESS} if the operation is successful.
 *         Returns {@link OH_DRAWING_ERROR_INVALID_PARAMETER} if any of region, rect or res is nullptr.
 * @since 16
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_RegionQuickContains(OH_Drawing_Region* region,
    const OH_Drawing_Rect* rect, bool* res);

/**
 * @brief Determines whether two regions does not intersect.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param region Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param other Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param res Indicates whether the rectangle does not intersect with the region.
 * @return Returns the error code.
 *         Returns {@link OH_DRAWING_SUCCESS} if the operation is successful.
 *         Returns {@link OH_DRAWING_ERROR_INVALID_PARAMETER} if any of region, other or res is nullptr.
 * @since 16
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_RegionQuickRejectWithRegion(OH_Drawing_Region* region,
    const OH_Drawing_Region* other, bool* res);

/**
 * @brief Combines two regions.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param region Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param dst Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param op Indicates the operation to apply to combine.
 * @return Returns <b>true</b> if constructed region is not empty; returns <b>false</b> otherwise.
 * @since 12
 * @version 1.0
 */
bool OH_Drawing_RegionOp(OH_Drawing_Region* region, const OH_Drawing_Region* dst, OH_Drawing_RegionOpMode op);

/**
 * @brief Combines regions and rect.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param region Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param rect Indicates the pointer to an <b>OH_Drawing_Rect</b> object.
 * @param other Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param op Indicates the operation to apply to combine.
 * @param res Indicates whether the region is not empty.
 * @return Returns the error code.
 *         Returns {@link OH_DRAWING_SUCCESS} if the operation is successful.
 *         Returns {@link OH_DRAWING_ERROR_INVALID_PARAMETER} if any of region, rect, other or res is nullptr.
 * @since 16
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_RegionOpWithRect(OH_Drawing_Region* region, const OH_Drawing_Rect* rect,
    const OH_Drawing_Region* other, OH_Drawing_RegionOpMode op, bool* res);

/**
 * @brief Determines whether rect and region does not intersect.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param region Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param rect Indicates the pointer to an <b>OH_Drawing_Rect</b> object.
 * @param res Indicates whether the rectangle does not intersect with the region.
 * @return Returns the error code.
 *         Returns {@link OH_DRAWING_SUCCESS} if the operation is successful.
 *         Returns {@link OH_DRAWING_ERROR_INVALID_PARAMETER} if any of region, rect or res is nullptr.
 * @since 16
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_RegionQuickReject(
    const OH_Drawing_Region* region, const OH_Drawing_Rect* rect, bool* res);

/**
 * @brief Get the external rect with the smallest region.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param region Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param rect Indicates the pointer to an <b>OH_Drawing_Rect</b> object.
 * @return Returns the error code.
 *         Returns {@link OH_DRAWING_SUCCESS} if the operation is successful.
 *         Returns {@link OH_DRAWING_ERROR_INVALID_PARAMETER} if region or rect is nullptr.
 * @since 16
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_RegionGetBounds(OH_Drawing_Region* region, OH_Drawing_Rect* rect);

/**
 * @brief Set the region to the specified rect.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param OH_Drawing_Region Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param OH_Drawing_Rect Indicates the pointer to an <b>OH_Drawing_Rect</b> object.
 * @return Return true if constructed Region is not empty.
 * @since 12
 * @version 1.0
 */
bool OH_Drawing_RegionSetRect(OH_Drawing_Region* region, const OH_Drawing_Rect* rect);

/**
 * @brief Constructs a copy of an existing region.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param cRegion Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param cCopy Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param isRegion Indicates whether the constructed region is empty.It is <b>true</b> if region is not empty;
 *                 it is <b>false</b> otherwise.
 * @return Returns the error code {@link OH_Drawing_ErrorCode}.
 *         Returns {@link OH_DRAWING_SUCCESS} if the operation is successful.
 *         Returns {@link OH_DRAWING_ERROR_INVALID_PARAMETER} if any of cRegion, cCopy and isRegion is nullptr.
 * @since 16
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_RegionSetRegion(OH_Drawing_Region* cRegion, const OH_Drawing_Region* cCopy,
    bool* isRegion);

/**
 * @brief Constructs region that matchs outline of path within clip.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param region Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param path Indicates the pointer to an <b>OH_Drawing_Path</b> object.
 * @param clip Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @return Returns <b>true</b> if constructed region is not empty; returns <b>false</b> otherwise.
 * @since 12
 * @version 1.0
 */
bool OH_Drawing_RegionSetPath(OH_Drawing_Region* region, const OH_Drawing_Path* path, const OH_Drawing_Region* clip);

/**
 * @brief Determines whether the region is a rect with positive dimensional.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param cRegion Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param isRect Indicates whether drawable area is a rect.
 * @return Returns the error code.
 *         Returns {@link OH_DRAWING_SUCCESS} if the operation is successful.
 *         Returns {@link OH_DRAWING_ERROR_INVALID_PARAMETER} if cRegion or isRect is nullptr.
 * @since 16
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_RegionIsRect(const OH_Drawing_Region* cRegion, bool* isRect);

/**
 * @brief Translates by dx along the x-axis and dy along the y-axis, and assign the result to the dst region.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param region Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @param dx Indicates the distance to translate on x-axis.
 * @param dy Indicates the distance to translate on y-axis.
 * @param dst Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @return Returns the error code.
 *         Returns {@link OH_DRAWING_SUCCESS} if the operation is successful.
 *         Returns {@link OH_DRAWING_ERROR_INVALID_PARAMETER} if region or dst is nullptr.
 * @since 16
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_RegionTranslate(OH_Drawing_Region* region,
    int32_t dx, int32_t dy, OH_Drawing_Region* dst);

/**
 * @brief Destroys an <b>OH_Drawing_Region</b> object and reclaims the memory occupied by the object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param OH_Drawing_Region Indicates the pointer to an <b>OH_Drawing_Region</b> object.
 * @since 12
 * @version 1.0
 */
void OH_Drawing_RegionDestroy(OH_Drawing_Region*);

#ifdef __cplusplus
}
#endif
/** @} */
#endif
