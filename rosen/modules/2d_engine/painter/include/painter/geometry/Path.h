PAINTER/*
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

#ifndef PAINTER_INCLUDE_PAINTER_GEOMETRY_PATH_H
#define PAINTER_INCLUDE_PAINTER_GEOMETRY_PATH_H

#include <vector>
#include <string>
#include <memory>

#include "data_stream/DataRef.h"
#include "painter/Types.h"
#include "painter/Point.h"
#include "painter/geometry/Rect.h"
#include "painter/geometry/RRect.h"
#include "painter/image/Image.h"
#include "utils/VectorX.h"
#include "utils/MatrixX.h"
#include "dstl/Vector.h"

class Paint;

enum class PathDirection {
    // clockwise direction for adding contours
    E_CW,
    // counter-clockwise direction for adding contours
    E_CCW,
    E_UNKNOWN,
};

enum class PathFillType {
    /**
     * fill pixels of non-zero winding number.
     */
    E_WINDING,
    /**
     * fill pixels of odd winding number.
     */
    E_EVENODD,
    /**
     * fill pixels of zero winding number.
     */
    E_INVERSE_WINDING,
    /**
     * fill pixels of even winding number.
     */
    E_INVERSE_EVENODD,
};

enum class ApplyPerspectiveClip {
    E_NO,
    E_YES,
};

enum class AddPathMode {
    E_APPEND, // start a new contour
    E_EXTEND, // extend last contour
};

enum class PathMeasureMatrixFlag {
    E_POSITON,
    E_TANGENT,
    E_BOTH,
};

class PathImpl;
class RawIterImpl;

class Path {
public:
    /*
        Writes Path to buffer, returning the number of bytes written.
        Pass nullptr to obtain the storage size.
    */
    size_t WriteToMemory(void* buffer) const;
    /*
        Initializes Path from buffer of size length.
        Returns zero on failure.
    */
    size_t ReadFromMemory(const void* buffer, size_t length);
    bool BuildFromSVGString(const std::string& str);
    enum class PathEncoding { E_ABSOLUTE, E_RELATIVE };
    void BuildToSVGString(std::string& str, PathEncoding encoding = PathEncoding::E_ABSOLUTE) const;
    Path();
    Path(const Path& path);
    explicit Path(const std::shared_ptr<PathImpl>& impl);
    ~Path();
    Path& operator=(const Path& path);

    friend bool operator==(const Path& a, const Path& b);
    friend bool operator!=(const Path& a, const Path& b);

    // reinitialize Path
    void Reset();
    void MoveTo(float x, float y);
    void LineTo(float x, float y);
    /*
        x1: x-coordinate of the control point
        y1: y-coordinate of the control point
        x2: x-coordinate of the end point
        y2: y-coordinate of the end point
    */
    void QuadTo(float x1, float y1, float x2, float y2);
    /*
        x1: x-coordinate of the first control point
        y1: y-coordinate of the first control point
        x2: x-coordinate of the second control point
        y2: y-coordinate of the second control point
        x3: x-coordinate of the end point
        y3: y-coordinate of the end point
    */
    void CubicTo(float x1, float y1, float x2, float y2, float x3, float y3);
    /*
        x1: x-coordinate of the control point
        y1: y-coordinate of the control point
        x2: x-coordinate of the end point
        y2: y-coordinate of the end point
        weight: weight of added conic
    */
    void ConicTo(float x1, float y1, float x2, float y2, float weight);
    void RMoveTo(float x, float y);
    void RLineTo(float x, float y);
    void RQuadTo(float x1, float y1, float x2, float y2);
    void RCubicTo(float x1, float y1, float x2, float y2, float x3, float y3);
    void RConicTo(float x1, float y1, float x2, float y2, float weight);

