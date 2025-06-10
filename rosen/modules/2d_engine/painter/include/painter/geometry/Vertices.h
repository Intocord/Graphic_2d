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

#ifndef PAINTER_INCLUDE_PAINTER_GEOMETRY_VERTICES_H
#define PAINTER_INCLUDE_PAINTER_GEOMETRY_VERTICES_H

#include <optional>
#include <vector>

#include "data_stream/DataRef.h"
#include "painter/color/Color.h"
#include "painter/geometry/BBox.h"
#include "painter/Point.h"
#include "painter/Types.h"
#include "dstl/Vector.h"

class Vertices {
public:
    static constexpr uint32_t DRAWVERTICES_MAX_VERTEXNUM = 65536;
    static constexpr uint32_t DRAWVERTICES_MAX_TOTALSIZE = UINT32_MAX; // defined to restrict vector size
    // Note: Don't change order
    enum VertexMode : uint32_t {
        TRIANGLES_VERTEX,
        TRIANGLESTRIP_VERTEX,
        TRIANGLEFAN_VERTEX
    };

    Vertices(const Vertices& other);
    Vertices(Vertices&& other) noexcept;
    Vertices& operator=(const Vertices& other);
    Vertices& operator=(Vertices&& other) noexcept;

    /**
     * @brief Create a default Vertices, without including any data.
     * @return A Vertices object.
     * @version 1.0
     */
    static Vertices Make();
    /**
     * @brief Create a Vertices using the given arrays of vertices, indices, texs, colorquad.
     * @param mode           VertexMode defining triangles among vertices.
     * @param vertexCount    array of vertices.
     * @param indexCount     array of indices.
     * @param texs           array of texs.
     * @param colorQuads     array of colorQuads. ColorQuad is represented in the color format of uint32_t.
     * @return A Vertices object.
     * @version 1.0
     */
    static Vertices Make(VertexMode mode,
                         const DSTL::Vector<Point>& positions,
                         const DSTL::Vector<uint16_t>& indices,
                         const DSTL::Vector<Point>& texs,
                         const DSTL::Vector<ColorQuad>& colorQuads);
    /**
     * @brief Create a Vertices using the given arrays of vertices, indices, texs, colors.
     * @param mode           VertexMode defining triangles among vertices.
     * @param vertexCount    array of vertices.
     * @param indexCount     array of indices.
     * @param texs           array of texs.
     * @param colors         array of colors. Color is represented in the color format of float * 4.
     * @return A Vertices object.
     * @version 1.0
     */
    static Vertices Make(VertexMode mode,
                         const DSTL::Vector<Point>& positions,
                         const DSTL::Vector<uint16_t>& indices,
                         const DSTL::Vector<Point>& texs,
                         const DSTL::Vector<Color>& colors);


    enum class BuilderFlags : uint32_t {
        HAS_TEXCOORDS   = 1 << 0,
        HAS_COLORS      = 1 << 1,
    };

    struct VerticesStorageInfo {
        size_t vertexCount = 0;
        size_t indexCount = 0;
        size_t texCount = 0;
        size_t colorCount = 0;
        bool IsValid() const;
        uint64_t GetTotalSize() const;
    };

    class Builder {
    public:
        /**
        * @brief Create a builder with assigned length of vertices.
        * @param mode           VertexMode defining triangles among vertices.
        * @param vertexCount    number of vertices.
        * @param indexCount     number of indices.
        * @param builderFlags   whether texcoords/colors is needed.
        * @return               A Builder object.
        * @version 1.0
        */
        Builder(VertexMode mode, size_t vertexCount, size_t indexCount, uint32_t builderFlags);
        bool IsValid() const
        {
            return mVertices != nullptr;
        }

        Point* Positions();
        uint16_t* Indices();        // returns null if there are no indices
        Point* TexCoords();         // returns null if there are no texCoords
        ColorQuad* ColorQuads();    // returns null if there are no colors

        std::shared_ptr<Vertices> Detach();
    private:
        void Init(VertexMode mode, size_t vertexCount, size_t indexCount, bool hasTexs, bool hasColors);
        // holds a partially complete object. only completed in detach()
        std::shared_ptr<Vertices> mVertices;
    };

