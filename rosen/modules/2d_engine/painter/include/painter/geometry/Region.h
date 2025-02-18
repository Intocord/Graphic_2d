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

#ifndef PAINTER_INCLUDE_PAINTER_GEOMETRY_REGION_H
#define PAINTER_INCLUDE_PAINTER_GEOMETRY_REGION_H

#include <vector>
#include <string>

#include "painter/Types.h"
#include "painter/geometry/Rect.h"
#include "painter/geometry/Path.h"
#include "painter/geometry/Vertices.h"
#include "core/geometry/PathImpl.h"
#include "utils/utils.h"
#include "dstl/Vector.h"


class RegionImpl;
class Region {
public:
    enum class OpType {
        SUB,                    // target minus operand
        AND,                    // target intersected with operand
        OR,                     // target unioned with operand
        XOR,                    // target exclusive or with operand
        RESUB,                  // operand minus target
        REPLACE,
        MAX_VALUE = REPLACE,
    };

    Region();
    ~Region();
    explicit Region(const IRect& r);
    Region(const Region& region);
    explicit Region(std::shared_ptr<RegionImpl> regionImpl);

    Region& operator=(const Region& other);
    bool operator==(const Region& other) const;
    bool operator!=(const Region& other) const;

    /**
     * @brief Set Region to src. The efficiency of this interface is not high, and it is not recommended to use it.
     * @param Region to copy
     * @return true if src is not empty
     * @version 1.0
     */
    bool Set(const Region& src);
    bool SetEmpty();
    bool IsEmpty() const;
    bool IsRect() const;
    bool IsComplex() const;
    const IRect GetBounds() const;
    const DSTL::Vector<IRect>& GetRects() const;
    bool SetPath(const Path& path, const Region& clip);
    /**
     * @brief set the boundaries of the region.
     * @param IRect that contains four coordinate points
     * @return true if iRect is not empty
     * @version 1.0
     */
    bool SetRect(const IRect& iRect);
    bool IsIntersects(const Region& other) const;
    bool GetBoundaryPath(Path& p) const;

    bool Contains(const Region& other) const;
    bool Contains(int32_t x, int32_t y) const;
    bool Contains(const IRect& iRect) const;

    /**
     * @brief Determine whether the region is a simple rectangle and contains rect.
     * @param rect IRect to contain
     * @return true if rect points are equal or inside. May return false even though Region contains rect.
     * @version 1.0
     */
    bool QuickContains(const IRect& rect) const;
    /**
     * @brief Offset an Region by dx, dy and write the result into dst. An Region can be passed as the
     *        dst parameter to offset the Region in place. If dst is nullptr, it is invalid.
     *        If SkRegion is empty, set dst to be empty.
     * @param dx x-axis offset
     * @param dy y-axis offset
     * @param dst translated result
     * @version 1.0
     */
    void Translate(int dx, int dy, Region* dst);

    bool Op(const IRect& rect, Region::OpType op);
    bool Op(const Region& rgn, Region::OpType op);
    bool Op(const IRect& rect, Region& rgn, Region::OpType op);
    bool Op(Region& rgn, const IRect& rect, Region::OpType op);
    bool Op(Region& rgna, Region& rgnb, Region::OpType op);

    bool QuickReject(const IRect& rect) const;
    Vertices MakeVertices() const;
    const RegionImpl* GetImpl() const;
    RegionImpl* GetImpl();

    std::shared_ptr<DataRef> Serialize() const;
    static Region Deserialize(std::shared_ptr<DataRef> data);

private:
    static constexpr size_t REGIONIMPL_MAXSIZE = 24;
    static constexpr size_t REGIONIMPL_MAXALIGN = 8;
    alignas(REGIONIMPL_MAXALIGN) uint8_t mRegionImplStorage[REGIONIMPL_MAXSIZE];

};

#endif // PAINTER_INCLUDE_PAINTER_GEOMETRY_REGION_H