    enum class ArcSize {
        E_SMALL_ARCSIZE, // smaller of arc pair
        E_LARGE_ARCSIZE, // larger of arc pair
    };
    /*
        oval:         bounds of ellipse containing arc
        startAngle:   starting angle of arc in degrees
        sweepAngle:   sweep, in degrees. Positive is clockwise; treated modulo 360
        forceMoveTo:  true to start a new contour with arc
    */
    void ArcTo(const Rect& oval, float startAngle, float sweepAngle, bool forceMoveTo = false);
    /**
     * @brief Appends arc to Path.
     * @param rx           x-axis radius of oval
     * @param ry           y-axis radius of oval
     * @param xAxisRotate  x-axis rotation in degrees; positive values are clockwise
     * @param largeArc     chooses smaller or larger arc
     * @param sweep        chooses clockwise or counterclockwise arc
     * @param dx           x-axis position of arc end
     * @param dy           y-axis position of arc end
     */
    void ArcTo(float rx, float ry, float xAxisRotate, ArcSize largeArc, PathDirection sweep, float x, float y);
    /**
     * @brief Appends arc to Path, relative to last point.
     * @param rx           x-axis radius of oval
     * @param ry           y-axis radius of oval
     * @param xAxisRotate  x-axis rotation in degrees; positive values are clockwise
     * @param largeArc     chooses smaller or larger arc
     * @param sweep        chooses clockwise or counterclockwise arc
     * @param dx           x-axis offset end of arc from last point
     * @param dy           y-axis offset end of arc from last point
     */
    void RArcTo(float rx, float ry, float xAxisRotate, ArcSize largeArc, PathDirection sweep, float dx, float dy);
    void ArcTo(float x1, float y1, float x2, float y2, float radius);
    void Close();
    void AddRect(const Rect& rect, PathDirection dir = PathDirection::E_CW);
    void AddRect(const Rect& rect, PathDirection dir, unsigned start);
    void AddOval(const Rect& oval, PathDirection dir = PathDirection::E_CW);
    void AddOval(const Rect& oval, PathDirection dir, unsigned start);
    void AddRRect(const RRect& rrect, PathDirection dir = PathDirection::E_CW);
    void AddCircle(float x, float y, float radius, PathDirection dir = PathDirection::E_CW);
    void AddArc(const Rect& rect, float startAngle, float sweepAngle);
    void AddPoly(const DSTL::Vector<Point>& points, bool close);
    void AddRoundRect(const Rect& rect, float rx, float ry, PathDirection dir = PathDirection::E_CW);

    void AddPath(const Path& src, float offsetX, float offsetY, AddPathMode mode = AddPathMode::E_APPEND);
    void AddPath(const Path& src, AddPathMode mode = AddPathMode::E_APPEND);
    void AddPath(const Path& src, const Matrix3& matrix, AddPathMode mode = AddPathMode::E_APPEND);
    void ReverseAddPath(const Path& src);
    bool Interpolate(const Path& ending, float weight, Path* out) const;

    void Offset(float dx, float dy);
    void Offset(Path* dst, float dx, float dy);
    void Transform(const Matrix3& matrix);
    void Transform(const Matrix3& matrix, Path* dst, ApplyPerspectiveClip pc = ApplyPerspectiveClip::E_YES);

    enum Verb {
        E_MOVE_VERB,
        E_LINE_VERB,
        E_QUAD_VERB,
        E_CONIC_VERB,
        E_CUBIC_VERB,
        E_CLOSE_VERB,
        E_DONE_VERB = E_CLOSE_VERB + 1,
        E_ERROR_VERB
    };

    /** \class Path::Iter
        Iterates through the verb array of Path, associated Point array and conic weight.
    */
    class Iter {
    public:
        /**
         * @brief   Initializes Path::Iter with an empty Path. Using next() on this Iter returns E_DONE_VERB.
         * @return  Path::Iter of an empty Path.
         * @version 1.0
        */
        Iter();

        /**
         * @brief   Sets Path::Iter to return the elements of verb array, Point array, and conic weight in the path.
         * @param   path:   Path to iterate.
         * @param   forceClose: If true, Path::Iter adds E_LINE_VERB and E_CLOSE_VERB after each open contour,
                                path is not changed.
         * @return  Path::Iter of path.
         * @version 1.0
        */
        Iter(const Path &path, bool forceClose);