    /**
     * @brief Get Vertex Mode
     * @return Vertex Mode
     * @version 1.0
     */
    VertexMode GetMode() const
    {
        return mVertMode;
    }

    /**
     * @brief Get Vertex Count
     * @return Vertex Count
     * @version 1.0
     */
    uint32_t GetVertexCount() const
    {
        return mDataSize.vertexCount;
    }

    /**
     * @brief Get Index Count
     * @return Index Count
     * @version 1.0
     */
    uint32_t GetIndexCount() const
    {
        return mDataSize.indexCount;
    }

    /**
     * @brief Get Tex Count
     * @return Tex Count
     * @version 1.0
     */
    uint32_t GetTexCount() const
    {
        return mDataSize.texCount;
    }

    /**
     * @brief Get Color Count
     * @return Color Count
     * @version 1.0
     */
    uint32_t GetColorCount() const
    {
        return mDataSize.colorCount;
    }

    /**
     * @brief Get Bounding Box
     * @return const reference of Bounding Box
     * @version 1.0
     */
    const Rect& GetBBox() const
    {
        return mBbox.rect;
    }

    /**
     * @brief Get const Pointer to Position
     * @return const Pointer to Position
     * @version 1.0
     */
    Point* GetPosition() const
    {
        return mPositions;
    }

    /**
     * @brief Get const Pointer to Index
     * @return const Pointer to Index
     * @version 1.0
     */
    uint16_t* GetIndex() const
    {
        return mIndices;
    }

    /**
     * @brief Get const Pointer to Tex
     * @return const Pointer to Tex
     * @version 1.0
     */
    Point* GetTex() const
    {
        return mTexs;
    }

    /**
     * @brief Get const Pointer to Color
     * @return const Pointer to Color
     * @version 1.0
     */
    Color* GetColor() const
    {
        return mColors;
    }

    bool HasTex() const;
    bool HasColor() const;
    void SetBounds();
    /**
     * @brief Writes data to allow later deserialize of Vertices.
     * @return           DataRef containing serialized Vertices.
     * @version 1.0
     */
    std::shared_ptr<DataRef> Serialize() const;
    /**
     * @brief Reads data of serialized Vertices to construct a Vertices object.
     * @param data       Serialized data.
     * @return           A pointer of constructed Vertices object.
     * @version 1.0
     */
    static std::shared_ptr<Vertices> Deserialize(std::shared_ptr<DataRef> data);

private:
    Vertices() {}
    Vertices(VertexMode mode, const VerticesStorageInfo& size);

    void InitBBox();
    static bool IsValidIndices(VertexMode mode, size_t vertexCount, const DSTL::Vector<uint16_t>& indices);

    struct VerticesInfo {
        VertexMode mode;
        const DSTL::Vector<Point>& positions;
        const DSTL::Vector<uint16_t>& indices;
        const DSTL::Vector<Point>& texs;
        const DSTL::Vector<Color>& colors;
    };

    static Vertices MakeCopy(const VerticesInfo &verticesInfo, const DSTL::Vector<ColorQuad>& colorQuads);
    static void BuildVertices(Vertices& own, VertexMode mode, const VerticesStorageInfo& size);
    static void CopyVertices(Vertices& own, const Vertices& other);
    static void MoveVertices(Vertices& own, Vertices&& other);

    Point*     mPositions = nullptr; // pointing to an array of vertex
    uint16_t*  mIndices = nullptr;   // pointing to an array of index
    Point*     mTexs = nullptr;      // pointing to an array of tex
    Color*     mColors = nullptr;    // pointing to an array of color
    /**
     *  mColorQuads is designed to interface with the adaptor layer ColorQuad (of type uint32_t).
     *  When Builder creates Vertices, mColorQuads and mColors will point to the same memory.
     *  When Builder calls Detach, ColorQuads will be converted to Colors and mColorQuads set to nullptr.
     */
    ColorQuad* mColorQuads = nullptr;
    DSTL::Vector<uint8_t> mStorage;
    VerticesStorageInfo mDataSize;

    BBox mBbox;
    VertexMode mVertMode = VertexMode::TRIANGLES_VERTEX;
};
#endif // PAINTER_INCLUDE_PAINTER_GEOMETRY_VERTICES_H