        /**
         * @brief   Sets Path::Iter to return the elements of verb array, Point array, and conic weight in the path.
         * @param   path:   Path to iterate.
         * @param   forceClose: If true, Path::Iter adds E_LINE_VERB and E_CLOSE_VERB after each open contour,
                                path is not changed.
         * @return  Path::Iter of path
         * @version 1.0
        */
        void SetPath(const Path &path, bool forceClose);

        /**
         * @brief   Returns the next Path::Verb in the verb array and advances Path::Iter.
            E_DONE_VERB is returned when the Path::Verb in verb array is exhausted.
            0 to 4 Points are stored in pts, depending on the Path::Verb returned.
         * @param   pts:    storage for Point data describing returned Path::Verb
         * @return  next Path::Verb
         * @version 1.0
        */
        Verb Next(Point pts[4]);

        /**
         * @brief   Returns conic weight if next() returned E_CONIC_VERB. If next() has not been called,
            or if next() does not return E_CONIC_VERB, the result is undefined.
         * @return  conic weight for conic Point returned by next()
                    Return -1 means that no Path is passed to the iterator.
         * @version 1.0
        */
        float ConicWeight() const;

        /**
         * @brief   Check whether the last ELine_Verb returned by next() was generated by E_Closed_VERB.
            If next() has not been called, or if next() does not return E_LINE_VERB, the result is undefined.
         * @return  true if last E_LINE_VERB was generated by EClose_Verb.
         * @version 1.0
        */
        bool IsCloseLine() const;

        /**
         * @brief   Returns true if subsequent calls to next() return E_CLOSE_VERB before returning E_MOVE_VERB.
            If true, the Path::Iter end with E_CLOSE_VERB, or have force close set to true at initialization.
         * @return  true if contour is closed.
         * @version 1.0
        */
        bool IsClosedContour() const;

    private:
        const Point *mPts = nullptr;
        const uint8_t *mVerbs = nullptr;
        const uint8_t *mVerbStop = nullptr;
        const float *mConicWeights = nullptr;
        Point mMoveTo;
        Point mLastPt;
        bool mForceClose = false;
        bool mNeedClose = false;
        bool mCloseLine = false;

        /**
         * @brief   Returns E_CLOSE_VERB if the last point is equal to the first point, The point is stored in pts.
            Returns E_LINE_VERB if the last point is not equal to the first point, The two points are stored in pts.
         * @param   pts:    storage for Point data describing returned Path::Verb.
         * @return  E_CLOSE_VERB or E_LINE_VERB.
         * @version 1.0
        */
        Verb AutoClose(Point pts[2]);
    };

    class RawIter {
    public:
        /**
         * @brief   Initializes Path::RawIter with an empty Path. Using next() on this Iter returns E_DONE_VERB.
         * @return  Path::RawIter of an empty Path.
         * @version 1.0
        */
        RawIter();

        /**
         * @brief   Sets Path::RawIter to return the elements of verb array, Point array, and conic weight in the path.
         * @param   path:   Path to iterate.
         * @return  Path::RawIter of path.
         * @version 1.0
        */
        RawIter(const Path& path);

        /**
         * @brief   Sets Path::RawIter to return the elements of verb array, Point array, and conic weight in the path.
         * @param   path:   Path to iterate.
         * @return  Path::RawIter of path.
         * @version 1.0
        */
        void SetPath(const Path& path);

        /**
         * @brief   Returns the next Path::Verb in the verb array and advances Path::RawIter.
         * @param   pts:    storage for Point data describing returned Path::Verb.
         * @return  next Path::Verb.
         * @version 1.0
        */
        Verb Next(Point pts[4]);

        /**
         * @brief   Returns the next Path::Verb in the verb array, not advances Path::RawIter.
         * @return  Relative to the current RawIter, next Path::Verb in the verb array.
         * @version 1.0
        */
        Verb Peek() const;

        /**
         * @brief   Returns conic weight if next() returned E_CONIC_VERB. If next() has not been called,
            or if next() does not return E_CONIC_VERB, the result is undefined.
         * @return  conic weight for conic Point returned by next().
         * @version 1.0
        */
        float ConicWeight() const;

    private:
        std::shared_ptr<RawIterImpl> mRawIterImpl = nullptr;
    };

    Path::Iter GetPathIterator(bool forceClose);
    Path::RawIter GetPathRawIter();
    void SetIsVolatile(bool isVolatile);
    bool IsVolatile() const;
    void SetFillType(PathFillType ft);
    PathFillType GetFillType() const;
    bool IsInverseFillType() const;
    bool IsWindingFillType() const;
    void RemoveFillTypeInverse();

    bool IsClose(bool forceClosed) const;
    /** return true if path is equivalent to rect when filled.
        If false: rect, isClosed, and direction are unchanged.
        If true: rect, isClosed, and direction are written if not nullptr.
        @param rect         bound of equivalent rect
        @param isClosed     set to true if path is closed
        @param direction    set to path direction
     */
    bool IsRect(Rect& rect, bool* isClosed = nullptr, PathDirection* direction = nullptr) const;
    bool IsRRect(RRect& rrect) const;
    bool IsOval(Rect& rect) const;
    bool IsConvex() const;
    bool IsEmpty() const;
    bool IsLineShape() const;
    bool IsBoundsEmpty() const;
    bool IsPolyShape() const;
    bool IsFinite() const;
    Rect GetBound() const;
    uint32_t CountPoints() const;
    uint32_t CountVerbs() const;
    PathDirection GetFirstDirection() const;
    DSTL::Vector<Point> GetPolyLinePoints() const;

    /*
        Returns true if rect is contained by Path.
        This method is conservative. it may return false when rect is actually contained by Path.
        For now, only returns true if Path has one contour and is convex.
    */
    bool Contains(const Rect& rect) const;
    bool Contains(float x, float y) const;
    float GetLength(bool forceClosed) const;
    bool GetPositionAndTangent(float distance, Point& position, Point& tangent, bool forceClosed) const;
    bool GetMatrix(bool forceClosed, float distance, PathMeasureMatrixFlag flag, Matrix3& matrix) const;
    uint32_t GetUniqueId() const;
    uint64_t GetShapeKey() const;
    void SetImpl(std::shared_ptr<PathImpl> impl);
    // only works for stroke or strokeAndFill style
    static Path GetFillPath(const Path& path, const Paint& paint, float scale);
    static uint32_t ToTriangles(const Path& path, float scale, DSTL::Vector<uint32_t>& vertices,
        const Rect& clipBound = {});
    static uint32_t ToAATriangles(const Path& path, float scale, DSTL::Vector<uint32_t>& vertices,
        const Rect& clipBound = {});
    PathImpl* GetImpl() const;
    std::shared_ptr<DataRef> Serialize() const;
    void Deserialize(const void* data, const size_t size);

    /**
     * @brief Writes text representation of Path to string.
     * @param indentNum     The number of spaces preceding each line.
     * @return              A string that has already been written into Path's information.
     */
    std::string DumpInfo(uint32_t indentNum = 0) const;

private:
    // PATHIMPL_MAXSIZE : Size of class PathImpl
    static constexpr size_t PATHIMPL_MAXSIZE = 16;
    // PATHIMPL_MAXALIGN : Align of class PathImpl
    static constexpr size_t PATHIMPL_MAXALIGN = 8;
    // mPathImplStorage is similar to mRegionImplStorage ,
    // PathImpl will be constructed in the memory space of mPathImplStorage.
    alignas(PATHIMPL_MAXALIGN) uint8_t mPathImplStorage[PATHIMPL_MAXSIZE];
};

enum class PathOp {
    E_DIFFERENCE_PATH_OP,         // subtract the op path from the first path
    E_INTERSECT_PATH_OP,          // intersect the two paths
    E_UNION_PATH_OP,              // union (inclusive-or) the two paths
    E_XOR_PATH_OP,                // exclusive-or the two paths
    E_REVERSE_DIFFERENCE_PATH_OP,  // subtract the first path from the op path
};
#endif // PAINTER_INCLUDE_PAINTER_GEOMETRY_PATH_H
